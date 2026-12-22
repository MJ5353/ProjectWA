#pragma once

#include "CoreMinimal.h"
#include "Character/WACharacter.h"
#include "WAHero.generated.h"

// ==================================================

class UWAHeroWireComponent;

UCLASS()
class PROJECTWA_API AWAHero : public AWACharacter
{
	GENERATED_BODY()

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MJ - Component")
	TObjectPtr<UWAHeroWireComponent> WireComponent;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MJ - Setting")
	UInputAction* WireAction;
	
public:
	AWAHero(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
	
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
};
