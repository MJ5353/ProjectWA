#include "WAHeroWireComponent.h"
#include "WAHero.h"

// ==================================================

UWAHeroWireComponent::UWAHeroWireComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UWAHeroWireComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UWAHeroWireComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	if (IsConnected)
		OnWireConnect();
}

void UWAHeroWireComponent::ConnectWire()
{
	AnchorPoint = FVector::ZeroVector;
	IsConnected = false;
	
	AWAHero* Hero = GetOwner<AWAHero>();
	if (!Hero)
		return;

	APlayerController* PC = Cast<APlayerController>(Hero->GetController());
	if (!PC)
		return;

	FVector Start;
	FRotator Rotation;
	PC->GetPlayerViewPoint(Start, Rotation);

	const FVector Direction = Rotation.Vector();
	const FVector End = Start + Direction * 5000.f;

	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(Hero);

	if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
	{
		AnchorPoint = Hit.ImpactPoint;
		IsConnected = true; 
	
		OnWireConnect();
	}
}

void UWAHeroWireComponent::ReleaseWire()
{
	AnchorPoint = FVector::ZeroVector;
	IsConnected = false;
}

void UWAHeroWireComponent::OnWireConnect()
{
	AActor* Owner = GetOwner();
	if (!Owner)
		return;
	
	const FVector Start = Owner->GetActorLocation();
	DrawDebugLine(GetWorld(), Start, AnchorPoint, FColor::Cyan, false, 0.f);
}

