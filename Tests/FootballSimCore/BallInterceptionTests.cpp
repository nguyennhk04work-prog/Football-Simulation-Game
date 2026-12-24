#include "FootballSimCore/BallInterception.h"
#include <exception>
#include <iostream>
using namespace footballsim;
int main(){
 auto r=classifyBallInterception({10,20,0,1,8.0,3.0});
 if(!r.intercepted||r.interceptorId!=20||r.interceptingTeamId!=1){std::cerr<<"FAIL: opponent fast-ball interception\n";return 1;}
 r=classifyBallInterception({10,20,0,0,8.0,3.0});
 if(r.intercepted){std::cerr<<"FAIL: same-team recovery is not interception\n";return 1;}
 r=classifyBallInterception({10,20,0,1,1.0,3.0});
 if(r.intercepted){std::cerr<<"FAIL: slow ball is not interception\n";return 1;}
 std::cout<<"Ball interception tests passed\n";return 0;
}
