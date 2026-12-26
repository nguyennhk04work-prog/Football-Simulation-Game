#include "FootballSimMatchHUD.h"
#include "FootballSimMatchSubsystem.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Blueprint/WidgetLayoutLibrary.h"

void UFootballSimMatchHUD::NativeConstruct()
{
    Super::NativeConstruct();
    UCanvasPanel* Root=WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(),TEXT("MatchHUDRoot"));
    WidgetTree->RootWidget=Root;
    ScoreClockText=WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(),TEXT("ScoreClock"));
    ScoreClockText->SetText(FText::FromString(TEXT("HOME  0 - 0  AWAY     00:00")));
    ScoreClockText->SetColorAndOpacity(FSlateColor(FLinearColor::White));
    ScoreClockText->SetShadowColorAndOpacity(FLinearColor(0,0,0,0.9f));
    ScoreClockText->SetShadowOffset(FVector2D(2,2));
    FSlateFontInfo ScoreFont=ScoreClockText->GetFont(); ScoreFont.Size=30; ScoreClockText->SetFont(ScoreFont);
    UCanvasPanelSlot* ScoreSlot=Root->AddChildToCanvas(ScoreClockText);
    ScoreSlot->SetAnchors(FAnchors(0.5f,0.0f,0.5f,0.0f)); ScoreSlot->SetAlignment(FVector2D(0.5f,0));
    ScoreSlot->SetPosition(FVector2D(0,28)); ScoreSlot->SetSize(FVector2D(620,48));

    MatchPhaseText=WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(),TEXT("MatchPhase"));
    MatchPhaseText->SetColorAndOpacity(FSlateColor(FLinearColor(0.9f,0.9f,0.9f)));
    FSlateFontInfo PhaseFont=MatchPhaseText->GetFont(); PhaseFont.Size=18; MatchPhaseText->SetFont(PhaseFont);
    MatchPhaseText->SetJustification(ETextJustify::Center);
    UCanvasPanelSlot* PhaseSlot=Root->AddChildToCanvas(MatchPhaseText);
    PhaseSlot->SetAnchors(FAnchors(0.5f,0.0f,0.5f,0.0f)); PhaseSlot->SetAlignment(FVector2D(0.5f,0));
    PhaseSlot->SetPosition(FVector2D(0,76)); PhaseSlot->SetSize(FVector2D(360,30));

    RestartStatusText=WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(),TEXT("RestartStatus"));
    RestartStatusText->SetColorAndOpacity(FSlateColor(FLinearColor(1.0f,0.82f,0.18f)));
    FSlateFontInfo RestartFont=RestartStatusText->GetFont(); RestartFont.Size=20; RestartStatusText->SetFont(RestartFont);
    RestartStatusText->SetJustification(ETextJustify::Center);
    UCanvasPanelSlot* RestartSlot=Root->AddChildToCanvas(RestartStatusText);
    RestartSlot->SetAnchors(FAnchors(0.5f,0.32f,0.5f,0.32f)); RestartSlot->SetAlignment(FVector2D(0.5f));
    RestartSlot->SetPosition(FVector2D(0,0)); RestartSlot->SetSize(FVector2D(460,36));
    RestartStatusText->SetVisibility(ESlateVisibility::Collapsed);

    GoalNotificationText=WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(),TEXT("GoalNotification"));
    GoalNotificationText->SetText(FText::GetEmpty());
    GoalNotificationText->SetColorAndOpacity(FSlateColor(FLinearColor(1.0f,0.82f,0.18f)));
    FSlateFontInfo GoalFont=GoalNotificationText->GetFont(); GoalFont.Size=44; GoalNotificationText->SetFont(GoalFont);
    GoalNotificationText->SetJustification(ETextJustify::Center);
    UCanvasPanelSlot* GoalSlot=Root->AddChildToCanvas(GoalNotificationText);
    GoalSlot->SetAnchors(FAnchors(0.5f,0.22f,0.5f,0.22f)); GoalSlot->SetAlignment(FVector2D(0.5f));
    GoalSlot->SetPosition(FVector2D(0)); GoalSlot->SetSize(FVector2D(500,64));

    ReceiverIndicatorText=WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(),TEXT("ReceiverIndicator"));
    ReceiverIndicatorText->SetColorAndOpacity(FSlateColor(FLinearColor(0.35f,0.9f,1.0f)));
    FSlateFontInfo ReceiverFont=ReceiverIndicatorText->GetFont(); ReceiverFont.Size=20; ReceiverIndicatorText->SetFont(ReceiverFont);
    UCanvasPanelSlot* ReceiverSlot=Root->AddChildToCanvas(ReceiverIndicatorText);
    ReceiverSlot->SetAnchors(FAnchors(1.0f,1.0f,1.0f,1.0f)); ReceiverSlot->SetAlignment(FVector2D(1.0f));
    ReceiverSlot->SetPosition(FVector2D(-36,-72)); ReceiverSlot->SetSize(FVector2D(280,36));

    AimReticleText=WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(),TEXT("AimReticle"));
    AimReticleText->SetText(FText::FromString(TEXT("◎")));
    AimReticleText->SetColorAndOpacity(FSlateColor(FLinearColor(1.0f,0.9f,0.25f)));
    AimReticleText->SetJustification(ETextJustify::Center);
    FSlateFontInfo AimFont=AimReticleText->GetFont(); AimFont.Size=30; AimReticleText->SetFont(AimFont);
    UCanvasPanelSlot* AimSlot=Root->AddChildToCanvas(AimReticleText);
    AimSlot->SetAnchors(FAnchors(0.5f,0.5f,0.5f,0.5f)); AimSlot->SetAlignment(FVector2D(0.5f));
    AimSlot->SetSize(FVector2D(44,44));

    ReceiverWorldMarkerText=WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(),TEXT("ReceiverWorldMarker"));
    ReceiverWorldMarkerText->SetText(FText::FromString(TEXT("◆")));
    ReceiverWorldMarkerText->SetColorAndOpacity(FSlateColor(FLinearColor(0.2f,0.95f,1.0f)));
    FSlateFontInfo MarkerFont=ReceiverWorldMarkerText->GetFont(); MarkerFont.Size=28;
    ReceiverWorldMarkerText->SetFont(MarkerFont);
    ReceiverWorldMarkerText->SetJustification(ETextJustify::Center);
    UCanvasPanelSlot* MarkerSlot=Root->AddChildToCanvas(ReceiverWorldMarkerText);
    MarkerSlot->SetSize(FVector2D(40,40)); MarkerSlot->SetAlignment(FVector2D(0.5f));

    for (int32 Index = 0; Index < 17; ++Index)
    {
        UTextBlock* Dot = WidgetTree->ConstructWidget<UTextBlock>(
            UTextBlock::StaticClass(), *FString::Printf(TEXT("PassTrajectoryDot_%02d"), Index));
        Dot->SetText(FText::FromString(TEXT("•")));
        Dot->SetColorAndOpacity(FSlateColor(FLinearColor(0.25f, 0.9f, 1.0f, 0.85f)));
        FSlateFontInfo DotFont = Dot->GetFont(); DotFont.Size = 15; Dot->SetFont(DotFont);
        Dot->SetJustification(ETextJustify::Center);
        UCanvasPanelSlot* DotSlot = Root->AddChildToCanvas(Dot);
        DotSlot->SetSize(FVector2D(16, 16));
        DotSlot->SetAlignment(FVector2D(0.5f));
        Dot->SetVisibility(ESlateVisibility::Collapsed);
        PassTrajectoryDots.Add(Dot);
    }
    RefreshFromSimulation(0.0f);
}

void UFootballSimMatchHUD::NativeTick(const FGeometry& MyGeometry,const float InDeltaTime)
{ Super::NativeTick(MyGeometry,InDeltaTime); RefreshFromSimulation(InDeltaTime); }

void UFootballSimMatchHUD::RefreshFromSimulation(const float DeltaTime)
{
    UWorld* World=GetWorld();
    UFootballSimMatchSubsystem* Match=World?World->GetSubsystem<UFootballSimMatchSubsystem>():nullptr;
    if(!Match||!Match->IsMatchInitialized()||!ScoreClockText) return;
    if (MatchPhaseText)
        MatchPhaseText->SetText(FText::FromString(Match->GetMatchPhaseLabel()));
    if (RestartStatusText)
    {
        const FString RestartLabel = Match->GetPendingRestartLabel();
        RestartStatusText->SetText(FText::FromString(RestartLabel));
        RestartStatusText->SetVisibility(RestartLabel.IsEmpty()
            ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
    }
    const int32 Team0=Match->GetTeam0Score(),Team1=Match->GetTeam1Score();
    const int32 Total=FMath::Max(0,FMath::FloorToInt(Match->GetMatchTimeSeconds()));
    ScoreClockText->SetText(FText::FromString(FString::Printf(
        TEXT("HOME  %d - %d  AWAY     %02d:%02d"),Team0,Team1,Total/60,Total%60)));
    if(PreviousTeam0Score!=INDEX_NONE&&(Team0>PreviousTeam0Score||Team1>PreviousTeam1Score))
    {
        GoalNotificationText->SetText(FText::FromString(Team0>PreviousTeam0Score?TEXT("GOAL!  HOME"):TEXT("GOAL!  AWAY")));
        GoalNotificationRemaining=3.0f;
    }
    PreviousTeam0Score=Team0; PreviousTeam1Score=Team1;
    if(GoalNotificationRemaining>0.0f)
    {
        GoalNotificationRemaining=FMath::Max(0.0f,GoalNotificationRemaining-FMath::Max(0.0f,DeltaTime));
        GoalNotificationText->SetVisibility(ESlateVisibility::Visible);
    }
    else
    {
        GoalNotificationText->SetText(FText::GetEmpty());
        GoalNotificationText->SetVisibility(ESlateVisibility::Collapsed);
    }
    if(ReceiverIndicatorText)
    {
        const int32 ReceiverId=Match->GetSelectedPassReceiverId();
        const float ReceiverDistance=Match->GetSelectedPassReceiverDistanceMeters();
        ReceiverIndicatorText->SetText(ReceiverId>0 && ReceiverDistance>=0.0f
            ? FText::FromString(FString::Printf(TEXT("PASS TARGET  #%02d  ·  %.1f m  [R]"),ReceiverId,ReceiverDistance))
            : FText::FromString(TEXT("PASS TARGET  —")));
    }
    APlayerController* Owner=GetOwningPlayer();
    if(!Owner) return;
    FVector2D ScreenPosition;
    const bool bAimVisible=UWidgetLayoutLibrary::ProjectWorldLocationToWidgetPosition(
        Owner,Match->GetShotAimWorldPosition(),ScreenPosition,true);
    if(AimReticleText)
    {
        AimReticleText->SetVisibility(bAimVisible?ESlateVisibility::HitTestInvisible:ESlateVisibility::Collapsed);
        if(bAimVisible)
            if(UCanvasPanelSlot* AimSlot=Cast<UCanvasPanelSlot>(AimReticleText->Slot))
                AimSlot->SetPosition(ScreenPosition);
    }
    const FVector ReceiverWorld=Match->GetSelectedPassReceiverWorldPosition();
    const bool bReceiverValid=!ReceiverWorld.IsNearlyZero();
    const bool bReceiverVisible=bReceiverValid&&UWidgetLayoutLibrary::ProjectWorldLocationToWidgetPosition(
        Owner,ReceiverWorld,ScreenPosition,true);
    if(ReceiverWorldMarkerText)
    {
        ReceiverWorldMarkerText->SetVisibility(bReceiverVisible?ESlateVisibility::HitTestInvisible:ESlateVisibility::Collapsed);
        if(bReceiverVisible)
        {
            if(UCanvasPanelSlot* MarkerSlot=Cast<UCanvasPanelSlot>(ReceiverWorldMarkerText->Slot))
                MarkerSlot->SetPosition(ScreenPosition);
        }
    }

    const TArray<FVector> Trajectory = Match->GetPassTrajectoryWorldPoints();
    for (int32 Index = 0; Index < PassTrajectoryDots.Num(); ++Index)
    {
        UTextBlock* Dot = PassTrajectoryDots[Index];
        if (!Dot) continue;
        FVector2D DotPosition;
        const bool bHasPoint = Trajectory.IsValidIndex(Index) &&
            Owner && UWidgetLayoutLibrary::ProjectWorldLocationToWidgetPosition(
                Owner, Trajectory[Index], DotPosition, true);
        Dot->SetVisibility(bHasPoint ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
        if (bHasPoint)
            if (UCanvasPanelSlot* DotSlot = Cast<UCanvasPanelSlot>(Dot->Slot))
                DotSlot->SetPosition(DotPosition);
    }
}
