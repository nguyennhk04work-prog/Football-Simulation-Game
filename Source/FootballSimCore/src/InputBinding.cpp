#include "FootballSimCore/InputBinding.h"

#include <cstddef>

namespace footballsim {
namespace {

constexpr std::uint16_t validContextMask =
    static_cast<std::uint16_t>(InputContext::OpenPlayAttack) |
    static_cast<std::uint16_t>(InputContext::OpenPlayDefence) |
    static_cast<std::uint16_t>(InputContext::SetPiece) |
    static_cast<std::uint16_t>(InputContext::Penalty) |
    static_cast<std::uint16_t>(InputContext::Goalkeeper) |
    static_cast<std::uint16_t>(InputContext::Menu) |
    static_cast<std::uint16_t>(InputContext::Replay);

bool validDevice(const InputDeviceClass value) noexcept {
    return value == InputDeviceClass::Keyboard ||
        value == InputDeviceClass::Controller;
}

bool validAction(const InputAction value) noexcept {
    return static_cast<std::uint16_t>(value) <=
        static_cast<std::uint16_t>(InputAction::Back);
}

bool validGesture(const InputGesture value) noexcept {
    return value == InputGesture::Press || value == InputGesture::Hold ||
        value == InputGesture::DoubleTap || value == InputGesture::Chord ||
        value == InputGesture::DirectionSequence;
}

bool contextsOverlap(const std::uint16_t left, const std::uint16_t right) noexcept {
    return (left & right) != 0U;
}

bool samePhysicalGesture(const InputBinding& left, const InputBinding& right) noexcept {
    return left.device == right.device &&
        left.primaryControl == right.primaryControl &&
        left.modifierControl == right.modifierControl &&
        left.gesture == right.gesture;
}

bool validBinding(const InputBinding& binding) noexcept {
    if (!validDevice(binding.device) || !validAction(binding.action) ||
        !validGesture(binding.gesture) ||
        binding.gesture == InputGesture::DirectionSequence ||
        binding.primaryControl == 0U ||
        binding.contextMask == 0U ||
        (binding.contextMask & static_cast<std::uint16_t>(~validContextMask)) != 0U) {
        return false;
    }
    if (binding.gesture == InputGesture::Chord) {
        return binding.modifierControl != 0U &&
            binding.modifierControl != binding.primaryControl;
    }
    return binding.modifierControl == 0U;
}

}  // namespace

std::vector<InputBindingValidation> validateInputBindings(
    const std::vector<InputBinding>& bindings) {
    std::vector<InputBindingValidation> result;
    result.reserve(bindings.size());

    for (std::size_t index = 0U; index < bindings.size(); ++index) {
        const auto& binding = bindings[index];
        InputBindingStatus status = InputBindingStatus::Valid;

        if (!validDevice(binding.device)) {
            status = InputBindingStatus::InvalidDevice;
        } else if (!validAction(binding.action)) {
            status = InputBindingStatus::InvalidAction;
        } else if (!validGesture(binding.gesture)) {
            status = InputBindingStatus::InvalidGesture;
        } else if (binding.gesture == InputGesture::DirectionSequence) {
            status = InputBindingStatus::UnsupportedGesture;
        } else if (binding.primaryControl == 0U) {
            status = InputBindingStatus::InvalidControl;
        } else if (binding.contextMask == 0U ||
            (binding.contextMask & static_cast<std::uint16_t>(~validContextMask)) != 0U) {
            status = InputBindingStatus::InvalidContext;
        } else if ((binding.gesture == InputGesture::Chord &&
                    (binding.modifierControl == 0U ||
                     binding.modifierControl == binding.primaryControl)) ||
                   (binding.gesture != InputGesture::Chord &&
                    binding.modifierControl != 0U)) {
            status = InputBindingStatus::InvalidModifier;
        }
        result.push_back({index, status});
    }

    // Conflicts are profile-level facts: mark both sides rather than making
    // the later vector entry appear uniquely invalid.
    for (std::size_t left = 0U; left < bindings.size(); ++left) {
        if (!validBinding(bindings[left])) continue;
        for (std::size_t right = left + 1U; right < bindings.size(); ++right) {
            if (!validBinding(bindings[right])) continue;
            const auto& a = bindings[left];
            const auto& b = bindings[right];
            if (!contextsOverlap(a.contextMask, b.contextMask) ||
                a.device != b.device) {
                continue;
            }

            const bool samePrimary = a.primaryControl == b.primaryControl;
            const bool sameAction = a.action == b.action;
            if (!samePrimary && !sameAction) continue;

            InputBindingStatus conflictStatus = InputBindingStatus::AmbiguousBinding;
            if (samePrimary && samePhysicalGesture(a, b)) {
                conflictStatus = sameAction
                    ? InputBindingStatus::DuplicateBinding
                    : InputBindingStatus::AmbiguousBinding;
            } else if (samePrimary && sameAction) {
                // One semantic action cannot resolve to multiple gestures in
                // the same context without an explicit profile-level policy.
                conflictStatus = InputBindingStatus::AmbiguousBinding;
            } else if (samePrimary &&
                       a.gesture == InputGesture::Chord &&
                       b.gesture == InputGesture::Chord) {
                // Two chords sharing a primary key but using distinct
                // modifiers are distinguishable; neither is a prefix of the other.
                continue;
            } else if (samePrimary) {
                // A single-key/hold/double-tap gesture may shadow a chord
                // or another gesture that begins with the same primary key.
                conflictStatus = InputBindingStatus::AmbiguousPrefix;
            }
            result[left].status = conflictStatus;
            result[right].status = conflictStatus;
        }
    }
    return result;
}

std::optional<InputBinding> findInputBinding(
    const std::vector<InputBinding>& bindings,
    const InputDeviceClass device,
    const InputAction action,
    const InputContext context) noexcept {
    if (!validDevice(device) || !validAction(action)) return std::nullopt;
    const auto contextBit = static_cast<std::uint16_t>(context);
    if (contextBit == 0U || (contextBit & validContextMask) == 0U ||
        (contextBit & static_cast<std::uint16_t>(contextBit - 1U)) != 0U) {
        return std::nullopt;
    }

    std::optional<InputBinding> match;
    for (const auto& binding : bindings) {
        if (!validBinding(binding)) continue;
        if (binding.device != device || binding.action != action ||
            (binding.contextMask & contextBit) == 0U) {
            continue;
        }
        // Never make binding order an implicit conflict-resolution policy.
        // A profile with multiple matches is ambiguous until validation/fixup.
        if (match.has_value()) return std::nullopt;
        match = binding;
    }
    if (!match.has_value()) return std::nullopt;

    // Lookup must not bypass profile validation: a different action or gesture
    // sharing this physical primary control is also ambiguous in this context.
    for (const auto& other : bindings) {
        if (!validBinding(other)) continue;
        if (other.device != match->device ||
            other.primaryControl != match->primaryControl ||
            !contextsOverlap(other.contextMask, contextBit)) {
            continue;
        }
        const bool distinctChordForDifferentActions =
            other.action != match->action &&
            other.gesture == InputGesture::Chord &&
            match->gesture == InputGesture::Chord &&
            other.modifierControl != match->modifierControl;
        if (distinctChordForDifferentActions) continue;
        if (other.action != match->action ||
            other.modifierControl != match->modifierControl ||
            other.gesture != match->gesture) {
            return std::nullopt;
        }
    }
    return match;
}

}  // namespace footballsim
