// UGroundDetectorComponent.h
#pragma once
#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "UGroundDetectorComponent.generated.h"

UCLASS(ClassGroup = (Player), meta = (BlueprintSpawnableComponent))
class TEST_API UGroundDetectorComponent : public USceneComponent
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, Category = "Ground") FVector BoxExtent = FVector(40, 40, 20);
    UPROPERTY(EditAnywhere, Category = "Ground") float   DistanceToGround = 50.f;
    UPROPERTY(EditAnywhere, Category = "Ground") TEnumAsByte<ECollisionChannel> TraceChannel = ECC_Visibility;

    UFUNCTION(BlueprintPure) bool IsGrounded() const;
};
