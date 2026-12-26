#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FootballSimBallActor.generated.h"

class USphereComponent;
class UStaticMeshComponent;

/** Visual-only ball representation; transform is driven by Simulation Core. */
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
