#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CampusPatrolEnemy.generated.h"

class UAnimSequence;
class USkeletalMesh;

UENUM(BlueprintType)
enum class ECampusEnemyState : uint8
{
	Patrol,
	Detect,
	Chase,
	Search,
	Return
};

UCLASS()
class CYCBERSCAPER_API ACampusPatrolEnemy : public ACharacter
{
	GENERATED_BODY()

public:
	ACampusPatrolEnemy();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="AI|Patrol")
	TArray<FVector> PatrolLocations;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="AI|Patrol", meta=(ClampMin="0"))
	float PatrolSpeed = 220.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="AI|Patrol", meta=(ClampMin="0"))
	float ChaseSpeed = 480.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="AI|Animation")
	TObjectPtr<UAnimSequence> IdleAnimation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="AI|Animation")
	TObjectPtr<UAnimSequence> WalkAnimation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="AI|Animation")
	TObjectPtr<UAnimSequence> RunAnimation;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="AI")
	ECampusEnemyState CurrentState = ECampusEnemyState::Patrol;

	void SetEnemyState(ECampusEnemyState NewState);
	void InitializePatrol(const TArray<FVector>& Locations);
	void InitializeAppearance(USkeletalMesh* SkeletalMeshAsset, UAnimSequence* Idle, UAnimSequence* Walk, UAnimSequence* Run);

protected:
	virtual void Tick(float DeltaSeconds) override;

private:
	void UpdateMovementAnimation();
	TObjectPtr<UAnimSequence> ActiveAnimation;
};
