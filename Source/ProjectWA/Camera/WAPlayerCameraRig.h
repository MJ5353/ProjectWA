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

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MJ - Setting", meta = (ClampMin = "0.1"))
	float CollisionCheckRadius = 12.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MJ - Setting", meta = (ClampMin = "0"))
	float SafetyMargin = 10.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MJ - Setting", meta = (ClampMin = "0.1"))
	float InterpSpeedHit = 20.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MJ - Setting", meta = (ClampMin = "0.1"))
	float InterpSpeedRecover = 6.f;

	UPROPERTY(Transient, VisibleInstanceOnly, BlueprintReadOnly, Category = "MJ - Runtime")
	float CurrentCameraDistance = -1.f;
	
public:
	AWAPlayerCameraRig(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

protected:
	virtual void BeginPlay() override;
	virtual void CalcCamera(float DeltaTime, struct FMinimalViewInfo& OutResult) override;

public:
	virtual void Tick(float DeltaTime) override;

protected:
	bool CheckCamCollision(const FVector& Start, const FVector& End, const APawn* TargetPawn, FHitResult* OutHit) const;
};
