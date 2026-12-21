#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "JumpyCharacter.generated.h"

class UInputAction;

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

	/*tecla del jetpack*/
	UPROPERTY(EditDefaultsOnly, Category = "Jetpack")
	UInputAction* JetpackAction;

	/*segons d'us amb diposit ple*/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jetpack", meta = (ClampMin = "0"))
	float MaxJetpackTime = 3.f;

	/*velocitat jetpack*/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jetpack", meta = (ClampMin = "0"))
	float JetpackRiseSpeed = 400.f;

	/*acceleracio jetpack*/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jetpack", meta = (ClampMin = "0"))
	float JetpackAcceleration = 1500.f;

	/*control horitzontal*/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jetpack", meta = (ClampMin = "0", ClampMax = "1"))
	float JetpackAirControl = 1.f;

	/*segons recarrega completa*/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jetpack", meta = (ClampMin = "0.01"))
	float JetpackRechargeTime = 1.5f;

	/*cooldown jetpack*/
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Jetpack")
	float RemainingJetpackTime = 0.f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Jetpack")
	bool bIsJetpackActive = false;

	UFUNCTION(BlueprintCallable, Category = "Jetpack")
	void StartJetpack();

	UFUNCTION(BlueprintCallable, Category = "Jetpack")
	void StopJetpack();

private:
	/*print bateria jetpack*/
	void ShowJetpackDebug() const;

	// valors normals del jumpycharacter per passar-li al jetpack
	float DefaultGravityScale = 1.f;
	float DefaultAirControl = 0.f;
};
