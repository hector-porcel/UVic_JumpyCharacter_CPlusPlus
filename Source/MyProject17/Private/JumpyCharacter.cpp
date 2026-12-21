#include "JumpyCharacter.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

AJumpyCharacter::AJumpyCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AJumpyCharacter::BeginPlay()
{
	// Antes del Super, que ejecuta el BeginPlay del Blueprint
	RemainingJetpackTime = MaxJetpackTime;
	Super::BeginPlay();
}

void AJumpyCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (Input && JetpackAction)
	{
		Input->BindAction(JetpackAction, ETriggerEvent::Started, this, &AJumpyCharacter::StartJetpack);
		Input->BindAction(JetpackAction, ETriggerEvent::Completed, this, &AJumpyCharacter::StopJetpack);
		Input->BindAction(JetpackAction, ETriggerEvent::Canceled, this, &AJumpyCharacter::StopJetpack);
	}
}

void AJumpyCharacter::StartJetpack()
{
	if (bIsJetpackActive || RemainingJetpackTime <= 0.f)
	{
		return;
	}

	UCharacterMovementComponent* Movement = GetCharacterMovement();
	DefaultGravityScale = Movement->GravityScale;
	DefaultAirControl = Movement->AirControl;

	Movement->GravityScale = 0.f;
	Movement->AirControl = JetpackAirControl;
	// Estar "cayendo" despega al personaje del suelo y mantiene las animaciones de salto
	Movement->SetMovementMode(MOVE_Falling);

	bIsJetpackActive = true;
}

void AJumpyCharacter::StopJetpack()
{
	if (!bIsJetpackActive)
	{
		return;
	}

	bIsJetpackActive = false;
	GetCharacterMovement()->GravityScale = DefaultGravityScale;
	GetCharacterMovement()->AirControl = DefaultAirControl;
}

void AJumpyCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bIsJetpackActive)
	{
		return;
	}

	FVector& Velocity = GetCharacterMovement()->Velocity;
	Velocity.Z = FMath::FInterpConstantTo(Velocity.Z, JetpackRiseSpeed, DeltaTime, JetpackAcceleration);

	RemainingJetpackTime = FMath::Max(0.f, RemainingJetpackTime - DeltaTime);
	if (RemainingJetpackTime <= 0.f)
	{
		StopJetpack();
	}
}

void AJumpyCharacter::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);

	StopJetpack();
	RemainingJetpackTime = MaxJetpackTime;
}
