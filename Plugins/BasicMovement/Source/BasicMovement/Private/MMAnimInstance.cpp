#include "MMAnimInstance.h"

#include "MMTrajectoryComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

void UMMAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	OwnerCharacter = Cast<AMMCharacter>(TryGetPawnOwner());

	if (OwnerCharacter)
	{
		TrajectoryComponent = OwnerCharacter->FindComponentByClass<UMMTrajectoryComponent>();
	}
}

void UMMAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	// Dans l'editeur (preview de l'AnimBP), le personnage peut etre absent
	if (!OwnerCharacter)
	{
		OwnerCharacter = Cast<AMMCharacter>(TryGetPawnOwner());
		if (!OwnerCharacter)
		{
			return;
		}
	}

	if (!TrajectoryComponent.IsValid())
	{
		TrajectoryComponent = OwnerCharacter->FindComponentByClass<UMMTrajectoryComponent>();
	}

	const UCharacterMovementComponent* MoveComp = OwnerCharacter->GetCharacterMovement();
	if (MoveComp)
	{
		GroundSpeed = MoveComp->Velocity.Size2D();
		bIsMoving = GroundSpeed > 3.f;
	}

	Gait = OwnerCharacter->GetGait();

	if (TrajectoryComponent.IsValid())
	{
		Trajectory = TrajectoryComponent->GetTrajectory();
	}
}