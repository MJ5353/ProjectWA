#include "WAPlayerCameraRig.h"
#include "Camera/CameraComponent.h"

// ==================================================

AWAPlayerCameraRig::AWAPlayerCameraRig(const FObjectInitializer& ObjectInitializer)
{
	CameraComponent = CreateDefaultSubobject<UCameraComponent>("MJ - CameraComponent");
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
			
			const FVector Offset(-250.f, 80.f, 50.f);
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

