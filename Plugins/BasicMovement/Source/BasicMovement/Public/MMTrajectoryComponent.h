#pragma once

#include "CoreMinimal.h"
#include "CharacterTrajectoryComponent.h"
#include "MMTrajectoryComponent.generated.h"

/** Composant de trajectoire d'Epic, avec un acces public a la trajectoire */
UCLASS(Blueprintable, BlueprintType, meta = (BlueprintSpawnableComponent))
class BASICMOVEMENT_API UMMTrajectoryComponent : public UCharacterTrajectoryComponent
{
	GENERATED_BODY()

public:
	const FTransformTrajectory& GetTrajectory() const { return Trajectory; }
};