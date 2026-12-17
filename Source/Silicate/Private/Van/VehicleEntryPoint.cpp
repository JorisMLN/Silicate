#include "Van/VehicleEntryPoint.h"
#include "Components/BoxComponent.h"
#include "Engine/CollisionProfile.h"
#include "Components/SceneComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "InputAction.h"
#include "InputMappingContext.h"

namespace
{
	// Above the vehicle's own bindings, so the exit key always works while driving.
	constexpr int32 ExitMappingPriority = 10;
}

AVehicleEntryPoint::AVehicleEntryPoint()
{
	PrimaryActorTick.bCanEverTick = false;

	InteractionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("InteractionBox"));
	InteractionBox->SetBoxExtent(FVector(40.f, 40.f, 60.f));
	InteractionBox->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
	// Only the interaction trace sees it: the player still walks through.
	InteractionBox->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	InteractionBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	SetRootComponent(InteractionBox);

	ExitPoint = CreateDefaultSubobject<USceneComponent>(TEXT("ExitPoint"));
	ExitPoint->SetupAttachment(InteractionBox);
	ExitPoint->SetRelativeLocation(FVector(0.f, -120.f, 0.f));

	EnterPrompt = NSLOCTEXT("Silicate", "EnterVehiclePrompt", "Get in");
}

bool AVehicleEntryPoint::CanInteract_Implementation(AActor* Interactor)
{
	return Vehicle != nullptr && !IsOccupied();
}

FText AVehicleEntryPoint::GetInteractionPrompt_Implementation(AActor* Interactor)
{
	return EnterPrompt;
}

void AVehicleEntryPoint::Interact_Implementation(AActor* Interactor)
{
	ACharacter* Character = Cast<ACharacter>(Interactor);
	APlayerController* PC = Character ? Cast<APlayerController>(Character->GetController()) : nullptr;
	if (!Vehicle || !PC || IsOccupied())
	{
		return;
	}

	Occupant = Character;
	OccupantController = PC;

	// The body stays where it is, invisible and inert, until the player gets out.
	Character->SetActorHiddenInGame(true);
	Character->SetActorEnableCollision(false);
	Character->GetCharacterMovement()->DisableMovement();

	PC->Possess(Vehicle);
	StartListeningForExit(PC);

	OnVehicleEntered.Broadcast(Character);
}

void AVehicleEntryPoint::ExitVehicle()
{
	ACharacter* Character = Occupant.Get();
	APlayerController* PC = OccupantController.Get();
	if (!Character || !PC)
	{
		return;
	}

	StopListeningForExit(PC);

	const FTransform Exit = ExitPoint->GetComponentTransform();
	const FRotator Facing(0.f, Exit.Rotator().Yaw, 0.f);
	Character->SetActorLocationAndRotation(Exit.GetLocation(), Facing, false, nullptr, ETeleportType::TeleportPhysics);
	Character->SetActorHiddenInGame(false);
	Character->SetActorEnableCollision(true);
	Character->GetCharacterMovement()->SetMovementMode(MOVE_Falling);

	PC->Possess(Character);
	PC->SetControlRotation(Facing);

	Occupant.Reset();
	OccupantController.Reset();

	OnVehicleExited.Broadcast(Character);
}

void AVehicleEntryPoint::StartListeningForExit(APlayerController* PC)
{
	if (!ExitAction)
	{
		ExitAction = NewObject<UInputAction>(this, TEXT("IA_ExitVehicle"));
		ExitAction->ValueType = EInputActionValueType::Boolean;

		ExitContext = NewObject<UInputMappingContext>(this, TEXT("IMC_ExitVehicle"));
		ExitContext->MapKey(ExitAction, EKeys::E);
		ExitContext->MapKey(ExitAction, EKeys::Gamepad_FaceButton_Left);
	}

	// Lets this actor receive the player's input while they drive.
	EnableInput(PC);
	if (UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(InputComponent))
	{
		if (!bExitBound)
		{
			Input->BindAction(ExitAction, ETriggerEvent::Started, this, &AVehicleEntryPoint::OnExitPressed);
			bExitBound = true;
		}
	}

	if (const ULocalPlayer* LocalPlayer = PC->GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			Subsystem->AddMappingContext(ExitContext, ExitMappingPriority);
		}
	}
}

void AVehicleEntryPoint::StopListeningForExit(APlayerController* PC)
{
	if (const ULocalPlayer* LocalPlayer = PC->GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			Subsystem->RemoveMappingContext(ExitContext);
		}
	}
	DisableInput(PC);
}

void AVehicleEntryPoint::OnExitPressed(const FInputActionValue& Value)
{
	ExitVehicle();
}

void AVehicleEntryPoint::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (APlayerController* PC = OccupantController.Get())
	{
		StopListeningForExit(PC);
	}
	Super::EndPlay(EndPlayReason);
}
