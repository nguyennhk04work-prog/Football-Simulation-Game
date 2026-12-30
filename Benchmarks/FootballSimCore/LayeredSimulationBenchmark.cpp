#include "FootballSimCore/BallPossession.h"
#include "FootballSimCore/Collision.h"
#include "FootballSimCore/PerceptionMemory.h"
#include "FootballSimCore/WorldStep.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <new>
#include <vector>

namespace {
std::atomic<std::size_t> allocations{0U};
std::atomic<std::size_t> bytes{0U};

struct Measurement {
    double allocationsPerCall{};
    double bytesPerCall{};
    double nanosecondsPerCall{};
    double checksum{};
};

template <typename F>
Measurement measure(F&& operation, const std::size_t callsPerSample = 1000U) {
    constexpr std::size_t sampleCount = 5U;
    for (std::size_t i = 0; i < 50U; ++i) (void)operation();

    std::array<double, sampleCount> allocationSamples{};
    std::array<double, sampleCount> byteSamples{};
    std::array<double, sampleCount> timeSamples{};
    double checksum = 0.0;
    using clock = std::chrono::steady_clock;

    for (std::size_t sample = 0; sample < sampleCount; ++sample) {
        allocations.store(0U, std::memory_order_relaxed);
        bytes.store(0U, std::memory_order_relaxed);
        const auto start = clock::now();
        for (std::size_t i = 0; i < callsPerSample; ++i) {
            checksum += operation();
        }
        const auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(
            clock::now() - start).count();
        allocationSamples[sample] =
            static_cast<double>(allocations.load(std::memory_order_relaxed)) / callsPerSample;
        byteSamples[sample] =
            static_cast<double>(bytes.load(std::memory_order_relaxed)) / callsPerSample;
        timeSamples[sample] = static_cast<double>(elapsed) / callsPerSample;
    }

    std::sort(allocationSamples.begin(), allocationSamples.end());
    std::sort(byteSamples.begin(), byteSamples.end());
    std::sort(timeSamples.begin(), timeSamples.end());
    constexpr std::size_t median = sampleCount / 2U;
    return {allocationSamples[median], byteSamples[median], timeSamples[median], checksum};
}

void printMeasurement(const char* name, const Measurement& measurement) {
    std::cout << name
              << " allocations_per_call_median=" << measurement.allocationsPerCall
              << " bytes_per_call_median=" << measurement.bytesPerCall
              << " ns_per_call_median=" << std::fixed << std::setprecision(1)
              << measurement.nanosecondsPerCall
              << " checksum=" << measurement.checksum << '\n';
}
}  // namespace

void* operator new(const std::size_t size) {
    if (void* pointer = std::malloc(size == 0U ? 1U : size)) {
        allocations.fetch_add(1U, std::memory_order_relaxed);
        bytes.fetch_add(size, std::memory_order_relaxed);
        return pointer;
    }
    throw std::bad_alloc();
}
void* operator new[](const std::size_t size) {
    if (void* pointer = std::malloc(size == 0U ? 1U : size)) {
        allocations.fetch_add(1U, std::memory_order_relaxed);
        bytes.fetch_add(size, std::memory_order_relaxed);
        return pointer;
    }
    throw std::bad_alloc();
}
void operator delete(void* pointer) noexcept { std::free(pointer); }
void operator delete[](void* pointer) noexcept { std::free(pointer); }
void operator delete(void* pointer, std::size_t) noexcept { std::free(pointer); }
void operator delete[](void* pointer, std::size_t) noexcept { std::free(pointer); }

int main() {
    using namespace footballsim;

    WorldStepInput worldInput{};
    worldInput.durationSeconds = 1.0 / 60.0;
    worldInput.ball = {{1000.0, 1000.0, 5.0}, 0.11};
    worldInput.ballBody = {{1.0, 0.25, 0.0}, 1.0};
    worldInput.restitution = 0.5;
    worldInput.frictionCoefficient = 0.3;
    worldInput.maxContactIterations = 4U;
    worldInput.ballId = 99U;
    worldInput.players.reserve(22U);
    std::vector<BallControlPlayer> controlPlayers;
    controlPlayers.reserve(22U);
    for (std::uint64_t i = 0; i < 22U; ++i) {
        const double x = static_cast<double>(i % 11U) * 4.0;
        const double y = static_cast<double>(i / 11U) * 20.0;
        worldInput.players.push_back({
            i + 1U,
            {{x, y - 0.5, 0.0}, {x, y + 0.5, 0.0}, 0.25},
            {{0.1, 0.0, 0.0}, 0.0},
            {}
        });
        controlPlayers.push_back({i + 1U, {x, y, 0.0}, {0.1, 0.0, 0.0}});
    }

    WorldStepResult worldResult{};
    worldResult.players.reserve(22U);
    worldResult.events.reserve(4U);
    worldResult.ballTrajectory.reserve(4U);
    const auto worldMeasurement = measure([&]() {
        stepWorld(worldInput, worldResult);
        return worldResult.ball.center.x + worldResult.elapsedSeconds +
            static_cast<double>(worldResult.players.size());
    }, 500U);

    BallPossessionState possessionState{};
    BallPossessionConfig possessionConfig{};
    double simulationTime = 1.0;
    const auto possessionMeasurement = measure([&]() {
        const auto result = updateBallPossession(
            possessionState, {1000.0, 1000.0, 0.0}, {1.0, 0.25, 0.0},
            controlPlayers, possessionConfig, simulationTime, false);
        simulationTime += 1.0 / 60.0;
        return result.ballVelocity.x + static_cast<double>(result.event == PossessionEventType::None);
    });

    PerceptionMemory perceptionMemory{};
    std::vector<EntityObservation> observations;
    observations.reserve(22U);
    for (std::uint64_t i = 0; i < 22U; ++i) {
        const double x = static_cast<double>(i % 11U) * 4.0;
        const double y = static_cast<double>(i / 11U) * 20.0;
        observations.push_back({i + 1U, static_cast<std::uint8_t>(i < 11U ? 0U : 1U),
                                {x, y}, {0.1, 0.0}, 1.0, 1.0});
    }
    double perceptionTime = 1.0;
    const auto perceptionMeasurement = measure([&]() {
        perceptionTime += 1.0 / 60.0;
        for (auto& observation : observations) {
            observation.observedAtSeconds = perceptionTime;
        }
        perceptionMemory.update(perceptionTime, observations);
        return static_cast<double>(perceptionMemory.beliefs().size()) +
            perceptionMemory.beliefs().front().estimatedPosition.x;
    });

    const auto capsuleSweepMeasurement = measure([&]() {
        double checksum = 0.0;
        for (std::uint64_t i = 0; i < 22U; ++i) {
            const double x = static_cast<double>(i % 11U) * 4.0;
            const double y = static_cast<double>(i / 11U) * 20.0;
            const auto hit = sweepSphereAgainstCapsule(
                {x - 2.0, y, 0.0}, {x + 2.0, y, 0.0}, 0.25,
                {{x, y - 0.5, 0.0}, {x, y + 0.5, 0.0}, 0.25});
            if (hit) checksum += hit->timeFraction + hit->contact.penetration;
        }
        return checksum;
    }, 500U);

    const auto contactQueryMeasurement = measure([&]() {
        double checksum = 0.0;
        for (std::uint64_t i = 0; i < 22U; ++i) {
            const double x = static_cast<double>(i % 11U) * 4.0;
            const double y = static_cast<double>(i / 11U) * 20.0;
            const auto contact = querySphereCapsuleContact(
                {{x, y, 0.0}, 0.35},
                {{x, y - 0.5, 0.0}, {x, y + 0.5, 0.0}, 0.25});
            if (contact) checksum += contact->penetration + contact->normal.x +
                contact->normal.y + contact->normal.z;
        }
        return checksum;
    }, 500U);


    const auto acceleratedCapsuleCcdMeasurement = measure([&]() {
        double checksum = 0.0;
        for (std::uint64_t i = 0; i < 22U; ++i) {
            const double laneOffset = static_cast<double>(i) * 2.0;
            const CapsuleCollider capsule{
                {1.0, laneOffset - 0.5, 0.6},
                {1.0, laneOffset + 0.5, 0.6},
                0.25
            };
            const auto hit = sweepAcceleratedSphereAgainstTranslatingCapsule(
                {0.0, 0.0, 0.6}, {20.0, 0.0, 0.0}, {0.0, 0.0, -1.0},
                0.1, 0.11, capsule, {0.1, 0.0, 0.0});
            if (hit) checksum += hit->timeFraction + hit->contact.penetration +
                hit->contact.normal.x + hit->contact.normal.y + hit->contact.normal.z;
        }
        return checksum;
    }, 100U);

    AcceleratedCapsuleCcdWorkspace acceleratedCcdWorkspace{};
    const auto acceleratedCapsuleCcdReusedWorkspaceMeasurement = measure([&]() {
        double checksum = 0.0;
        for (std::uint64_t i = 0; i < 22U; ++i) {
            const double laneOffset = static_cast<double>(i) * 2.0;
            const CapsuleCollider capsule{
                {1.0, laneOffset - 0.5, 0.6},
                {1.0, laneOffset + 0.5, 0.6},
                0.25
            };
            const auto hit = sweepAcceleratedSphereAgainstTranslatingCapsule(
                {0.0, 0.0, 0.6}, {20.0, 0.0, 0.0}, {0.0, 0.0, -1.0},
                0.1, 0.11, capsule, {0.1, 0.0, 0.0}, acceleratedCcdWorkspace);
            if (hit) checksum += hit->timeFraction + hit->contact.penetration +
                hit->contact.normal.x + hit->contact.normal.y + hit->contact.normal.z;
        }
        return checksum;
    }, 100U);


    const auto runDenseCcdQueries = [](AcceleratedCapsuleCcdWorkspace* workspace) {
        double checksum = 0.0;
        for (std::uint64_t i = 0; i < 22U; ++i) {
            const double laneOffset = (static_cast<double>(i) - 10.5) * 0.15;
            const double height = 0.6 + 0.02 * static_cast<double>(i % 3U);
            const CapsuleCollider capsule{
                {1.0, laneOffset - 0.5, height},
                {1.0, laneOffset + 0.5, height},
                0.22 + 0.01 * static_cast<double>(i % 4U)
            };
            const Vec3 capsuleVelocity{
                0.05 * static_cast<double>(i % 4U),
                0.02 * static_cast<double>(i % 3U),
                0.0
            };
            const auto hit = workspace
                ? sweepAcceleratedSphereAgainstTranslatingCapsule(
                    {0.0, 0.0, 0.6}, {20.0, 0.0, 0.0}, {0.0, 0.0, -0.3},
                    0.1, 0.11, capsule, capsuleVelocity, *workspace)
                : sweepAcceleratedSphereAgainstTranslatingCapsule(
                    {0.0, 0.0, 0.6}, {20.0, 0.0, 0.0}, {0.0, 0.0, -0.3},
                    0.1, 0.11, capsule, capsuleVelocity);
            if (hit) checksum += hit->timeFraction + hit->contact.penetration +
                hit->contact.normal.x + hit->contact.normal.y + hit->contact.normal.z;
        }
        return checksum;
    };
    const auto acceleratedCapsuleCcdDenseConvenienceMeasurement = measure([&]() {
        return runDenseCcdQueries(nullptr);
    }, 100U);
    AcceleratedCapsuleCcdWorkspace denseCcdWorkspace{};
    const auto acceleratedCapsuleCcdDenseReusedWorkspaceMeasurement = measure([&]() {
        return runDenseCcdQueries(&denseCcdWorkspace);
    }, 100U);

    std::cout << "FootballSimCore layered diagnostic benchmark (not a performance gate)\\n"
              << "players=22 samples=5 world_calls_per_sample=500 possession_calls_per_sample=1000 perception_calls_per_sample=1000\\n"
              << "scenario=WorldStep free-flight against 22 translating capsules; no contacts expected\\n"
              << "scenario=PerceptionMemory refresh 22 observations per call; warmed reusable memory buffers\\n"
              << "scenario=22 sphere-vs-capsule linear sweeps per call; deterministic contact geometry\\n"
              << "scenario=22 sphere-capsule overlap queries per call; deterministic contact geometry\\n"
              << "scenario=22 accelerated sphere-vs-translating-capsule CCD queries per call; one near-lane impact and 21 separated lanes\\n"
              << "scenario=22 accelerated capsule CCD queries reusing caller-owned workspace per call\\n"
              << "scenario=22 accelerated capsule CCD queries across dense, moving, mixed-height lanes; convenience vs reused workspace\\n";
    printMeasurement("world_step", worldMeasurement);
    printMeasurement("ball_possession", possessionMeasurement);
    printMeasurement("perception_memory", perceptionMeasurement);
    printMeasurement("capsule_sweep_22", capsuleSweepMeasurement);
    printMeasurement("capsule_contact_query_22", contactQueryMeasurement);
    printMeasurement("accelerated_capsule_ccd_22", acceleratedCapsuleCcdMeasurement);
    printMeasurement("accelerated_capsule_ccd_reused_workspace_22", acceleratedCapsuleCcdReusedWorkspaceMeasurement);
    printMeasurement("accelerated_capsule_ccd_dense_22", acceleratedCapsuleCcdDenseConvenienceMeasurement);
    printMeasurement("accelerated_capsule_ccd_dense_reused_workspace_22", acceleratedCapsuleCcdDenseReusedWorkspaceMeasurement);
    std::cout << "note=counts scalar/array new; aligned allocations excluded; warmed reusable buffers\\n";
    return 0;
}
