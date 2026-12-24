#include "FootballSimCore/BallInterception.h"
#include <cmath>
#include <stdexcept>
namespace footballsim {
BallInterceptionResult classifyBallInterception(const BallInterceptionInput& in) {
 if(in.previousTouchPlayerId==0||in.interceptorId==0||in.previousTouchPlayerId==in.interceptorId||
    in.previousTouchTeamId>1U||in.interceptorTeamId>1U||
    !std::isfinite(in.incomingBallSpeed)||in.incomingBallSpeed<0||
    !std::isfinite(in.minimumInterceptionSpeed)||in.minimumInterceptionSpeed<0)
  throw std::invalid_argument("invalid ball interception input");
 return {in.previousTouchTeamId!=in.interceptorTeamId&&
         in.incomingBallSpeed>=in.minimumInterceptionSpeed,
         in.previousTouchPlayerId,in.interceptorId,in.interceptorTeamId,in.incomingBallSpeed};
}
} // namespace footballsim
