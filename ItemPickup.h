// ItemPickup.h

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ItemPickup.generated.h" // .h 파일의 마지막 include여야 함

class USphereComponent;
class UStaticMeshComponent;

UCLASS() // 이 클래스를 언리얼 엔진에 노출시킵니다.
class KEEPDIG_002_API AItemPickup : public AActor
{
    GENERATED_BODY() // 언리얼 필수 매크로

    public:
    AItemPickup();

protected:

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    USphereComponent* SphereComponent; // 구체 충돌 컴포넌트를 가리킬 포인터 변수

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    UStaticMeshComponent* MeshComponent; // 3D 모델을 표시할 컴포넌트를 가리킬 포인터 변수
};
