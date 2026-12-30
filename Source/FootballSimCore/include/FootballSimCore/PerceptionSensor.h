#pragma once

#include "FootballSimCore/PerceptionMemory.h"

#include <cstdint>
#include <vector>

namespace footballsim {

struct PerceptionObserver {
    std::uint64_t entityId{};
    Vec2 position{};
    double headingRadians{};
};

struct PerceptionTarget {
    std::uint64_t entityId{};
    std::uint8_t teamId{};
    Vec2 position{};
    Vec2 velocity{};
    double radius{};
};

struct PerceptionOccluder {
    Vec2 center{};
    double radius{};
};

struct PerceptionSensorConfig {
    double maxRange{};
    // Full horizontal field of view in radians, constrained to (0, 2*pi].
    double fieldOfViewRadians{};
};

// Stateless geometric sensor. It emits only targets passing range, view-cone
// and occlusion tests; callers feed these observations into PerceptionMemory.
// Occluders are explicit geometry supplied by the caller, not inferred from
// hidden entities. No scan cadence or tactical decision is implied here.
class PerceptionSensor {
public:
    explicit PerceptionSensor(PerceptionSensorConfig config);

    [[nodiscard]] std::vector<EntityObservation> observe(
        const PerceptionObserver& observer,
        const std::vector<PerceptionTarget>& targets,
        const std::vector<PerceptionOccluder>& occluders,
        double observedAtSeconds
    ) const;

private:
    PerceptionSensorConfig config_;
};

}  // namespace footballsim
