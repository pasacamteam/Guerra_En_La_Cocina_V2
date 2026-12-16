// Fill out your copyright notice in the Description page of Project Settings.


#include "WorldItem.h"
#include "PlayerCharacter.h"
#include "InventoryComponent.h"

// Sets default values
AWorldItem::AWorldItem()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AWorldItem::BeginPlay()
{
	Super::BeginPlay();
	this->OnActorBeginOverlap.AddDynamic(this, &AWorldItem::OnBeginOverlap);
}

// Called every frame
void AWorldItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}



void AWorldItem::OnBeginOverlap(AActor* OverlappedActor, AActor* OtherActor) {
	APlayerCharacter* player = Cast<APlayerCharacter>(OtherActor);
	if (player) {
		UInventoryComponent* inventory = player->FindComponentByClass<UInventoryComponent>();
		if(inventory) {
			inventory->AddItem(ItemData, Quantity);
		}
		this->Destroy();
	}
	UE_LOG(LogTemp, Warning, TEXT("Collision with World Item"));
}