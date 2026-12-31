#pragma once

#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <variant>
#include <vector>

namespace footballsim {

enum class SettingsScope : std::uint8_t {
    Global = 0U,
    Profile,
    Match
};

using SettingsValue = std::variant<bool, std::int64_t, double, std::string>;

struct SettingDefinition {
    std::string key;
    SettingsScope scope{SettingsScope::Global};
    SettingsValue defaultValue{false};
};

enum class SettingsStatus : std::uint8_t {
    Staged,
    Applied,
    Cancelled,
    NoChanges,
    UnknownKey,
    ScopeMismatch,
    TypeMismatch,
    InvalidValue,
    SnapshotVersionMismatch,
    SnapshotMalformed,
    SnapshotDuplicateKey,
    SnapshotPendingChanges
};

// A deterministic, in-memory settings transaction boundary. Definitions own
// scope and type; staged values remain invisible until apply() succeeds.
// Persistence and profile identity are intentionally handled by a later layer.
class SettingsRegistry final {
public:
    explicit SettingsRegistry(std::vector<SettingDefinition> definitions);

    [[nodiscard]] SettingsStatus stage(
        SettingsScope scope, const std::string& key, SettingsValue value);
    [[nodiscard]] SettingsStatus apply(SettingsScope scope);
    [[nodiscard]] SettingsStatus cancel(SettingsScope scope);

    [[nodiscard]] std::optional<SettingsValue> read(
        SettingsScope scope, const std::string& key) const;
    [[nodiscard]] bool hasPendingChanges(SettingsScope scope) const noexcept;

    // Stable, deterministic text snapshot. Import validates the entire payload
    // before changing any current values; unspecified keys retain their values.
    [[nodiscard]] std::string exportSnapshot(SettingsScope scope) const;
    [[nodiscard]] SettingsStatus importSnapshot(
        SettingsScope scope, const std::string& snapshot);

private:
    struct Entry {
        SettingsScope scope{SettingsScope::Global};
        SettingsValue defaultValue{false};
        SettingsValue currentValue{false};
    };

    [[nodiscard]] static bool validScope(SettingsScope scope) noexcept;
    [[nodiscard]] static bool validValue(const SettingsValue& value) noexcept;

    std::map<std::string, Entry> entries_;
    std::map<std::string, SettingsValue> staged_;
};

}  // namespace footballsim
