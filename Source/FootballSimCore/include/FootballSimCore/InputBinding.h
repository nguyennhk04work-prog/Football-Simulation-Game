#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace footballsim {

enum class InputDeviceClass : std::uint8_t {
    Keyboard = 0U,
    Controller
};

enum class InputGesture : std::uint8_t {
    Press = 0U,
    Hold,
    DoubleTap,
    Chord,
    DirectionSequence
};

enum class InputAction : std::uint16_t {
    Move = 0U,
    Sprint,
    ShortPass,
    ThroughPass,
    LobPass,
    Cross,
    Shoot,
    ControlledShot,
    SwitchPlayer,
    ManualSwitchDirection,
    Pressure,
    TeammatePressure,
    Tackle,
    SlideTackle,
    Clear,
    SkillMove,
    CallSupport,
    QuickTactic,
    Pause,
    Confirm,
    Back
};

enum class InputContext : std::uint16_t {
    OpenPlayAttack = 1U << 0U,
    OpenPlayDefence = 1U << 1U,
    SetPiece = 1U << 2U,
    Penalty = 1U << 3U,
    Goalkeeper = 1U << 4U,
    Menu = 1U << 5U,
    Replay = 1U << 6U
};

struct InputBinding {
    InputDeviceClass device{InputDeviceClass::Keyboard};
    InputAction action{InputAction::Move};
    std::uint16_t primaryControl{};
    std::uint16_t modifierControl{};
    InputGesture gesture{InputGesture::Press};
    std::uint16_t contextMask{};
};

enum class InputBindingStatus : std::uint8_t {
    Valid,
    InvalidDevice,
    InvalidAction,
    InvalidGesture,
    InvalidControl,
    InvalidContext,
    InvalidModifier,
    DuplicateBinding,
    AmbiguousBinding,
    AmbiguousPrefix,
    UnsupportedGesture
};

struct InputBindingValidation {
    std::size_t bindingIndex{};
    InputBindingStatus status{InputBindingStatus::Valid};
};

[[nodiscard]] std::vector<InputBindingValidation> validateInputBindings(
    const std::vector<InputBinding>& bindings);

[[nodiscard]] std::optional<InputBinding> findInputBinding(
    const std::vector<InputBinding>& bindings,
    InputDeviceClass device,
    InputAction action,
    InputContext context) noexcept;

}  // namespace footballsim
