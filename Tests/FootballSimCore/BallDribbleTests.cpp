#include "FootballSimCore/BallDribble.h"
#include <cmath>
#include <exception>
#include <iostream>
using namespace footballsim;
int failures=0;
void expect(bool v,const char* m){if(!v){++failures;std::cerr<<"FAIL: "<<m<<"\n";}}
void near(double a,double b,const char*m){expect(std::abs(a-b)<1e-9,m);}
template<class F> void throws(F f,const char*m){try{f();expect(false,m);}catch(const std::exception&){}}
BallDribbleInput sample(){BallDribbleInput i{};i.requested=true;i.ownerId=7;i.playerVelocity={2,0};i.ballPosition={0.72,0,0.11};return i;}
int main(){
 auto i=sample();auto r=updateBallDribbling(i);
 expect(r.event==BallDribbleEventType::Started,"start event");expect(r.state.playerId==7,"owner set");
 near(r.ballPosition.x,0.72,"forward anchor");near(r.ballPosition.z,0.11,"ball height");near(r.ballVelocity.x,2,"carrier velocity");
 i=sample();i.state.playerId=7;i.state.secondsSinceLastTouch=0.10;i.playerPosition={0.2,0};i.elapsedSeconds=0.10;
 r=updateBallDribbling(i);expect(r.event==BallDribbleEventType::Touch,"timed touch");near(r.ballPosition.x,0.92,"anchor advances");near(r.state.secondsSinceLastTouch,0.02,"timer remainder");
 i=sample();i.playerHeadingRadians=1.5707963267948966;i.config.lateralOffset=0.2;
 r=updateBallDribbling(i);near(r.ballPosition.x,-0.2,"rotated lateral");near(r.ballPosition.y,0.72,"rotated forward");
 i=sample();i.state.playerId=7;i.requested=false;r=updateBallDribbling(i);expect(r.event==BallDribbleEventType::Released,"release event");expect(!r.state.playerId,"owner cleared");
 i=sample();i.state.playerId=7;i.ballPosition={3,0,0.11};r=updateBallDribbling(i);expect(r.event==BallDribbleEventType::LostControl,"distance loss");
 i=sample();i.config.touchIntervalSeconds=0;throws([&]{(void)updateBallDribbling(i);},"invalid config");
 if(failures){std::cerr<<failures<<" failures\n";return 1;}std::cout<<"Ball dribbling tests passed\n";return 0;
}
