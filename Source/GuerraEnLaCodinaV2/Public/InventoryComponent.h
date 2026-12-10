#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ItemDataAsset.h" // Incluimos el padre DataAsset
#include "InventoryComponent.generated.h"

USTRUCT(BlueprintType)
struct FInventorySlot
{
	GENERATED_BODY()

	// Referencia al DataAsset
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	UItemDataAsset* ItemData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	int Quantity = 0;

	bool IsEmpty() const { return ItemData == nullptr || Quantity <= 0; }
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInventoryUpdated);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class GUERRAENLACODINAV2_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UInventoryComponent();

	/// <summary>
	/// La capacidad máxima del inventario
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	int Capacity = 20;

	/// <summary>
	/// Los items con los que el inventario empieza, se agregan al inicio del juego
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	TArray<FInventorySlot> StartingItems;
	
	/// <summary>
	/// Las casillas del inventario
	/// </summary>
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
	TArray<FInventorySlot> Slots;

	/// <summary>
	/// Se llama cuando se actualiza el inventario
	/// </summary>
	UPROPERTY(BlueprintAssignable, Category = "Inventory")
	FOnInventoryUpdated OnInventoryUpdated;




	// Funciones de inventario
	/// <summary>
	/// agrega un item al inventario, si hay espacio y el item es apilable, se apila en la casilla correspondiente
	/// Si no hay espacio, devuelve la cantidad que no se pudo agregar
	/// </summary>
	/// <param name="ItemToAdd">El item a agregar</param>
	/// <param name="Amount">La cantidad del item a agregar</param>
	/// <returns>Retorna la cantidad sobrante que no se pudo agregar en el inventario</returns>
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	int AddItem(UItemDataAsset* ItemToAdd, int Amount);

	/// <summary>
	/// consume una cantidad de un item de una casilla del inventario
	/// </summary>
	/// <param name="SlotIndex">El índice de la casilla</param>
	/// <param name="Amount">La cantidad a consumir</param>
	/// <returns>true si se consumió la cantidad especificada, false en caso contrario</returns>
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool ConsumeFromSlot(int SlotIndex, int Amount);

	/// <summary>
	/// obtiene la cantidad total de un item en el inventario
	/// </summary>
	/// <param name="TargetItem">El item a buscar</param>
	/// <returns>La cantidad total del item en el inventario</returns>
	UFUNCTION(BlueprintPure, Category = "Inventory")
	int GetTotalCount(UItemDataAsset* TargetItem) const;

	/// <summary>
	/// intercambia o apila los items de dos casillas del inventario. Si ambos items son del mismo tipo y apilables,
	/// se apilan en la casilla de destino, si no, se intercambian los items entre las casillas
	/// </summary>
	/// <param name="FromIndex">El índice de la casilla de origen</param>
	/// <param name="ToIndex">El índice de la casilla de destino</param>
	/// <returns>true si se realizó la operación correctamente, false en caso contrario</returns>
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool SwapOrStackSlots(int FromIndex, int ToIndex);

	/// <summary>
	/// elimina una cantidad de un item de una casilla del inventario y lo devuelve.
	/// </summary>
	/// <param name="SlotIndex">El índice de la casilla</param>
	/// <returns>El item eliminado de la casilla</returns>
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	FInventorySlot DropFromSlot(int SlotIndex);

	/// <summary>
	/// extrae todos los items del inventario y los devuelve.
	/// </summary>
	/// <returns>Un array con todos los items del inventario</returns>
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	TArray<FInventorySlot> ExtractAllItems();

protected:
	virtual void BeginPlay() override;
};
