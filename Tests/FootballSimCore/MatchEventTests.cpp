#include "FootballSimCore/MatchEvents.h"

#include <iostream>
#include <vector>

using namespace footballsim;

int main() {
    GameplayFrameResult frame{};
    MatchAdvanceResult step{};
    step.state.timeSeconds = 2.0;

    WorldContactEvent contact{};
    contact.timeSeconds = 0.4;
    contact.playerId = 11U;
    contact.contact.point = {1.0, 2.0, 0.11};
    contact.target = WorldContactTarget::StaticPlane;
    step.contactEvents.push_back(contact);

    step.foulEvents.push_back({1.2, 7U, 8U, 1U, true, false, true});
    step.offsideEvents.push_back({1.5, 3U, 4U, 0U, {12.0, 3.0, 0.0}});
    step.interceptionEvents.push_back({1.6, 5U, 6U, 1U, 14.0});
    step.goalkeeperEvents.push_back({1.7, 1U, 0U, GoalkeeperAction::Parried, {52.5, 0.5, 1.2}});
    step.goalEvents.push_back({1.8, 0U, 1U, {52.5, 0.0, 1.0}});

    step.possessionEvents.push_back({{}, {}, PossessionEventType::Acquired, 0U, 3U});
    BallDribbleResult dribble{};
    dribble.state.playerId = 3U;
    dribble.ballPosition = {2.0, 1.0, 0.11};
    dribble.event = BallDribbleEventType::Started;
    step.dribblingEvents.push_back(dribble);
    step.passingEvents.push_back({{}, PassEventType::GroundPass, 3U, 4U, {1.0, 0.0, 0.0}});
    step.shootingEvents.push_back({{}, ShotEventType::LoftedShot, 9U, {0.0, 0.0, 8.0}});
    step.tacklingEvents.push_back({{}, TackleEventType::Won, 10U, 3U, 0.5, 4.0, true, false});

    MatchRestart restart{};
    restart.type = MatchRestartType::CornerKick;
    restart.awardedTeamId = 1U;
    restart.position = {52.5, 20.0, 0.0};
    restart.timeSeconds = 2.0;
    restart.offenderPlayerId = 0U;
    step.restartEvents.push_back({restart, 10U});

    frame.stepResults.push_back(step);
    const auto events = collectMatchEvents(frame);
    if (events.size() != 12U) {
        std::cerr << "Expected twelve normalized match events, got " << events.size() << "\n";
        return 1;
    }

    const std::vector<MatchEventType> expected{
        MatchEventType::BallContact,
        MatchEventType::Foul,
        MatchEventType::Offside,
        MatchEventType::Interception,
        MatchEventType::GoalkeeperParried,
        MatchEventType::Goal,
        MatchEventType::PossessionAcquired,
        MatchEventType::DribbleStarted,
        MatchEventType::GroundPass,
        MatchEventType::LoftedShot,
        MatchEventType::TackleWon,
        MatchEventType::Restart
    };
    for (std::size_t i = 0; i < expected.size(); ++i) {
        if (events[i].type != expected[i]) {
            std::cerr << "Unexpected event type at sorted index " << i << "\n";
            return 1;
        }
    }

    if (events[0].timeSeconds != 0.4 || events[0].actorId != 11U ||
        events[0].position.x != 1.0 || events[0].code != static_cast<int>(WorldContactTarget::StaticPlane)) {
        std::cerr << "Contact payload was not preserved\n";
        return 1;
    }
    if (events[1].actorId != 7U || events[1].targetId != 8U ||
        events[1].teamId != 1U || !events[1].flag ||
        events[1].redCard || !events[1].yellowCard || !events[1].advantagePlayed) {
        std::cerr << "Foul card/advantage payload was not preserved independently\n";
        return 1;
    }
    if (events[2].actorId != 3U || events[2].targetId != 4U ||
        events[2].teamId != 0U || events[2].position.x != 12.0) {
        std::cerr << "Offside payload was not preserved\n";
        return 1;
    }
    if (events[3].actorId != 6U || events[3].targetId != 5U ||
        events[3].teamId != 1U || !events[3].flag) {
        std::cerr << "Interception payload was not preserved\n";
        return 1;
    }
    if (events[4].actorId != 1U || events[4].teamId != 0U ||
        events[4].code != static_cast<int>(GoalkeeperAction::Parried)) {
        std::cerr << "Goalkeeper payload was not preserved\n";
        return 1;
    }
    if (events[5].teamId != 0U || events[5].position.x != 52.5) {
        std::cerr << "Goal payload was not preserved\n";
        return 1;
    }
    if (events[6].actorId != 3U || events[7].actorId != 3U ||
        events[8].actorId != 3U || events[8].targetId != 4U ||
        events[9].actorId != 9U || events[10].actorId != 10U ||
        events[10].targetId != 3U || !events[10].flag ||
        events[11].teamId != 1U || events[11].targetId != 10U ||
        events[11].code != static_cast<int>(MatchRestartType::CornerKick)) {
        std::cerr << "Action/restart actor, target or team payload was not preserved\n";
        return 1;
    }

    std::cout << "Match events: all tests passed\n";
    return 0;
}
