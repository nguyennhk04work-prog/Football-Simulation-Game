#include "FootballSimCore/MatchEvents.h"

#include <algorithm>

namespace footballsim {
namespace {

void append(std::vector<MatchEvent>& out, MatchEventType type, double time,
            std::optional<std::uint64_t> actor = {},
            std::optional<std::uint64_t> target = {},
            std::optional<std::uint8_t> team = {},
            Vec3 position = {}, int code = 0, bool flag = false) {
    out.push_back({type, time, actor, target, team, position, code, flag});
}

}  // namespace

std::vector<MatchEvent> collectMatchEvents(const GameplayFrameResult& frame) {
    std::vector<MatchEvent> events;
    for (const auto& step : frame.stepResults) {
        const double stepTime = step.state.timeSeconds;
        for (const auto& contact : step.contactEvents) {
            append(events, MatchEventType::BallContact, contact.timeSeconds,
                   contact.playerId, {}, {}, contact.contact.point,
                   static_cast<int>(contact.target));
        }
        for (const auto& possession : step.possessionEvents) {
            const auto type = possession.event == PossessionEventType::Acquired
                ? MatchEventType::PossessionAcquired
                : MatchEventType::PossessionReleased;
            append(events, type, stepTime, possession.currentPlayerId,
                   possession.previousPlayerId);
        }
        for (const auto& dribble : step.dribblingEvents) {
            MatchEventType type = MatchEventType::DribbleTouch;
            switch (dribble.event) {
                case BallDribbleEventType::Started: type = MatchEventType::DribbleStarted; break;
                case BallDribbleEventType::Touch: type = MatchEventType::DribbleTouch; break;
                case BallDribbleEventType::Released: type = MatchEventType::DribbleReleased; break;
                case BallDribbleEventType::LostControl: type = MatchEventType::DribbleLostControl; break;
                case BallDribbleEventType::None: continue;
            }
            append(events, type, stepTime, dribble.state.playerId, {}, {}, dribble.ballPosition);
        }
        for (const auto& pass : step.passingEvents) {
            if (pass.event == PassEventType::None) continue;
            const auto type = pass.event == PassEventType::GroundPass
                ? MatchEventType::GroundPass : MatchEventType::LoftedPass;
            append(events, type, stepTime, pass.passerId, pass.receiverId, {}, pass.ball.position);
        }
        for (const auto& shot : step.shootingEvents) {
            if (shot.event == ShotEventType::None) continue;
            const auto type = shot.event == ShotEventType::GroundShot
                ? MatchEventType::GroundShot : MatchEventType::LoftedShot;
            append(events, type, stepTime, shot.shooterId, {}, {}, shot.ball.position);
        }
        for (const auto& tackle : step.tacklingEvents) {
            if (tackle.event == TackleEventType::None) continue;
            MatchEventType type = MatchEventType::TackleMissed;
            if (tackle.event == TackleEventType::Won) type = MatchEventType::TackleWon;
            if (tackle.event == TackleEventType::Foul) type = MatchEventType::TackleFoul;
            append(events, type, stepTime, tackle.tacklerId, tackle.targetPlayerId,
                   {}, tackle.ball.position, 0, tackle.successful);
        }
        for (const auto& goal : step.goalEvents) {
            append(events, MatchEventType::Goal, goal.timeSeconds, {}, {},
                   goal.scoringTeamId, goal.crossingPosition);
        }
        for (const auto& restart : step.restartEvents) {
            append(events, MatchEventType::Restart, stepTime,
                   restart.restart.offenderPlayerId == 0U
                       ? std::optional<std::uint64_t>{}
                       : std::optional<std::uint64_t>{restart.restart.offenderPlayerId},
                   restart.lastTouchPlayerId, restart.restart.awardedTeamId,
                   restart.restart.position, static_cast<int>(restart.restart.type));
        }
        for (const auto& foul : step.foulEvents) {
            MatchEvent event{};
            event.type = MatchEventType::Foul;
            event.timeSeconds = foul.timeSeconds;
            event.actorId = foul.offenderPlayerId;
            event.targetId = foul.victimPlayerId;
            event.teamId = foul.awardedTeamId;
            event.flag = foul.redCard || foul.yellowCard || foul.advantagePlayed;
            event.redCard = foul.redCard;
            event.yellowCard = foul.yellowCard;
            event.advantagePlayed = foul.advantagePlayed;
            events.push_back(event);
        }
        for (const auto& offside : step.offsideEvents) {
            append(events, MatchEventType::Offside, offside.timeSeconds,
                   offside.passerPlayerId, offside.offendingPlayerId,
                   offside.awardedTeamId, offside.restartPosition);
        }
        for (const auto& interception : step.interceptionEvents) {
            append(events, MatchEventType::Interception, stepTime,
                   interception.interceptorId, interception.previousTouchPlayerId,
                   interception.interceptingTeamId, {}, 0, true);
        }
        for (const auto& goalkeeper : step.goalkeeperEvents) {
            MatchEventType type = MatchEventType::GoalkeeperMissed;
            if (goalkeeper.action == GoalkeeperAction::Caught) type = MatchEventType::GoalkeeperCaught;
            if (goalkeeper.action == GoalkeeperAction::Parried) type = MatchEventType::GoalkeeperParried;
            append(events, type, goalkeeper.timeSeconds, goalkeeper.goalkeeperId,
                   {}, goalkeeper.defendingTeamId, goalkeeper.crossingPosition,
                   static_cast<int>(goalkeeper.action));
        }
    }

    std::stable_sort(events.begin(), events.end(),
        [](const MatchEvent& lhs, const MatchEvent& rhs) {
            return lhs.timeSeconds < rhs.timeSeconds;
        });
    return events;
}

}  // namespace footballsim
