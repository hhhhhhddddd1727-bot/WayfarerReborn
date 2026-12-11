#include "ValeCharacter.h"
#include "ValeMovementConfig.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/PlayerController.h"
#include "Camera/PlayerCameraManager.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"

AValeCharacter::AValeCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    GetCapsuleComponent()->InitCapsuleSize(38.f, 92.f);
    bUseControllerRotationYaw = bUseControllerRotationPitch = bUseControllerRotationRoll = false;
    auto* Movement = GetCharacterMovement();
    Movement->bOrientRotationToMovement = true;
    Movement->RotationRate = FRotator(0, 540, 0);
    Movement->MaxWalkSpeed = 240.f;
    Movement->MaxAcceleration = 1400.f;
    Movement->BrakingDecelerationWalking = 1600.f;
    Movement->JumpZVelocity = 520.f;
    Movement->AirControl = .3f;
    Movement->MinAnalogWalkSpeed = 20.f;
    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 340.f;
    CameraBoom->SocketOffset = FVector(0, 38, 65);
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->bDoCollisionTest = true;
    CameraBoom->ProbeSize = 16.f;
    CameraBoom->bEnableCameraLag = true;
    CameraBoom->CameraLagSpeed = 12.f;
    CameraBoom->CameraLagMaxDistance = 60.f;
    CameraBoom->bUseCameraLagSubstepping = true;
    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->FieldOfView = 80.f;
    GetMesh()->SetRelativeLocation(FVector(0, 0, -92));
    GetMesh()->SetRelativeRotation(FRotator(0, -90, 0));
    GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AValeCharacter::BeginPlay()
{
    Super::BeginPlay();
    if (MovementConfig)
    {
        auto* M = GetCharacterMovement();
        M->MaxWalkSpeed = MovementConfig->WalkSpeed;
        M->MaxAcceleration = MovementConfig->Acceleration;
        M->BrakingDecelerationWalking = MovementConfig->Braking;
        M->JumpZVelocity = MovementConfig->JumpVelocity;
        M->AirControl = MovementConfig->AirControl;
        CameraBoom->TargetArmLength = MovementConfig->ArmLength;
        CameraBoom->CameraLagSpeed = MovementConfig->CameraLag;
        FollowCamera->FieldOfView = MovementConfig->FieldOfView;
    }
    AddMappings();
}
void AValeCharacter::PawnClientRestart() { Super::PawnClientRestart(); AddMappings(); }
void AValeCharacter::AddMappings()
{
    if (auto* PC = Cast<APlayerController>(Controller))
    {
        if (PC->PlayerCameraManager)
        {
            PC->PlayerCameraManager->ViewPitchMin = -65.f;
            PC->PlayerCameraManager->ViewPitchMax = 55.f;
        }
        if (auto* LP = PC->GetLocalPlayer())
            if (auto* S = LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
                for (auto* Mapping : { DefaultMapping.Get(), MouseMapping.Get(), RunMapping.Get() })
                    if (Mapping) S->AddMappingContext(Mapping, 0);
    }
}
void AValeCharacter::SetupPlayerInputComponent(UInputComponent* Input)
{
    Super::SetupPlayerInputComponent(Input);
    auto* E = CastChecked<UEnhancedInputComponent>(Input);
    if (MoveAction) E->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AValeCharacter::Move);
    if (LookAction) E->BindAction(LookAction, ETriggerEvent::Triggered, this, &AValeCharacter::LookGamepad);
    if (MouseLookAction) E->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AValeCharacter::Look);
    if (JumpAction) {
        E->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
        E->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
        E->BindAction(JumpAction, ETriggerEvent::Canceled, this, &ACharacter::StopJumping);
    }
    if (RunAction) {
        E->BindAction(RunAction, ETriggerEvent::Started, this, &AValeCharacter::StartRun);
        E->BindAction(RunAction, ETriggerEvent::Completed, this, &AValeCharacter::StopRun);
        E->BindAction(RunAction, ETriggerEvent::Canceled, this, &AValeCharacter::StopRun);
    }
}
void AValeCharacter::Move(const FInputActionValue& V)
{
    if (!Controller) return;
    const FVector2D Axes = V.Get<FVector2D>();
    const FRotationMatrix Yaw(FRotator(0, Controller->GetControlRotation().Yaw, 0));
    AddMovementInput(Yaw.GetUnitAxis(EAxis::X), Axes.Y);
    AddMovementInput(Yaw.GetUnitAxis(EAxis::Y), Axes.X);
}
void AValeCharacter::Look(const FInputActionValue& V)
{
    const FVector2D Axes = V.Get<FVector2D>();
    AddControllerYawInput(Axes.X);
    AddControllerPitchInput(Axes.Y);
}
void AValeCharacter::LookGamepad(const FInputActionValue& V)
{
    const FVector2D Axes = V.Get<FVector2D>() * 90.f * GetWorld()->GetDeltaSeconds();
    AddControllerYawInput(Axes.X);
    AddControllerPitchInput(Axes.Y);
}
void AValeCharacter::SetRunning(bool bEnabled) { bRunning = bEnabled; }
void AValeCharacter::StartRun() { SetRunning(true); }
void AValeCharacter::StopRun() { SetRunning(false); }
void AValeCharacter::Tick(float Dt)
{
    Super::Tick(Dt);
    const float Walk = MovementConfig ? MovementConfig->WalkSpeed : 240.f;
    const float Run = MovementConfig ? MovementConfig->RunSpeed : 560.f;
    auto* M = GetCharacterMovement();
    M->MaxWalkSpeed = FMath::FInterpTo(M->MaxWalkSpeed, bRunning ? Run : Walk, Dt, 7.f);
}
