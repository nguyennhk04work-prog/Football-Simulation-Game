#include "FootballSimCore/TacticalAI.h"
#include <algorithm>
#include <exception>
#include <iostream>
#include <string_view>
using namespace footballsim;
namespace {
int failures=0;
void expect(bool v,std::string_view m){if(!v){++failures;std::cerr<<"FAIL: "<<m<<'\n';}}
template<class F>void throws(F&& f,std::string_view m){try{f();expect(false,m);}catch(const std::exception&){}}
MatchState state(){
 MatchState s{};s.ball={99U,{{0,0,0.5},0.11},{0,0,0},1.0};
 for(std::uint64_t i=0;i<22;++i){MatchPlayerState p{};p.id=i+1;p.teamId=static_cast<std::uint8_t>(i/11);p.motion.position={static_cast<double>(i%11)*3.0,static_cast<double>(i/11)*18.0};p.movement={20,8,8,12};s.players.push_back(p);}
 return s;
}
}
int main(){
 auto s=state();auto result=generateTacticalCommands(s);
 expect(result.commands.size()==22U&&result.playersAssigned==22U,"assigns a deterministic command to all 22 players");
 expect(result.pressingPlayers==0U,"no arbitrary pressing role when ball is loose");
 const auto firstHalfKeeper=std::find_if(result.commands.begin(),result.commands.end(),[](const auto& c){return c.playerId==1U;});
 expect(firstHalfKeeper!=result.commands.end()&&firstHalfKeeper->movement.requestedAcceleration.x<0.0,"team zero attacks toward positive x in first half");
 s.period=MatchPeriod::SecondHalf;
 const auto secondHalf=generateTacticalCommands(s);
 const auto secondHalfKeeper=std::find_if(secondHalf.commands.begin(),secondHalf.commands.end(),[](const auto& c){return c.playerId==1U;});
 expect(secondHalfKeeper!=secondHalf.commands.end()&&secondHalfKeeper->movement.requestedAcceleration.x>0.0,"teams swap attacking direction in second half");
 s.period=MatchPeriod::FirstHalf;
 for(const auto& c:result.commands)expect(c.movement.requestedAcceleration.isFinite(),"movement acceleration remains finite");
 s.possession.playerId=1U;s.players[0].motion.position={0,0};
 s.players[1].motion.position={18,-8};s.players[2].motion.position={25,7};
 s.players[11].motion.position={0.8,0.0};
 result=generateTacticalCommands(s);
 expect(result.supportPlayers==10U,"ten teammates provide attacking support");
 const auto carrier=std::find_if(result.commands.begin(),result.commands.end(),[](const auto& c){return c.playerId==1U;});
 expect(carrier!=result.commands.end()&&(carrier->passRequested||carrier->dribbleRequested||carrier->shotRequested),"carrier receives a contextual ball action");
 const auto presser=std::find_if(result.commands.begin(),result.commands.end(),[](const auto& c){return c.playerId==12U;});
 expect(presser!=result.commands.end()&&presser->tackleRequested&&presser->tackleTargetPlayerId==1U,"nearest defender presses and tackles the carrier in reach");
 s.players[0].motion.position={45,0};
 result=generateTacticalCommands(s);
 const auto shooter=std::find_if(result.commands.begin(),result.commands.end(),[](const auto& c){return c.playerId==1U;});
 expect(shooter!=result.commands.end()&&shooter->shotRequested,"carrier shoots inside configured shooting range");
 TacticalAIConfig reversed{};reversed.attackDirection={{-1,1}};
 auto reversedFirstHalf=generateTacticalCommands(state(),reversed);
 const auto reversedKeeper=std::find_if(reversedFirstHalf.commands.begin(),reversedFirstHalf.commands.end(),[](const auto& c){return c.playerId==1U;});
 expect(reversedKeeper!=reversedFirstHalf.commands.end()&&reversedKeeper->movement.requestedAcceleration.x>0.0,"uses configured first-half attacking direction");
 auto reversedState=state();reversedState.period=MatchPeriod::SecondHalf;
 auto reversedSecondHalf=generateTacticalCommands(reversedState,reversed);
 const auto reversedSecondKeeper=std::find_if(reversedSecondHalf.commands.begin(),reversedSecondHalf.commands.end(),[](const auto& c){return c.playerId==1U;});
 expect(reversedSecondKeeper!=reversedSecondHalf.commands.end()&&reversedSecondKeeper->movement.requestedAcceleration.x<0.0,"reverses configured direction in second half");
 // Dismissed players remain in the roster but must not receive AI actions,
 // press assignments, support roles, or pass-target selection.
 auto dismissedOwner=state();
 dismissedOwner.possession.playerId=1U;
 dismissedOwner.players[0].yellowCards=2U; dismissedOwner.players[0].sentOff=true;
 dismissedOwner.players[11].motion.position={0.5,0.0};
 auto dismissedOwnerAI=generateTacticalCommands(dismissedOwner);
 const auto dismissedCarrier=std::find_if(dismissedOwnerAI.commands.begin(),dismissedOwnerAI.commands.end(),[](const auto& c){return c.playerId==1U;});
 expect(dismissedCarrier!=dismissedOwnerAI.commands.end()&&!dismissedCarrier->passRequested&&!dismissedCarrier->shotRequested&&!dismissedCarrier->dribbleRequested,"dismissed possession owner receives no ball action");
 expect(dismissedOwnerAI.pressingPlayers==0U&&dismissedOwnerAI.supportPlayers==0U,"dismissed possession owner does not create press or support roles");
 auto activeCarrierState=state(); activeCarrierState.possession.playerId=1U;
 activeCarrierState.players[1].yellowCards=2U; activeCarrierState.players[1].sentOff=true;
 activeCarrierState.players[0].motion.position={0.0,0.0};
 activeCarrierState.players[2].motion.position={12.0,0.0};
 auto activeCarrierAI=generateTacticalCommands(activeCarrierState);
 const auto activeCarrier=std::find_if(activeCarrierAI.commands.begin(),activeCarrierAI.commands.end(),[](const auto& c){return c.playerId==1U;});
 expect(activeCarrier!=activeCarrierAI.commands.end()&&(!activeCarrier->passRequested||activeCarrier->receiverId!=2U),"AI never selects a dismissed teammate as pass receiver");
 const auto dismissedCommand=std::find_if(activeCarrierAI.commands.begin(),activeCarrierAI.commands.end(),[](const auto& c){return c.playerId==2U;});
 expect(dismissedCommand!=activeCarrierAI.commands.end()&&!dismissedCommand->tackleRequested&&!dismissedCommand->passRequested&&!dismissedCommand->shotRequested&&!dismissedCommand->dribbleRequested,"dismissed outfield player receives no tactical action");
 TacticalAIConfig invalid{};invalid.pitchHalfWidth=0;
 throws([&]{(void)generateTacticalCommands(s,invalid);},"rejects invalid tactical configuration");
 s.possession.playerId=999U;
 throws([&]{(void)generateTacticalCommands(s);},"rejects possession owner outside roster");
 if(failures){std::cerr<<failures<<" tactical AI assertion(s) failed\n";return 1;}
 std::cout<<"Tactical AI: all tests passed\n";return 0;
}
