#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "JumpyCharacter.generated.h"

class UInputAction;

/** Clase padre de BP_JumpyCharacter. Añade el jetpack; el resto (mover, saltar, animar) sigue en el Blueprint. */
UCLASS()
class MYPROJECT17_API AJumpyCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AJumpyCharacter();

	virtual void Tick(float DeltaTime) override;
	virtual void Landed(const FHitResult& Hit) override;

protected:
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	/** Tecla del jetpack */
	UPROPERTY(EditDefaultsOnly, Category = "Jetpack")
	UInputAction* JetpackAction;

	/** Segundos de uso con el depósito lleno */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jetpack", meta = (ClampMin = "0"))
	float MaxJetpackTime = 3.f;

	/** Velocidad de subida (cm/s) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jetpack", meta = (ClampMin = "0"))
	float JetpackRiseSpeed = 400.f;

	/** Con qué rapidez llega a la velocidad de subida (cm/s²) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jetpack", meta = (ClampMin = "0"))
	float JetpackAcceleration = 1500.f;

	/** Control horizontal mientras vuela (1 = total) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jetpack", meta = (ClampMin = "0", ClampMax = "1"))
	float JetpackAirControl = 1.f;

	/** Segundos que tarda en recargarse entera estando en el suelo */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jetpack", meta = (ClampMin = "0.01"))
	float JetpackRechargeTime = 1.5f;

	/** Tiempo que queda. Solo se recarga en el suelo */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Jetpack")
	float RemainingJetpackTime = 0.f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Jetpack")
	bool bIsJetpackActive = false;

	UFUNCTION(BlueprintCallable, Category = "Jetpack")
	void StartJetpack();

	UFUNCTION(BlueprintCallable, Category = "Jetpack")
	void StopJetpack();

private:
	/** Escribe arriba a la izquierda la batería y lo que falta para recargarla */
	void ShowJetpackDebug() const;

	// Valores normales del personaje, para devolverlos al parar el jetpack
	float DefaultGravityScale = 1.f;
	float DefaultAirControl = 0.f;
};
