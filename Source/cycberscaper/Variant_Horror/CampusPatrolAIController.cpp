#include "Variant_Horror/CampusPatrolAIController.h"
#include "Variant_Horror/CampusPatrolEnemy.h"
#include "Variant_Horror/CyberEscapeGameOverWidget.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISenseConfig_Hearing.h"
#include "Perception/AISense.h"
#include "Perception/AISense_Hearing.h"
#include "Perception/AISense_Sight.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "Navigation/PathFollowingComponent.h"
#include "TimerManager.h"

ACampusPatrolAIController::ACampusPatrolAIController()
{
	PrimaryActorTick.bCanEverTick = true;
	Perception = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("Perception"));
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
	SightConfig->SightRadius = 1800.0f;
	SightConfig->LoseSightRadius = 2200.0f;
	SightConfig->PeripheralVisionAngleDegrees = 60.0f;
	SightConfig->SetMaxAge(1.5f);
	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectFriendlies = true;
	SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
	Perception->ConfigureSense(*SightConfig);

	HearingConfig = CreateDefaultSubobject<UAISenseConfig_Hearing>(TEXT("HearingConfig"));
	HearingConfig->HearingRange = 2600.0f;
	HearingConfig->DetectionByAffiliation.bDetectEnemies = true;
	HearingConfig->DetectionByAffiliation.bDetectFriendlies = true;
	HearingConfig->DetectionByAffiliation.bDetectNeutrals = true;
	Perception->ConfigureSense(*HearingConfig);
	Perception->SetDominantSense(UAISense_Sight::StaticClass());
	Perception->OnTargetPerceptionUpdated.AddDynamic(this, &ACampusPatrolAIController::OnTargetPerceptionUpdated);
}

void ACampusPatrolAIController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!bPlayerCaught && bCanCatchPlayer)
	{
		if (APawn* PlayerPawn = TargetPlayer.Get())
		{
			if (GetPawn() && FVector::DistSquared(GetPawn()->GetActorLocation(), PlayerPawn->GetActorLocation()) <= FMath::Square(175.0f))
			{
				CatchPlayer(PlayerPawn);
			}
		}
	}
}

void ACampusPatrolAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	MoveToPatrolPoint();
}

void ACampusPatrolAIController::StartPatrol()
{
	PatrolIndex = INDEX_NONE;
	MoveToPatrolPoint();
}

void ACampusPatrolAIController::MoveToPatrolPoint()
{
	ACampusPatrolEnemy* Enemy = Cast<ACampusPatrolEnemy>(GetPawn());
	if (!Enemy || Enemy->PatrolLocations.IsEmpty()) return;

	PatrolIndex = (PatrolIndex + 1) % Enemy->PatrolLocations.Num();
	Enemy->SetEnemyState(ECampusEnemyState::Patrol);
	MoveToLocation(Enemy->PatrolLocations[PatrolIndex], 90.0f, true);
}

void ACampusPatrolAIController::OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result)
{
	Super::OnMoveCompleted(RequestID, Result);
	if (bHasSightTarget) return;

	ACampusPatrolEnemy* Enemy = Cast<ACampusPatrolEnemy>(GetPawn());
	if (!Enemy) return;

	if (Enemy->CurrentState == ECampusEnemyState::Search)
	{
		GetWorldTimerManager().SetTimer(SearchTimer, this, &ACampusPatrolAIController::FinishSearch, 2.0f, false);
	}
	else
	{
		GetWorldTimerManager().SetTimer(SearchTimer, this, &ACampusPatrolAIController::MoveToPatrolPoint, 0.5f, false);
	}
}

void ACampusPatrolAIController::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	APawn* PlayerPawn = Cast<APawn>(Actor);
	if (!PlayerPawn || !PlayerPawn->IsPlayerControlled()) return;

	ACampusPatrolEnemy* Enemy = Cast<ACampusPatrolEnemy>(GetPawn());
	if (!Enemy) return;

	if (Stimulus.Type == UAISense::GetSenseID(UAISense_Sight::StaticClass()))
	{
		if (Stimulus.WasSuccessfullySensed())
		{
			bHasSightTarget = true;
			bCanCatchPlayer = true;
			TargetPlayer = PlayerPawn;
			GetWorldTimerManager().ClearTimer(SearchTimer);
			LastSeenLocation = PlayerPawn->GetActorLocation();
			Enemy->SetEnemyState(ECampusEnemyState::Detect);
			Enemy->SetEnemyState(ECampusEnemyState::Chase);
			MoveToActor(PlayerPawn, 120.0f, true);
		}
		else if (bHasSightTarget)
		{
			bHasSightTarget = false;
			BeginSearch(Stimulus.StimulusLocation);
		}
	}
	else if (Stimulus.Type == UAISense::GetSenseID(UAISense_Hearing::StaticClass()) && Stimulus.WasSuccessfullySensed() && !bHasSightTarget)
	{
		bCanCatchPlayer = true;
		TargetPlayer = PlayerPawn;
		GetWorldTimerManager().ClearTimer(SearchTimer);
		BeginSearch(Stimulus.StimulusLocation);
	}
}

void ACampusPatrolAIController::CatchPlayer(APawn* PlayerPawn)
{
	if (bPlayerCaught || !PlayerPawn) return;
	bPlayerCaught = true;
	StopMovement();

	APlayerController* PlayerController = Cast<APlayerController>(PlayerPawn->GetController());
	if (!PlayerController) return;

	PlayerController->SetIgnoreMoveInput(true);
	PlayerController->SetIgnoreLookInput(true);
	GameOverWidget = CreateWidget<UCyberEscapeGameOverWidget>(PlayerController, UCyberEscapeGameOverWidget::StaticClass());
	if (GameOverWidget)
	{
		GameOverWidget->AddToViewport(100);
	}
	PlayerController->SetInputMode(FInputModeUIOnly());
	PlayerController->bShowMouseCursor = true;
	PlayerController->SetPause(true);
}

void ACampusPatrolAIController::BeginSearch(const FVector& Location)
{
	LastSeenLocation = Location;
	if (ACampusPatrolEnemy* Enemy = Cast<ACampusPatrolEnemy>(GetPawn()))
	{
		Enemy->SetEnemyState(ECampusEnemyState::Search);
		MoveToLocation(LastSeenLocation, 80.0f, true);
	}
}

void ACampusPatrolAIController::FinishSearch()
{
	bCanCatchPlayer = false;
	TargetPlayer.Reset();
	ReturnToPatrol();
}

void ACampusPatrolAIController::ReturnToPatrol()
{
	if (ACampusPatrolEnemy* Enemy = Cast<ACampusPatrolEnemy>(GetPawn()))
	{
		Enemy->SetEnemyState(ECampusEnemyState::Return);
		if (PatrolIndex >= 0 && Enemy->PatrolLocations.IsValidIndex(PatrolIndex))
		{
			MoveToLocation(Enemy->PatrolLocations[PatrolIndex], 90.0f, true);
		}
		else
		{
			MoveToPatrolPoint();
		}
	}
}
