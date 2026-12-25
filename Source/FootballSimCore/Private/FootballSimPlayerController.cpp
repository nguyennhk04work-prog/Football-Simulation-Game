#include "FootballSimPlayerController.h"

#include "FootballSimMatchHUD.h"
#include "FootballSimMatchSubsystem.h"
#include "Engine/World.h"

void AFootballSimPlayerController::BeginPlay()
{
    Super::BeginPlay();
    bShowMouseCursor = false;
    SetInputMode(FInputModeGameOnly());
    if (IsLocalController())
    {
        if (UFootballSimMatchHUD* MatchHUD = CreateWidget<UFootballSimMatchHUD>(
            this, UFootballSimMatchHUD::StaticClass()))
            MatchHUD->AddToViewport(100);
    }
}

void AFootballSimPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();
    if (!InputComponent) return;
    InputComponent->BindAxis(TEXT("MoveForward"), this, &AFootballSimPlayerController::MoveForward);
    InputComponent->BindAxis(TEXT("MoveRight"), this, &AFootballSimPlayerController::MoveRight);
    InputComponent->BindAxis(TEXT("AimHorizontal"), this, &AFootballSimPlayerController::AimHorizontal);
    InputComponent->BindAxis(TEXT("AimVertical"), this, &AFootballSimPlayerController::AimVertical);
    InputComponent->BindAction(TEXT("SwitchPlayer"), IE_Pressed, this, &AFootballSimPlayerController::SwitchPlayerPressed);
    InputComponent->BindAction(TEXT("CyclePassReceiver"), IE_Pressed, this, &AFootballSimPlayerController::CyclePassReceiverPressed);
    InputComponent->BindAction(TEXT("Sprint"), IE_Pressed, this, &AFootballSimPlayerController::SprintPressed);
    InputComponent->BindAction(TEXT("Sprint"), IE_Released, this, &AFootballSimPlayerController::SprintReleased);
    InputComponent->BindAction(TEXT("Brake"), IE_Pressed, this, &AFootballSimPlayerController::BrakePressed);
    InputComponent->BindAction(TEXT("Brake"), IE_Released, this, &AFootballSimPlayerController::BrakeReleased);
    InputComponent->BindAction(TEXT("Dribble"), IE_Pressed, this, &AFootballSimPlayerController::DribblePressed);
    InputComponent->BindAction(TEXT("Dribble"), IE_Released, this, &AFootballSimPlayerController::DribbleReleased);
    InputComponent->BindAction(TEXT("Pass"), IE_Pressed, this, &AFootballSimPlayerController::PassPressed);
    InputComponent->BindAction(TEXT("Pass"), IE_Released, this, &AFootballSimPlayerController::PassReleased);
    InputComponent->BindAction(TEXT("ThroughPass"), IE_Pressed, this, &AFootballSimPlayerController::ThroughPassPressed);
    InputComponent->BindAction(TEXT("ThroughPass"), IE_Released, this, &AFootballSimPlayerController::ThroughPassReleased);
    InputComponent->BindAction(TEXT("Shoot"), IE_Pressed, this, &AFootballSimPlayerController::ShootPressed);
    InputComponent->BindAction(TEXT("Shoot"), IE_Released, this, &AFootballSimPlayerController::ShootReleased);
    InputComponent->BindAction(TEXT("Tackle"), IE_Pressed, this, &AFootballSimPlayerController::TacklePressed);
    InputComponent->BindAction(TEXT("Tackle"), IE_Released, this, &AFootballSimPlayerController::TackleReleased);
    InputComponent->BindAction(TEXT("SlidingTackle"), IE_Pressed, this, &AFootballSimPlayerController::SlidingTacklePressed);
    InputComponent->BindAction(TEXT("SlidingTackle"), IE_Released, this, &AFootballSimPlayerController::SlidingTackleReleased);
}

void AFootballSimPlayerController::SwitchPlayerPressed()
{
    if (UWorld* World = GetWorld())
        if (UFootballSimMatchSubsystem* Subsystem = World->GetSubsystem<UFootballSimMatchSubsystem>())
            if (APawn* NextPawn = Subsystem->SwitchHumanPlayerToNextActiveTeammate())
            {
                Possess(NextPawn);
                MoveX = MoveY = 0.0f;
                AimX = AimY = 0.0f;
                bSprint = bBrake = bDribble = bPass = bThroughPass = false;
                bShoot = bTackle = bSlidingTackle = false;
                PublishInput();
            }
}

void AFootballSimPlayerController::ResetGameplayInputState()
{
    MoveX = MoveY = 0.0f;
    AimX = AimY = 0.0f;
    bSprint = bBrake = bDribble = bPass = bThroughPass = false;
    bShoot = bTackle = bSlidingTackle = false;
    PublishInput();
}

void AFootballSimPlayerController::CyclePassReceiverPressed()
{
    if (UWorld* World = GetWorld())
        if (UFootballSimMatchSubsystem* Subsystem = World->GetSubsystem<UFootballSimMatchSubsystem>())
        {
            Subsystem->SelectNextPassReceiver();
            PublishInput();
        }
}

void AFootballSimPlayerController::PublishInput()
{
    if (UWorld* World = GetWorld())
        if (auto* Subsystem = World->GetSubsystem<UFootballSimMatchSubsystem>())
        {
            Subsystem->SetHumanMovementInput(MoveX, MoveY, bBrake ? 1.0f : 0.0f, bSprint);
            Subsystem->SetHumanAimInput(AimX, AimY);
            Subsystem->SetHumanActionInput(bDribble, bPass || bThroughPass,
                bThroughPass, bShoot, bTackle || bSlidingTackle, bSlidingTackle);
        }
}

void AFootballSimPlayerController::MoveForward(float Value) { MoveY = Value; PublishInput(); }
void AFootballSimPlayerController::MoveRight(float Value) { MoveX = Value; PublishInput(); }
void AFootballSimPlayerController::AimHorizontal(float Value) { AimX = FMath::Clamp(Value, -1.0f, 1.0f); PublishInput(); }
void AFootballSimPlayerController::AimVertical(float Value) { AimY = FMath::Clamp(Value, -1.0f, 1.0f); PublishInput(); }
void AFootballSimPlayerController::SprintPressed() { bSprint = true; PublishInput(); }
void AFootballSimPlayerController::SprintReleased() { bSprint = false; PublishInput(); }
void AFootballSimPlayerController::BrakePressed() { bBrake = true; PublishInput(); }
void AFootballSimPlayerController::BrakeReleased() { bBrake = false; PublishInput(); }
void AFootballSimPlayerController::DribblePressed() { bDribble = true; PublishInput(); }
void AFootballSimPlayerController::DribbleReleased() { bDribble = false; PublishInput(); }
void AFootballSimPlayerController::PassPressed() { bPass = true; PublishInput(); }
void AFootballSimPlayerController::PassReleased() { bPass = false; PublishInput(); }
void AFootballSimPlayerController::ThroughPassPressed() { bThroughPass = true; PublishInput(); }
void AFootballSimPlayerController::ThroughPassReleased() { bThroughPass = false; PublishInput(); }
void AFootballSimPlayerController::ShootPressed() { bShoot = true; PublishInput(); }
void AFootballSimPlayerController::ShootReleased() { bShoot = false; PublishInput(); }
void AFootballSimPlayerController::TacklePressed() { bTackle = true; PublishInput(); }
void AFootballSimPlayerController::TackleReleased() { bTackle = false; PublishInput(); }
void AFootballSimPlayerController::SlidingTacklePressed() { bSlidingTackle = true; PublishInput(); }
void AFootballSimPlayerController::SlidingTackleReleased() { bSlidingTackle = false; PublishInput(); }
