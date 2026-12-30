#include "FootballSimCore/DifficultyProfile.h"
#include <cmath>
#include <exception>
#include <iostream>
#include <type_traits>
using namespace footballsim;
namespace {
int failures=0;
void expect(bool ok,const char* msg){if(!ok){++failures;std::cerr<<"FAIL: "<<msg<<'\n';}}
template<class F> void throws(F&& f,const char* msg){try{f();expect(false,msg);}catch(const std::exception&){}}
DifficultyProfileDefinition valid(){DifficultyProfileDefinition d{};d.profileId="test.profile";d.schemaVersion=1;d.revision=3;d.level=DifficultyLevel::Level4;d.policy={.4,.45,.5,.55,.5,.3,.6,.5,.8,.6,4,3,5};return d;}
void snapshot(){static_assert(!std::is_default_constructible_v<DifficultyProfile>);static_assert(!std::is_copy_assignable_v<DifficultyProfile>);
 auto d=valid();const auto p=DifficultyProfile::create(d);d.profileId="changed";d.policy.decisionQuality=1;
 expect(p.profileId()=="test.profile","stable profile identity");expect(p.schemaVersion()==1,"schema version");
 expect(p.revision()==3,"revision");expect(p.level()==DifficultyLevel::Level4,"level");
 expect(std::abs(p.policy().decisionQuality-.5)<1e-12,"snapshot isolated from source mutation");}
void identity(){auto d=valid();d.profileId.clear();throws([&]{(void)DifficultyProfile::create(d);},"empty ID");
 d=valid();d.schemaVersion=2;throws([&]{(void)DifficultyProfile::create(d);},"unsupported schema");
 d=valid();d.revision=0;throws([&]{(void)DifficultyProfile::create(d);},"zero revision");
 d=valid();d.level=static_cast<DifficultyLevel>(9);throws([&]{(void)DifficultyProfile::create(d);},"invalid level");}
void scanScheduler(){
 auto d=valid();d.policy.scanIntervalSeconds=.25;const auto p=DifficultyProfile::create(d);
 PerceptionScanScheduler scheduler(p);
 expect(scheduler.shouldScan(1.0),"first perception scan is immediately available");
 expect(!scheduler.shouldScan(1.1),"scan is suppressed before profile cadence expires");
 expect(scheduler.shouldScan(1.25),"scan becomes available at configured cadence");
 expect(!scheduler.shouldScan(1.3),"scan cadence is restarted after a scan");
 throws([&]{(void)scheduler.shouldScan(1.2);},"non-monotonic scan time is rejected");
 throws([&]{(void)scheduler.shouldScan(NAN);},"non-finite scan time is rejected");
 d=valid();d.policy.scanIntervalSeconds=1.0e308;const auto overflowProfile=DifficultyProfile::create(d);
 PerceptionScanScheduler overflowScheduler(overflowProfile);
 throws([&]{(void)overflowScheduler.shouldScan(1.0e308);},"scan schedule overflow is rejected");
}
void policy(){auto d=valid();d.policy.perceptionQuality=-.01;throws([&]{(void)DifficultyProfile::create(d);},"negative quality");
 d=valid();d.policy.predictionQuality=1.01;throws([&]{(void)DifficultyProfile::create(d);},"quality above one");
 d=valid();d.policy.tacticalQuality=NAN;throws([&]{(void)DifficultyProfile::create(d);},"nonfinite quality");
 d=valid();d.policy.scanIntervalSeconds=0;throws([&]{(void)DifficultyProfile::create(d);},"zero scan interval");
 d=valid();d.policy.predictionHorizonSeconds=-.1;throws([&]{(void)DifficultyProfile::create(d);},"negative prediction horizon");
 d=valid();d.policy.maxDecisionCandidates=0;throws([&]{(void)DifficultyProfile::create(d);},"zero decision budget");
 d=valid();d.policy.coordinationSignalBudget=0;d.policy.adaptationEvidenceWindow=0;
 const auto p=DifficultyProfile::create(d);expect(p.policy().coordinationSignalBudget==0,"zero coordination budget allowed");
 expect(p.policy().adaptationEvidenceWindow==0,"zero adaptation window allowed");}
}
int main(){snapshot();identity();scanScheduler();policy();if(failures){std::cerr<<failures<<" failure(s)\n";return 1;}std::cout<<"Difficulty profile tests passed\n";return 0;}
