#include "WAHero.h"
#include "EnhancedInputComponent.h"
#include "WAHeroWireComponent.h"

// ==================================================

AWAHero::AWAHero(const FObjectInitializer& ObjectInitializer)
{
	WireComponent = CreateDefaultSubobject<UWAHeroWireComponent>(" MJ - HeroWireComponent");
}

void AWAHero::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(WireAction, ETriggerEvent::Started, WireComponent.Get(), &UWAHeroWireComponent::ConnectWire);
		EnhancedInputComponent->BindAction(WireAction, ETriggerEvent::Completed, WireComponent.Get(), &UWAHeroWireComponent::ReleaseWire);
		EnhancedInputComponent->BindAction(WireAction, ETriggerEvent::Canceled, WireComponent.Get(), &UWAHeroWireComponent::ReleaseWire);
	}
}
