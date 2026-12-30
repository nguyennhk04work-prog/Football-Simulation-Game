#include "FootballSimCore/DifficultyProfile.h"
#include <cmath>
#include <stdexcept>
#include <utility>
namespace footballsim {
namespace {
bool validLevel(DifficultyLevel level) noexcept {
 const auto v=static_cast<std::uint8_t>(level);
 return v>=1U && v<=8U;
}
void unit(double v,const char* name) {
 if(!std::isfinite(v)||v<0.0||v>1.0) throw std::invalid_argument(name);
}
void validate(const DifficultyPolicyParameters& p) {
 unit(p.perceptionQuality,"perceptionQuality must be in [0,1]");
 unit(p.predictionQuality,"predictionQuality must be in [0,1]");
 unit(p.decisionQuality,"decisionQuality must be in [0,1]");
 unit(p.tacticalQuality,"tacticalQuality must be in [0,1]");
 unit(p.coordinationQuality,"coordinationQuality must be in [0,1]");
 unit(p.adaptationQuality,"adaptationQuality must be in [0,1]");
 unit(p.executionConsistency,"executionConsistency must be in [0,1]");
 unit(p.riskManagementQuality,"riskManagementQuality must be in [0,1]");
 if(!std::isfinite(p.scanIntervalSeconds)||p.scanIntervalSeconds<=0.0)
  throw std::invalid_argument("scanIntervalSeconds must be finite and positive");
 if(!std::isfinite(p.predictionHorizonSeconds)||p.predictionHorizonSeconds<0.0)
  throw std::invalid_argument("predictionHorizonSeconds must be finite and non-negative");
 if(p.maxDecisionCandidates==0U)
  throw std::invalid_argument("maxDecisionCandidates must be positive");
}
}
DifficultyProfile DifficultyProfile::create(DifficultyProfileDefinition d) {
 if(d.profileId.empty()) throw std::invalid_argument("difficulty profile ID must not be empty");
 if(d.schemaVersion!=1U) throw std::invalid_argument("unsupported difficulty profile schema version");
 if(d.revision==0U) throw std::invalid_argument("difficulty profile revision must be positive");
 if(!validLevel(d.level)) throw std::invalid_argument("difficulty level must be in [1,8]");
 validate(d.policy);
 return DifficultyProfile(std::move(d));
}
DifficultyProfile::DifficultyProfile(DifficultyProfileDefinition d)
 :profileId_(std::move(d.profileId)),schemaVersion_(d.schemaVersion),revision_(d.revision),
  level_(d.level),policy_(d.policy) {}
const std::string& DifficultyProfile::profileId() const noexcept{return profileId_;}
std::uint32_t DifficultyProfile::schemaVersion() const noexcept{return schemaVersion_;}
std::uint32_t DifficultyProfile::revision() const noexcept{return revision_;}
DifficultyLevel DifficultyProfile::level() const noexcept{return level_;}
const DifficultyPolicyParameters& DifficultyProfile::policy() const noexcept{return policy_;}
PerceptionScanScheduler::PerceptionScanScheduler(const DifficultyProfile& profile) noexcept
 : intervalSeconds_(profile.policy().scanIntervalSeconds) {}

bool PerceptionScanScheduler::shouldScan(const double nowSeconds) {
 if (!std::isfinite(nowSeconds) || nowSeconds < 0.0 ||
     (initialized_ && nowSeconds < lastCallSeconds_)) {
  throw std::invalid_argument("perception scan time must be finite, non-negative and monotonic");
 }
 if (!initialized_) {
  initialized_ = true;
  lastCallSeconds_ = nowSeconds;
  nextScanAtSeconds_ = nowSeconds + intervalSeconds_;
  return true;
 }
 lastCallSeconds_ = nowSeconds;
 if (nowSeconds < nextScanAtSeconds_) return false;
 nextScanAtSeconds_ = nowSeconds + intervalSeconds_;
 return true;
}

} // namespace footballsim
