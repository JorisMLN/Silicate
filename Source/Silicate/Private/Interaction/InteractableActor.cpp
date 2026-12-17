#include "Interaction/InteractableActor.h"
#include "Components/StaticMeshComponent.h"

AInteractableActor::AInteractableActor()
{
	PrimaryActorTick.bCanEverTick = false;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);

	// NSLOCTEXT: the default prompt is localizable; designers override it per instance.
	InteractionPrompt = NSLOCTEXT("Silicate", "DefaultInteractionPrompt", "Use");
}

bool AInteractableActor::CanInteract_Implementation(AActor* Interactor)
{
	return bInteractionEnabled;
}

FText AInteractableActor::GetInteractionPrompt_Implementation(AActor* Interactor)
{
	return InteractionPrompt;
}

void AInteractableActor::Interact_Implementation(AActor* Interactor)
{
	OnInteracted.Broadcast(Interactor);
	ReceiveInteracted(Interactor);
}
