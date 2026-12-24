#include "FootballSimCore/BallPassing.h"
#include <cmath>
#include <stdexcept>
namespace footballsim {
BallPassResult applyBallPass(const BallPassInput& in) {
 if(in.passerId==0||in.receiverId==0||in.passerId==in.receiverId||
    !in.passerPosition.isFinite()||!in.receiverPosition.isFinite()||
    !in.ballPosition.isFinite()||!in.ballVelocity.isFinite()||!in.passerVelocity.isFinite()||
    !std::isfinite(in.ballMass)||in.ballMass<=0||
    !std::isfinite(in.launchSpeed)||in.launchSpeed<=0||
    !std::isfinite(in.loftAngleRadians)||in.loftAngleRadians<0||
    in.loftAngleRadians>=1.5707963267948966)
  throw std::invalid_argument("invalid ball pass input");
 const double dx=in.receiverPosition.x-in.passerPosition.x;
 const double dy=in.receiverPosition.y-in.passerPosition.y;
 const double length=std::hypot(dx,dy);
 if(!std::isfinite(length)||length<=1e-9) throw std::invalid_argument("pass receiver must be horizontally separated");
 const double angle=in.type==PassType::Ground?0.0:in.loftAngleRadians;
 const double horizontal=in.launchSpeed*std::cos(angle);
 const Vec3 desired{dx/length*horizontal,dy/length*horizontal,
                    in.type==PassType::Ground?0.0:in.launchSpeed*std::sin(angle)};
 const Vec3 impulse{(desired.x-in.ballVelocity.x)*in.ballMass,
                    (desired.y-in.ballVelocity.y)*in.ballMass,
                    (desired.z-in.ballVelocity.z)*in.ballMass};
 const auto action=applyBallAction({BallActionType::Pass,{in.ballPosition,in.ballVelocity},
                                    in.passerVelocity,impulse,in.ballMass,0.0});
 if(!action.ball.velocity.isFinite()) throw std::overflow_error("pass produced non-finite velocity");
 return {action.ball,in.type==PassType::Ground?PassEventType::GroundPass:PassEventType::LoftedPass,
         in.passerId,in.receiverId,action.ball.velocity};
}
} // namespace footballsim
