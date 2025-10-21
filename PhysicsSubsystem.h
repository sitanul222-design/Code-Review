// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "PhysicsSubsystem.generated.h"

//class KEEPDIG_002_API UPhysicsSubsystem : public UGameInstanceSubsystem

USTRUCT(BlueprintType)
struct FMaterialProperties
{
    GENERATED_BODY()
    float Mass;
    float Hardness;
    // ... 기타 속성 ...
};

UCLASS()
class UPhysicsSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()
    public:
    // 두 물체의 충돌 결과를 시뮬레이션합니다.
    void ResolveCollision(AActor* Instigator, const FMaterialProperties& InstigatorProps, AActor* Recipient, const FMaterialProperties& RecipientProps, const FHitResult& Hit);
};
