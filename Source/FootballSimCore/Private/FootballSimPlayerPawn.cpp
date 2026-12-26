#include "FootballSimPlayerPawn.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "GameFramework/SpringArmComponent.h"
#include "UObject/ConstructorHelpers.h"

AFootballSimPlayerPawn::AFootballSimPlayerPawn()
{
    PrimaryActorTick.bCanEverTick = false;
    AutoPossessPlayer = EAutoReceiveInput::Disabled;

    CollisionCapsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CollisionCapsule"));
    SetRootComponent(CollisionCapsule);
    CollisionCapsule->InitCapsuleSize(35.0f, 90.0f);
    CollisionCapsule->SetCollisionProfileName(TEXT("Pawn"));

    VisualBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("VisualBody"));
    VisualBody->SetupAttachment(CollisionCapsule);
    VisualBody->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(
        TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh.Succeeded())
    {
        VisualBody->SetStaticMesh(CubeMesh.Object);
    }
    VisualBody->SetRelativeScale3D(FVector(0.35, 0.35, 0.9));
    VisualBody->SetRelativeLocation(FVector::ZeroVector);

    FloatingMovement = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("FloatingMovement"));
    FloatingMovement->UpdatedComponent = CollisionCapsule;
    FloatingMovement->MaxSpeed = 600.0f;
    FloatingMovement->Acceleration = 1800.0f;
    FloatingMovement->Deceleration = 2200.0f;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(CollisionCapsule);
    CameraBoom->TargetArmLength = 650.0f;
    CameraBoom->SetRelativeLocation(FVector(0.0, 0.0, 65.0f));
    CameraBoom->SetRelativeRotation(FRotator(-48.0f, 0.0f, 0.0f));
    CameraBoom->bUsePawnControlRotation = false;
    CameraBoom->bDoCollisionTest = true;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;
}

void AFootballSimPlayerPawn::SetSimulationPlayerId(const uint64 PlayerId)
{
    SimulationPlayerId = static_cast<int64>(PlayerId);
    // Core owns movement. Disable local floating movement as an authority.
    if (FloatingMovement)
    {
        FloatingMovement->Deactivate();
    }
    if (CollisionCapsule)
    {
        CollisionCapsule->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }
}
