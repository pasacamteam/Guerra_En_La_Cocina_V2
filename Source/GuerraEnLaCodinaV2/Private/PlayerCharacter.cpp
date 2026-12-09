// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter.h"
#include "HealthComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
APlayerCharacter::APlayerCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	HealthComponent = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComponent"));

}

// Called when the game starts or when spawned
void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	HealthComponent->OnDeath.AddDynamic(this, &APlayerCharacter::Die);
	
}

// Called every frame
void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	PlayerInputComponent->BindKey(EKeys::F, IE_Pressed, this, &APlayerCharacter::TakeDamageTest);
	PlayerInputComponent->BindKey(EKeys::W, IE_Pressed, this, &APlayerCharacter::MoveForward);
	PlayerInputComponent->BindKey(EKeys::S, IE_Pressed, this, &APlayerCharacter::MoveBackward);
	PlayerInputComponent->BindKey(EKeys::A, IE_Pressed, this, &APlayerCharacter::MoveLeft);
	PlayerInputComponent->BindKey(EKeys::D, IE_Pressed, this, &APlayerCharacter::MoveRight);


}

void APlayerCharacter::Die()
{
	UE_LOG(LogTemp, Warning, TEXT("ME MUERO"));
	Destroy();
}

void APlayerCharacter::TakeDamageTest()
{
	HealthComponent->TakeDamage(25.0f);
}
void APlayerCharacter::MoveForward()
{
	AddMovementInput(GetActorForwardVector(), 1.0f);
}

void APlayerCharacter::MoveRight()
{
	AddMovementInput(GetActorRightVector(), 1.0f);
}

void APlayerCharacter::MoveBackward()
{
	AddMovementInput(GetActorForwardVector(), -1.0f);	
}

void APlayerCharacter::MoveLeft()
{
	AddMovementInput(GetActorRightVector(), -1.0f);
}

