// Fill out your copyright notice in the Description page of Project Settings.


#include "HomeWorkPlayerController.h"
#include "EnhancedInputSubsystems.h"

AHomeWorkPlayerController::AHomeWorkPlayerController()
	:InputMappingContext(nullptr),
	 MoveAction(nullptr),
	 LookAction(nullptr),
	 FlyAction(nullptr),
	 LandAction(nullptr)
{

}

void AHomeWorkPlayerController::BeginPlay()
{
	Super::BeginPlay();
	if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* SubSystem =
			LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			if (InputMappingContext)
			{
				SubSystem->AddMappingContext(InputMappingContext, 0);
			}
		}
	}
}
