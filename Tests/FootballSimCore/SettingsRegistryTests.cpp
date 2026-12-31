#include "FootballSimCore/SettingsRegistry.h"

#include <cmath>
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
using namespace footballsim;
int failures = 0;

void expect(bool condition, const char* message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

SettingsRegistry makeRegistry() {
    return SettingsRegistry({
        {"audio.master_volume", SettingsScope::Global, 0.8},
        {"display.fullscreen", SettingsScope::Global, true},
        {"control.layout", SettingsScope::Profile, std::string("classic")},
        {"match.camera_shake", SettingsScope::Match, false}
    });
}

void stagedValuesAreNotVisibleUntilApply() {
    auto registry = makeRegistry();
    expect(registry.stage(SettingsScope::Global, "audio.master_volume", 0.35) ==
           SettingsStatus::Staged, "global setting can be staged");
    const auto before = registry.read(SettingsScope::Global, "audio.master_volume");
    expect(before.has_value() && std::get<double>(*before) == 0.8,
           "staged value is not visible before apply");
    expect(registry.apply(SettingsScope::Global) == SettingsStatus::Applied,
           "global apply commits staged values");
    const auto after = registry.read(SettingsScope::Global, "audio.master_volume");
    expect(after.has_value() && std::get<double>(*after) == 0.35,
           "apply publishes the new value");
}

void cancelDiscardsOnlyTheRequestedScope() {
    auto registry = makeRegistry();
    expect(registry.stage(SettingsScope::Global, "display.fullscreen", false) ==
           SettingsStatus::Staged, "global value stages");
    expect(registry.stage(SettingsScope::Profile, "control.layout", std::string("modern")) ==
           SettingsStatus::Staged, "profile value stages");
    expect(registry.cancel(SettingsScope::Global) == SettingsStatus::Cancelled,
           "global cancel discards global pending changes");
    expect(!registry.hasPendingChanges(SettingsScope::Global),
           "global pending changes are cleared");
    expect(registry.hasPendingChanges(SettingsScope::Profile),
           "profile pending changes remain isolated");
    expect(registry.apply(SettingsScope::Profile) == SettingsStatus::Applied,
           "profile can be applied independently");
    const auto layout = registry.read(SettingsScope::Profile, "control.layout");
    expect(layout.has_value() && std::get<std::string>(*layout) == "modern",
           "profile apply persists in memory");
}

void unknownKeysScopesAndTypesAreRejected() {
    auto registry = makeRegistry();
    expect(registry.stage(SettingsScope::Global, "missing", true) ==
           SettingsStatus::UnknownKey, "unknown key is rejected");
    expect(registry.stage(SettingsScope::Match, "display.fullscreen", false) ==
           SettingsStatus::ScopeMismatch, "scope mismatch is rejected");
    expect(registry.stage(SettingsScope::Global, "display.fullscreen", std::int64_t{1}) ==
           SettingsStatus::TypeMismatch, "type mismatch is rejected");
    expect(registry.stage(SettingsScope::Global, "audio.master_volume",
                          std::numeric_limits<double>::infinity()) ==
           SettingsStatus::InvalidValue, "non-finite numeric value is rejected");
}

void applyDoesNotCommitOtherScopes() {
    auto registry = makeRegistry();
    (void)registry.stage(SettingsScope::Global, "display.fullscreen", false);
    (void)registry.stage(SettingsScope::Match, "match.camera_shake", true);
    expect(registry.apply(SettingsScope::Global) == SettingsStatus::Applied,
           "global scope commits");
    expect(!registry.hasPendingChanges(SettingsScope::Global),
           "global pending state clears");
    expect(registry.hasPendingChanges(SettingsScope::Match),
           "match setting remains pending");
    const auto matchValue = registry.read(SettingsScope::Match, "match.camera_shake");
    expect(matchValue.has_value() && !std::get<bool>(*matchValue),
           "match value remains unchanged until its own apply");
}

void invalidDefinitionsAreRejected() {
    bool duplicateRejected = false;
    try {
        SettingsRegistry duplicate({
            {"same", SettingsScope::Global, true},
            {"same", SettingsScope::Profile, false}
        });
        (void)duplicate;
    } catch (const std::invalid_argument&) {
        duplicateRejected = true;
    }
    expect(duplicateRejected, "duplicate keys are rejected");

    bool invalidScopeRejected = false;
    try {
        SettingsRegistry invalid({
            {"bad.scope", static_cast<SettingsScope>(255U), true}
        });
        (void)invalid;
    } catch (const std::invalid_argument&) {
        invalidScopeRejected = true;
    }
    expect(invalidScopeRejected, "unknown scope enum is rejected");
}

}  // namespace

int main() {
    stagedValuesAreNotVisibleUntilApply();
    cancelDiscardsOnlyTheRequestedScope();
    unknownKeysScopesAndTypesAreRejected();
    applyDoesNotCommitOtherScopes();
    invalidDefinitionsAreRejected();
    if (failures != 0) {
        std::cerr << failures << " settings registry assertion(s) failed\n";
        return 1;
    }
    std::cout << "Settings registry tests: all tests passed\n";
    return 0;
}
