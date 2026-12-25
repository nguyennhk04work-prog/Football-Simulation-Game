#include "FootballSimCore/TacticalAI.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <map>
#include <stdexcept>
namespace footballsim {
namespace {
struct Slot { double x; double y; };
constexpr std::array<Slot,11> k433{{
 {-0.91,0.0},
 {-0.61,-0.72},{-0.66,-0.24},{-0.66,0.24},{-0.61,0.72},
 {-0.18,-0.58},{-0.24,0.0},{-0.18,0.58},
 {0.38,-0.68},{0.52,0.0},{0.38,0.68}
}};
double distance(const Vec2& a,const Vec2& b){return std::hypot(a.x-b.x,a.y-b.y);}
double clamp(double v,double lo,double hi){return std::max(lo,std::min(v,hi));}
MovementInput moveToward(const MatchPlayerState& p,const Vec2& target,const TacticalAIConfig& c){
 const double dx=target.x-p.motion.position.x,dy=target.y-p.motion.position.y;
 const double length=std::hypot(dx,dy);
 MovementInput out{};
 out.requestedAcceleration={dx*c.movementGain-p.motion.velocity.x*c.velocityDamping,
                            dy*c.movementGain-p.motion.velocity.y*c.velocityDamping};
 if(length>1e-6) out.desiredHeadingRadians=std::atan2(dy,dx);
 return out;
}
}
TacticalAIResult generateTacticalCommands(const MatchState& state,const TacticalAIConfig& c){
 if(state.players.size()!=22U||!std::isfinite(c.pitchHalfLength)||c.pitchHalfLength<=5.0||
    !std::isfinite(c.pitchHalfWidth)||c.pitchHalfWidth<=5.0||
    !std::isfinite(c.formationBlend)||c.formationBlend<0.0||c.formationBlend>1.0||
    !std::isfinite(c.movementGain)||c.movementGain<=0.0||
    !std::isfinite(c.velocityDamping)||c.velocityDamping<0.0||
    !std::isfinite(c.supportForwardOffset)||c.supportForwardOffset<0.0||
    !std::isfinite(c.supportLateralSpacing)||c.supportLateralSpacing<=0.0||
    !std::isfinite(c.pressRadius)||c.pressRadius<=0.0||
    !std::isfinite(c.tackleReach)||c.tackleReach<=0.0||
    !std::isfinite(c.shootingRange)||c.shootingRange<=0.0||
    !std::isfinite(c.shotSpeed)||c.shotSpeed<=0.0||
    !std::isfinite(c.passSpeed)||c.passSpeed<=0.0||
    !std::isfinite(c.dribbleSpeed)||c.dribbleSpeed<=0.0||
    !std::isfinite(c.tackleSkill)||c.tackleSkill<0.0||c.tackleSkill>1.0||
    !std::isfinite(c.targetControl)||c.targetControl<0.0||c.targetControl>1.0||
    (c.attackDirection[0] != -1 && c.attackDirection[0] != 1) ||
    (c.attackDirection[1] != -1 && c.attackDirection[1] != 1) ||
    c.attackDirection[0] == c.attackDirection[1] ||
    !state.ball.sphere.center.isFinite()) throw std::invalid_argument("invalid tactical AI input");
 TacticalAIResult out{}; out.commands.reserve(22);
 std::array<std::vector<const MatchPlayerState*>,2> teams;
 for(const auto& p:state.players){if(p.teamId>1U||!p.motion.position.isFinite()||!p.motion.velocity.isFinite())throw std::invalid_argument("invalid tactical player");teams[p.teamId].push_back(&p);}
 for(auto& team:teams){if(team.size()!=11U)throw std::invalid_argument("tactical AI requires 11 players per team");std::sort(team.begin(),team.end(),[](auto a,auto b){return a->id<b->id;});}
 const int directionSign=state.period==MatchPeriod::SecondHalf||state.period==MatchPeriod::FullTime?-1:1;
 const int attack[2]={c.attackDirection[0]*directionSign,c.attackDirection[1]*directionSign};
 const MatchPlayerState* owner=nullptr;
 if(state.possession.playerId){auto it=std::find_if(state.players.begin(),state.players.end(),[&](const auto& p){return p.id==*state.possession.playerId;});if(it==state.players.end())throw std::invalid_argument("tactical possession owner missing");owner=&*it;}
 for(std::uint8_t teamId=0;teamId<2;++teamId){
  const auto& squad=teams[teamId];const bool attacking=owner&&!owner->sentOff&&owner->teamId==teamId;
  const bool defending=owner&&!owner->sentOff&&owner->teamId!=teamId;
  std::size_t nearestIndex=0;double nearest=1e30;
  if(defending){for(std::size_t i=0;i<squad.size();++i){if(squad[i]->sentOff)continue;const double d=distance(squad[i]->motion.position,{owner->motion.position.x,owner->motion.position.y});if(d<nearest){nearest=d;nearestIndex=i;}}}
  for(std::size_t i=0;i<squad.size();++i){
   const auto& p=*squad[i];MatchPlayerCommand cmd{};cmd.playerId=p.id;
   if(p.sentOff){out.commands.push_back(cmd);++out.playersAssigned;continue;}
   const auto slot=k433[i];
   Vec2 anchor{attack[teamId]*slot.x*c.pitchHalfLength,slot.y*c.pitchHalfWidth};
   const double blend=c.formationBlend;
   Vec2 target{anchor.x*(1.0-blend)+state.ball.sphere.center.x*blend,
               anchor.y*(1.0-blend)+state.ball.sphere.center.y*blend};
   if(defending&&i==nearestIndex){
    target={owner->motion.position.x-attack[teamId]*0.8,owner->motion.position.y};
    ++out.pressingPlayers;
    if(nearest<=c.tackleReach){cmd.tackleRequested=true;cmd.tackleTargetPlayerId=owner->id;cmd.tackleType=TackleType::Standing;cmd.tackleSkill=c.tackleSkill;cmd.targetControl=c.targetControl;}
   }else if(attacking&&p.id!=owner->id){
    const double lane=(static_cast<double>(i%3)-1.0)*c.supportLateralSpacing;
    target={owner->motion.position.x+attack[teamId]*c.supportForwardOffset,
            owner->motion.position.y+lane};
    ++out.supportPlayers;
   }else if(!owner){
    target={anchor.x*0.72+state.ball.sphere.center.x*0.28,
            anchor.y*0.72+state.ball.sphere.center.y*0.28};
   }
   target.x=clamp(target.x,-c.pitchHalfLength+1.0,c.pitchHalfLength-1.0);
   target.y=clamp(target.y,-c.pitchHalfWidth+1.0,c.pitchHalfWidth-1.0);
   cmd.movement=moveToward(p,target,c);
   if(attacking&&p.id==owner->id){
    const double goalX=attack[teamId]*c.pitchHalfLength;
    const double goalDistance=std::abs(goalX-p.motion.position.x);
    if(goalDistance<=c.shootingRange){cmd.shotRequested=true;cmd.shotAimPoint={goalX,0.0,1.0};cmd.shotSpeed=c.shotSpeed;cmd.shotType=ShotType::Ground;}
    else{
     const MatchPlayerState* receiver=nullptr;double best=-1e30;
     for(const auto* candidate:squad){if(candidate->id==p.id||candidate->sentOff)continue;
      const double progress=attack[teamId]*(candidate->motion.position.x-p.motion.position.x);
      const double d=distance(candidate->motion.position,p.motion.position);
      if(progress>2.0&&d<30.0){const double score=progress-0.22*d;if(score>best){best=score;receiver=candidate;}}
     }
     if(receiver&&best>1.0){cmd.passRequested=true;cmd.receiverId=receiver->id;cmd.passSpeed=c.passSpeed;}
     else cmd.dribbleRequested=true;
    }
   }
   out.commands.push_back(cmd);++out.playersAssigned;
  }
 }
 return out;
}
} // namespace footballsim
