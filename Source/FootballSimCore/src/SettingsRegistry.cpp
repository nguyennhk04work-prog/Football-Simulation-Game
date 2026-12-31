#include "FootballSimCore/SettingsRegistry.h"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace footballsim {

SettingsRegistry::SettingsRegistry(std::vector<SettingDefinition> definitions) {
    for (auto& definition : definitions) {
        if (definition.key.empty() || !validScope(definition.scope) ||
            !validValue(definition.defaultValue)) {
            throw std::invalid_argument("invalid settings definition");
        }
        Entry entry{definition.scope, definition.defaultValue, definition.defaultValue};
        const auto [iterator, inserted] = entries_.emplace(
            std::move(definition.key), std::move(entry));
        (void)iterator;
        if (!inserted) {
            throw std::invalid_argument("duplicate settings key");
        }
    }
}

SettingsStatus SettingsRegistry::stage(
    const SettingsScope scope, const std::string& key, SettingsValue value) {
    const auto entry = entries_.find(key);
    if (entry == entries_.end()) return SettingsStatus::UnknownKey;
    if (entry->second.scope != scope || !validScope(scope)) {
        return SettingsStatus::ScopeMismatch;
    }
    if (entry->second.defaultValue.index() != value.index()) {
        return SettingsStatus::TypeMismatch;
    }
    if (!validValue(value)) return SettingsStatus::InvalidValue;
    staged_.insert_or_assign(key, std::move(value));
    return SettingsStatus::Staged;
}

SettingsStatus SettingsRegistry::apply(const SettingsScope scope) {
    if (!validScope(scope)) return SettingsStatus::ScopeMismatch;
    bool applied = false;
    for (auto iterator = staged_.begin(); iterator != staged_.end();) {
        const auto entry = entries_.find(iterator->first);
        if (entry == entries_.end()) {
            iterator = staged_.erase(iterator);
            continue;
        }
        if (entry->second.scope != scope) {
            ++iterator;
            continue;
        }
        entry->second.currentValue = std::move(iterator->second);
        iterator = staged_.erase(iterator);
        applied = true;
    }
    return applied ? SettingsStatus::Applied : SettingsStatus::NoChanges;
}

SettingsStatus SettingsRegistry::cancel(const SettingsScope scope) {
    if (!validScope(scope)) return SettingsStatus::ScopeMismatch;
    bool cancelled = false;
    for (auto iterator = staged_.begin(); iterator != staged_.end();) {
        const auto entry = entries_.find(iterator->first);
        if (entry != entries_.end() && entry->second.scope == scope) {
            iterator = staged_.erase(iterator);
            cancelled = true;
        } else {
            ++iterator;
        }
    }
    return cancelled ? SettingsStatus::Cancelled : SettingsStatus::NoChanges;
}

std::optional<SettingsValue> SettingsRegistry::read(
    const SettingsScope scope, const std::string& key) const {
    if (!validScope(scope)) return std::nullopt;
    const auto entry = entries_.find(key);
    if (entry == entries_.end() || entry->second.scope != scope) {
        return std::nullopt;
    }
    return entry->second.currentValue;
}

bool SettingsRegistry::hasPendingChanges(const SettingsScope scope) const noexcept {
    if (!validScope(scope)) return false;
    for (const auto& [key, value] : staged_) {
        (void)value;
        const auto entry = entries_.find(key);
        if (entry != entries_.end() && entry->second.scope == scope) return true;
    }
    return false;
}

bool SettingsRegistry::validScope(const SettingsScope scope) noexcept {
    return scope == SettingsScope::Global || scope == SettingsScope::Profile ||
        scope == SettingsScope::Match;
}

bool SettingsRegistry::validValue(const SettingsValue& value) noexcept {
    if (const auto* real = std::get_if<double>(&value)) return std::isfinite(*real);
    return true;
}

}  // namespace footballsim
