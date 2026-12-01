// Fill out your copyright notice in the Description page of Project Settings.


#include "ToolInterface.h"
#include "Components/Button.h"

void UToolInterface::AbrirWidget()
{
	SetVisibility(ESlateVisibility::Visible);
}
void UToolInterface::CerrarWidget()
{
	SetVisibility(ESlateVisibility::Hidden);
}

void UToolInterface::ResetLevelCaller()
{
}

void UToolInterface::GodMode()
{
}