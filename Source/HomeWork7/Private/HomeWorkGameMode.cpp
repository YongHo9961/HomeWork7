// Fill out your copyright notice in the Description page of Project Settings.


#include "HomeWorkGameMode.h"
#include "HomeWorkPawn.h"
#include "HomeWorkPlayerController.h"

AHomeWorkGameMode::AHomeWorkGameMode()
{
	DefaultPawnClass = AHomeWorkPawn::StaticClass();
	PlayerControllerClass = AHomeWorkPlayerController::StaticClass();

}
