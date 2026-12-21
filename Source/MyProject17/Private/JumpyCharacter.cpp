#include "JumpyCharacter.h"
#include "EnhancedInputComponent.h"
#include "Engine/Engine.h"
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

	UCharacterMovementComponent* Movement = GetCharacterMovement();

	if (bIsJetpackActive)
	{
		Movement->Velocity.Z = FMath::FInterpConstantTo(Movement->Velocity.Z, JetpackRiseSpeed, DeltaTime, JetpackAcceleration);

		RemainingJetpackTime = FMath::Max(0.f, RemainingJetpackTime - DeltaTime);
		if (RemainingJetpackTime <= 0.f)
		{
			StopJetpack();
		}
	}
	else if (!Movement->IsFalling())
	{
		// En el suelo se recarga poco a poco; en el aire no
		RemainingJetpackTime = FMath::Min(MaxJetpackTime, RemainingJetpackTime + MaxJetpackTime / JetpackRechargeTime * DeltaTime);
	}

	ShowJetpackDebug();
}

void AJumpyCharacter::ShowJetpackDebug() const
{
	if (!GEngine || !IsPlayerControlled())
	{
		return;
	}

	const float Battery = MaxJetpackTime > 0.f ? RemainingJetpackTime / MaxJetpackTime * 100.f : 0.f;

	FString Cooldown;
	if (RemainingJetpackTime >= MaxJetpackTime)
	{
		Cooldown = TEXT("carregat");
	}
	else if (GetCharacterMovement()->IsFalling())
	{
		Cooldown = TEXT("es recarrega en tocar terra");
	}
	else
	{
		const float SecondsLeft = (MaxJetpackTime - RemainingJetpackTime) / MaxJetpackTime * JetpackRechargeTime;
		Cooldown = FString::Printf(TEXT("%.1f s per estar carregat"), SecondsLeft);
	}

	// Claves fijas: cada frame se sustituye el mismo mensaje en vez de apilar uno nuevo
	GEngine->AddOnScreenDebugMessage(1, 0.5f, FColor::Cyan, FString::Printf(TEXT("Bateria del jetpack: %.0f%%"), Battery));
	GEngine->AddOnScreenDebugMessage(2, 0.5f, FColor::Yellow, FString::Printf(TEXT("Temps de rec\u00E0rrega: %s"), *Cooldown));
}

void AJumpyCharacter::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);

	// La recarga la hace Tick mientras está en el suelo
	StopJetpack();
}
