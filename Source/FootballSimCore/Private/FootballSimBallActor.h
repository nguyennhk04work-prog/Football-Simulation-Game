#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FootballSimBallActor.generated.h"

class USphereComponent;
class UStaticMeshComponent;

/** Visual/physical placeholder for the match ball; not yet simulation-authoritative. */
UCLASS()
class AFootballSimBallActor : public AActor
{
    GENERATED_BODY()

public:
    AFootballSimBallActor();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ball")
    TObjectPtr<USphereComponent> CollisionSphere;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ball")
    TObjectPtr<UStaticMeshComponent> VisualMesh;
};
