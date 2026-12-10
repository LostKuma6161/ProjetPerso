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
	
	/** Vrai si le personnage est en l'air (saut ou chute) */
	UPROPERTY(BlueprintReadOnly, Category = "Motion Matching")
	bool bIsFalling = false;

	/** Vrai si le personnage est accroupi */
	UPROPERTY(BlueprintReadOnly, Category = "Motion Matching")
	bool bIsCrouching = false;
	
	/** Vitesse verticale (positive = monte, negative = descend) */
	UPROPERTY(BlueprintReadOnly, Category = "Motion Matching")
	float VerticalSpeed = 0.f;

	/** Etat de deplacement (marche / course) */
	UPROPERTY(BlueprintReadOnly, Category = "Motion Matching")
	EMMGait Gait = EMMGait::Walk;

	/** Copie de la trajectoire, a brancher sur le noeud Motion Matching */
	UPROPERTY(BlueprintReadOnly, Category = "Motion Matching")
	FTransformTrajectory Trajectory;
	
	/** Ecart (deg) entre la camera et le corps, limite et lisse */
	UPROPERTY(BlueprintReadOnly, Category = "Aim")
	float AimYaw = 0.f;

	/** Rotation a appliquer a CHAQUE os de colonne (AimYaw divise par 5) */
	UPROPERTY(BlueprintReadOnly, Category = "Aim")
	float SpineTwistYaw = 0.f;

	/** Torsion maximale du haut du corps (deg) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Aim", meta = (ClampMin = "0", ClampMax = "180"))
	float MaxSpineTwist = 60.f;

	/** Vitesse de lissage de la rotation du haut du corps */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Aim", meta = (ClampMin = "0"))
	float AimInterpSpeed = 8.f;

private:
	TWeakObjectPtr<UMMTrajectoryComponent> TrajectoryComponent;
};