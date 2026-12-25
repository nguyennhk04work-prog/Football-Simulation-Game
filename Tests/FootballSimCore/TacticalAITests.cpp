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
 TacticalAIConfig invalid{};invalid.pitchHalfWidth=0;
 throws([&]{(void)generateTacticalCommands(s,invalid);},"rejects invalid tactical configuration");
 s.possession.playerId=999U;
 throws([&]{(void)generateTacticalCommands(s);},"rejects possession owner outside roster");
 if(failures){std::cerr<<failures<<" tactical AI assertion(s) failed\n";return 1;}
 std::cout<<"Tactical AI: all tests passed\n";return 0;
}
