#pragma once
#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ValeMovementConfig.generated.h"

/** Designer-owned locomotion and camera tuning; distances in cm, speeds in cm/s. */
UCLASS(BlueprintType)
class WAYFARERREBORN_API UValeMovementConfig : public UDataAsset
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Locomotion", meta=(ClampMin="1")) float WalkSpeed = 240.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Locomotion", meta=(ClampMin="1")) float RunSpeed = 560.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Locomotion", meta=(ClampMin="1")) float Acceleration = 1400.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Locomotion", meta=(ClampMin="1")) float Braking = 1600.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Locomotion", meta=(ClampMin="1")) float JumpVelocity = 520.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Locomotion", meta=(ClampMin="0",ClampMax="1")) float AirControl = .3f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Camera", meta=(ClampMin="100",ClampMax="600")) float ArmLength = 340.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Camera", meta=(ClampMin="1")) float CameraLag = 12.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Camera", meta=(ClampMin="60",ClampMax="110")) float FieldOfView = 80.f;
};
