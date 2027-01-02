#include "FootballSimCore/PresentationSnapshotJson.h"

#include <array>
#include <cmath>
#include <iomanip>
#include <locale>
#include <limits>
#include <sstream>
#include <stdexcept>

namespace footballsim {
namespace {

void validateForExport(const MatchPresentationSnapshot& snapshot) {
    if (!std::isfinite(snapshot.timeSeconds) || snapshot.timeSeconds < 0.0 ||
        snapshot.players.size() < 2U || snapshot.ball.ballId == 0U ||
        !snapshot.ball.position.isFinite() || !snapshot.ball.velocity.isFinite() ||
        !std::isfinite(snapshot.ball.radius) || snapshot.ball.radius <= 0.0) {
        throw std::invalid_argument("presentation snapshot cannot be exported");
    }

    std::array<std::size_t, 2U> teamCounts{};
    std::uint64_t previousPlayerId = 0U;
    bool possessionOwnerFound = !snapshot.possessionPlayerId.has_value();
    for (const auto& player : snapshot.players) {
        if (player.playerId == 0U || player.playerId <= previousPlayerId ||
            player.playerId == snapshot.ball.ballId || player.teamId > 1U ||
            !player.position.isFinite() || !player.velocity.isFinite() ||
            !std::isfinite(player.headingRadians)) {
            throw std::invalid_argument("presentation player cannot be exported");
        }
        previousPlayerId = player.playerId;
        ++teamCounts[player.teamId];
        if (snapshot.possessionPlayerId == player.playerId) {
            possessionOwnerFound = true;
        }
    }
    if (teamCounts[0] == 0U || teamCounts[1] == 0U || !possessionOwnerFound) {
        throw std::invalid_argument("presentation roster or possession cannot be exported");
    }
}

void writeSnapshotBody(std::ostream& json, const MatchPresentationSnapshot& snapshot) {
    json << "{\"timeSeconds\":" << snapshot.timeSeconds << ",\"players\":[";
    for (std::size_t index = 0U; index < snapshot.players.size(); ++index) {
        const auto& player = snapshot.players[index];
        if (index != 0U) json << ',';
        json << "{\"playerId\":" << player.playerId
             << ",\"teamId\":" << static_cast<unsigned int>(player.teamId)
             << ",\"position\":{\"x\":" << player.position.x
             << ",\"y\":" << player.position.y << '}'
             << ",\"velocity\":{\"x\":" << player.velocity.x
             << ",\"y\":" << player.velocity.y << '}'
             << ",\"headingRadians\":" << player.headingRadians << '}';
    }
    json << "],\"ball\":{"
         << "\"ballId\":" << snapshot.ball.ballId
         << ",\"position\":{\"x\":" << snapshot.ball.position.x
         << ",\"y\":" << snapshot.ball.position.y
         << ",\"z\":" << snapshot.ball.position.z << '}'
         << ",\"velocity\":{\"x\":" << snapshot.ball.velocity.x
         << ",\"y\":" << snapshot.ball.velocity.y
         << ",\"z\":" << snapshot.ball.velocity.z << '}'
         << ",\"radius\":" << snapshot.ball.radius << "},"
         << "\"possessionPlayerId\":";
    if (snapshot.possessionPlayerId) json << *snapshot.possessionPlayerId;
    else json << "null";
    json << '}';
}

}  // namespace

std::string serializePresentationSnapshotJson(
    const MatchPresentationSnapshot& snapshot) {
    validateForExport(snapshot);
    std::ostringstream json;
    json.imbue(std::locale::classic());
    json << std::setprecision(std::numeric_limits<double>::max_digits10);
    json << "{\"schemaVersion\":1,"
         << "\"source\":\"FootballSimCore.PresentationSnapshot\","
         << "\"snapshot\":";
    writeSnapshotBody(json, snapshot);
    json << '}';
    if (!json) throw std::runtime_error("failed to serialize presentation snapshot");
    return json.str();
}

std::string serializePresentationSnapshotSequenceJson(
    const std::vector<MatchPresentationSnapshot>& snapshots,
    const PresentationSnapshotSequenceKind kind) {
    if (snapshots.empty()) {
        throw std::invalid_argument("presentation snapshot sequence cannot be empty");
    }
    for (std::size_t index = 0U; index < snapshots.size(); ++index) {
        validateForExport(snapshots[index]);
        if (index > 0U && snapshots[index].timeSeconds <= snapshots[index - 1U].timeSeconds) {
            throw std::invalid_argument("presentation snapshot sequence must advance in time");
        }
    }

    std::ostringstream json;
    json.imbue(std::locale::classic());
    json << std::setprecision(std::numeric_limits<double>::max_digits10);
    json << "{\"schemaVersion\":1,"
         << "\"source\":\"FootballSimCore.PresentationSnapshot\","
         << "\"scenarioType\":\""
         << (kind == PresentationSnapshotSequenceKind::ControlledDebugFixture
                 ? "controlled_debug_fixture"
                 : (kind == PresentationSnapshotSequenceKind::ObserverLimitedAiFixture
                        ? "observer_limited_ai_fixture" : "runtime_capture"))
         << "\",\"frames\":[";
    for (std::size_t index = 0U; index < snapshots.size(); ++index) {
        if (index != 0U) json << ',';
        writeSnapshotBody(json, snapshots[index]);
    }
    json << "]}";
    if (!json) throw std::runtime_error("failed to serialize presentation snapshot sequence");
    return json.str();
}

}  // namespace footballsim
