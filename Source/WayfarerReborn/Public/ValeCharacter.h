#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "ValeCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UInputAction;
class UInputMappingContext;
class UValeMovementConfig;

/** Native locomotion. A child Blueprint supplies mesh, AnimBP, input and tuning assets. */
UCLASS(Blueprintable)
class WAYFARERREBORN_API AValeCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    AValeCharacter();
    virtual void Tick(float DeltaSeconds) override;
    virtual void PawnClientRestart() override;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera") TObjectPtr<USpringArmComponent> CameraBoom;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera") TObjectPtr<UCameraComponent> FollowCamera;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Tuning") TObjectPtr<UValeMovementConfig> MovementConfig;
    UPROPERTY(EditDefaultsOnly, Category="Input") TObjectPtr<UInputMappingContext> DefaultMapping;
    UPROPERTY(EditDefaultsOnly, Category="Input") TObjectPtr<UInputMappingContext> MouseMapping;
    UPROPERTY(EditDefaultsOnly, Category="Input") TObjectPtr<UInputMappingContext> RunMapping;
    UPROPERTY(EditDefaultsOnly, Category="Input") TObjectPtr<UInputAction> MoveAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") TObjectPtr<UInputAction> LookAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") TObjectPtr<UInputAction> MouseLookAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") TObjectPtr<UInputAction> JumpAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") TObjectPtr<UInputAction> RunAction;
    UFUNCTION(BlueprintCallable, Category="Locomotion") void SetRunning(bool bEnabled);
    UFUNCTION(BlueprintPure, Category="Locomotion") bool IsRunning() const { return bRunning; }
protected:
    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(UInputComponent* Input) override;
private:
    bool bRunning = false;
    void Move(const FInputActionValue& Value);
    void Look(const FInputActionValue& Value);
    void LookGamepad(const FInputActionValue& Value);
    void StartRun();
    void StopRun();
    void AddMappings();
};
