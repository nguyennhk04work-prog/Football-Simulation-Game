#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "FootballSimPlayerController.generated.h"

/** Legacy axis adapter for keyboard/gamepad prototype controls. */
UCLASS()
class AFootballSimPlayerController : public APlayerController
{
    GENERATED_BODY()

protected:
    virtual void BeginPlay() override;
    virtual void SetupInputComponent() override;

private:
    void MoveForward(float Value);
    void MoveRight(float Value);
};
