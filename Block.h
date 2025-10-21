// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Block.generated.h"

UCLASS()
class KEEPDIG_002_API ABlock : public AActor
{
	GENERATED_BODY()

	private:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* MeshComponent;

protected:
    // 이 블록이 참조할 데이터 테이블입니다. 에디터에서 설정할 수 있습니다.
    UPROPERTY(EditAnywhere, Category = "Config")
    UDataTable* MaterialDataTable;

    // 이 블록의 재질에 해당하는 데이터 테이블의 '행 이름(Row Name)'입니다.
    // 에디터에서 'Wood', 'Stone' 등으로 직접 지정해줍니다.
    UPROPERTY(EditAnywhere, Category = "Config")
    FName MaterialDataTableRowName;

public:

	ABlock();

    /** 이 블록의 재질 속성을 데이터 테이블에서 찾아 반환합니다. */
    FMaterialProperties GetMaterialProperties() const;
};


    