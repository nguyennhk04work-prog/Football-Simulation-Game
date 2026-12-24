#include "FootballSimCore/Goalkeeper.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>
namespace footballsim {
GoalkeeperResult resolveGoalkeeperSave(const GoalkeeperInput& in) {
 const auto& c=in.config;
 if(in.goalkeeperId==0||in.teamId>1||!in.goalkeeperPosition.isFinite()||!in.crossingPosition.isFinite()||!in.incomingVelocity.isFinite()||!std::isfinite(in.ballMass)||in.ballMass<=0||(in.crossingDirection!=-1&&in.crossingDirection!=1)||!std::isfinite(c.standingReach)||c.standingReach<=0||!std::isfinite(c.diveReach)||c.diveReach<c.standingReach||!std::isfinite(c.catchRadius)||c.catchRadius<=0||!std::isfinite(c.maxCatchSpeed)||c.maxCatchSpeed<=0||!std::isfinite(c.reactionTimeSeconds)||c.reactionTimeSeconds<0||!std::isfinite(c.parrySpeed)||c.parrySpeed<=0) throw std::invalid_argument("invalid goalkeeper input");
 GoalkeeperResult out{}; out.goalkeeperId=in.goalkeeperId; out.ballPosition=in.crossingPosition; out.ballVelocity=in.incomingVelocity;
 out.lateralReachDistance=std::hypot(in.crossingPosition.y-in.goalkeeperPosition.y,in.crossingPosition.z-in.goalkeeperPosition.z);
 const double speed=in.incomingVelocity.length(); out.reactionPenalty=speed*c.reactionTimeSeconds*0.08;
 if(out.lateralReachDistance>std::max(0.0,c.diveReach-out.reactionPenalty)) return out;
 if(speed<=c.maxCatchSpeed&&out.lateralReachDistance<=c.standingReach&&out.lateralReachDistance<=c.catchRadius){out.action=GoalkeeperAction::Caught;out.ballVelocity={};return out;}
 out.action=GoalkeeperAction::Parried; const double lateral=out.lateralReachDistance>1e-9?(in.crossingPosition.y-in.goalkeeperPosition.y)/out.lateralReachDistance:0.0;
 out.ballVelocity={-static_cast<double>(in.crossingDirection)*c.parrySpeed,lateral*c.parrySpeed*0.35,std::max(1.5,std::abs(in.incomingVelocity.z)*0.35)};
 if(!out.ballVelocity.isFinite()) throw std::overflow_error("goalkeeper parry overflow");
 return out;
}
}
