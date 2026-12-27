#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AIPerceptionTypes.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISenseConfig_Hearing.h"
#include "CampusPatrolAIController.generated.h"

class UCyberEscapeGameOverWidget;

UCLASS()
class CYCBERSCAPER_API ACampusPatrolAIController : public AAIController
{
	GENERATED_BODY()

public:
	ACampusPatrolAIController();
	void StartPatrol();
	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result) override;

	UPROPERTY(VisibleAnywhere, Category="AI")
	TObjectPtr<UAIPerceptionComponent> Perception;

	UPROPERTY()
	TObjectPtr<UAISenseConfig_Sight> SightConfig;

	UPROPERTY()
	TObjectPtr<UAISenseConfig_Hearing> HearingConfig;

	UFUNCTION()
	void OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

private:
	void MoveToPatrolPoint();
	void BeginSearch(const FVector& LastSeenLocation);
	void ReturnToPatrol();
	void FinishSearch();
	void CatchPlayer(APawn* PlayerPawn);

	int32 PatrolIndex = INDEX_NONE;
	FVector LastSeenLocation = FVector::ZeroVector;
	FTimerHandle SearchTimer;
	bool bHasSightTarget = false;
	bool bCanCatchPlayer = false;
	bool bPlayerCaught = false;
	TWeakObjectPtr<APawn> TargetPlayer;
	UPROPERTY()
	TObjectPtr<UCyberEscapeGameOverWidget> GameOverWidget;
};
