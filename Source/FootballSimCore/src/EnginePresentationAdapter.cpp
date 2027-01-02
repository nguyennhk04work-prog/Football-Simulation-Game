#include "FootballSimCore/EnginePresentationAdapter.h"

#include <cmath>
#include <stdexcept>

namespace footballsim {

EngineMatchPresentationSnapshot makeEnginePresentationSnapshot(
    const std::uint64_t tick,
    const MatchState& state,
    const PresentationCoordinateConfig& coordinates,
    const double coreGroundHeight) {
    if (!std::isfinite(coreGroundHeight)) {
        throw std::invalid_argument("Core ground height must be finite");
    }

    const MatchPresentationSnapshot core = makePresentationSnapshot(state);
    EngineMatchPresentationSnapshot engine{};
    engine.tick = tick;
    engine.timeSeconds = core.timeSeconds;
    engine.possessionPlayerId = core.possessionPlayerId;
    engine.players.reserve(core.players.size());

    for (const auto& player : core.players) {
        engine.players.push_back({
            player.playerId,
            player.teamId,
            toEnginePosition(
                {player.position.x, player.position.y, coreGroundHeight}, coordinates),
            toEngineVelocity(
                {player.velocity.x, player.velocity.y, 0.0}, coordinates),
            toEngineHeadingRadians(player.headingRadians)
        });
    }

    const double engineRadius = core.ball.radius * coordinates.engineUnitsPerCoreUnit;
    if (!std::isfinite(engineRadius) || engineRadius <= 0.0) {
        throw std::invalid_argument("mapped engine ball radius is invalid");
    }
    engine.ball = {
        core.ball.ballId,
        toEnginePosition(core.ball.position, coordinates),
        toEngineVelocity(core.ball.velocity, coordinates),
        engineRadius
    };
    return engine;
}

}  // namespace footballsim
