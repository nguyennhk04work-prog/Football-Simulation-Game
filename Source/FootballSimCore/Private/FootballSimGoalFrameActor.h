#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FootballSimGoalFrameActor.generated.h"

class UStaticMeshComponent;

/** Temporary goal frame built from engine cube meshes. */
UCLASS()
class AFootballSimGoalFrameActor : public AActor
{
    GENERATED_BODY()

public:
    AFootballSimGoalFrameActor();

private:
    UPROPERTY(VisibleAnywhere, Category = "Goal")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, Category = "Goal")
    TObjectPtr<UStaticMeshComponent> LeftPost;

    UPROPERTY(VisibleAnywhere, Category = "Goal")
    TObjectPtr<UStaticMeshComponent> RightPost;

    UPROPERTY(VisibleAnywhere, Category = "Goal")
    TObjectPtr<UStaticMeshComponent> Crossbar;
};
