#include "FootballSimCore/PlayerInput.h"

#include <cmath>
#include <exception>
#include <iostream>

using namespace footballsim;

namespace {
int failures = 0;
void expect(bool condition, const char* message) {
    if (!condition) { ++failures; std::cerr << "FAIL: " << message << '\n'; }
}
template<class F> void throws(F&& f, const char* message) {
    try { f(); expect(false, message); } catch (const std::exception&) {}
}
MatchState makeState() {
    MatchState state{};
    state.ball = {99U, {{0.0, 0.0, 0.5}, 0.11}, {}, 1.0};
    for (std::uint64_t i=0; i<22U; ++i) {
        MatchPlayerState p{};
        p.id=i+1U; p.teamId=static_cast<std::uint8_t>(i/11U);
        p.motion.position={static_cast<double>(i%11U),static_cast<double>(i/11U)*20.0};
        p.movement={10.0,8.0,8.0,12.0};
        state.players.push_back(p);
    }
    return state;
}
}
int main() {
    const auto state=makeState();
    PlayerInputSnapshot input{};
    input.moveX=1.0; input.moveY=1.0; input.braking=0.25;
    input.dribble=true;
    input.pass=true; input.throughPass=true; input.passReceiverId=2U;
    input.shoot=true; input.shotAimPoint={52.5,0.0,1.0};
    input.tackle=true; input.tackleTargetPlayerId=12U; input.slidingTackle=true;
    const auto command=mapPlayerInput(state.players.front(),input);
    expect(command.playerId==1U,"maps the controlled player identity");
    expect(std::abs(command.movement.requestedAcceleration.length()-10.0)<1e-9,
           "normalizes diagonal analog movement to the acceleration limit");
    expect(command.movement.brakingIntensity==0.25,"maps braking intensity");
    expect(command.dribbleRequested,"maps dribble action");
    expect(command.passRequested && command.passType==PassType::Lofted,
           "maps through-pass action to a lofted pass");
    expect(command.shotRequested,"maps shooting action and aim point");
    expect(command.tackleRequested && command.tackleType==TackleType::Sliding,
           "maps sliding tackle action");
    expect(validateControlledPlayer(state,1U,0U)==1U,"accepts explicit active teammate");
    expect(selectNearestActivePlayer(state,0U)==1U,"assisted switch selects nearest teammate");
    auto dismissed=state; dismissed.players.front().sentOff=true;
    expect(selectNearestActivePlayer(dismissed,0U)!=1U,
           "assisted switch excludes sent-off players");
    throws([&]{(void)validateControlledPlayer(state,12U,0U);},
           "rejects explicit selection from the opposing team");
    throws([&]{auto bad=input; bad.moveX=2.0; (void)mapPlayerInput(state.players.front(),bad);},
           "rejects out-of-range analog input");
    throws([&]{auto bad=input; bad.passReceiverId=1U; (void)mapPlayerInput(state.players.front(),bad);},
           "rejects self-pass input");
    if(failures){std::cerr<<failures<<" assertion(s) failed\n";return 1;}
    std::cout<<"Player input: all tests passed\n";
    return 0;
}
