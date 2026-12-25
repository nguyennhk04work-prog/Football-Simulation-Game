#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "FootballSimPlayerController.generated.h"

UCLASS()
class AFootballSimPlayerController : public APlayerController
{
    GENERATED_BODY()

protected:
    virtual void BeginPlay() override;
    virtual void SetupInputComponent() override;

public:
    // Called when simulation-side dismissal transfers or removes human control.
    void ResetGameplayInputState();

private:
    void MoveForward(float Value);
    void MoveRight(float Value);
    void AimHorizontal(float Value);
    void AimVertical(float Value);
    void SwitchPlayerPressed();
    void CyclePassReceiverPressed();
    void SprintPressed();
    void SprintReleased();
    void BrakePressed();
    void BrakeReleased();
    void DribblePressed();
    void DribbleReleased();
    void PassPressed();
    void PassReleased();
    void ThroughPassPressed();
    void ThroughPassReleased();
    void ShootPressed();
    void ShootReleased();
    void TacklePressed();
    void TackleReleased();
    void SlidingTacklePressed();
    void SlidingTackleReleased();
    bool bSprint = false;
    bool bBrake = false;
    bool bDribble = false;
    bool bPass = false;
    bool bThroughPass = false;
    bool bShoot = false;
    bool bTackle = false;
    bool bSlidingTackle = false;
    float MoveX = 0.0f;
    float MoveY = 0.0f;
    float AimX = 0.0f;
    float AimY = 0.0f;
    void PublishInput();
};
