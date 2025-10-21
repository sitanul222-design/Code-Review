#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "BlockData.generated.h"

class AItemPickup;

USTRUCT(BlueprintType)
// KEEPDIG_002_API 를 여기서 삭제했습니다.
struct FBlockData : public FTableRowBase
{
    GENERATED_BODY()

    public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Gameplay")
    TSubclassOf<AItemPickup> ItemToDrop;

    // ---== 물리적 속성 (Physical Properties) ==---
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Physics")
    float Mass = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Physics")
    float Density = 2700.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Physics")
    float Hardness = 70.0e6f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Physics", meta = (ClampMin = "0.0", ClampMax = "1.0"))
    float Restitution = 0.3f;
};