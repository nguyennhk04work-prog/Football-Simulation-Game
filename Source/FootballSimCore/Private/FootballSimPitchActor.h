#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FootballSimPitchActor.generated.h"

class UStaticMeshComponent;

/**
 * First Unreal presentation surface for the simulation.
 * Dimensions are expressed in Unreal centimetres (105 m x 68 m).
 */
UCLASS()
class AFootballSimPitchActor : public AActor
{
    GENERATED_BODY()

public:
    AFootballSimPitchActor();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pitch")
    TObjectPtr<UStaticMeshComponent> PitchSurface;
};
