#include "Player/SilicateCharacter.h"
#include "Player/SilicateInputConfig.h"
#include "Interaction/InteractionComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Engine/LocalPlayer.h"

ASilicateCharacter::ASilicateCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	GetCapsuleComponent()->InitCapsuleSize(34.f, 88.f);
	BaseEyeHeight = 74.f;

	// The body follows where the player looks; the camera uses the controller's rotation.
	bUseControllerRotationYaw = true;
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;

	FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
	FirstPersonCamera->SetRelativeLocation(FVector(0.f, 0.f, BaseEyeHeight));
	FirstPersonCamera->bUsePawnControlRotation = true;

	Interaction = CreateDefaultSubobject<UInteractionComponent>(TEXT("Interaction"));

	UCharacterMovementComponent* Movement = GetCharacterMovement();
	Movement->MaxWalkSpeed = 450.f;
	Movement->JumpZVelocity = 420.f;
	Movement->AirControl = 0.3f;
	Movement->BrakingDecelerationWalking = 2000.f;
	JumpMaxCount = 1;
}

USilicateInputConfig* ASilicateCharacter::GetInputConfig()
{
	if (InputConfigOverride)
	{
		return InputConfigOverride;
	}
	if (!DefaultInputConfig)
	{
		DefaultInputConfig = USilicateInputConfig::CreateDefault(this);
	}
	return DefaultInputConfig;
}

void ASilicateCharacter::PawnClientRestart()
{
	Super::PawnClientRestart();

	// Activates the key bindings for the local player who now controls this character.
	if (const APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (const ULocalPlayer* LocalPlayer = PC->GetLocalPlayer())
		{
			if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
			{
				Subsystem->ClearAllMappings();
				Subsystem->AddMappingContext(GetInputConfig()->MappingContext, 0);
			}
		}
	}
}

void ASilicateCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!ensureMsgf(Input, TEXT("Silicate needs the Enhanced Input component (see Config/DefaultInput.ini).")))
	{
		return;
	}

	const USilicateInputConfig* Config = GetInputConfig();
	Input->BindAction(Config->MoveAction, ETriggerEvent::Triggered, this, &ASilicateCharacter::OnMove);
	Input->BindAction(Config->LookAction, ETriggerEvent::Triggered, this, &ASilicateCharacter::OnLook);
	Input->BindAction(Config->JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
	Input->BindAction(Config->JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
	Input->BindAction(Config->InteractAction, ETriggerEvent::Started, this, &ASilicateCharacter::OnInteract);
}

void ASilicateCharacter::OnMove(const FInputActionValue& Value)
{
	MoveInput(Value.Get<FVector2D>());
}

void ASilicateCharacter::OnLook(const FInputActionValue& Value)
{
	LookInput(Value.Get<FVector2D>());
}

void ASilicateCharacter::OnInteract()
{
	Interaction->TryInteract();
}

void ASilicateCharacter::MoveInput(FVector2D Axis)
{
	if (!Controller)
	{
		return;
	}

	// Move relative to where the player faces, ignoring pitch.
	const FRotator YawRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);
	AddMovementInput(YawRotation.RotateVector(FVector::ForwardVector), Axis.Y);
	AddMovementInput(YawRotation.RotateVector(FVector::RightVector), Axis.X);
}

void ASilicateCharacter::LookInput(FVector2D Axis)
{
	AddControllerYawInput(Axis.X);
	AddControllerPitchInput(Axis.Y);
}
