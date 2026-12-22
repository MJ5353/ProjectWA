#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "WAPlayerController.generated.h"

class AWAPlayerCameraRig;
class UInputMappingContext;
class UUserWidget;

// ==================================================

UCLASS(abstract)
class AWAPlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MJ - Setting")
	TArray<UInputMappingContext*> DefaultMappingContexts;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MJ - Setting")
	TArray<UInputMappingContext*> MobileExcludedMappingContexts;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MJ - Setting")
	TSubclassOf<UUserWidget> MobileControlsWidgetClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MJ - Setting")
	TSubclassOf<AWAPlayerCameraRig> CameraRigClass;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MJ - Component")
	TObjectPtr<UUserWidget> MobileControlsWidget;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "MJ - Public")
	bool bForceTouchControls = false; // 모바일 기기 없이도 터치 UI를 시험할 수 있다.
	
	UPROPERTY(Transient, VisibleInstanceOnly, BlueprintReadOnly, Category = "MJ - Runtime")
	TObjectPtr<AWAPlayerCameraRig> CameraRig;
	
	// ------------------------------------------------

	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	virtual void OnPossess(APawn* InPawn) override;
	
	// view
	virtual void SetViewTarget(class AActor* NewViewTarget, FViewTargetTransitionParams TransitionParams = FViewTargetTransitionParams()) override;
	virtual AActor* GetViewTarget() const override;
	
	bool ShouldUseTouchControls() const;
};
