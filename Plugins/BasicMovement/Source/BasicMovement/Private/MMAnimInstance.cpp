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
		bIsFalling = MoveComp->IsFalling();
		bIsCrouching = MoveComp->IsCrouching();
		VerticalSpeed = MoveComp->Velocity.Z;
	}

	Gait = OwnerCharacter->GetGait();

	if (TrajectoryComponent.IsValid())
	{
		Trajectory = TrajectoryComponent->GetTrajectory();
	}

	// Ecart entre la direction de la camera et celle du corps
	const float AimWorldYaw = OwnerCharacter->GetBaseAimRotation().Yaw;
	const float BodyYaw = OwnerCharacter->GetActorRotation().Yaw;
	const float DeltaYaw = FRotator::NormalizeAxis(AimWorldYaw - BodyYaw);

	const float TargetYaw = FMath::Clamp(DeltaYaw, -MaxSpineTwist, MaxSpineTwist);
	AimYaw = FMath::FInterpTo(AimYaw, TargetYaw, DeltaSeconds, AimInterpSpeed);

	// Repartie egalement sur 5 os (spine_01, 02, 03, neck_01, neck_02)
	SpineTwistYaw = AimYaw / 5.f;
}