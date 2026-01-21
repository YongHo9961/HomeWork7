// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "HomeWorkPawn.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UCapsuleComponent;
struct FInputActionValue;

UCLASS()
class HOMEWORK7_API AHomeWorkPawn : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	AHomeWorkPawn();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "HomeWorkPawn|Components")
	UCapsuleComponent* CapsuleComp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HomeWorkPawn|Components")
	USkeletalMeshComponent* SkeletalMeshComp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HomeWorkPawn|Components")
	USpringArmComponent* SpringArmComp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HomeWorkPawn|Components")
	UCameraComponent* CameraComp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HomeWorkPawn|InputValue")
	float GroundSpeed = 300.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HomeWorkPawn|InputValue")
	float FlySpeed = 200.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HomeWorkPawn|InputValue")
	float LookSpeed = 200.0f;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void Move(const FInputActionValue& value);

	void Look(const FInputActionValue& value);

	void Fly(const FInputActionValue& value);

	void Land(const FInputActionValue& value);
	

};
