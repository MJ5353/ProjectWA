#include "WAPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "Blueprint/UserWidget.h"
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

bool AWAPlayerController::ShouldUseTouchControls() const
{
	return SVirtualJoystick::ShouldDisplayTouchInterface() || bForceTouchControls;
}
