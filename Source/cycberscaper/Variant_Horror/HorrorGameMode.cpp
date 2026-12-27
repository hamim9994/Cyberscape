// Copyright Epic Games, Inc. All Rights Reserved.


#include "Variant_Horror/HorrorGameMode.h"
#include "Variant_Horror/CampusPatrolEnemy.h"
#include "Components/SkeletalMeshComponent.h"
#include "Animation/AnimSequence.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerStart.h"
#include "Animation/SkeletalMeshActor.h"
#include "EngineUtils.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"

AHorrorGameMode::AHorrorGameMode()
{
	static ConstructorHelpers::FObjectFinder<UAnimSequence> IdleAnim(
		TEXT("/Game/Characters/Mannequins/Anims/Unarmed/MM_Idle.MM_Idle"));
	static ConstructorHelpers::FObjectFinder<UAnimSequence> WalkAnim(
		TEXT("/Game/Characters/Mannequins/Anims/Unarmed/Walk/MF_Unarmed_Walk_Fwd.MF_Unarmed_Walk_Fwd"));
	static ConstructorHelpers::FObjectFinder<UAnimSequence> RunAnim(
		TEXT("/Game/Characters/Mannequins/Anims/Unarmed/Jog/MF_Unarmed_Jog_Fwd.MF_Unarmed_Jog_Fwd"));
	if (IdleAnim.Succeeded()) EnemyIdleAnimation = IdleAnim.Object;
	if (WalkAnim.Succeeded()) EnemyWalkAnimation = WalkAnim.Object;
	if (RunAnim.Succeeded()) EnemyRunAnimation = RunAnim.Object;
}

void AHorrorGameMode::BeginPlay()
{
	Super::BeginPlay();

	// CP04: one visible enemy patrols the four sides around the campus void.
	// Coordinates match Scripts/build_blockout.py's metre layout, converted
	// to Unreal's (Y, X) centimetre convention.
	const TArray<FVector> PatrolRoute = {
		FVector(800.0f, 600.0f, 100.0f),
		FVector(800.0f, 2000.0f, 100.0f),
		FVector(4800.0f, 2000.0f, 100.0f),
		FVector(4800.0f, 600.0f, 100.0f)
	};

	// Replace the editor-placed actor tagged by the user with the AI Character,
	// keeping its exact skeletal mesh and placement as the enemy appearance.
	ASkeletalMeshActor* PlacedEnemyActor = nullptr;
	for (TActorIterator<ASkeletalMeshActor> It(GetWorld()); It; ++It)
	{
		if (It->ActorHasTag(TEXT("CyberEscapeEnemy")))
		{
			PlacedEnemyActor = *It;
			break;
		}
	}

	USkeletalMesh* SelectedEnemyMesh = EnemySkeletalMesh;
	FTransform EnemyTransform(FRotator::ZeroRotator, PatrolRoute[0]);
	if (PlacedEnemyActor)
	{
		if (USkeletalMeshComponent* PlacedMeshComponent = PlacedEnemyActor->GetSkeletalMeshComponent())
		{
			if (PlacedMeshComponent->GetSkeletalMeshAsset())
			{
				SelectedEnemyMesh = PlacedMeshComponent->GetSkeletalMeshAsset();
			}
		}
		EnemyTransform = PlacedEnemyActor->GetActorTransform();
		EnemyTransform.AddToTranslation(FVector(0.0f, 0.0f, 96.0f));
	}

	FActorSpawnParameters EnemySpawnParams;
	EnemySpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
	if (ACampusPatrolEnemy* Enemy = GetWorld()->SpawnActor<ACampusPatrolEnemy>(
		ACampusPatrolEnemy::StaticClass(), EnemyTransform, EnemySpawnParams))
	{
		Enemy->InitializeAppearance(SelectedEnemyMesh, EnemyIdleAnimation, EnemyWalkAnimation, EnemyRunAnimation);
		Enemy->InitializePatrol(PatrolRoute);
		if (PlacedEnemyActor)
		{
			PlacedEnemyActor->Destroy();
		}
	}

	// create each additional local player.
	// Player 0 will be created automatically as part of regular game init
	for (int32 i = 2; i <= NumberOfLocalPlayers; ++i)
	{
		UGameplayStatics::CreatePlayer(GetWorld(), -1, true);
	}
}

AActor* AHorrorGameMode::ChoosePlayerStart_Implementation(AController* Player)
{
	// build the current player tag
	FName PlayerTag = FName(*FString::Printf(TEXT("Player%d"), CurrentPlayerStartAssignment));

	// find all player starts with the matching player tag
	TArray<AActor*> PlayerStarts;

	UGameplayStatics::GetAllActorsOfClassWithTag(GetWorld(), APlayerStart::StaticClass(), PlayerTag, PlayerStarts);

	// increment the player start assignment index
	++CurrentPlayerStartAssignment;

	// if no PlayerStarts were found, default to all PlayerStarts instead
	if (PlayerStarts.IsEmpty())
	{
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), APlayerStart::StaticClass(), PlayerStarts);
	}

	// have we found at least one PlayerStart?
	if (!PlayerStarts.IsEmpty())
	{
		return PlayerStarts[ FMath::RandRange(0, PlayerStarts.Num() - 1) ];
	}

	// no PlayerStarts in the level
	return nullptr;
}
