#include "FootballSimCore/TacticalDecisionAdapter.h"
#include "FootballSimCore/FootballCommandAdapter.h"

#include <iostream>
#include <limits>
#include <string_view>
#include <vector>

using namespace footballsim;

namespace {
int failures = 0;
void expect(bool condition, std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

TacticalCommandResolution resolution(
    TacticalCommandType command,
    std::uint8_t team = 0U) {
    return {
        team, tacticalCommandChannel(command), command,
        TacticalCommandIssuer::HumanManager, 10U, 4U, 5U, 20U
    };
}

FootballActionCandidate candidate(
    FootballIntentType intent,
    std::uint64_t target,
    Vec2 position,
    double score,
    double risk = 0.0) {
    return {intent, target, position, 1.0, score, risk, 0.0};
}

FootballDecisionContext context(bool possession = false) {
    return {{1U, 0U, {0.0, 0.0}}, {5.0, 0.0}, {0.0, 0.0},
            {1.0, 0.0}, 1.0, possession};
}

void pressNowSelectsAnExistingPressCandidate() {
    const auto selected = selectTacticalDecisionCandidate(
        resolution(TacticalCommandType::PressNow), context(), 5U,
        {candidate(FootballIntentType::Support, 0U, {5.0, 1.0}, 0.95),
         candidate(FootballIntentType::Press, 9U, {4.0, 0.0}, 0.55)});
    expect(selected.status == TacticalDecisionStatus::Applied &&
           selected.candidate.has_value() &&
           selected.candidate->intent == FootballIntentType::Press,
           "PressNow selects an existing press candidate without inflating its score");
}

void shapeAndForwardCommandsSelectTheirLegalMovementIntent() {
    const auto hold = selectTacticalDecisionCandidate(
        resolution(TacticalCommandType::HoldShape), context(), 5U,
        {candidate(FootballIntentType::Support, 0U, {5.0, 1.0}, 0.6),
         candidate(FootballIntentType::Cover, 8U, {3.0, 0.0}, 0.9),
         candidate(FootballIntentType::Pass, 7U, {8.0, 0.0}, 1.0)});
    expect(hold.status == TacticalDecisionStatus::Applied &&
           hold.candidate.has_value() &&
           hold.candidate->intent == FootballIntentType::Cover,
           "HoldShape chooses the highest-scoring shape-preserving candidate");

    const auto push = selectTacticalDecisionCandidate(
        resolution(TacticalCommandType::PushForward), context(true), 5U,
        {candidate(FootballIntentType::Support, 0U, {5.0, 1.0}, 0.7),
         candidate(FootballIntentType::Carry, 0U, {8.0, 0.0}, 0.8)});
    expect(push.status == TacticalDecisionStatus::Applied &&
           push.candidate.has_value() &&
           push.candidate->intent == FootballIntentType::Carry,
           "PushForward selects an existing forward movement option");
}

void overloadCommandsRespectTheRequestedLateralSide() {
    const std::vector<FootballActionCandidate> options{
        candidate(FootballIntentType::Support, 0U, {5.0, 4.0}, 0.8),
        candidate(FootballIntentType::Support, 0U, {5.0, -4.0}, 0.7)
    };
    const auto left = selectTacticalDecisionCandidate(
        resolution(TacticalCommandType::OverloadLeft), context(), 5U, options);
    const auto right = selectTacticalDecisionCandidate(
        resolution(TacticalCommandType::OverloadRight), context(), 5U, options);
    expect(left.status == TacticalDecisionStatus::Applied &&
           left.candidate.has_value() && left.candidate->targetPosition.y > 0.0,
           "OverloadLeft selects a support target on the attack-relative left");
    expect(right.status == TacticalDecisionStatus::Applied &&
           right.candidate.has_value() && right.candidate->targetPosition.y < 0.0,
           "OverloadRight selects a support target on the attack-relative right");
}

void retainPossessionChoosesLowestRiskPassAndRequiresPossession() {
    const std::vector<FootballActionCandidate> options{
        candidate(FootballIntentType::Pass, 9U, {10.0, 0.0}, 0.95, 0.45),
        candidate(FootballIntentType::Pass, 8U, {9.0, 1.0}, 0.60, 0.10),
        candidate(FootballIntentType::Support, 0U, {5.0, 2.0}, 0.9)
    };
    const auto selected = selectTacticalDecisionCandidate(
        resolution(TacticalCommandType::RetainPossession), context(true), 5U, options);
    expect(selected.status == TacticalDecisionStatus::Applied &&
           selected.candidate.has_value() &&
           selected.candidate->targetEntityId == 8U,
           "RetainPossession chooses the lowest-interception-risk legal pass");

    const auto withoutPossession = selectTacticalDecisionCandidate(
        resolution(TacticalCommandType::RetainPossession), context(false), 5U, options);
    expect(withoutPossession.status == TacticalDecisionStatus::NoLegalCandidate &&
           !withoutPossession.candidate.has_value(),
           "RetainPossession cannot force a non-possessor to pass");
}

void timeManagementAndMissingCandidatesAreExplicit() {
    const auto selected = selectTacticalDecisionCandidate(
        resolution(TacticalCommandType::TimeManagement), context(), 5U,
        {candidate(FootballIntentType::Shoot, 0U, {20.0, 0.0}, 1.0),
         candidate(FootballIntentType::Support, 0U, {5.0, 0.0}, 0.5)});
    expect(selected.status == TacticalDecisionStatus::Applied &&
           selected.candidate.has_value() &&
           selected.candidate->intent == FootballIntentType::Support,
           "TimeManagement prefers a shape-preserving option over a shot");

    const auto missing = selectTacticalDecisionCandidate(
        resolution(TacticalCommandType::PressNow), context(), 5U,
        {candidate(FootballIntentType::Support, 0U, {5.0, 0.0}, 0.5)});
    expect(missing.status == TacticalDecisionStatus::NoLegalCandidate &&
           !missing.candidate.has_value(),
           "unavailable tactical intent is reported rather than fabricated");
}


void selectedPressCandidateTranslatesThroughExistingCommandAdapter() {
    const auto selected = selectTacticalDecisionCandidate(
        resolution(TacticalCommandType::PressNow), context(), 5U,
        {candidate(FootballIntentType::Press, 9U, {4.0, 0.0}, 0.55)});
    expect(selected.status == TacticalDecisionStatus::Applied &&
           selected.candidate.has_value(),
           "PressNow resolves to an existing press candidate before command translation");
    if (!selected.candidate.has_value()) return;

    const MovementConfig movement{20.0, 8.0, 8.0, 12.0, false, 0.0};
    const FootballCommandAdapterContext adapterContext{
        1U, {0.0, 0.0}, 0.0, movement, {0.5, 2.0}, false
    };
    const auto command = translateFootballCandidate(
        *selected.candidate, adapterContext);
    expect(command.playerId == 1U,
           "selected tactical candidate preserves actor identity in MatchPlayerCommand");
    expect(command.movement.requestedAcceleration.x > 0.0,
           "selected press intent translates into a legal forward movement request");
    expect(!command.ballAction.has_value(),
           "movement tactical intent does not invent a ball-contact action");
}

void entityTargetedIntentsRejectMissingAndSelfTargets() {
    const auto missingPassTarget = candidate(FootballIntentType::Pass, 0U, {8.0, 0.0}, 0.8);
    const auto missingPass = selectTacticalDecisionCandidate(
        resolution(TacticalCommandType::RetainPossession), context(true), 5U,
        {missingPassTarget});
    expect(missingPass.status == TacticalDecisionStatus::InvalidCommandResolution &&
           !missingPass.candidate.has_value(),
           "pass candidate without a receiver identity is rejected before selection");

    const auto selfPressTarget = candidate(
        FootballIntentType::Press, 1U, {4.0, 0.0}, 0.8);
    const auto selfPress = selectTacticalDecisionCandidate(
        resolution(TacticalCommandType::PressNow), context(), 5U,
        {selfPressTarget});
    expect(selfPress.status == TacticalDecisionStatus::InvalidCommandResolution &&
           !selfPress.candidate.has_value(),
           "press candidate cannot target the acting player itself");

    const auto missingCoverTarget = candidate(
        FootballIntentType::Cover, 0U, {4.0, 1.0}, 0.7);
    const auto missingCover = selectTacticalDecisionCandidate(
        resolution(TacticalCommandType::HoldShape), context(), 5U,
        {missingCoverTarget});
    expect(missingCover.status == TacticalDecisionStatus::InvalidCommandResolution &&
           !missingCover.candidate.has_value(),
           "cover candidate without a threat identity is rejected");
}

void invalidDecisionContextIsRejectedBeforeSelection() {
    auto nonUnitDirection = context();
    nonUnitDirection.attackDirection = {2.0, 0.0};
    const auto directionResult = selectTacticalDecisionCandidate(
        resolution(TacticalCommandType::OverloadLeft), nonUnitDirection, 5U,
        {candidate(FootballIntentType::Support, 0U, {5.0, 4.0}, 0.8)});
    expect(directionResult.status == TacticalDecisionStatus::InvalidCommandResolution &&
           !directionResult.candidate.has_value(),
           "overload selection rejects a non-unit attack direction");

    auto invalidTime = context();
    invalidTime.decisionTimeSeconds = std::numeric_limits<double>::quiet_NaN();
    const auto timeResult = selectTacticalDecisionCandidate(
        resolution(TacticalCommandType::PressNow), invalidTime, 5U,
        {candidate(FootballIntentType::Press, 9U, {4.0, 0.0}, 0.8)});
    expect(timeResult.status == TacticalDecisionStatus::InvalidCommandResolution &&
           !timeResult.candidate.has_value(),
           "candidate selection rejects a non-finite decision timestamp");

    auto invalidBall = context();
    invalidBall.ballPosition.x = std::numeric_limits<double>::infinity();
    const auto ballResult = selectTacticalDecisionCandidate(
        resolution(TacticalCommandType::PressNow), invalidBall, 5U,
        {candidate(FootballIntentType::Press, 9U, {4.0, 0.0}, 0.8)});
    expect(ballResult.status == TacticalDecisionStatus::InvalidCommandResolution &&
           !ballResult.candidate.has_value(),
           "candidate selection rejects a non-finite ball position");
}

void invalidResolutionOrCandidateIsRejected() {
    auto wrongTeam = resolution(TacticalCommandType::PressNow, 1U);
    const auto mismatch = selectTacticalDecisionCandidate(
        wrongTeam, context(), 5U, {candidate(FootballIntentType::Press, 9U, {1.0, 0.0}, 0.5)});
    expect(mismatch.status == TacticalDecisionStatus::InvalidCommandResolution,
           "command for another team cannot affect this actor");

    auto badCommand = resolution(TacticalCommandType::PressNow);
    badCommand.channel = TacticalCommandChannel::TeamShape;
    const auto badChannel = selectTacticalDecisionCandidate(
        badCommand, context(), 5U, {candidate(FootballIntentType::Press, 9U, {1.0, 0.0}, 0.5)});
    expect(badChannel.status == TacticalDecisionStatus::InvalidCommandResolution,
           "command/channel mismatch is rejected");

    auto invalidCandidate = candidate(FootballIntentType::Press, 9U, {1.0, 0.0}, 0.5);
    invalidCandidate.score = 1.5;
    const auto invalid = selectTacticalDecisionCandidate(
        resolution(TacticalCommandType::PressNow), context(), 5U, {invalidCandidate});
    expect(invalid.status == TacticalDecisionStatus::InvalidCommandResolution,
           "invalid candidate cannot enter tactical selection");

    auto expired = resolution(TacticalCommandType::PressNow);
    expired.expiresAtTick = 5U;
    const auto expiredResult = selectTacticalDecisionCandidate(
        expired, context(), 5U,
        {candidate(FootballIntentType::Press, 9U, {1.0, 0.0}, 0.5)});
    expect(expiredResult.status == TacticalDecisionStatus::InvalidCommandResolution,
           "expired resolution cannot influence a later decision tick");

    auto future = resolution(TacticalCommandType::PressNow);
    future.issuedAtTick = 6U;
    const auto futureResult = selectTacticalDecisionCandidate(
        future, context(), 5U,
        {candidate(FootballIntentType::Press, 9U, {1.0, 0.0}, 0.5)});
    expect(futureResult.status == TacticalDecisionStatus::InvalidCommandResolution,
           "future resolution cannot influence an earlier decision tick");

    auto invalidIssuer = resolution(TacticalCommandType::PressNow);
    invalidIssuer.issuer = static_cast<TacticalCommandIssuer>(255U);
    const auto issuerResult = selectTacticalDecisionCandidate(
        invalidIssuer, context(), 5U,
        {candidate(FootballIntentType::Press, 9U, {1.0, 0.0}, 0.5)});
    expect(issuerResult.status == TacticalDecisionStatus::InvalidCommandResolution,
           "invalid command issuer is rejected at the decision boundary");
}

}  // namespace

int main() {
    pressNowSelectsAnExistingPressCandidate();
    shapeAndForwardCommandsSelectTheirLegalMovementIntent();
    overloadCommandsRespectTheRequestedLateralSide();
    retainPossessionChoosesLowestRiskPassAndRequiresPossession();
    timeManagementAndMissingCandidatesAreExplicit();
    selectedPressCandidateTranslatesThroughExistingCommandAdapter();
    invalidDecisionContextIsRejectedBeforeSelection();
    invalidResolutionOrCandidateIsRejected();
    entityTargetedIntentsRejectMissingAndSelfTargets();
    if (failures != 0) {
        std::cerr << failures << " tactical decision adapter assertion(s) failed\n";
        return 1;
    }
    std::cout << "Tactical decision adapter tests: all tests passed\n";
}
