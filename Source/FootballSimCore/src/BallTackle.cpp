#include "FootballSimCore/BallTackle.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>
namespace footballsim {
namespace {
double dot(const Vec3& a,const Vec3& b){return a.x*b.x+a.y*b.y+a.z*b.z;}
Vec3 sub(const Vec3& a,const Vec3& b){return {a.x-b.x,a.y-b.y,a.z-b.z};}
double distance(const Vec3& a,const Vec3& b){return sub(a,b).length();}
}
BallTackleResult attemptBallTackle(const BallTackleInput& in) {
 const auto& c=in.config;
 constexpr double halfPi=1.57079632679489661923;
 if(in.tacklerId==0||in.targetPlayerId==0||in.tacklerId==in.targetPlayerId||
    in.tacklerTeamId>1U||in.targetTeamId>1U||in.tacklerTeamId==in.targetTeamId||
    (in.type!=TackleType::Standing&&in.type!=TackleType::Sliding)||
    !in.tacklerPosition.isFinite()||!in.targetPosition.isFinite()||
    !in.ballPosition.isFinite()||!in.ballVelocity.isFinite()||
    !in.tacklerVelocity.isFinite()||!in.targetVelocity.isFinite()||
    !std::isfinite(in.tacklerHeadingRadians)||
    !std::isfinite(in.tacklerSkill)||in.tacklerSkill<0||in.tacklerSkill>1||
    !std::isfinite(in.targetControl)||in.targetControl<0||in.targetControl>1||
    !std::isfinite(in.ballMass)||in.ballMass<=0||
    !std::isfinite(c.standingReach)||c.standingReach<=0||
    !std::isfinite(c.slidingReach)||c.slidingReach<c.standingReach||
    !std::isfinite(c.maxFacingAngleRadians)||c.maxFacingAngleRadians<=0||c.maxFacingAngleRadians>halfPi||
    !std::isfinite(c.maxOwnerBallDistance)||c.maxOwnerBallDistance<=0||
    !std::isfinite(c.foulRelativeSpeed)||c.foulRelativeSpeed<=0||
    !std::isfinite(c.minSkillAdvantage)||!std::isfinite(c.approachBonusScale)||c.approachBonusScale<0||
    !std::isfinite(c.ballImpulseSpeed)||c.ballImpulseSpeed<=0)
  throw std::invalid_argument("invalid ball tackle input or configuration");
 BallTackleResult out{};
 out.ball={in.ballPosition,in.ballVelocity};out.tacklerId=in.tacklerId;out.targetPlayerId=in.targetPlayerId;
 out.contactDistance=distance(in.tacklerPosition,in.ballPosition);
 out.relativeSpeed=distance(in.tacklerVelocity,in.targetVelocity);
 const double ownerBallDistance=distance(in.targetPosition,in.ballPosition);
 const double reach=in.type==TackleType::Standing?c.standingReach:c.slidingReach;
 if(!std::isfinite(out.contactDistance)||!std::isfinite(out.relativeSpeed)||
    !std::isfinite(ownerBallDistance)) throw std::overflow_error("tackle geometry overflowed");
 const double fx=std::cos(in.tacklerHeadingRadians),fy=std::sin(in.tacklerHeadingRadians);
 const Vec3 toBall=sub(in.ballPosition,in.tacklerPosition);
 const double planarDistance=std::hypot(toBall.x,toBall.y);
 const double facingDot=planarDistance>1e-12?(fx*toBall.x+fy*toBall.y)/planarDistance:-1.0;
 const bool inReach=out.contactDistance<=reach&&ownerBallDistance<=c.maxOwnerBallDistance;
 const bool facing=facingDot>=std::cos(c.maxFacingAngleRadians);
 if(!inReach||!facing){out.event=TackleEventType::Missed;return out;}
 if(out.relativeSpeed>=c.foulRelativeSpeed){out.event=TackleEventType::Foul;out.foul=true;return out;}
 const double approachSpeed=std::max(0.0,dot(in.tacklerVelocity, toBall)/(planarDistance>1e-12?planarDistance:1.0));
 const double advantage=in.tacklerSkill-in.targetControl+
     std::min(0.25,approachSpeed*c.approachBonusScale);
 if(advantage<c.minSkillAdvantage){out.event=TackleEventType::Missed;return out;}
 Vec3 direction=planarDistance>1e-12?Vec3{toBall.x/planarDistance,toBall.y/planarDistance,0.0}:Vec3{fx,fy,0.0};
 const Vec3 impulse{direction.x*c.ballImpulseSpeed*in.ballMass,
                    direction.y*c.ballImpulseSpeed*in.ballMass,0.0};
 const auto action=applyBallAction({BallActionType::Kick,out.ball,{},impulse,in.ballMass,0.0});
 out.ball=action.ball;out.successful=true;out.event=TackleEventType::Won;
 return out;
}
} // namespace footballsim
