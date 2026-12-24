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

private:
    void MoveForward(float Value);
    void MoveRight(float Value);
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
    void ShootPressed();
    void ShootReleased();
    void TacklePressed();
    void TackleReleased();
    bool bSprint = false;
    bool bBrake = false;
    bool bDribble = false;
    bool bPass = false;
    bool bShoot = false;
    bool bTackle = false;
    float MoveX = 0.0f;
    float MoveY = 0.0f;
    void PublishInput();
};
