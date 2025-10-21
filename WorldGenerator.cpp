// Fill out your copyright notice in the Description page of Project Settings.


#include "WorldGenerator.h"
#include "Block.h"

// Sets default values
AWorldGenerator::AWorldGenerator()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AWorldGenerator::BeginPlay()
{
	Super::BeginPlay();

	const int32 WorldSizeX = 10;

	const int32 WorldSizeY = 10;

	const float BlockSize = 100.0f; // 언리얼 기본 큐브의 크기

	// 2중 for 루프를 사용하여 그리드 형태로 블록 스폰

	for (int32 x = 0; x < WorldSizeX; ++x)

	{

		for (int32 y = 0; y < WorldSizeY; ++y)

		{

			const FVector Location(x * BlockSize, y * BlockSize, 0.0f);

			const FRotator Rotation = FRotator::ZeroRotator;

			// 월드에 ABlock 액터를 동적으로 스폰합니다.

			GetWorld()->SpawnActor<ABlock>(Location, Rotation);

		}

	}

}

// Called every frame
void AWorldGenerator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

