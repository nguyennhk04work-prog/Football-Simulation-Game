#include "FootballSimCore/PresentationSnapshotJson.h"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

using namespace footballsim;

namespace {
int failures = 0;

void expect(bool condition, const char* message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

MatchPresentationSnapshot makeSnapshot() {
    MatchPresentationSnapshot snapshot{};
    snapshot.timeSeconds = 12.5;
    snapshot.ball = {900U, {4.0, -2.0, 0.11}, {3.0, 1.0, 0.0}, 0.11};
    snapshot.possessionPlayerId = 1U;
    for (std::uint64_t id = 1U; id <= 22U; ++id) {
        snapshot.players.push_back({
            id,
            static_cast<std::uint8_t>(id <= 11U ? 0U : 1U),
            {static_cast<double>(id) * 0.25, -static_cast<double>(id)},
            {1.5, -0.5},
            0.125
        });
    }
    return snapshot;
}

void serializesViewerContractWithStableNumericPrecision() {
    const auto snapshot = makeSnapshot();
    const auto json = serializePresentationSnapshotJson(snapshot);
    expect(json.find("\"schemaVersion\":1") != std::string::npos,
           "export declares viewer schema version one");
    expect(json.find("\"source\":\"FootballSimCore.PresentationSnapshot\"") != std::string::npos,
           "export declares the presentation snapshot source");
    expect(json.find("\"timeSeconds\":12.5") != std::string::npos,
           "export includes authoritative snapshot time");
    expect(json.find("\"playerId\":1,\"teamId\":0") != std::string::npos,
           "export includes stable player identity and team");
    expect(json.find("\"playerId\":22,\"teamId\":1") != std::string::npos,
           "export includes the final player in the full-match roster");
    expect(json.find("\"ballId\":900") != std::string::npos,
           "export includes ball identity");
    expect(json.find("\"possessionPlayerId\":1") != std::string::npos,
           "export includes discrete possession owner");
    expect(json == serializePresentationSnapshotJson(snapshot),
           "serialization is deterministic for the same snapshot");
}

void serializesSmallSidedRuntimeSnapshots() {
    auto snapshot = makeSnapshot();
    snapshot.players.resize(2U);
    snapshot.players[1].teamId = 1U;
    const auto json = serializePresentationSnapshotJson(snapshot);
    expect(json.find("\\"playerId\\":1,\\"teamId\\":0") != std::string::npos &&
           json.find("\\"playerId\\":2,\\"teamId\\":1") != std::string::npos,
           "1v1 snapshot exports both teams and stable player identities");
    expect(json.find("\\"playerId\\":3") == std::string::npos,
           "small-sided export contains only the authoritative roster");
}

void serializesUnknownPossessionAsNullAndRejectsInvalidSnapshots() {
    auto snapshot = makeSnapshot();
    snapshot.possessionPlayerId.reset();
    const auto json = serializePresentationSnapshotJson(snapshot);
    expect(json.find("\"possessionPlayerId\":null") != std::string::npos,
           "unknown possession is serialized as JSON null, not zero");

    snapshot.players[0].velocity.x = std::numeric_limits<double>::infinity();
    bool rejected = false;
    try {
        (void)serializePresentationSnapshotJson(snapshot);
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    expect(rejected, "non-finite player values are rejected before export");

    snapshot = makeSnapshot();
    snapshot.players.erase(snapshot.players.begin() + 11, snapshot.players.end());
    rejected = false;
    try {
        (void)serializePresentationSnapshotJson(snapshot);
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    expect(rejected, "snapshot with one team missing is rejected");
}
}  // namespace

int main() {
    serializesViewerContractWithStableNumericPrecision();
    serializesSmallSidedRuntimeSnapshots();
    serializesUnknownPossessionAsNullAndRejectsInvalidSnapshots();
    if (failures != 0) {
        std::cerr << failures << " presentation snapshot JSON assertion(s) failed\n";
        return 1;
    }
    std::cout << "Presentation snapshot JSON tests: all tests passed\n";
}
