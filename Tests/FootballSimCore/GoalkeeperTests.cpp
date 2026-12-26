#include "FootballSimCore/Goalkeeper.h"
#include <iostream>
using namespace footballsim;
int main() {
 const auto caught=resolveGoalkeeperSave({1U,1U,{0,0,1},{0,0.2,1.1},{8,0,0},0.43,1,{1.2,2.0,0.8,12.0,0.1,9.0}});
 if(caught.action!=GoalkeeperAction::Caught||caught.ballVelocity.length()!=0.0)return 1;
 const auto parried=resolveGoalkeeperSave({1U,1U,{0,0,1},{0,0.5,1.2},{24,0,1},0.43,1,{1.2,2.0,0.8,8.0,0.1,10.0}});
 if(parried.action!=GoalkeeperAction::Parried||parried.ballVelocity.x>=0.0)return 1;
 std::cout<<"Goalkeeper: all tests passed\n";
 return 0;
}
