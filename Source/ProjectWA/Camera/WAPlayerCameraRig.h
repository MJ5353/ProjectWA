#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WAPlayerCameraRig.generated.h"

class UCurveVector;
class UCameraComponent;

// ==================================================

UCLASS()
class PROJECTWA_API AWAPlayerCameraRig : public AActor
{
	GENERATED_BODY()

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MJ - Component")
	TObjectPtr<UCameraComponent> CameraComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MJ - Setting")
	TObjectPtr<UCurveVector> CamOffsetCurve;
	
public:
	AWAPlayerCameraRig(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

protected:
	virtual void BeginPlay() override;
	virtual void CalcCamera(float DeltaTime, struct FMinimalViewInfo& OutResult) override;

public:
	virtual void Tick(float DeltaTime) override;
};
