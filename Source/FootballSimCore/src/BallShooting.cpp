#include "FootballSimCore/BallShooting.h"
#include <cmath>
#include <stdexcept>
namespace footballsim {
BallShotResult applyBallShot(const BallShotInput& in) {
 constexpr double halfPi=1.57079632679489661923;
 if((in.type!=ShotType::Ground&&in.type!=ShotType::Lofted)||in.shooterId==0||!in.aimPoint.isFinite()||!in.ballPosition.isFinite()||
    !in.ballVelocity.isFinite()||!in.shooterVelocity.isFinite()||
    !std::isfinite(in.ballMass)||in.ballMass<=0||
    !std::isfinite(in.launchSpeed)||in.launchSpeed<=0||
    !std::isfinite(in.loftAngleRadians)||in.loftAngleRadians<0||in.loftAngleRadians>=halfPi||
    !std::isfinite(in.yawErrorRadians))
  throw std::invalid_argument("invalid ball shot input");
 const double dx=in.aimPoint.x-in.ballPosition.x,dy=in.aimPoint.y-in.ballPosition.y;
 const double length=std::hypot(dx,dy);
 if(!std::isfinite(length)||length<=1e-9) throw std::invalid_argument("shot aim must have a horizontal direction");
 const double yaw=std::atan2(dy,dx)+in.yawErrorRadians;
 const double angle=in.type==ShotType::Ground?0.0:in.loftAngleRadians;
 const double horizontal=in.launchSpeed*std::cos(angle);
 const Vec3 desired{horizontal*std::cos(yaw),horizontal*std::sin(yaw),
                    in.type==ShotType::Ground?0.0:in.launchSpeed*std::sin(angle)};
 const Vec3 impulse{(desired.x-in.ballVelocity.x)*in.ballMass,
                    (desired.y-in.ballVelocity.y)*in.ballMass,
                    (desired.z-in.ballVelocity.z)*in.ballMass};
 const auto action=applyBallAction({BallActionType::Kick,{in.ballPosition,in.ballVelocity},
                                    in.shooterVelocity,impulse,in.ballMass,0.0});
 if(!action.ball.velocity.isFinite()) throw std::overflow_error("shot produced non-finite velocity");
 return {action.ball,in.type==ShotType::Ground?ShotEventType::GroundShot:ShotEventType::LoftedShot,
         in.shooterId,action.ball.velocity};
}
} // namespace footballsim
