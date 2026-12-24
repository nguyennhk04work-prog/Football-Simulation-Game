#include "FootballSimCore/MatchEvents.h"

#include <iostream>

using namespace footballsim;

int main() {
    GameplayFrameResult frame{};
    MatchAdvanceResult step{};
    step.state.timeSeconds = 2.0;
    step.goalEvents.push_back({1.8, 0U, 1U, {52.5, 0.0, 1.0}});
    step.foulEvents.push_back({1.2, 7U, 8U, 1U, true, false, true});
    step.passingEvents.push_back({{}, PassEventType::GroundPass, 3U, 4U, {}, {}});
    step.possessionEvents.push_back({{}, {}, PossessionEventType::Acquired, 0U, 3U});
    frame.stepResults.push_back(step);

    const auto events = collectMatchEvents(frame);
    if (events.size() != 4U) {
        std::cerr << "Expected four normalized match events\n";
        return 1;
    }
    if (events[0].type != MatchEventType::Foul ||
        events[1].type != MatchEventType::GroundPass ||
        events[2].type != MatchEventType::PossessionAcquired ||
        events[3].type != MatchEventType::Goal) {
        std::cerr << "Events are not ordered by match time\n";
        return 1;
    }
    if (events[0].actorId != 7U || events[0].targetId != 8U ||
        events[0].teamId != 1U || !events[0].flag) {
        std::cerr << "Foul event payload was not preserved\n";
        return 1;
    }
    if (events[3].teamId != 0U || events[3].position.x != 52.5) {
        std::cerr << "Goal event payload was not preserved\n";
        return 1;
    }
    std::cout << "Match events: all tests passed\n";
    return 0;
}
