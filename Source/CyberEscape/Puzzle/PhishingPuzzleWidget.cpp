#include "PhishingPuzzleWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"

UButton* UPhishingPuzzleWidget::MakeButton(UVerticalBox* Box, const FString& Label)
{
    UButton* Button = WidgetTree->ConstructWidget<UButton>();
    UTextBlock* Caption = WidgetTree->ConstructWidget<UTextBlock>();
    Caption->SetText(FText::FromString(Label));
    Caption->SetColorAndOpacity(FSlateColor(FLinearColor::Black));
    Button->AddChild(Caption);
    Box->AddChildToVerticalBox(Button)->SetPadding(FMargin(0.f, 6.f));
    return Button;
}

bool UPhishingPuzzleWidget::Initialize()
{
    const bool bOk = Super::Initialize();
    if (!bOk || !WidgetTree || WidgetTree->RootWidget) return bOk;

    UBorder* Back = WidgetTree->ConstructWidget<UBorder>();
    Back->SetBrushColor(FLinearColor(0.01f, 0.02f, 0.02f, 0.96f));
    Back->SetPadding(FMargin(120.f, 80.f));
    WidgetTree->RootWidget = Back;

    UVerticalBox* Box = WidgetTree->ConstructWidget<UVerticalBox>();
    Back->AddChild(Box);
    Text = WidgetTree->ConstructWidget<UTextBlock>();
    Text->SetAutoWrapText(true);
    Box->AddChildToVerticalBox(Text)->SetPadding(FMargin(0.f, 20.f));

    PhishButton = MakeButton(Box, TEXT("PHISHING"));
    SafeButton = MakeButton(Box, TEXT("SAFE"));
    NextButton = MakeButton(Box, TEXT("Continue"));
    UButton* Exit = MakeButton(Box, TEXT("Step away"));
    PhishButton->OnClicked.AddDynamic(this, &UPhishingPuzzleWidget::OnPhish);
    SafeButton->OnClicked.AddDynamic(this, &UPhishingPuzzleWidget::OnSafe);
    NextButton->OnClicked.AddDynamic(this, &UPhishingPuzzleWidget::OnNext);
    Exit->OnClicked.AddDynamic(this, &UPhishingPuzzleWidget::OnExit);
    return bOk;
}

void UPhishingPuzzleWidget::Start(APhishingTerminal* InTerminal, const TArray<FPhishEmail>& InRound)
{
    Terminal = InTerminal;
    Round = InRound;
    Index = 0;
    bFailed = false;
    Show();
}

void UPhishingPuzzleWidget::Show()
{
    const FPhishEmail& E = Round[Index];
    Text->SetText(FText::FromString(FString::Printf(TEXT("Email %d of %d\n\nFrom: %s\nSubject: %s\n\n%s"),
        Index + 1, Round.Num(), *E.From, *E.Subject, *E.Body)));
    PhishButton->SetVisibility(ESlateVisibility::Visible);
    SafeButton->SetVisibility(ESlateVisibility::Visible);
    NextButton->SetVisibility(ESlateVisibility::Collapsed);
}

void UPhishingPuzzleWidget::Answer(bool bSaysPhishing)
{
    const FPhishEmail& E = Round[Index];
    bFailed = bSaysPhishing != E.bIsPhishing;
    if (bFailed) Terminal->RaiseAlarm();
    Text->SetText(FText::FromString((bFailed ? TEXT("WRONG. Alarm triggered!\n\n") : TEXT("Correct.\n\n")) + E.Why));
    PhishButton->SetVisibility(ESlateVisibility::Collapsed);
    SafeButton->SetVisibility(ESlateVisibility::Collapsed);
    NextButton->SetVisibility(ESlateVisibility::Visible);
}

void UPhishingPuzzleWidget::OnNext()
{
    if (bFailed) { Terminal->ClosePuzzle(); return; }
    if (++Index < Round.Num()) { Show(); return; }
    Terminal->Solve();
    Terminal->ClosePuzzle();
}

void UPhishingPuzzleWidget::OnExit()
{
    Terminal->ClosePuzzle();
}
