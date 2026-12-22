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
			SetActorLocationAndRotation(Pivot + RotatedOffset, Rotation);
		}
	}
	
	Super::CalcCamera(DeltaTime, OutResult);
}

void AWAPlayerCameraRig::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

