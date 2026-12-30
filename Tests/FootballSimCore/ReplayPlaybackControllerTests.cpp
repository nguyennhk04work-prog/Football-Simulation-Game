#include "FootballSimCore/ReplayPlaybackController.h"

#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>

using namespace footballsim;

namespace {
int failures = 0;
void expect(bool condition, const char* message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}
void near(double actual, double expected, const char* message) {
    expect(std::abs(actual - expected) <= 1e-12, message);
}
void rejects(void (*operation)(), const char* message) {
    bool threw = false;
    try { operation(); } catch (const std::invalid_argument&) { threw = true; }
    expect(threw, message);
}

void replayTransportIsIndependentAndStartsPaused() {
    ReplayPlaybackController replay(120.0);
    expect(!replay.snapshot().playing, "replay starts paused");
    near(replay.snapshot().positionSeconds, 0.0, "replay starts at timeline origin");
    replay.advance(10.0);
    near(replay.snapshot().positionSeconds, 0.0,
         "advancing a paused replay does not move its playhead");
    replay.play();
    replay.advance(2.5);
    near(replay.snapshot().positionSeconds, 2.5, "normal-speed playback advances replay time");
    replay.pause();
    replay.advance(3.0);
    near(replay.snapshot().positionSeconds, 2.5, "replay pause freezes only replay transport");
}

void seekAndSpeedAreDeterministic() {
    ReplayPlaybackController replay(90.0);
    replay.seek(12.0);
    replay.setPlaybackSpeed(2.0);
    replay.play();
    replay.advance(3.0);
    near(replay.snapshot().positionSeconds, 18.0,
         "playback speed scales elapsed real time");
    replay.seek(40.0);
    near(replay.snapshot().positionSeconds, 40.0, "seek sets an exact timeline position");
    expect(replay.snapshot().playing, "seek within timeline preserves playing state");
}

void endOfTimelineStopsAndCannotPlayPastEnd() {
    ReplayPlaybackController replay(5.0);
    replay.setPlaybackSpeed(4.0);
    replay.play();
    replay.advance(2.0);
    near(replay.snapshot().positionSeconds, 5.0, "playback clamps at replay duration");
    expect(!replay.snapshot().playing, "replay automatically stops at timeline end");
    replay.play();
    expect(!replay.snapshot().playing, "play at timeline end does not run past the end");
    replay.seek(1.0);
    expect(!replay.snapshot().playing, "seeking back from end does not implicitly resume");
    replay.play();
    expect(replay.snapshot().playing, "explicit play resumes after seeking back");
}

void invalidInputsAreRejected() {
    bool badDuration = false;
    try { ReplayPlaybackController replay(0.0); (void)replay; }
    catch (const std::invalid_argument&) { badDuration = true; }
    expect(badDuration, "non-positive replay duration is rejected");

    ReplayPlaybackController replay(10.0);
    bool badSeek = false;
    try { replay.seek(11.0); } catch (const std::invalid_argument&) { badSeek = true; }
    expect(badSeek, "out-of-range seek is rejected");
    bool badSpeed = false;
    try { replay.setPlaybackSpeed(std::numeric_limits<double>::infinity()); }
    catch (const std::invalid_argument&) { badSpeed = true; }
    expect(badSpeed, "non-finite playback speed is rejected");
    bool badDelta = false;
    try { replay.advance(-1.0); } catch (const std::invalid_argument&) { badDelta = true; }
    expect(badDelta, "negative elapsed time is rejected");
}

}  // namespace

int main() {
    replayTransportIsIndependentAndStartsPaused();
    seekAndSpeedAreDeterministic();
    endOfTimelineStopsAndCannotPlayPastEnd();
    invalidInputsAreRejected();
    if (failures != 0) {
        std::cerr << failures << " replay playback assertion(s) failed\n";
        return 1;
    }
    std::cout << "Replay playback transport tests: all tests passed\n";
}
