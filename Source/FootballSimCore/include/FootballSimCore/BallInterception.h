#pragma once
#include <cstdint>
namespace footballsim {
struct BallInterceptionInput {
 std::uint64_t previousTouchPlayerId{}, interceptorId{};
 std::uint8_t previousTouchTeamId{}, interceptorTeamId{};
 double incomingBallSpeed{};
 double minimumInterceptionSpeed{3.0};
};
struct BallInterceptionResult {
 bool intercepted{};
 std::uint64_t previousTouchPlayerId{}, interceptorId{};
 std::uint8_t interceptingTeamId{};
 double incomingBallSpeed{};
};
[[nodiscard]] BallInterceptionResult classifyBallInterception(const BallInterceptionInput& input);
} // namespace footballsim
