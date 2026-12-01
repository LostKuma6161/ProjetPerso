#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "Animation/TrajectoryTypes.h"
#include "MMCharacter.h"
#include "MMAnimInstance.generated.h"

class UMMTrajectoryComponent;

UCLASS()
class BASICMOVEMENT_API UMMAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

	/** Personnage proprietaire de cet AnimBP */
	UPROPERTY(BlueprintReadOnly, Category = "Motion Matching")
	TObjectPtr<AMMCharacter> OwnerCharacter;

	/** Vitesse au sol (cm/s) */
	UPROPERTY(BlueprintReadOnly, Category = "Motion Matching")
	float GroundSpeed = 0.f;

	/** Vrai si le personnage se deplace */
	UPROPERTY(BlueprintReadOnly, Category = "Motion Matching")
	bool bIsMoving = false;

	/** Etat de deplacement (marche / course) */
	UPROPERTY(BlueprintReadOnly, Category = "Motion Matching")
	EMMGait Gait = EMMGait::Walk;

	/** Copie de la trajectoire, a brancher sur le noeud Motion Matching */
	UPROPERTY(BlueprintReadOnly, Category = "Motion Matching")
	FTransformTrajectory Trajectory;

private:
	TWeakObjectPtr<UMMTrajectoryComponent> TrajectoryComponent;
};