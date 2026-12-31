#include "FootballSimCore/SettingsRegistry.h"

#include <charconv>
#include <cmath>
#include <limits>
#include <set>
#include <string_view>
#include <stdexcept>
#include <utility>

namespace footballsim {
namespace {

constexpr char hexDigits[] = "0123456789abcdef";

std::string encodeHex(const std::string& input) {
    std::string output;
    output.reserve(input.size() * 2U);
    for (const unsigned char value : input) {
        output.push_back(hexDigits[value >> 4U]);
        output.push_back(hexDigits[value & 0x0FU]);
    }
    return output;
}

int hexValue(const char value) noexcept {
    if (value >= '0' && value <= '9') return value - '0';
    if (value >= 'a' && value <= 'f') return value - 'a' + 10;
    if (value >= 'A' && value <= 'F') return value - 'A' + 10;
    return -1;
}

bool decodeHex(const std::string_view input, std::string& output) {
    if (input.size() % 2U != 0U) return false;
    output.clear();
    output.reserve(input.size() / 2U);
    for (std::size_t index = 0U; index < input.size(); index += 2U) {
        const int high = hexValue(input[index]);
        const int low = hexValue(input[index + 1U]);
        if (high < 0 || low < 0) return false;
        output.push_back(static_cast<char>((high << 4) | low));
    }
    return true;
}

char typeTag(const SettingsValue& value) noexcept {
    switch (value.index()) {
    case 0U: return 'b';
    case 1U: return 'i';
    case 2U: return 'd';
    case 3U: return 's';
    default: return '?';
    }
}

std::string encodeValue(const SettingsValue& value) {
    if (const auto* boolean = std::get_if<bool>(&value)) {
        return *boolean ? "1" : "0";
    }
    if (const auto* integer = std::get_if<std::int64_t>(&value)) {
        char buffer[32]{};
        const auto result = std::to_chars(buffer, buffer + sizeof(buffer), *integer);
        return result.ec == std::errc{} ? std::string(buffer, result.ptr) : std::string{};
    }
    if (const auto* real = std::get_if<double>(&value)) {
        char buffer[64]{};
        const auto result = std::to_chars(
            buffer, buffer + sizeof(buffer), *real, std::chars_format::general,
            std::numeric_limits<double>::max_digits10);
        return result.ec == std::errc{} ? std::string(buffer, result.ptr) : std::string{};
    }
    return encodeHex(std::get<std::string>(value));
}

bool decodeValue(const char tag, const std::string_view encoded, SettingsValue& value) {
    if (tag == 'b') {
        if (encoded == "0") { value = false; return true; }
        if (encoded == "1") { value = true; return true; }
        return false;
    }
    if (tag == 'i') {
        std::int64_t parsed{};
        const auto result = std::from_chars(
            encoded.data(), encoded.data() + encoded.size(), parsed);
        if (result.ec != std::errc{} || result.ptr != encoded.data() + encoded.size()) {
            return false;
        }
        value = parsed;
        return true;
    }
    if (tag == 'd') {
        double parsed{};
        const auto result = std::from_chars(
            encoded.data(), encoded.data() + encoded.size(), parsed,
            std::chars_format::general);
        if (result.ec != std::errc{} || result.ptr != encoded.data() + encoded.size() ||
            !std::isfinite(parsed)) {
            return false;
        }
        value = parsed;
        return true;
    }
    if (tag == 's') {
        std::string parsed;
        if (!decodeHex(encoded, parsed)) return false;
        value = std::move(parsed);
        return true;
    }
    return false;
}

bool parseUnsigned(const std::string_view input, unsigned int& value) {
    const auto result = std::from_chars(
        input.data(), input.data() + input.size(), value);
    return result.ec == std::errc{} && result.ptr == input.data() + input.size();
}

}  // namespace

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


std::string SettingsRegistry::exportSnapshot(const SettingsScope scope) const {
    if (!validScope(scope)) return {};
    const auto scopeValue = static_cast<unsigned int>(scope);
    std::string output = "PLSETTINGS\t1\t" + std::to_string(scopeValue) + "\n";
    for (const auto& [key, entry] : entries_) {
        if (entry.scope != scope) continue;
        const char tag = typeTag(entry.currentValue);
        const std::string value = encodeValue(entry.currentValue);
        if (tag == '?' || (tag != 's' && value.empty())) return {};
        output.push_back(tag);
        output.push_back('\t');
        output += encodeHex(key);
        output.push_back('\t');
        output += value;
        output.push_back('\n');
    }
    return output;
}

SettingsStatus SettingsRegistry::importSnapshot(
    const SettingsScope scope, const std::string& snapshot) {
    if (!validScope(scope)) return SettingsStatus::ScopeMismatch;
    const auto firstNewline = snapshot.find('\n');
    if (firstNewline == std::string::npos) return SettingsStatus::SnapshotMalformed;
    const std::string_view header(snapshot.data(), firstNewline);
    const auto firstTab = header.find('\t');
    const auto secondTab = firstTab == std::string_view::npos
        ? std::string_view::npos : header.find('\t', firstTab + 1U);
    if (firstTab == std::string_view::npos || secondTab == std::string_view::npos ||
        header.substr(0U, firstTab) != "PLSETTINGS" ||
        header.substr(firstTab + 1U, secondTab - firstTab - 1U) != "1") {
        return SettingsStatus::SnapshotVersionMismatch;
    }
    unsigned int encodedScope{};
    if (!parseUnsigned(header.substr(secondTab + 1U), encodedScope) ||
        encodedScope != static_cast<unsigned int>(scope)) {
        return SettingsStatus::ScopeMismatch;
    }

    std::map<std::string, SettingsValue> parsedValues;
    std::size_t lineStart = firstNewline + 1U;
    while (lineStart < snapshot.size()) {
        const auto lineEnd = snapshot.find('\n', lineStart);
        const auto end = lineEnd == std::string::npos ? snapshot.size() : lineEnd;
        const std::string_view line(snapshot.data() + lineStart, end - lineStart);
        lineStart = lineEnd == std::string::npos ? snapshot.size() : lineEnd + 1U;
        if (line.empty()) {
            if (lineStart == snapshot.size()) break;
            return SettingsStatus::SnapshotMalformed;
        }
        const auto tabOne = line.find('\t');
        const auto tabTwo = tabOne == std::string_view::npos
            ? std::string_view::npos : line.find('\t', tabOne + 1U);
        if (tabOne != 1U || tabTwo == std::string_view::npos ||
            line.find('\t', tabTwo + 1U) != std::string_view::npos) {
            return SettingsStatus::SnapshotMalformed;
        }
        std::string key;
        if (!decodeHex(line.substr(tabOne + 1U, tabTwo - tabOne - 1U), key) ||
            key.empty()) {
            return SettingsStatus::SnapshotMalformed;
        }
        if (parsedValues.find(key) != parsedValues.end()) {
            return SettingsStatus::SnapshotDuplicateKey;
        }
        const auto entry = entries_.find(key);
        if (entry == entries_.end()) return SettingsStatus::UnknownKey;
        if (entry->second.scope != scope) return SettingsStatus::ScopeMismatch;

        SettingsValue value;
        if (!decodeValue(line[0], line.substr(tabTwo + 1U), value)) {
            return SettingsStatus::SnapshotMalformed;
        }
        if (value.index() != entry->second.defaultValue.index()) {
            return SettingsStatus::TypeMismatch;
        }
        if (!validValue(value)) return SettingsStatus::InvalidValue;
        parsedValues.emplace(std::move(key), std::move(value));
    }

    // Do not mix a snapshot restore with staged edits in the same scope.
    // The caller must explicitly apply or cancel those edits before importing,
    // otherwise a later apply could silently overwrite the restored values.
    if (hasPendingChanges(scope)) return SettingsStatus::SnapshotPendingChanges;

    // All records have passed validation and the scope has no staged edits.
    // Commit only after complete parsing.
    for (auto& [key, value] : parsedValues) {
        entries_.find(key)->second.currentValue = std::move(value);
    }
    return parsedValues.empty() ? SettingsStatus::NoChanges : SettingsStatus::Applied;
}

}  // namespace footballsim
