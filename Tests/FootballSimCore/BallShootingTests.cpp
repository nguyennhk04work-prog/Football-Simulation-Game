#include "FootballSimCore/BallShooting.h"
#include <cmath>
#include <exception>
#include <iostream>\n#include <limits>
using namespace footballsim;
int failures=0;
void expect(bool v,const char*m){if(!v){++failures;std::cerr<<"FAIL: "<<m<<"\n";}}
void near(double a,double b,const char*m){expect(std::abs(a-b)<1e-8,m);}
template<class F>void throws(F f,const char*m){try{f();expect(false,m);}catch(const std::exception&){}}
BallShotInput sample(){BallShotInput i{};i.shooterId=7;i.aimPoint={20,0,0};i.ballPosition={0,0,0.11};i.launchSpeed=25;return i;}
int main(){
 auto i=sample();auto r=applyBallShot(i);expect(r.event==ShotEventType::GroundShot,"ground shot event");near(r.ball.velocity.x,25,"ground shot power");near(r.ball.velocity.z,0,"ground shot elevation");
 i.type=ShotType::Lofted;i.loftAngleRadians=0.4;r=applyBallShot(i);expect(r.event==ShotEventType::LoftedShot,"lofted shot event");near(r.ball.velocity.x,25*std::cos(0.4),"lofted horizontal");near(r.ball.velocity.z,25*std::sin(0.4),"lofted vertical");
 i=sample();i.yawErrorRadians=0.2;r=applyBallShot(i);near(r.ball.velocity.y,25*std::sin(0.2),"shot yaw error changes direction");
 i=sample();i.aimPoint=i.ballPosition;throws([&]{(void)applyBallShot(i);},"reject zero aim vector");
 i=sample();i.launchSpeed=0;throws([&]{(void)applyBallShot(i);},"reject zero shot power");\n i=sample();i.yawErrorRadians=std::numeric_limits<double>::quiet_NaN();throws([&]{(void)applyBallShot(i);},"reject non-finite yaw error");
 if(failures){std::cerr<<failures<<" failures\n";return 1;}std::cout<<"Ball shooting tests passed\n";return 0;
}
