// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ToolInterface.generated.h"


/**
 *
 */
UCLASS()
class GUERRAENLACODINAV2_API UToolInterface : public UUserWidget
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable)
	void ResetLevelCaller();
	UFUNCTION(BlueprintCallable)
	void CerrarWidget();
	UFUNCTION(BlueprintCallable)
	void AbrirWidget();
	UFUNCTION(BlueprintCallable)
	void GodMode();

};
