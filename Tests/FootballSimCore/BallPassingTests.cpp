#include "FootballSimCore/BallPassing.h"
#include <cmath>
#include <exception>
#include <iostream>
using namespace footballsim;
int failures=0;
void expect(bool x,const char*m){if(!x){++failures;std::cerr<<"FAIL: "<<m<<"\n";}}
void near(double a,double b,const char*m){expect(std::abs(a-b)<1e-9,m);}
template<class F>void throws(F f,const char*m){try{f();expect(false,m);}catch(const std::exception&){}}
BallPassInput sample(){BallPassInput i{};i.passerId=1;i.receiverId=2;i.passerPosition={0,0,0};i.receiverPosition={10,0,0};i.ballPosition={0,0,0.11};i.ballVelocity={1,2,0};i.launchSpeed=10;return i;}
int main(){
 auto i=sample();auto r=applyBallPass(i);expect(r.event==PassEventType::GroundPass,"ground pass event");near(r.ball.velocity.x,10,"ground pass speed");near(r.ball.velocity.y,0,"ground pass direction");near(r.ball.velocity.z,0,"ground pass elevation");
 i.type=PassType::Lofted;i.loftAngleRadians=0.5;r=applyBallPass(i);expect(r.event==PassEventType::LoftedPass,"lofted pass event");near(r.ball.velocity.x,10*std::cos(0.5),"lofted horizontal");near(r.ball.velocity.z,10*std::sin(0.5),"lofted vertical");
 i=sample();i.receiverPosition={0,0,0};throws([&]{(void)applyBallPass(i);},"reject coincident players");
 i=sample();i.launchSpeed=-1;throws([&]{(void)applyBallPass(i);},"reject negative speed");
 if(failures){std::cerr<<failures<<" failures\n";return 1;}std::cout<<"Ball passing tests passed\n";return 0;
}
