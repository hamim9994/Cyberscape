#include "Variant_Horror/CampusPatrolEnemy.h"
#include "Variant_Horror/CampusPatrolAIController.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Animation/AnimSequence.h"

ACampusPatrolEnemy::ACampusPatrolEnemy()
{
	PrimaryActorTick.bCanEverTick = true;
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	AIControllerClass = ACampusPatrolAIController::StaticClass();
	GetCharacterMovement()->MaxWalkSpeed = PatrolSpeed;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	bUseControllerRotationYaw = false;

	GetMesh()->SetRelativeLocation(FVector(0.0f, 0.0f, -GetCapsuleComponent()->GetScaledCapsuleHalfHeight()));
	GetMesh()->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ACampusPatrolEnemy::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	UpdateMovementAnimation();
}

void ACampusPatrolEnemy::SetEnemyState(ECampusEnemyState NewState)
{
	CurrentState = NewState;
	GetCharacterMovement()->MaxWalkSpeed = NewState == ECampusEnemyState::Chase ? ChaseSpeed : PatrolSpeed;
	UpdateMovementAnimation();
}

void ACampusPatrolEnemy::InitializeAppearance(USkeletalMesh* SkeletalMeshAsset, UAnimSequence* Idle, UAnimSequence* Walk, UAnimSequence* Run)
{
	if (SkeletalMeshAsset)
	{
		GetMesh()->SetSkeletalMesh(SkeletalMeshAsset);
		GetMesh()->SetAnimationMode(EAnimationMode::AnimationSingleNode);
	}
	IdleAnimation = Idle;
	WalkAnimation = Walk;
	RunAnimation = Run;
	ActiveAnimation = nullptr;
	UpdateMovementAnimation();
}

void ACampusPatrolEnemy::UpdateMovementAnimation()
{
	if (!GetMesh()->GetSkeletalMeshAsset()) return;

	const float Speed = GetVelocity().Size2D();
	UAnimSequence* DesiredAnimation = nullptr;
	if (Speed > 5.0f)
	{
		DesiredAnimation = (CurrentState == ECampusEnemyState::Chase && RunAnimation) ? RunAnimation : WalkAnimation;
	}
	else
	{
		DesiredAnimation = IdleAnimation;
	}

	if (DesiredAnimation && DesiredAnimation != ActiveAnimation)
	{
		ActiveAnimation = DesiredAnimation;
		GetMesh()->PlayAnimation(ActiveAnimation, true);
	}
}

void ACampusPatrolEnemy::InitializePatrol(const TArray<FVector>& Locations)
{
	PatrolLocations = Locations;
	if (ACampusPatrolAIController* PatrolController = Cast<ACampusPatrolAIController>(GetController()))
	{
		PatrolController->StartPatrol();
	}
}
