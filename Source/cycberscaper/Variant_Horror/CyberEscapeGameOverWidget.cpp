#include "Variant_Horror/CyberEscapeGameOverWidget.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"
#include "Components/Border.h"
#include "Components/TextBlock.h"
#include "Blueprint/WidgetTree.h"

void UCyberEscapeGameOverWidget::NativeConstruct()
{
	Super::NativeConstruct();
	if (!WidgetTree) return;

	UOverlay* Root = WidgetTree->ConstructWidget<UOverlay>(UOverlay::StaticClass(), TEXT("GameOverRoot"));
	WidgetTree->RootWidget = Root;

	UBorder* Background = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("GameOverBackground"));
	Background->SetBrushColor(FLinearColor(0.015f, 0.01f, 0.02f, 0.92f));
	UOverlaySlot* BackgroundSlot = Root->AddChildToOverlay(Background);
	BackgroundSlot->SetHorizontalAlignment(EHorizontalAlignment::HAlign_Fill);
	BackgroundSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Fill);

	UTextBlock* Message = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("GameOverMessage"));
	Message->SetText(FText::FromString(TEXT("CAUGHT\nGAME OVER")));
	Message->SetJustification(ETextJustify::Center);
	FSlateFontInfo Font = Message->GetFont();
	Font.Size = 64;
	Message->SetFont(Font);
	Message->SetColorAndOpacity(FSlateColor(FLinearColor(0.9f, 0.08f, 0.05f, 1.0f)));
	UOverlaySlot* MessageSlot = Root->AddChildToOverlay(Message);
	MessageSlot->SetHorizontalAlignment(EHorizontalAlignment::HAlign_Center);
	MessageSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
}
