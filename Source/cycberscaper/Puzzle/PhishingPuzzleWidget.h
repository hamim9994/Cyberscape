#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PhishingTerminal.h"
#include "PhishingPuzzleWidget.generated.h"

class UButton;
class UTextBlock;
class UVerticalBox;

/** UI is built in code, so no Widget Blueprint is needed. */
UCLASS()
class CYCBERSCAPER_API UPhishingPuzzleWidget : public UUserWidget
{
    GENERATED_BODY()
public:
    void Start(APhishingTerminal* InTerminal, const TArray<FPhishEmail>& InRound);
    virtual bool Initialize() override;

private:
    UPROPERTY() TObjectPtr<APhishingTerminal> Terminal;
    UPROPERTY() TObjectPtr<UTextBlock> Text;
    UPROPERTY() TObjectPtr<UButton> PhishButton;
    UPROPERTY() TObjectPtr<UButton> SafeButton;
    UPROPERTY() TObjectPtr<UButton> NextButton;
    TArray<FPhishEmail> Round;
    int32 Index = 0;
    bool bFailed = false;

    UButton* MakeButton(UVerticalBox* Box, const FString& Label);
    void Show();
    void Answer(bool bSaysPhishing);
    UFUNCTION() void OnPhish() { Answer(true); }
    UFUNCTION() void OnSafe() { Answer(false); }
    UFUNCTION() void OnNext();
    UFUNCTION() void OnExit();
};
