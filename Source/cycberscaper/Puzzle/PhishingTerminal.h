#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PhishingTerminal.generated.h"

class UBoxComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;
class USoundBase;
class UPhishingPuzzleWidget;

USTRUCT(BlueprintType)
struct FPhishEmail
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere) FString From;
    UPROPERTY(EditAnywhere) FString Subject;
    UPROPERTY(EditAnywhere) FString Body;
    UPROPERTY(EditAnywhere) bool bIsPhishing = false;
    UPROPERTY(EditAnywhere) FString Why;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPuzzleResult);

/** Walk up, press E, judge 3 emails. All correct opens DoorToOpen; a mistake raises the alarm. */
UCLASS()
class CYCBERSCAPER_API APhishingTerminal : public AActor
{
    GENERATED_BODY()
public:
    APhishingTerminal();

    UPROPERTY(EditAnywhere, Category="Puzzle") TArray<FPhishEmail> Emails;
    UPROPERTY(EditAnywhere, Category="Puzzle") int32 EmailsPerRound = 3;
    UPROPERTY(EditInstanceOnly, Category="Puzzle") TObjectPtr<AActor> DoorToOpen;
    UPROPERTY(EditAnywhere, Category="Puzzle") TObjectPtr<USoundBase> AlarmSound;
    UPROPERTY(BlueprintAssignable) FPuzzleResult OnSolved;
    UPROPERTY(BlueprintAssignable) FPuzzleResult OnFailed;

    void RaiseAlarm();
    void Solve();
    void ClosePuzzle();

protected:
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Mesh;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UBoxComponent> Trigger;
    UPROPERTY() TObjectPtr<UPhishingPuzzleWidget> Widget;

    virtual void BeginPlay() override;
    void OpenPuzzle();

    UFUNCTION() void OnEnter(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp,
                             int32 BodyIndex, bool bSweep, const FHitResult& Hit);
    UFUNCTION() void OnLeave(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp,
                             int32 BodyIndex);
    bool bSolved = false;
    bool bKeyBound = false;
};
