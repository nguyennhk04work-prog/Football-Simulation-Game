#include "FootballSimCore/MatchRuntime.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <new>

namespace {
// The benchmark is single-threaded. Keep allocation counters thread-local and
// disable the instrumentation entirely during timing samples.
thread_local bool trackAllocations = false;
std::size_t allocations = 0U;
std::size_t bytes = 0U;
footballsim::MatchState makeState() {
    footballsim::MatchState state{};
    state.ball = {99U, {{0.5, 0.0, 0.5}, 0.11}, {-6.0, 0.0, 0.0}, 1.0};
    state.players.reserve(22U);
    for (std::uint64_t i = 0; i < 22U; ++i) {
        footballsim::MatchPlayerState player{};
        player.id = i + 1U;
        player.teamId = static_cast<std::uint8_t>(i / 11U);
        player.motion.position = {static_cast<double>(i % 11U) * 4.0,
                                  static_cast<double>(i / 11U) * 20.0};
        player.movement = {20.0, 8.0, 8.0, 12.0};
        state.players.push_back(player);
    }
    return state;
}
}
void* operator new(std::size_t size) {
    if (void* p = std::malloc(size == 0U ? 1U : size)) {
        if (trackAllocations) {
            ++allocations;
            bytes += size;
        }
        return p;
    }
    throw std::bad_alloc();
}
void* operator new[](std::size_t size) {
    if (void* p = std::malloc(size == 0U ? 1U : size)) {
        if (trackAllocations) {
            ++allocations;
            bytes += size;
        }
        return p;
    }
    throw std::bad_alloc();
}
void operator delete(void* p) noexcept { std::free(p); }
void operator delete[](void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }
void operator delete[](void* p, std::size_t) noexcept { std::free(p); }

int main() {
    using namespace footballsim;
    using clock = std::chrono::steady_clock;
    const auto initial = makeState();
    std::vector<MatchPlayerCommand> commands;
    commands.reserve(22U);
    for (std::uint64_t i = 0; i < 22U; ++i) {
        MatchPlayerCommand command{};
        command.playerId = i + 1U;
        const double direction = i == 0U ? -1.0 : (i < 11U ? 1.0 : -1.0);
        command.movement.requestedAcceleration = {direction * 1.5, (i % 2U == 0U) ? 0.2 : -0.2};
        commands.push_back(command);
    }
    MatchRuntimeConfig config{};
    config.maxSubstepsPerAdvance = 1U;
    config.gravityAcceleration = 0.0;
    constexpr std::size_t callsPerSample = 1000U;
    // Twenty-one independent batches provide enough observations for a discrete
    // nearest-rank p95 (the 20th ordered sample) while retaining an exact
    // middle observation for the median, rather than labelling a small-sample
    // maximum as p95.
    constexpr std::size_t sampleCount = 21U;
    constexpr std::size_t p95Index = (sampleCount * 95U + 99U) / 100U - 1U;
    static_assert(p95Index < sampleCount);
    for (int i = 0; i < 100; ++i) (void)advanceMatch(initial, 1.0 / 60.0, commands, config);

    double checksum = 0.0;
    // Measure the call/setup allocation floor with no fixed substep. Comparing
    // it with the existing one-substep sample estimates allocations introduced
    // by fixed-step execution without claiming per-function attribution.
    std::array<double, sampleCount> setupAllocationSamples{};
    std::array<double, sampleCount> setupByteSamples{};
    for (std::size_t sample = 0; sample < sampleCount; ++sample) {
        allocations = 0U;
        bytes = 0U;
        trackAllocations = true;
        for (std::size_t i = 0; i < callsPerSample; ++i) {
            const auto result = advanceMatch(initial, 0.0, commands, config);
            checksum += result.state.timeSeconds;
        }
        trackAllocations = false;
        setupAllocationSamples[sample] =
            static_cast<double>(allocations) / callsPerSample;
        setupByteSamples[sample] =
            static_cast<double>(bytes) / callsPerSample;
    }

    std::array<double, sampleCount> allocationSamples{};
    std::array<double, sampleCount> byteSamples{};
    std::array<double, sampleCount> timeSamples{};
    std::size_t contactEventsTotal = 0U;
    std::size_t trajectorySegmentsTotal = 0U;
    for (std::size_t sample = 0; sample < sampleCount; ++sample) {
        // Allocation attribution and wall-clock timing are separate passes.
        // The timed pass therefore skips counter updates; the operator-new shim
        // still performs one thread-local enable check for each allocation.
        allocations = 0U;
        bytes = 0U;
        trackAllocations = true;
        for (std::size_t i = 0; i < callsPerSample; ++i) {
            const auto result = advanceMatch(initial, 1.0 / 60.0, commands, config);
            checksum += result.state.timeSeconds;
        }
        trackAllocations = false;
        allocationSamples[sample] =
            static_cast<double>(allocations) / callsPerSample;
        byteSamples[sample] =
            static_cast<double>(bytes) / callsPerSample;

        std::size_t steps = 0U;
        const auto start = clock::now();
        for (std::size_t i = 0; i < callsPerSample; ++i) {
            const auto result = advanceMatch(initial, 1.0 / 60.0, commands, config);
            steps += result.substepsExecuted;
            contactEventsTotal += result.contactEvents.size();
            trajectorySegmentsTotal += result.ballTrajectory.size();
            checksum += result.state.timeSeconds + static_cast<double>(result.contactEvents.size()) + static_cast<double>(result.ballTrajectory.size());
        }
        const auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
            clock::now() - start).count();
        timeSamples[sample] = static_cast<double>(ns) / steps;
    }

    std::sort(setupAllocationSamples.begin(), setupAllocationSamples.end());
    std::sort(setupByteSamples.begin(), setupByteSamples.end());
    std::sort(allocationSamples.begin(), allocationSamples.end());
    std::sort(byteSamples.begin(), byteSamples.end());
    std::sort(timeSamples.begin(), timeSamples.end());
    const auto median = sampleCount / 2U;
    const double incrementalAllocations = std::max(
        0.0, allocationSamples[median] - setupAllocationSamples[median]);
    const double incrementalBytes = std::max(
        0.0, byteSamples[median] - setupByteSamples[median]);
    std::cout << "MatchRuntime diagnostic benchmark (not a performance gate)\n"
              << "players=22 commands=22 fixed_hz=60 substeps_per_call=1 calls_per_sample="
              << callsPerSample << " samples=" << sampleCount << '\n'
              << "zero_substep_setup_allocations_per_call_median=" << setupAllocationSamples[median] << '\n'
              << "zero_substep_setup_bytes_per_call_median=" << setupByteSamples[median] << '\n'
              << "one_substep_total_allocations_per_call_median=" << allocationSamples[median] << '\n'
              << "one_substep_total_bytes_per_call_median=" << byteSamples[median] << '\n'
              << "estimated_incremental_step_allocations_per_call=" << incrementalAllocations << '\n'
              << "estimated_incremental_step_bytes_per_call=" << incrementalBytes << '\n'
              << "allocations_per_call_median=" << allocationSamples[median] << '\n'
              << "bytes_per_call_median=" << byteSamples[median] << '\n'
              << "ns_per_substep_median=" << std::fixed << std::setprecision(1)
              << timeSamples[median] << '\n'
              << "ns_per_substep_p95_nearest_rank=" << timeSamples[p95Index] << '\n'
              << "ns_per_substep_max=" << timeSamples.back() << '\n'
              << "contact_events_per_call=" << static_cast<double>(contactEventsTotal) / (callsPerSample * sampleCount) << '\n'
              << "trajectory_segments_per_call=" << static_cast<double>(trajectorySegmentsTotal) / (callsPerSample * sampleCount) << '\n'
              << "checksum=" << checksum << '\n'
              << "note=timing uses a separate pass with counter updates disabled (operator-new shim retains a thread-local flag check); allocation counts cover scalar/array new on benchmark thread; aligned allocations excluded\n";
}
