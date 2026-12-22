#include "WAPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "Blueprint/UserWidget.h"
#include "Camera/WAPlayerCameraRig.h"
#include "ProjectWA/ProjectWA.h"
#include "Widgets/Input/SVirtualJoystick.h"

// ==================================================

void AWAPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// 원격 플레이어의 터치 UI가 이 화면에 표시되지 않도록 한다.
	if (IsLocalPlayerController() && ShouldUseTouchControls())
	{
		MobileControlsWidget = CreateWidget<UUserWidget>(this, MobileControlsWidgetClass);

		if (MobileControlsWidget)
			MobileControlsWidget->AddToPlayerScreen(0);
		else
			UE_LOG(LogProjectWA, Error, TEXT("Could not spawn mobile controls widget."));
	}
}

void AWAPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (IsLocalPlayerController())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
				Subsystem->AddMappingContext(CurrentContext, 0);

			// 터치 조작과 충돌하는 입력 매핑은 터치 UI를 쓰지 않을 때만 추가한다.
			if (!ShouldUseTouchControls())
			{
				for (UInputMappingContext* CurrentContext : MobileExcludedMappingContexts)
					Subsystem->AddMappingContext(CurrentContext, 0);
			}
		}
	}
}

void AWAPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	
	if (!IsLocalPlayerController() || !InPawn) // 내 화면을 담당하는 컨트롤러인지 확인
		return;

	if (!IsValid(CameraRig)) // 중복 생성 방지
	{
		const FVector Location(0.f, 0.f, 300.f);
		const FRotator Rotation(-20.f, 0.f, 0.f);
		
		if (!CameraRigClass)
			return;
		
		// 생성
		CameraRig = GetWorld()->SpawnActor<AWAPlayerCameraRig>(CameraRigClass, Location, Rotation);
	}
	
	if (IsValid(CameraRig))
	{
		CameraRig->SetOwner(this);
		SetViewTarget(CameraRig);
	}
}

void AWAPlayerController::SetViewTarget(class AActor* NewViewTarget, FViewTargetTransitionParams TransitionParams)
{
	Super::SetViewTarget(NewViewTarget, TransitionParams);
}

AActor* AWAPlayerController::GetViewTarget() const
{
	return Super::GetViewTarget();
}

bool AWAPlayerController::ShouldUseTouchControls() const
{
	return SVirtualJoystick::ShouldDisplayTouchInterface() || bForceTouchControls;
}
