#include "FootballSimPlayerController.h"

#include "GameFramework/Pawn.h"

void AFootballSimPlayerController::BeginPlay()
{
    Super::BeginPlay();
    bShowMouseCursor = false;
    SetInputMode(FInputModeGameOnly());
}

void AFootballSimPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();

    if (InputComponent)
    {
        InputComponent->BindAxis(TEXT("MoveForward"), this, &AFootballSimPlayerController::MoveForward);
        InputComponent->BindAxis(TEXT("MoveRight"), this, &AFootballSimPlayerController::MoveRight);
    }
}

void AFootballSimPlayerController::MoveForward(float Value)
{
    if (APawn* ControlledPawn = GetPawn())
    {
        const FRotator YawRotation(0.0f, GetControlRotation().Yaw, 0.0f);
        const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
        ControlledPawn->AddMovementInput(Direction, Value);
    }
}

void AFootballSimPlayerController::MoveRight(float Value)
{
    if (APawn* ControlledPawn = GetPawn())
    {
        const FRotator YawRotation(0.0f, GetControlRotation().Yaw, 0.0f);
        const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
        ControlledPawn->AddMovementInput(Direction, Value);
    }
}
