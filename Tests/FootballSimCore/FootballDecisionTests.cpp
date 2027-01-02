#include "FootballSimCore/FootballDecision.h"

#include <algorithm>
#include <cmath>
#include <exception>
#include <iostream>
#include <string_view>

using namespace footballsim;

namespace {
int failures = 0;
void expect(bool value, std::string_view message) {
    if (!value) { ++failures; std::cerr << "FAIL: " << message << '\n'; }
}
DifficultyProfile profile(std::uint32_t budget = 8U) {
    DifficultyProfileDefinition d{};
    d.profileId = "test.decision";
    d.schemaVersion = 1U;
    d.revision = 1U;
    d.level = DifficultyLevel::Level4;
    d.policy = {0.6, 0.6, 0.7, 0.8, 0.5, 0.5, 0.5, 0.5,
                0.25, 0.5, budget, 0U, 0U};
    return DifficultyProfile::create(d);
}
FootballCandidateConfig config() {
    return {0.2, 2.0, 30.0, 12.0, 8.0, 5.0, 3.0, 22.0, 1.5, 20.0};
}
FootballDecisionContext context() {
    return {{1U, 0U, {10.0, 10.0}}, {12.0, 10.0}, {0.0, 10.0}, {1.0, 0.0}, 1.0, true};
}
void generatesObservedFootballOptions() {
    const std::vector<EntityBelief> beliefs{
        {2U, 0U, {20.0, 10.0}, {20.0, 10.0}, {}, 1.0, 0.9, true},
        {3U, 1U, {14.0, 10.0}, {14.0, 10.0}, {}, 1.0, 0.8, true},
        {4U, 1U, {18.0, 10.0}, {18.0, 10.0}, {}, 1.0, 0.1, false}
    };
    const auto result = generateFootballActionCandidates(
        profile(), context(), beliefs, config());
    bool pass = false, press = false, cover = false;
    for (const auto& candidate : result) {
        pass = pass || (candidate.intent == FootballIntentType::Pass &&
                        candidate.targetEntityId == 2U);
        press = press || (candidate.intent == FootballIntentType::Press &&
                          candidate.targetEntityId == 3U);
        cover = cover || candidate.intent == FootballIntentType::Cover;
        expect(candidate.score >= 0.0 && candidate.score <= 1.0,
               "candidate score remains normalized");
    }
    expect(pass, "visible teammate creates a pass option");
    expect(press, "nearest visible opponent near ball creates a press option");
    expect(cover, "near-goal threat creates a cover option");
}
void candidateBudgetIsEnforced() {
    const std::vector<EntityBelief> beliefs{
        {2U, 0U, {20.0, 10.0}, {20.0, 10.0}, {}, 1.0, 0.9, true},
        {3U, 0U, {22.0, 10.0}, {22.0, 10.0}, {}, 1.0, 0.9, true},
        {4U, 1U, {14.0, 10.0}, {14.0, 10.0}, {}, 1.0, 0.9, true}
    };
    const auto result = generateFootballActionCandidates(
        profile(2U), context(), beliefs, config());
    expect(result.size() == 2U, "difficulty candidate budget caps output");
    if (result.size() == 2U)
        expect(result[0].score >= result[1].score, "candidate order is score descending");
}
void nonPossessorDoesNotReceivePassOption() {
    auto decisionContext = context();
    decisionContext.hasPossession = false;
    const std::vector<EntityBelief> beliefs{
        {2U, 0U, {20.0, 10.0}, {20.0, 10.0}, {}, 1.0, 0.9, true},
        {3U, 1U, {14.0, 10.0}, {14.0, 10.0}, {}, 1.0, 0.8, true}
    };
    const auto result = generateFootballActionCandidates(
        profile(), decisionContext, beliefs, config());
    bool pass = false;
    bool press = false;
    bool support = false;
    for (const auto& candidate : result) {
        pass = pass || candidate.intent == FootballIntentType::Pass;
        press = press || candidate.intent == FootballIntentType::Press;
        support = support || candidate.intent == FootballIntentType::Support;
    }
    expect(!pass, "non-possessor cannot receive a pass action candidate");
    expect(press, "non-possessor retains defensive pressure candidate");
    expect(support, "non-possessor retains off-ball support candidate");
}
void lowConfidenceBeliefsDoNotCreateOptions() {
    auto hidden = std::vector<EntityBelief>{
        {2U, 0U, {20.0, 10.0}, {20.0, 10.0}, {}, 1.0, 0.1, false},
        {3U, 1U, {14.0, 10.0}, {14.0, 10.0}, {}, 1.0, 0.1, true}
    };
    const auto result = generateFootballActionCandidates(
        profile(), context(), hidden, config());
    for (const auto& candidate : result)
        expect(candidate.intent != FootballIntentType::Pass &&
               candidate.intent != FootballIntentType::Press,
               "below-threshold beliefs do not create pass or press options");
}
void malformedBeliefIsRejected() {
    auto beliefs = std::vector<EntityBelief>{
        {2U, 1U, {14.0, 10.0}, {14.0, 10.0}, {}, 1.0, 1.2, true}
    };
    bool threw = false;
    try {
        (void)generateFootballActionCandidates(profile(), context(), beliefs, config());
    } catch (const std::exception&) {
        threw = true;
    }
    expect(threw, "out-of-range belief confidence is rejected before scoring");
}
void invalidCandidateConfigIsRejected() {
    auto c = config();
    c.maximumPassDistance = c.minimumPassDistance;
    bool threw = false;
    try {
        (void)generateFootballActionCandidates(profile(), context(), {}, c);
    } catch (const std::exception&) {
        threw = true;
    }
    expect(threw, "degenerate pass distance interval is rejected");
}
void candidateOrderingIsDeterministic() {
    const std::vector<EntityBelief> beliefs{
        {7U, 0U, {20.0, 10.0}, {20.0, 10.0}, {}, 1.0, 0.9, true},
        {6U, 0U, {20.0, 12.0}, {20.0, 12.0}, {}, 1.0, 0.9, true},
        {3U, 1U, {14.0, 10.0}, {14.0, 10.0}, {}, 1.0, 0.8, true}
    };
    const auto first = generateFootballActionCandidates(profile(), context(), beliefs, config());
    const auto second = generateFootballActionCandidates(profile(), context(), beliefs, config());
    expect(first.size() == second.size(), "repeated decision calls preserve candidate count");
    for (std::size_t i = 0; i < first.size() && i < second.size(); ++i) {
        expect(first[i].intent == second[i].intent &&
               first[i].targetEntityId == second[i].targetEntityId &&
               first[i].targetPosition.x == second[i].targetPosition.x &&
               first[i].targetPosition.y == second[i].targetPosition.y &&
               first[i].score == second[i].score,
               "candidate ordering and values are deterministic");
    }
}
void passLaneRiskReducesExposedPassScore() {
    const EntityBelief teammate{
        2U, 0U, {20.0, 10.0}, {20.0, 10.0}, {}, 1.0, 0.9, true
    };
    const auto clear = generateFootballActionCandidates(
        profile(), context(), {teammate}, config());
    const EntityBelief laneOpponent{
        3U, 1U, {16.0, 10.2}, {16.0, 10.2}, {}, 1.0, 0.9, true
    };
    const auto blocked = generateFootballActionCandidates(
        profile(), context(), {teammate, laneOpponent}, config());
    const auto findPass = [](const auto& candidates) -> const FootballActionCandidate* {
        for (const auto& candidate : candidates)
            if (candidate.intent == FootballIntentType::Pass) return &candidate;
        return nullptr;
    };
    const auto* clearPass = findPass(clear);
    const auto* blockedPass = findPass(blocked);
    expect(clearPass != nullptr && blockedPass != nullptr,
           "pass option exists with and without a lane opponent");
    if (clearPass && blockedPass) {
        expect(clearPass->interceptionRisk == 0.0,
               "clear lane has zero interception risk");
        expect(blockedPass->interceptionRisk > 0.0,
               "opponent in the pass corridor contributes interception risk");
        expect(blockedPass->score < clearPass->score,
               "exposed pass receives a lower decision score");
    }
}
void beliefAgeIsExposedWithoutChangingConfidenceOrScore() {
    auto c = context();
    c.decisionTimeSeconds = 1.25;
    const EntityBelief teammate{
        2U, 0U, {20.0, 10.0}, {20.0, 10.0}, {}, 1.0, 0.9, false
    };
    auto agedBelief = teammate;
    agedBelief.lastObservedAtSeconds = 1.0;
    const auto result = generateFootballActionCandidates(
        profile(), c, {agedBelief}, config());
    const FootballActionCandidate* pass = nullptr;
    for (const auto& candidate : result)
        if (candidate.intent == FootballIntentType::Pass) pass = &candidate;
    expect(pass != nullptr, "aged teammate belief still creates an eligible pass candidate");
    if (pass) {
        expect(std::abs(pass->targetBeliefAgeSeconds - 0.25) < 1e-12,
               "pass candidate exposes belief age");
        expect(pass->sourceConfidence == agedBelief.confidence,
               "candidate preserves PerceptionMemory confidence without double decay");
    }
}

void futureObservationAndInconsistentCurrentFlagAreRejected() {
    auto c = context();
    c.decisionTimeSeconds = 1.0;
    auto future = EntityBelief{
        2U, 0U, {20.0, 10.0}, {20.0, 10.0}, {}, 1.1, 0.9, false
    };
    bool futureRejected = false;
    try { (void)generateFootballActionCandidates(profile(), c, {future}, config()); }
    catch (const std::exception&) { futureRejected = true; }
    expect(futureRejected, "belief timestamp after decision time is rejected");

    auto staleCurrent = future;
    staleCurrent.lastObservedAtSeconds = 0.9;
    staleCurrent.currentlyObserved = true;
    bool staleCurrentRejected = false;
    try { (void)generateFootballActionCandidates(profile(), c, {staleCurrent}, config()); }
    catch (const std::exception&) { staleCurrentRejected = true; }
    expect(staleCurrentRejected, "stale belief cannot be marked currently observed");
}


void futureOpponentBeliefCanEnterPassLaneDuringBallTravel() {
    auto c = context();
    c.decisionTimeSeconds = 1.0;
    const EntityBelief teammate{
        2U, 0U, {20.0, 10.0}, {20.0, 10.0}, {}, 1.0, 0.9, true
    };
    const EntityBelief movingOpponent{
        3U, 1U, {16.0, 12.2}, {16.0, 12.2}, {0.0, -5.0}, 1.0, 0.9, true
    };
    auto cfg = config();
    cfg.estimatedPassSpeed = 20.0;
    const auto result = generateFootballActionCandidates(
        profile(), c, {teammate, movingOpponent}, cfg);
    const FootballActionCandidate* pass = nullptr;
    for (const auto& candidate : result)
        if (candidate.intent == FootballIntentType::Pass) pass = &candidate;
    expect(pass != nullptr, "pass candidate exists for future-lane test");
    if (pass) {
        expect(pass->interceptionRisk > 0.0,
               "opponent predicted to move into corridor contributes future lane risk");
    }
}


void passCandidatePredictsReceiverPositionAtArrival() {
    auto c = context();
    c.decisionTimeSeconds = 1.0;
    const EntityBelief movingTeammate{
        2U, 0U, {20.0, 10.0}, {20.0, 10.0}, {0.0, 2.0}, 1.0, 0.9, true
    };
    const auto result = generateFootballActionCandidates(
        profile(), c, {movingTeammate}, config());
    const FootballActionCandidate* pass = nullptr;
    for (const auto& candidate : result)
        if (candidate.intent == FootballIntentType::Pass) pass = &candidate;
    expect(pass != nullptr, "moving receiver produces a pass candidate");
    if (pass) {
        expect(std::abs(pass->targetPosition.y - 10.8) < 1e-9,
               "pass target follows receiver's bounded predicted arrival position");
    }
}

void invalidObserverIdentityAndSelfBeliefsAreRejected() {
    auto c = context();
    auto invalidActor = c;
    invalidActor.actor.entityId = 0U;
    bool rejected = false;
    try { (void)generateFootballActionCandidates(profile(), invalidActor, {}, config()); }
    catch (const std::exception&) { rejected = true; }
    expect(rejected, "zero actor identity is rejected");

    invalidActor = c;
    invalidActor.actor.teamId = 2U;
    rejected = false;
    try { (void)generateFootballActionCandidates(profile(), invalidActor, {}, config()); }
    catch (const std::exception&) { rejected = true; }
    expect(rejected, "team IDs outside the two-team match contract are rejected");

    const EntityBelief self{c.actor.entityId, c.actor.teamId,
        c.actor.position, c.actor.position, {}, c.decisionTimeSeconds, 1.0, true};
    const auto selfOnly = generateFootballActionCandidates(profile(), c, {self}, config());
    expect(std::none_of(selfOnly.begin(), selfOnly.end(), [](const auto& option) {
        return option.intent == FootballIntentType::Pass ||
            option.intent == FootballIntentType::Press ||
            option.intent == FootballIntentType::Cover;
    }), "actor's own perception record is ignored as a receiver or opponent target");

    const EntityBelief invalidTeam{2U, 2U, {20.0, 10.0}, {20.0, 10.0},
        {}, c.decisionTimeSeconds, 0.9, true};
    rejected = false;
    try { (void)generateFootballActionCandidates(profile(), c, {invalidTeam}, config()); }
    catch (const std::exception&) { rejected = true; }
    expect(rejected, "beliefs with an invalid team identity are rejected");

    const EntityBelief duplicate{2U, 0U, {20.0, 10.0}, {20.0, 10.0},
        {}, c.decisionTimeSeconds, 0.9, true};
    rejected = false;
    try { (void)generateFootballActionCandidates(profile(), c, {duplicate, duplicate}, config()); }
    catch (const std::exception&) { rejected = true; }
    expect(rejected, "duplicate entity IDs cannot create ambiguous candidate ownership");
}

void invalidContextIsRejected() {
    auto c = context();
    c.attackDirection = {2.0, 0.0};
    bool threw = false;
    try { (void)generateFootballActionCandidates(profile(), c, {}, config()); }
    catch (const std::exception&) { threw = true; }
    expect(threw, "non-unit attack direction is rejected");
}
}
int main() {
    generatesObservedFootballOptions();
    nonPossessorDoesNotReceivePassOption();
    candidateBudgetIsEnforced();
    lowConfidenceBeliefsDoNotCreateOptions();
    invalidContextIsRejected();
    invalidObserverIdentityAndSelfBeliefsAreRejected();
    malformedBeliefIsRejected();
    invalidCandidateConfigIsRejected();
    candidateOrderingIsDeterministic();
    passLaneRiskReducesExposedPassScore();
    beliefAgeIsExposedWithoutChangingConfidenceOrScore();
    futureObservationAndInconsistentCurrentFlagAreRejected();
    futureOpponentBeliefCanEnterPassLaneDuringBallTravel();
    passCandidatePredictsReceiverPositionAtArrival();
    if (failures != 0) return 1;
    std::cout << "FootballSimCore football decision tests passed\\n";
    return 0;
}
