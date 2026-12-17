#include "Interaction/InteractionComponent.h"
#include "Interaction/Interactable.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "TimerManager.h"

UInteractionComponent::UInteractionComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UInteractionComponent::BeginPlay()
{
	Super::BeginPlay();

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(FocusTimer, this, &UInteractionComponent::UpdateFocus, FocusUpdateInterval, true);
	}
}

void UInteractionComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(FocusTimer);
	}
	Super::EndPlay(EndPlayReason);
}

void UInteractionComponent::UpdateFocus()
{
	AActor* Owner = GetOwner();
	UWorld* World = GetWorld();
	if (!Owner || !World)
	{
		return;
	}

	FVector ViewLocation;
	FRotator ViewRotation;
	Owner->GetActorEyesViewPoint(ViewLocation, ViewRotation);

	FCollisionQueryParams Params(SCENE_QUERY_STAT(Interaction), false, Owner);
	FHitResult Hit;
	const FVector End = ViewLocation + ViewRotation.Vector() * InteractionDistance;

	AActor* NewFocus = nullptr;
	if (World->LineTraceSingleByChannel(Hit, ViewLocation, End, TraceChannel, Params))
	{
		AActor* HitActor = Hit.GetActor();
		if (HitActor && HitActor->Implements<UInteractable>() && IInteractable::Execute_CanInteract(HitActor, Owner))
		{
			NewFocus = HitActor;
		}
	}

	SetFocus(NewFocus);
}

void UInteractionComponent::SetFocus(AActor* NewFocus)
{
	if (FocusedActor.Get() == NewFocus)
	{
		return;
	}

	FocusedActor = NewFocus;

	const FText Prompt = NewFocus ? IInteractable::Execute_GetInteractionPrompt(NewFocus, GetOwner()) : FText::GetEmpty();
	OnFocusChanged.Broadcast(NewFocus, Prompt);
}

bool UInteractionComponent::TryInteract()
{
	// Look again right now so the answer matches what the player sees this frame.
	UpdateFocus();

	AActor* Target = FocusedActor.Get();
	if (!Target)
	{
		return false;
	}

	IInteractable::Execute_Interact(Target, GetOwner());
	return true;
}
