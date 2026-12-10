#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ItemDataAsset.generated.h"

UCLASS(BlueprintType)
class GUERRAENLACODINAV2_API UItemDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	// Nombre visible en la UI
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item Info")
	FText DisplayName;

	// Icono para la casilla del inventario
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item Info")
	UTexture2D* Icon = nullptr;

	// Cantidad máxima por casilla (1 para armas/armaduras, 99 para pociones/materiales)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item Info", meta = (ClampMin = "1"))
	int MaxStack = 99;

	// Clase del Actor físico que el System Drop instanciará en el suelo
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "World")
	TSubclassOf<AActor> PickupActorClass;
};
