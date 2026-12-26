#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "FootballSimPlayerPawn.generated.h"

class UCapsuleComponent;
class UCameraComponent;
class USpringArmComponent;
class UStaticMeshComponent;
class UFloatingPawnMovement;

/** Presentation pawn; its transform is driven by Simulation Core once assigned an ID. */
UCLASS()
class AFootballSimPlayerPawn : public APawn
{
    GENERATED_BODY()

public:
    AFootballSimPlayerPawn();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Player")
    TObjectPtr<UCapsuleComponent> CollisionCapsule;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Player")
    TObjectPtr<UStaticMeshComponent> VisualBody;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
    TObjectPtr<UFloatingPawnMovement> FloatingMovement;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Simulation")
    int64 SimulationPlayerId = 0;

    void SetSimulationPlayerId(uint64 PlayerId);
};
