#include "InventoryComponent.h"

UInventoryComponent::UInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UInventoryComponent::BeginPlay()
{
	Super::BeginPlay();
	Slots.SetNum(Capacity);

	for (const FInventorySlot& StartItem : StartingItems)
	{
		if (!StartItem.IsEmpty())
		{
			AddItem(StartItem.ItemData, StartItem.Quantity);
		}
	}
}

int UInventoryComponent::AddItem(UItemDataAsset* ItemToAdd, int Amount)
{
	if (ItemToAdd == nullptr || Amount <= 0) return Amount;

	int Remaining = Amount;
	int MaxStack = ItemToAdd->MaxStack;
	bool bChanged = false;

	// 1. Apilar en casillas con el mismo DataAsset
	for (FInventorySlot& Slot : Slots)
	{
		if (Slot.ItemData == ItemToAdd && Slot.Quantity < MaxStack)
		{
			int CanAdd = FMath::Min(Remaining, MaxStack - Slot.Quantity);
			Slot.Quantity += CanAdd;
			Remaining -= CanAdd;
			bChanged = true;

			if (Remaining <= 0) break;
		}
	}

	// 2. Buscar casillas vacías
	if (Remaining > 0)
	{
		for (FInventorySlot& Slot : Slots)
		{
			if (Slot.IsEmpty())
			{
				int CanAdd = FMath::Min(Remaining, MaxStack);
				Slot.ItemData = ItemToAdd;
				Slot.Quantity = CanAdd;
				Remaining -= CanAdd;
				bChanged = true;

				if (Remaining <= 0) break;
			}
		}
	}

	if (bChanged)
	{
		OnInventoryUpdated.Broadcast();
	}

	return Remaining;
}

bool UInventoryComponent::ConsumeFromSlot(int SlotIndex, int Amount)
{
	if (!Slots.IsValidIndex(SlotIndex) || Amount <= 0) return false;

	FInventorySlot& Slot = Slots[SlotIndex];
	if (Slot.Quantity < Amount) return false;

	Slot.Quantity -= Amount;
	if (Slot.Quantity <= 0)
	{
		Slot.ItemData = nullptr;
		Slot.Quantity = 0;
	}

	OnInventoryUpdated.Broadcast();
	return true;
}

int UInventoryComponent::GetTotalCount(UItemDataAsset* TargetItem) const
{
	if (TargetItem == nullptr) return 0;

	int Total = 0;
	for (const FInventorySlot& Slot : Slots)
	{
		if (Slot.ItemData == TargetItem)
		{
			Total += Slot.Quantity;
		}
	}
	return Total;
}

bool UInventoryComponent::SwapOrStackSlots(int FromIndex, int ToIndex)
{
	if (!Slots.IsValidIndex(FromIndex) || !Slots.IsValidIndex(ToIndex) || FromIndex == ToIndex)
	{
		return false;
	}

	FInventorySlot& SourceSlot = Slots[FromIndex];
	FInventorySlot& TargetSlot = Slots[ToIndex];

	if (SourceSlot.IsEmpty()) return false;

	int MaxStack = SourceSlot.ItemData->MaxStack;

	// Mismo DataAsset -> Apilar
	if (SourceSlot.ItemData == TargetSlot.ItemData && TargetSlot.Quantity < MaxStack)
	{
		int SpaceAvailable = MaxStack - TargetSlot.Quantity;
		int AmountToMove = FMath::Min(SourceSlot.Quantity, SpaceAvailable);

		TargetSlot.Quantity += AmountToMove;
		SourceSlot.Quantity -= AmountToMove;

		if (SourceSlot.Quantity <= 0)
		{
			SourceSlot.ItemData = nullptr;
			SourceSlot.Quantity = 0;
		}
	}
	// Distinto DataAsset o vacío -> Intercambiar
	else
	{
		Slots.Swap(FromIndex, ToIndex);
	}

	OnInventoryUpdated.Broadcast();
	return true;
}

FInventorySlot UInventoryComponent::DropFromSlot(int SlotIndex)
{
	FInventorySlot DroppedData;

	if (!Slots.IsValidIndex(SlotIndex) || Slots[SlotIndex].IsEmpty())
	{
		return DroppedData;
	}

	DroppedData = Slots[SlotIndex];

	Slots[SlotIndex].ItemData = nullptr;
	Slots[SlotIndex].Quantity = 0;

	OnInventoryUpdated.Broadcast();
	return DroppedData;
}

TArray<FInventorySlot> UInventoryComponent::ExtractAllItems()
{
	TArray<FInventorySlot> ExtractedItems;

	for (FInventorySlot& Slot : Slots)
	{
		if (!Slot.IsEmpty())
		{
			ExtractedItems.Add(Slot);
			Slot.ItemData = nullptr;
			Slot.Quantity = 0;
		}
	}

	if (ExtractedItems.Num() > 0)
	{
		OnInventoryUpdated.Broadcast();
	}

	return ExtractedItems;
}
