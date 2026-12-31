#include "FootballSimCore/InputBinding.h"

#include <iostream>
#include <vector>

using namespace footballsim;

namespace {
int failures = 0;
void expect(bool condition, const char* message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

InputBinding binding(InputDeviceClass device, InputAction action,
    std::uint16_t primary, std::uint16_t modifier, InputGesture gesture,
    std::uint16_t contexts) {
    return {device, action, primary, modifier, gesture, contexts};
}

void keyboardAndControllerCanMapTheSameSemanticAction() {
    const std::vector<InputBinding> bindings{
        binding(InputDeviceClass::Keyboard, InputAction::ShortPass, 32U, 0U,
            InputGesture::Press, static_cast<std::uint16_t>(InputContext::OpenPlayAttack)),
        binding(InputDeviceClass::Controller, InputAction::ShortPass, 1U, 0U,
            InputGesture::Press, static_cast<std::uint16_t>(InputContext::OpenPlayAttack))
    };
    const auto keyboard = findInputBinding(bindings, InputDeviceClass::Keyboard,
        InputAction::ShortPass, InputContext::OpenPlayAttack);
    const auto controller = findInputBinding(bindings, InputDeviceClass::Controller,
        InputAction::ShortPass, InputContext::OpenPlayAttack);
    expect(keyboard.has_value() && keyboard->primaryControl == 32U,
        "keyboard binding resolves to semantic short pass");
    expect(controller.has_value() && controller->primaryControl == 1U,
        "controller binding resolves to same semantic short pass");
    const auto validation = validateInputBindings(bindings);
    expect(validation.size() == 2U &&
        validation[0].status == InputBindingStatus::Valid &&
        validation[1].status == InputBindingStatus::Valid,
        "different devices can map the same semantic action without conflict");
}

void samePhysicalGestureConflictsOnlyWhenContextsOverlap() {
    const auto attack = static_cast<std::uint16_t>(InputContext::OpenPlayAttack);
    const auto defence = static_cast<std::uint16_t>(InputContext::OpenPlayDefence);
    const std::vector<InputBinding> disjoint{
        binding(InputDeviceClass::Keyboard, InputAction::ShortPass, 32U, 0U,
            InputGesture::Press, attack),
        binding(InputDeviceClass::Keyboard, InputAction::Tackle, 32U, 0U,
            InputGesture::Press, defence)
    };
    auto result = validateInputBindings(disjoint);
    expect(result[0].status == InputBindingStatus::Valid &&
        result[1].status == InputBindingStatus::Valid,
        "same key may serve different actions in disjoint contexts");

    const std::vector<InputBinding> overlapping{
        disjoint[0],
        binding(InputDeviceClass::Keyboard, InputAction::Tackle, 32U, 0U,
            InputGesture::Press, attack)
    };
    result = validateInputBindings(overlapping);
    expect(result[0].status == InputBindingStatus::AmbiguousBinding &&
        result[1].status == InputBindingStatus::AmbiguousBinding,
        "both sides of a cross-action physical gesture conflict are marked ambiguous");
}

void samePrimaryControlWithDifferentGestureIsRejectedAsPrefixConflict() {
    const auto attack = static_cast<std::uint16_t>(InputContext::OpenPlayAttack);
    const std::vector<InputBinding> bindings{
        binding(InputDeviceClass::Keyboard, InputAction::ShortPass, 32U, 0U,
            InputGesture::Press, attack),
        binding(InputDeviceClass::Keyboard, InputAction::ThroughPass, 32U, 16U,
            InputGesture::Chord, attack)
    };
    const auto result = validateInputBindings(bindings);
    expect(result[1].status == InputBindingStatus::AmbiguousPrefix,
        "single-key action cannot shadow a longer chord with the same primary key");
}

void distinctChordsMaySharePrimaryControlWithoutFalseConflict() {
    const auto attack = static_cast<std::uint16_t>(InputContext::OpenPlayAttack);
    const std::vector<InputBinding> bindings{
        binding(InputDeviceClass::Keyboard, InputAction::ShortPass, 32U, 16U,
            InputGesture::Chord, attack),
        binding(InputDeviceClass::Keyboard, InputAction::ThroughPass, 32U, 17U,
            InputGesture::Chord, attack)
    };
    const auto validation = validateInputBindings(bindings);
    expect(validation.size() == 2U &&
        validation[0].status == InputBindingStatus::Valid &&
        validation[1].status == InputBindingStatus::Valid,
        "different modifiers distinguish chords that share a primary control");
    const auto shortPass = findInputBinding(bindings, InputDeviceClass::Keyboard,
        InputAction::ShortPass, InputContext::OpenPlayAttack);
    const auto throughPass = findInputBinding(bindings, InputDeviceClass::Keyboard,
        InputAction::ThroughPass, InputContext::OpenPlayAttack);
    expect(shortPass.has_value() && shortPass->modifierControl == 16U,
        "first distinct chord resolves to its own semantic action");
    expect(throughPass.has_value() && throughPass->modifierControl == 17U,
        "second distinct chord resolves to its own semantic action");
}

void lookupRejectsMultipleDistinctChordsForOneSemanticAction() {
    const auto attack = static_cast<std::uint16_t>(InputContext::OpenPlayAttack);
    const std::vector<InputBinding> bindings{
        binding(InputDeviceClass::Keyboard, InputAction::ShortPass, 32U, 16U,
            InputGesture::Chord, attack),
        binding(InputDeviceClass::Keyboard, InputAction::ShortPass, 32U, 17U,
            InputGesture::Chord, attack)
    };
    const auto validation = validateInputBindings(bindings);
    expect(validation[0].status == InputBindingStatus::AmbiguousBinding &&
        validation[1].status == InputBindingStatus::AmbiguousBinding,
        "one semantic action cannot have multiple unresolved chord routes");
    const auto lookup = findInputBinding(bindings, InputDeviceClass::Keyboard,
        InputAction::ShortPass, InputContext::OpenPlayAttack);
    expect(!lookup.has_value(),
        "lookup must reject the same ambiguous same-action chord set as validation");
}

void chordsRequireDistinctModifierAndPrimaryControls() {
    const auto attack = static_cast<std::uint16_t>(InputContext::OpenPlayAttack);
    const std::vector<InputBinding> valid{
        binding(InputDeviceClass::Keyboard, InputAction::SkillMove, 83U, 16U,
            InputGesture::Chord, attack)
    };
    expect(validateInputBindings(valid)[0].status == InputBindingStatus::Valid,
        "valid chord has a primary and distinct modifier");

    const std::vector<InputBinding> invalid{
        binding(InputDeviceClass::Keyboard, InputAction::SkillMove, 83U, 83U,
            InputGesture::Chord, attack)
    };
    expect(validateInputBindings(invalid)[0].status == InputBindingStatus::InvalidModifier,
        "chord rejects identical primary and modifier controls");
}

void invalidControlsAndContextQueriesAreRejected() {
    const std::vector<InputBinding> invalid{
        binding(InputDeviceClass::Keyboard, InputAction::Move, 0U, 0U,
            InputGesture::Press, static_cast<std::uint16_t>(InputContext::Menu)),
        binding(InputDeviceClass::Keyboard, InputAction::Move, 17U, 0U,
            InputGesture::Press, 0U)
    };
    const auto result = validateInputBindings(invalid);
    expect(result[0].status == InputBindingStatus::InvalidControl,
        "zero physical control is rejected");
    expect(result[1].status == InputBindingStatus::InvalidContext,
        "empty context mask is rejected");

    const auto invalidContext = findInputBinding({}, InputDeviceClass::Keyboard,
        InputAction::Move, static_cast<InputContext>(0U));
    expect(!invalidContext.has_value(), "zero context lookup is rejected");
}

void directionSequencesAreRejectedUntilTheyCanBeRepresented() {
    const auto attack = static_cast<std::uint16_t>(InputContext::OpenPlayAttack);
    const std::vector<InputBinding> bindings{
        binding(InputDeviceClass::Keyboard, InputAction::SkillMove, 83U, 0U,
            InputGesture::DirectionSequence, attack)
    };
    const auto result = validateInputBindings(bindings);
    expect(result.size() == 1U &&
        result[0].status == InputBindingStatus::UnsupportedGesture,
        "direction sequences are rejected instead of accepting an incomplete one-control representation");
    expect(!findInputBinding(bindings, InputDeviceClass::Keyboard,
        InputAction::SkillMove, InputContext::OpenPlayAttack).has_value(),
        "unsupported direction sequence cannot resolve into a gameplay binding");
}

void lookupRejectsAmbiguousProfilesInsteadOfTakingFirstMatch() {
    const auto attack = static_cast<std::uint16_t>(InputContext::OpenPlayAttack);
    const std::vector<InputBinding> ambiguous{
        binding(InputDeviceClass::Keyboard, InputAction::ShortPass, 32U, 0U,
            InputGesture::Press, attack),
        binding(InputDeviceClass::Keyboard, InputAction::ShortPass, 33U, 0U,
            InputGesture::Press, attack)
    };
    expect(!findInputBinding(ambiguous, InputDeviceClass::Keyboard,
        InputAction::ShortPass, InputContext::OpenPlayAttack).has_value(),
        "lookup rejects multiple matches rather than depending on vector order");
    const auto validation = validateInputBindings(ambiguous);
    expect(validation[0].status == InputBindingStatus::AmbiguousBinding &&
        validation[1].status == InputBindingStatus::AmbiguousBinding,
        "both bindings for one action in the same context are marked ambiguous");

    const std::vector<InputBinding> tripleDuplicate{
        ambiguous[0], ambiguous[1],
        binding(InputDeviceClass::Keyboard, InputAction::ShortPass, 34U, 0U,
            InputGesture::Press, attack)
    };
    const auto tripleValidation = validateInputBindings(tripleDuplicate);
    expect(tripleValidation.size() == 3U &&
        tripleValidation[0].status == InputBindingStatus::AmbiguousBinding &&
        tripleValidation[1].status == InputBindingStatus::AmbiguousBinding &&
        tripleValidation[2].status == InputBindingStatus::AmbiguousBinding,
        "all members of a three-way ambiguous action mapping are marked");
}

void lookupRejectsCrossActionAndGestureConflicts() {
    const auto attack = static_cast<std::uint16_t>(InputContext::OpenPlayAttack);
    const std::vector<InputBinding> crossAction{
        binding(InputDeviceClass::Keyboard, InputAction::ShortPass, 32U, 0U,
            InputGesture::Press, attack),
        binding(InputDeviceClass::Keyboard, InputAction::Tackle, 32U, 0U,
            InputGesture::Press, attack)
    };
    expect(!findInputBinding(crossAction, InputDeviceClass::Keyboard,
        InputAction::ShortPass, InputContext::OpenPlayAttack).has_value(),
        "lookup rejects a physical gesture assigned to another action");

    const std::vector<InputBinding> prefixConflict{
        binding(InputDeviceClass::Keyboard, InputAction::ShortPass, 32U, 0U,
            InputGesture::Press, attack),
        binding(InputDeviceClass::Keyboard, InputAction::ThroughPass, 32U, 16U,
            InputGesture::Chord, attack)
    };
    expect(!findInputBinding(prefixConflict, InputDeviceClass::Keyboard,
        InputAction::ShortPass, InputContext::OpenPlayAttack).has_value(),
        "lookup rejects a single-key binding shadowed by a chord");
}

void contextLookupDoesNotLeakAcrossModes() {
    const auto attack = static_cast<std::uint16_t>(InputContext::OpenPlayAttack);
    const auto defence = static_cast<std::uint16_t>(InputContext::OpenPlayDefence);
    const std::vector<InputBinding> bindings{
        binding(InputDeviceClass::Keyboard, InputAction::ShortPass, 32U, 0U,
            InputGesture::Press, attack)
    };
    expect(findInputBinding(bindings, InputDeviceClass::Keyboard,
        InputAction::ShortPass, InputContext::OpenPlayAttack).has_value(),
        "action resolves in its declared context");
    expect(!findInputBinding(bindings, InputDeviceClass::Keyboard,
        InputAction::ShortPass, InputContext::OpenPlayDefence).has_value(),
        "action does not leak into an undeclared context");
    (void)defence;
}

void invalidEnumValuesAndUnknownContextBitsAreRejected() {
    const auto attack = static_cast<std::uint16_t>(InputContext::OpenPlayAttack);
    const std::vector<InputBinding> invalidDevice{
        binding(static_cast<InputDeviceClass>(255U), InputAction::Move, 1U, 0U,
            InputGesture::Press, attack)
    };
    const std::vector<InputBinding> invalidAction{
        binding(InputDeviceClass::Keyboard, static_cast<InputAction>(65535U), 1U, 0U,
            InputGesture::Press, attack)
    };
    const std::vector<InputBinding> unknownContext{
        binding(InputDeviceClass::Keyboard, InputAction::Move, 1U, 0U,
            InputGesture::Press, static_cast<std::uint16_t>(attack | 0x8000U))
    };
    expect(validateInputBindings(invalidDevice)[0].status == InputBindingStatus::InvalidDevice,
        "unknown device enum values are rejected");
    expect(validateInputBindings(invalidAction)[0].status == InputBindingStatus::InvalidAction,
        "unknown action enum values are rejected");
    expect(validateInputBindings(unknownContext)[0].status == InputBindingStatus::InvalidContext,
        "unknown context bits are rejected rather than silently masked");
}

void exactDuplicateBindingsAreDistinguishedFromAmbiguousMappings() {
    const auto attack = static_cast<std::uint16_t>(InputContext::OpenPlayAttack);
    const std::vector<InputBinding> duplicates{
        binding(InputDeviceClass::Controller, InputAction::ShortPass, 1U, 0U,
            InputGesture::Press, attack),
        binding(InputDeviceClass::Controller, InputAction::ShortPass, 1U, 0U,
            InputGesture::Press, attack)
    };
    const auto validation = validateInputBindings(duplicates);
    expect(validation.size() == 2U &&
        validation[0].status == InputBindingStatus::DuplicateBinding &&
        validation[1].status == InputBindingStatus::DuplicateBinding,
        "identical physical-to-semantic mappings are classified as duplicate bindings");
    expect(!findInputBinding(duplicates, InputDeviceClass::Controller,
        InputAction::ShortPass, InputContext::OpenPlayAttack).has_value(),
        "lookup rejects duplicate entries rather than selecting one by order");
}

}

int main() {
    keyboardAndControllerCanMapTheSameSemanticAction();
    samePhysicalGestureConflictsOnlyWhenContextsOverlap();
    chordsRequireDistinctModifierAndPrimaryControls();
    distinctChordsMaySharePrimaryControlWithoutFalseConflict();
    lookupRejectsMultipleDistinctChordsForOneSemanticAction();
    samePrimaryControlWithDifferentGestureIsRejectedAsPrefixConflict();
    invalidControlsAndContextQueriesAreRejected();
    contextLookupDoesNotLeakAcrossModes();
    lookupRejectsAmbiguousProfilesInsteadOfTakingFirstMatch();
    lookupRejectsCrossActionAndGestureConflicts();
    directionSequencesAreRejectedUntilTheyCanBeRepresented();
    invalidEnumValuesAndUnknownContextBitsAreRejected();
    exactDuplicateBindingsAreDistinguishedFromAmbiguousMappings();
    if (failures != 0) return 1;
    std::cout << "All input binding tests passed\n";
    return 0;
}
