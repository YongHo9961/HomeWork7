// Fill out your copyright notice in the Description page of Project Settings.


#include "HomeWorkPawn.h"
#include "HomeWorkPlayerController.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/CapsuleComponent.h"



// Sets default values
AHomeWorkPawn::AHomeWorkPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
	SetRootComponent(CapsuleComp);
	CapsuleComp->SetSimulatePhysics(false);

	SkeletalMeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Skeletal Mesh"));
	SkeletalMeshComp->SetupAttachment(CapsuleComp);
	SkeletalMeshComp->SetSimulatePhysics(false);

	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArmComp->SetupAttachment(SkeletalMeshComp);
	SpringArmComp->TargetArmLength = 300.0f;
	SpringArmComp->bUsePawnControlRotation = false;

	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	CameraComp->SetupAttachment(SpringArmComp, USpringArmComponent::SocketName);
	CameraComp->bUsePawnControlRotation = false;


	static ConstructorHelpers::FObjectFinder<USkeletalMesh> MeshAsset(TEXT("/Script/Engine.SkeletalMesh'/Game/Drone_Scavenger/SK/SK_Drone_Scavenger.SK_Drone_Scavenger'"));
	if (MeshAsset.Succeeded())
	{
		SkeletalMeshComp->SetSkeletalMesh(MeshAsset.Object);
	}

	static ConstructorHelpers::FObjectFinder<UMaterialInterface> MaterialAsset0(TEXT("/Script/Engine.MaterialInstanceConstant'/Game/Drone_Scavenger/Materials/MI_Drone_Scavenger_V1_02.MI_Drone_Scavenger_V1_02'"));
	if (MaterialAsset0.Succeeded())
	{
		SkeletalMeshComp->SetMaterial(0, MaterialAsset0.Object);
	}

	static ConstructorHelpers::FObjectFinder<UMaterialInterface> MaterialAsset1(TEXT("/Script/Engine.Material'/Game/Drone_Scavenger/Materials/M_Drone_Scavenger_V1_01.M_Drone_Scavenger_V1_01'"));
	if (MaterialAsset1.Succeeded())
	{
		SkeletalMeshComp->SetMaterial(1, MaterialAsset1.Object);
	}

}

// Called when the game starts or when spawned
void AHomeWorkPawn::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AHomeWorkPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AHomeWorkPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (AHomeWorkPlayerController* PC = Cast<AHomeWorkPlayerController>(GetController()))
		{
			if (PC->MoveAction)
			{
				EnhancedInput->BindAction(
					PC->MoveAction,
					ETriggerEvent::Triggered,
					this,
					&AHomeWorkPawn::Move
				);
			}

			if (PC->LookAction)
			{
				EnhancedInput->BindAction(
					PC->LookAction,
					ETriggerEvent::Triggered,
					this,
					&AHomeWorkPawn::Look
				);
			}

			if (PC->FlyAction)
			{
				EnhancedInput->BindAction(
					PC->FlyAction,
					ETriggerEvent::Triggered,
					this,
					&AHomeWorkPawn::Fly
				);
			}

			if (PC->LandAction)
			{
				EnhancedInput->BindAction(
					PC->LandAction,
					ETriggerEvent::Triggered,
					this,
					&AHomeWorkPawn::Land
				);
			}
		}
	}
}

void AHomeWorkPawn::Move(const FInputActionValue& value)
{
	if (!Controller) return;

	FVector2D MoveInput = value.Get<FVector2D>();
	float DeltaTime = GetWorld()->GetDeltaSeconds();
	FVector DeltaLocation = FVector(MoveInput.X, MoveInput.Y, 0.0f) * GroundSpeed * DeltaTime;
	AddActorLocalOffset(DeltaLocation,true);
}

void AHomeWorkPawn::Look(const FInputActionValue& value)
{
	if (!Controller) return;

	FVector2D LookInput = value.Get<FVector2D>();
	float DeltaTime = GetWorld()->GetDeltaSeconds();
	float NewYaw = LookInput.X * LookSpeed * DeltaTime;
	float NewPitch = -LookInput.Y * LookSpeed * DeltaTime;
	AddActorLocalRotation(FRotator(0.0f, NewYaw, 0.0f));
	FRotator DeltaRotation(NewPitch,0.0f, 0.0f);
	SpringArmComp->AddLocalRotation(DeltaRotation);
}

void AHomeWorkPawn::Fly(const FInputActionValue& value)
{
	float FlyInput = value.Get<float>();
	float DeltaTime = GetWorld()->GetDeltaSeconds();
	FVector DeltaLocation = FVector(0.0f, 0.0f, FlyInput) * FlySpeed * DeltaTime;
	AddActorLocalOffset(DeltaLocation,true);
}

void AHomeWorkPawn::Land(const FInputActionValue& value)
{
	float FlyInput = -value.Get<float>();
	float DeltaTime = GetWorld()->GetDeltaSeconds();
	FVector DeltaLocation = FVector(0.0f, 0.0f, FlyInput) * FlySpeed * DeltaTime;
	AddActorLocalOffset(DeltaLocation,true);
}
