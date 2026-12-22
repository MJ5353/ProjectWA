// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WAHeroWireComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PROJECTWA_API UWAHeroWireComponent : public UActorComponent
{
	GENERATED_BODY()

protected:
	FVector AnchorPoint;
	bool IsConnected;
	
public:
	UWAHeroWireComponent();

protected:
	virtual void BeginPlay() override;

public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	// input action
	virtual void ConnectWire();
	virtual void ReleaseWire();
	virtual void OnWireConnect();
};
