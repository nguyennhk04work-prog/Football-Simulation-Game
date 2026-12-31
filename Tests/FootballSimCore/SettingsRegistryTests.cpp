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


void snapshotsRoundTripDeterministicallyByScope() {
    auto source = makeRegistry();
    (void)source.stage(SettingsScope::Global, "audio.master_volume", 0.375);
    (void)source.stage(SettingsScope::Global, "display.fullscreen", false);
    (void)source.apply(SettingsScope::Global);
    (void)source.stage(SettingsScope::Profile, "control.layout", std::string("wide\tcustom\n"));
    (void)source.apply(SettingsScope::Profile);

    const auto globalSnapshot = source.exportSnapshot(SettingsScope::Global);
    expect(!globalSnapshot.empty(), "global snapshot is exported");
    expect(globalSnapshot == source.exportSnapshot(SettingsScope::Global),
           "snapshot serialization is deterministic");

    auto restored = makeRegistry();
    expect(restored.importSnapshot(SettingsScope::Global, globalSnapshot) ==
           SettingsStatus::Applied, "global snapshot imports");
    const auto volume = restored.read(SettingsScope::Global, "audio.master_volume");
    const auto fullscreen = restored.read(SettingsScope::Global, "display.fullscreen");
    expect(volume.has_value() && std::get<double>(*volume) == 0.375,
           "double value round-trips without precision loss");
    expect(fullscreen.has_value() && !std::get<bool>(*fullscreen),
           "boolean value round-trips");

    const auto profileSnapshot = source.exportSnapshot(SettingsScope::Profile);
    expect(restored.importSnapshot(SettingsScope::Profile, profileSnapshot) ==
           SettingsStatus::Applied, "profile snapshot imports independently");
    const auto layout = restored.read(SettingsScope::Profile, "control.layout");
    expect(layout.has_value() && std::get<std::string>(*layout) == "wide\tcustom\n",
           "string delimiters round-trip through hex encoding");
}

void snapshotImportIsAtomicAndRejectsMalformedRecords() {
    auto registry = makeRegistry();
    const std::string validHeader = "PLSETTINGS\t1\t0\n";
    const auto before = registry.read(SettingsScope::Global, "display.fullscreen");
    const std::string partialThenInvalid =
        validHeader + "b\t" + "646973706c61792e66756c6c73637265656e" + "\t0\n"
        + "d\t" + "617564696f2e6d61737465725f766f6c756d65" + "\tnot-a-number\n";
    expect(registry.importSnapshot(SettingsScope::Global, partialThenInvalid) ==
           SettingsStatus::SnapshotMalformed,
           "malformed snapshot value is rejected");
    const auto after = registry.read(SettingsScope::Global, "display.fullscreen");
    expect(before == after, "failed import leaves every setting unchanged");

    expect(registry.importSnapshot(SettingsScope::Global, "PLSETTINGS\t2\t0\n") ==
           SettingsStatus::SnapshotVersionMismatch,
           "unsupported snapshot version is rejected");
    expect(registry.importSnapshot(SettingsScope::Profile, validHeader) ==
           SettingsStatus::ScopeMismatch,
           "snapshot scope mismatch is rejected");
}

void snapshotImportRejectsWhenScopeHasPendingChanges() {
    auto registry = makeRegistry();
    const std::string snapshot =
        "PLSETTINGS\t1\t0\n"
        "b\t646973706c61792e66756c6c73637265656e\t0\n";

    (void)registry.stage(SettingsScope::Global, "display.fullscreen", true);
    expect(registry.importSnapshot(SettingsScope::Global, snapshot) ==
           SettingsStatus::SnapshotPendingChanges,
           "snapshot import is rejected while its scope has staged edits");
    const auto current = registry.read(SettingsScope::Global, "display.fullscreen");
    expect(current.has_value() && std::get<bool>(*current),
           "rejected import leaves the applied value unchanged");
    expect(registry.hasPendingChanges(SettingsScope::Global),
           "rejected import preserves staged edits");

    expect(registry.cancel(SettingsScope::Global) == SettingsStatus::Cancelled,
           "caller can explicitly cancel staged edits");
    expect(registry.importSnapshot(SettingsScope::Global, snapshot) ==
           SettingsStatus::Applied,
           "snapshot imports after pending edits are explicitly resolved");
    const auto restored = registry.read(SettingsScope::Global, "display.fullscreen");
    expect(restored.has_value() && !std::get<bool>(*restored),
           "resolved import publishes the snapshot value");
}

void snapshotImportRejectsDuplicateAndUnknownKeys() {
    auto registry = makeRegistry();
    const std::string key = "646973706c61792e66756c6c73637265656e";
    const std::string duplicate =
        "PLSETTINGS\t1\t0\nb\t" + key + "\t0\nb\t" + key + "\t1\n";
    expect(registry.importSnapshot(SettingsScope::Global, duplicate) ==
           SettingsStatus::SnapshotDuplicateKey,
           "duplicate snapshot keys are rejected");

    const std::string unknown =
        "PLSETTINGS\t1\t0\nb\t6d697373696e67\t1\n";
    expect(registry.importSnapshot(SettingsScope::Global, unknown) ==
           SettingsStatus::UnknownKey, "unknown snapshot key is rejected");
}


void snapshotImportChangesOnlyItsTargetScope() {
    auto registry = makeRegistry();
    (void)registry.stage(SettingsScope::Profile, "control.layout", std::string("wide"));
    (void)registry.stage(SettingsScope::Match, "match.camera_shake", true);
    expect(registry.apply(SettingsScope::Match) == SettingsStatus::Applied,
           "match scope can be committed independently before global import");

    const std::string globalSnapshot =
        "PLSETTINGS\t1\t0\n"
        "b\t646973706c61792e66756c6c73637265656e\t0\n";
    expect(registry.importSnapshot(SettingsScope::Global, globalSnapshot) ==
           SettingsStatus::Applied,
           "global snapshot imports while another scope has pending edits");

    const auto fullscreen = registry.read(SettingsScope::Global, "display.fullscreen");
    const auto match = registry.read(SettingsScope::Match, "match.camera_shake");
    const auto profile = registry.read(SettingsScope::Profile, "control.layout");
    expect(fullscreen.has_value() && !std::get<bool>(*fullscreen),
           "target global scope receives imported value");
    expect(match.has_value() && std::get<bool>(*match),
           "non-target match scope remains unchanged");
    expect(profile.has_value() && std::get<std::string>(*profile) == "classic",
           "pending profile edit is not published by global import");
    expect(registry.hasPendingChanges(SettingsScope::Profile),
           "pending profile edit remains staged after unrelated global import");
}

}  // namespace

int main() {
    stagedValuesAreNotVisibleUntilApply();
    cancelDiscardsOnlyTheRequestedScope();
    unknownKeysScopesAndTypesAreRejected();
    applyDoesNotCommitOtherScopes();
    invalidDefinitionsAreRejected();
    snapshotsRoundTripDeterministicallyByScope();
    snapshotImportIsAtomicAndRejectsMalformedRecords();
    snapshotImportRejectsWhenScopeHasPendingChanges();
    snapshotImportRejectsDuplicateAndUnknownKeys();
    snapshotImportChangesOnlyItsTargetScope();
    if (failures != 0) {
        std::cerr << failures << " settings registry assertion(s) failed\n";
        return 1;
    }
    std::cout << "Settings registry tests: all tests passed\n";
    return 0;
}
