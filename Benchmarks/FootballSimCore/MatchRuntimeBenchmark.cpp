#include "FootballSimCore/MatchRuntime.h"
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
    state.ball = {99U, {{100.0, 100.0, 5.0}, 0.11}, {}, 1.0};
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
    MatchRuntimeConfig config{};
    config.maxSubstepsPerAdvance = 120U;
    constexpr std::size_t calls = 30U;
    for (int i = 0; i < 5; ++i) (void)advanceMatch(initial, 2.0, {}, config);
    allocations.store(0U, std::memory_order_relaxed);
    bytes.store(0U, std::memory_order_relaxed);
    std::size_t steps = 0U;
    double checksum = 0.0;
    const auto start = clock::now();
    for (std::size_t i = 0; i < calls; ++i) {
        const auto result = advanceMatch(initial, 2.0, {}, config);
        steps += result.substepsExecuted;
        checksum += result.state.timeSeconds;
    }
    const auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(clock::now() - start).count();
    std::cout << "MatchRuntime diagnostic benchmark (not a performance gate)\n"
              << "players=22 fixed_hz=60 substeps_per_call=120 calls=" << calls << '\n'
              << "allocations_per_call=" << static_cast<double>(allocations.load()) / calls << '\n'
              << "bytes_per_call=" << static_cast<double>(bytes.load()) / calls << '\n'
              << "ns_per_substep=" << std::fixed << std::setprecision(1)
              << static_cast<double>(ns) / steps << '\n'
              << "checksum=" << checksum << '\n'
              << "note=counts scalar/array new; aligned allocations excluded\n";
}
