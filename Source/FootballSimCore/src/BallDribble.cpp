#include "FootballSimCore/BallDribble.h"
#include <cmath>
#include <stdexcept>
namespace footballsim {
namespace {
double distanceSquared(const Vec3& a,const Vec3& b) {
 const double x=a.x-b.x,y=a.y-b.y,z=a.z-b.z;
 return x*x+y*y+z*z;
}
Vec3 anchor(const BallDribbleInput& in) {
 const double fx=std::cos(in.playerHeadingRadians), fy=std::sin(in.playerHeadingRadians);
 const double rx=-fy, ry=fx;
 return {in.playerPosition.x+fx*in.config.forwardOffset+rx*in.config.lateralOffset,
         in.playerPosition.y+fy*in.config.forwardOffset+ry*in.config.lateralOffset,
         in.groundHeight+in.ballRadius};
}
}
BallDribbleResult updateBallDribbling(const BallDribbleInput& in) {
 const auto& c=in.config;
 if(!in.playerPosition.isFinite()||!in.playerVelocity.isFinite()||
    !std::isfinite(in.playerHeadingRadians)||!in.ballPosition.isFinite()||
    !in.ballVelocity.isFinite()||!std::isfinite(in.ballRadius)||in.ballRadius<=0||
    !std::isfinite(in.groundHeight)||!std::isfinite(in.elapsedSeconds)||in.elapsedSeconds<0||
    !std::isfinite(in.state.secondsSinceLastTouch)||in.state.secondsSinceLastTouch<0||
    !std::isfinite(c.forwardOffset)||c.forwardOffset<0||
    !std::isfinite(c.lateralOffset)||!std::isfinite(c.touchIntervalSeconds)||c.touchIntervalSeconds<=0||
    !std::isfinite(c.maxControlDistance)||c.maxControlDistance<=0||
    !std::isfinite(c.maxCarrySpeed)||c.maxCarrySpeed<=0)
  throw std::invalid_argument("invalid dribbling input or configuration");
 BallDribbleResult out{in.state,in.ballPosition,in.ballVelocity,BallDribbleEventType::None};
 if(!in.requested||!in.ownerId) {
  if(out.state.playerId){out.state={};out.event=BallDribbleEventType::Released;}
  return out;
 }
 if(out.state.playerId&&out.state.playerId!=in.ownerId){out.state={};out.event=BallDribbleEventType::Released;}
 const double speed2=in.playerVelocity.x*in.playerVelocity.x+in.playerVelocity.y*in.playerVelocity.y;
 if(speed2>c.maxCarrySpeed*c.maxCarrySpeed) {
  if(out.state.playerId) out.event=BallDribbleEventType::LostControl;
  out.state={}; return out;
 }
 const Vec3 target=anchor(in);
 if(!target.isFinite()) throw std::overflow_error("dribble anchor overflow");
 if(!out.state.playerId) {
  if(distanceSquared(in.ballPosition,target)>c.maxControlDistance*c.maxControlDistance) return out;
  out.state.playerId=in.ownerId; out.state.secondsSinceLastTouch=0;
  out.ballPosition=target; out.ballVelocity={in.playerVelocity.x,in.playerVelocity.y,0};
  out.event=BallDribbleEventType::Started; return out;
 }
 if(distanceSquared(in.ballPosition,target)>c.maxControlDistance*c.maxControlDistance) {
  out.state={}; out.event=BallDribbleEventType::LostControl; return out;
 }
 out.state.secondsSinceLastTouch+=in.elapsedSeconds;
 if(!std::isfinite(out.state.secondsSinceLastTouch)) throw std::overflow_error("dribble timer overflow");
 if(out.state.secondsSinceLastTouch>=c.touchIntervalSeconds) {
  out.state.secondsSinceLastTouch=std::fmod(out.state.secondsSinceLastTouch,c.touchIntervalSeconds);
  out.ballPosition=target; out.ballVelocity={in.playerVelocity.x,in.playerVelocity.y,0};
  out.event=BallDribbleEventType::Touch;
 }
 return out;
}
} // namespace footballsim
