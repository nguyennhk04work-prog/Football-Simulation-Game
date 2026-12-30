#include "FootballSimCore/MatchRuntime.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <new>

namespace {
std::atomic<std::size_t> allocations{0U};
std::atomic<std::size_t> bytes{0U};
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
        allocations.fetch_add(1U, std::memory_order_relaxed);
        bytes.fetch_add(size, std::memory_order_relaxed);
        return p;
    }
    throw std::bad_alloc();
}
void* operator new[](std::size_t size) {
    if (void* p = std::malloc(size == 0U ? 1U : size)) {
        allocations.fetch_add(1U, std::memory_order_relaxed);
        bytes.fetch_add(size, std::memory_order_relaxed);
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

    std::array<double, sampleCount> allocationSamples{};
    std::array<double, sampleCount> byteSamples{};
    std::array<double, sampleCount> timeSamples{};
    double checksum = 0.0;
    std::size_t contactEventsTotal = 0U;
    std::size_t trajectorySegmentsTotal = 0U;
    for (std::size_t sample = 0; sample < sampleCount; ++sample) {
        allocations.store(0U, std::memory_order_relaxed);
        bytes.store(0U, std::memory_order_relaxed);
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
        allocationSamples[sample] =
            static_cast<double>(allocations.load(std::memory_order_relaxed)) / callsPerSample;
        byteSamples[sample] =
            static_cast<double>(bytes.load(std::memory_order_relaxed)) / callsPerSample;
        timeSamples[sample] = static_cast<double>(ns) / steps;
    }

    std::sort(allocationSamples.begin(), allocationSamples.end());
    std::sort(byteSamples.begin(), byteSamples.end());
    std::sort(timeSamples.begin(), timeSamples.end());
    const auto median = sampleCount / 2U;
    std::cout << "MatchRuntime diagnostic benchmark (not a performance gate)\n"
              << "players=22 commands=22 fixed_hz=60 substeps_per_call=1 calls_per_sample="
              << callsPerSample << " samples=" << sampleCount << '\n'
              << "allocations_per_call_median=" << allocationSamples[median] << '\n'
              << "bytes_per_call_median=" << byteSamples[median] << '\n'
              << "ns_per_substep_median=" << std::fixed << std::setprecision(1)
              << timeSamples[median] << '\n'
              << "ns_per_substep_p95_nearest_rank=" << timeSamples[p95Index] << '\n'
              << "ns_per_substep_max=" << timeSamples.back() << '\n'
              << "contact_events_per_call=" << static_cast<double>(contactEventsTotal) / (callsPerSample * sampleCount) << '\n'
              << "trajectory_segments_per_call=" << static_cast<double>(trajectorySegmentsTotal) / (callsPerSample * sampleCount) << '\n'
              << "checksum=" << checksum << '\n'
              << "note=median and nearest-rank p95 across independent batches; counts scalar/array new; aligned allocations excluded\n";
}
