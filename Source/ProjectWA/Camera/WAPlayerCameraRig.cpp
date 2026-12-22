#include "WAPlayerCameraRig.h"
#include "Camera/CameraComponent.h"
#include "Curves/CurveVector.h"

// ==================================================

AWAPlayerCameraRig::AWAPlayerCameraRig(const FObjectInitializer& ObjectInitializer)
{
	CameraComponent = CreateDefaultSubobject<UCameraComponent>("CameraComponent");
	SetRootComponent(CameraComponent);
}

void AWAPlayerCameraRig::BeginPlay()
{
	Super::BeginPlay();
}

void AWAPlayerCameraRig::CalcCamera(float DeltaTime, struct FMinimalViewInfo& OutResult)
{
	if (APlayerController* PC = GetOwner<APlayerController>())
	{
		if (APawn* TargetPawn = PC->GetPawn())
		{
			const FVector Pivot = TargetPawn->GetPawnViewLocation();
			const FRotator Rotation = TargetPawn->GetViewRotation();
			const float Pitch = FRotator::NormalizeAxis(Rotation.Pitch); // 회전각을 -180° 초과, 180° 이하의 범위로 변환

			FVector Offset(-300.f, 100.f, 30.f);
			if (IsValid(CamOffsetCurve))
				Offset = CamOffsetCurve->GetVectorValue(Pitch);

			const FVector RotatedOffset = Rotation.RotateVector(Offset); // offset을 rotation만큼 회전
			const FVector Start = Pivot;
			const FVector End = Pivot + RotatedOffset;

			FHitResult Hit;
			const bool bHit = CheckCamCollision(Start, End, TargetPawn, &Hit);
			const FVector Direction = RotatedOffset.GetSafeNormal(); // camera를 향하는 방향
			
			const float MaxDistance = bHit ? Hit.Distance : RotatedOffset.Size();
			float TargetDistance = MaxDistance;
			
			if (bHit)
				TargetDistance = FMath::Max(Hit.Distance - SafetyMargin, 0.f); // 충돌한 경우 거리 게산
			
			if (CurrentCameraDistance < 0.f)
				CurrentCameraDistance = TargetDistance;
			
			const float InterpSpeed = TargetDistance < CurrentCameraDistance ? InterpSpeedHit : InterpSpeedRecover;
			CurrentCameraDistance = FMath::FInterpTo(CurrentCameraDistance, TargetDistance, DeltaTime, InterpSpeed);
			CurrentCameraDistance = FMath::Min(CurrentCameraDistance, MaxDistance);

			FVector CamLocation = Pivot + Direction * CurrentCameraDistance;
			SetActorLocationAndRotation(CamLocation, Rotation);
		}
	}

	Super::CalcCamera(DeltaTime, OutResult);
}

void AWAPlayerCameraRig::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

bool AWAPlayerCameraRig::CheckCamCollision(const FVector& Start, const FVector& End, const APawn* TargetPawn, FHitResult* OutHit) const
{
	if (!OutHit || !GetWorld())
		return false;

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(TargetPawn);
	Params.AddIgnoredActor(this);

	bool bHit = GetWorld()->SweepSingleByChannel(*OutHit, Start, End, FQuat::Identity, ECC_Camera, FCollisionShape::MakeSphere(CollisionCheckRadius), Params);

#if !UE_BUILD_SHIPPING
	if (bHit)
	{
		DrawDebugSphere(GetWorld(), OutHit->Location, CollisionCheckRadius, 16, FColor::Red);
		DrawDebugLine(GetWorld(), Start, OutHit->Location, FColor::Red);
	}
	else
	{
		DrawDebugLine(GetWorld(), Start, End, FColor::Green);
	}
#endif

	return bHit;
}
