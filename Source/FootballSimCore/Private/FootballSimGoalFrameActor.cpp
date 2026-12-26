#include "FootballSimGoalFrameActor.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AFootballSimGoalFrameActor::AFootballSimGoalFrameActor()
{
    PrimaryActorTick.bCanEverTick = false;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(
        TEXT("/Engine/BasicShapes/Cube.Cube"));
    const auto MakeBar = [this, &CubeMesh](const TCHAR* Name, const FVector& Location,
                                           const FVector& Scale) -> UStaticMeshComponent*
    {
        UStaticMeshComponent* Part = CreateDefaultSubobject<UStaticMeshComponent>(Name);
        Part->SetupAttachment(SceneRoot);
        if (CubeMesh.Succeeded())
        {
            Part->SetStaticMesh(CubeMesh.Object);
        }
        Part->SetRelativeLocation(Location);
        Part->SetRelativeScale3D(Scale);
        Part->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
        Part->SetMobility(EComponentMobility::Static);
        return Part;
    };

    // Regulation opening: 7.32 m wide x 2.44 m high.
    LeftPost = MakeBar(TEXT("LeftPost"), FVector(0.0, -366.0, 122.0), FVector(0.12, 0.12, 2.44));
    RightPost = MakeBar(TEXT("RightPost"), FVector(0.0, 366.0, 122.0), FVector(0.12, 0.12, 2.44));
    Crossbar = MakeBar(TEXT("Crossbar"), FVector(0.0, 0.0, 244.0), FVector(0.12, 7.32, 0.12));
}
