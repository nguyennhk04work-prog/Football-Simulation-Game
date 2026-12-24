#include "FootballSimCore/BallTackle.h"
#include <cmath>
#include <exception>
#include <iostream>
using namespace footballsim;
int failures=0;
void expect(bool v,const char*m){if(!v){++failures;std::cerr<<"FAIL: "<<m<<"\n";}}
template<class F>void throws(F f,const char*m){try{f();expect(false,m);}catch(const std::exception&){}}
BallTackleInput sample(){BallTackleInput i{};i.tacklerId=2;i.targetPlayerId=1;i.tacklerTeamId=1;i.targetTeamId=0;i.tacklerPosition={0,-0.6,0};i.targetPosition={0,0,0};i.ballPosition={0,0,0.2};i.tacklerHeadingRadians=1.5707963267948966;i.tacklerSkill=0.95;i.targetControl=0.2;return i;}
int main(){
 auto i=sample();auto r=attemptBallTackle(i);expect(r.successful,"standing tackle wins when in reach and facing");expect(r.event==TackleEventType::Won,"successful tackle event");expect(r.ball.velocity.y>0,"successful tackle redirects ball away from tackler");
 i=sample();i.type=TackleType::Sliding;i.tacklerPosition={0,-1.2,0};r=attemptBallTackle(i);expect(r.successful,"sliding tackle uses extended reach");
 i=sample();i.tacklerHeadingRadians=0;r=attemptBallTackle(i);expect(r.event==TackleEventType::Missed,"tackle misses outside facing cone");
 i=sample();i.type=TackleType::Sliding;i.tacklerVelocity={0,9,0};r=attemptBallTackle(i);expect(r.foul&&r.event==TackleEventType::Foul,"high-speed sliding contact is foul");
 i=sample();i.tacklerTeamId=i.targetTeamId;throws([&]{(void)attemptBallTackle(i);},"reject same-team tackle");
 i=sample();i.tacklerSkill=2;throws([&]{(void)attemptBallTackle(i);},"reject invalid tackle skill");
 if(failures){std::cerr<<failures<<" failures\n";return 1;}std::cout<<"Ball tackle tests passed\n";return 0;
}
