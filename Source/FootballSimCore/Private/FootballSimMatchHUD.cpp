#include "FootballSimMatchHUD.h"

#include "FootballSimMatchSubsystem.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "Engine/World.h"

void UFootballSimMatchHUD::NativeConstruct()
{
    Super::NativeConstruct();

    UCanvasPanel* Root = WidgetTree->ConstructWidget<UCanvasPanel>(
        UCanvasPanel::StaticClass(), TEXT("MatchHUDRoot"));
    WidgetTree->RootWidget = Root;

    ScoreClockText = WidgetTree->ConstructWidget<UTextBlock>(
        UTextBlock::StaticClass(), TEXT("ScoreClock"));
    ScoreClockText->SetText(FText::FromString(TEXT("HOME  0 - 0  AWAY     00:00")));
    ScoreClockText->SetColorAndOpacity(FSlateColor(FLinearColor::White));
    ScoreClockText->SetShadowColorAndOpacity(FLinearColor(0.0f, 0.0f, 0.0f, 0.9f));
    ScoreClockText->SetShadowOffset(FVector2D(2.0f, 2.0f));
    FSlateFontInfo ScoreFont = ScoreClockText->GetFont();
    ScoreFont.Size = 30;
    ScoreClockText->SetFont(ScoreFont);

    UCanvasPanelSlot* ScoreSlot = Root->AddChildToCanvas(ScoreClockText);
    ScoreSlot->SetAnchors(FAnchors(0.5f, 0.0f, 0.5f, 0.0f));
    ScoreSlot->SetAlignment(FVector2D(0.5f, 0.0f));
    ScoreSlot->SetPosition(FVector2D(0.0f, 28.0f));
    ScoreSlot->SetSize(FVector2D(620.0f, 48.0f));

    GoalNotificationText = WidgetTree->ConstructWidget<UTextBlock>(
        UTextBlock::StaticClass(), TEXT("GoalNotification"));
    GoalNotificationText->SetText(FText::GetEmpty());
    GoalNotificationText->SetColorAndOpacity(FSlateColor(FLinearColor(1.0f, 0.82f, 0.18f)));
    FSlateFontInfo GoalFont = GoalNotificationText->GetFont();
    GoalFont.Size = 44;
    GoalNotificationText->SetFont(GoalFont);
    GoalNotificationText->SetJustification(ETextJustify::Center);

    UCanvasPanelSlot* GoalSlot = Root->AddChildToCanvas(GoalNotificationText);
    GoalSlot->SetAnchors(FAnchors(0.5f, 0.22f, 0.5f, 0.22f));
    GoalSlot->SetAlignment(FVector2D(0.5f, 0.5f));
    GoalSlot->SetPosition(FVector2D(0.0f, 0.0f));
    GoalSlot->SetSize(FVector2D(500.0f, 64.0f));

    RefreshFromSimulation(0.0f);
}

void UFootballSimMatchHUD::NativeTick(
    const FGeometry& MyGeometry, const float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
    RefreshFromSimulation(InDeltaTime);
}

void UFootballSimMatchHUD::RefreshFromSimulation(const float DeltaTime)
{
    UWorld* World = GetWorld();
    UFootballSimMatchSubsystem* Match =
        World ? World->GetSubsystem<UFootballSimMatchSubsystem>() : nullptr;
    if (!Match || !Match->IsMatchInitialized() || !ScoreClockText)
    {
        return;
    }

    const int32 Team0 = Match->GetTeam0Score();
    const int32 Team1 = Match->GetTeam1Score();
    const int32 TotalSeconds = FMath::Max(
        0, FMath::FloorToInt(Match->GetMatchTimeSeconds()));
    const int32 Minutes = TotalSeconds / 60;
    const int32 Seconds = TotalSeconds % 60;

    ScoreClockText->SetText(FText::FromString(FString::Printf(
        TEXT("HOME  %d - %d  AWAY     %02d:%02d"),
        Team0, Team1, Minutes, Seconds)));

    if (PreviousTeam0Score != INDEX_NONE &&
        (Team0 > PreviousTeam0Score || Team1 > PreviousTeam1Score))
    {
        const bool bTeam0Scored = Team0 > PreviousTeam0Score;
        GoalNotificationText->SetText(FText::FromString(
            bTeam0Scored ? TEXT("GOAL!  HOME") : TEXT("GOAL!  AWAY")));
        GoalNotificationRemaining = 3.0f;
    }

    PreviousTeam0Score = Team0;
    PreviousTeam1Score = Team1;

    if (GoalNotificationRemaining > 0.0f)
    {
        GoalNotificationRemaining = FMath::Max(
            0.0f, GoalNotificationRemaining - FMath::Max(0.0f, DeltaTime));
        GoalNotificationText->SetVisibility(ESlateVisibility::Visible);
    }
    else if (GoalNotificationText)
    {
        GoalNotificationText->SetText(FText::GetEmpty());
        GoalNotificationText->SetVisibility(ESlateVisibility::Collapsed);
    }
}
