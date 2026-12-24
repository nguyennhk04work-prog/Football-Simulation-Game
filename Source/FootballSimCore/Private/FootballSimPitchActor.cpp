#include "FootballSimPitchActor.h"

#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AFootballSimPitchActor::AFootballSimPitchActor()
{
    PrimaryActorTick.bCanEverTick = false;

    PitchSurface = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PitchSurface"));
    SetRootComponent(PitchSurface);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(
        TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh.Succeeded())
    {
        PitchSurface->SetStaticMesh(CubeMesh.Object);
    }

    // The engine's 100 cm basic cube becomes a 105 m x 68 m x 10 cm slab.
    PitchSurface->SetRelativeScale3D(FVector(105.0, 68.0, 0.1));
    PitchSurface->SetRelativeLocation(FVector(0.0, 0.0, -5.0));
    PitchSurface->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    PitchSurface->SetMobility(EComponentMobility::Static);
}
