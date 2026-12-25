#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "FootballSimMatchHUD.generated.h"
class UTextBlock;
UCLASS()
class UFootballSimMatchHUD : public UUserWidget
{
    GENERATED_BODY()
protected:
    virtual void NativeConstruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry,float InDeltaTime) override;
private:
    UPROPERTY() TObjectPtr<UTextBlock> ScoreClockText;
    UPROPERTY() TObjectPtr<UTextBlock> GoalNotificationText;
    UPROPERTY() TObjectPtr<UTextBlock> MatchPhaseText;
    UPROPERTY() TObjectPtr<UTextBlock> RestartStatusText;
    UPROPERTY() TObjectPtr<UTextBlock> ReceiverIndicatorText;
    UPROPERTY() TObjectPtr<UTextBlock> AimReticleText;
    UPROPERTY() TObjectPtr<UTextBlock> ReceiverWorldMarkerText;
    UPROPERTY() TArray<TObjectPtr<UTextBlock>> PassTrajectoryDots;
    int32 PreviousTeam0Score=INDEX_NONE;
    int32 PreviousTeam1Score=INDEX_NONE;
    float GoalNotificationRemaining=0.0f;
    void RefreshFromSimulation(float DeltaTime);
};
