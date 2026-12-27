// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "HorrorGameMode.generated.h"

class UAnimSequence;
class USkeletalMesh;

/**
 *  Simple GameMode for a first person horror game
 */
UCLASS(abstract)
class CYCBERSCAPER_API AHorrorGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
public:

	/** Constructor */
	AHorrorGameMode();

protected:

	/** Initialization */
	virtual void BeginPlay() override;

	/** Assigns a PlayerStart to a specific player */
	virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;

protected:

	/** Determines how many local players should be spawned on game start */
	UPROPERTY(EditDefaultsOnly, Category="Local Multiplayer", meta = (ClampMin = 1, ClampMax = 4))
	int32 NumberOfLocalPlayers = 1;

	/** Choose the enemy's appearance and clips in BP_HorrorGameMode Class Defaults. */
	UPROPERTY(EditDefaultsOnly, Category="Enemy|Appearance")
	TObjectPtr<USkeletalMesh> EnemySkeletalMesh;

	UPROPERTY(EditDefaultsOnly, Category="Enemy|Appearance")
	TObjectPtr<UAnimSequence> EnemyIdleAnimation;

	UPROPERTY(EditDefaultsOnly, Category="Enemy|Appearance")
	TObjectPtr<UAnimSequence> EnemyWalkAnimation;

	UPROPERTY(EditDefaultsOnly, Category="Enemy|Appearance")
	TObjectPtr<UAnimSequence> EnemyRunAnimation;

	/** Used to assign players to different PlayerStarts in the level */
	int32 CurrentPlayerStartAssignment = 0;
};
