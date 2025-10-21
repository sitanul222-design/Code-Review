// Fill out your copyright notice in the Description page of Project Settings.


#include "KDCharacter.h"
#include "Block.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

#include "PhysicsSubsystem.h"

#include "Engine/GameInstance.h"                    // GetGameInstance()
#include "Engine/World.h"                           // GetWorld(), 충돌 관련 함수

AKDCharacter::AKDCharacter()
{
	// 캡슐 크기 설정
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	// 플레이어 방향이 컨트롤러 회전에 따라 바뀌도록 설정
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false; // <<< 이 값을 false로 해야 캐릭터가 이동 방향으로 부드럽게 회전합니다.
	bUseControllerRotationRoll = false;

	// 캐릭터 이동 컴포넌트 설정
	GetCharacterMovement()->bOrientRotationToMovement = true; // 이동 방향으로 캐릭터 회전
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f); // 초당 540도 회전 속도

	// 카메라 붐(SpringArm) 생성: 카메라를 캐릭터 뒤에 일정 거리를 두고 따라다니게 만듭니다.
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent); // 루트 컴포넌트(캡슐)에 부착
	CameraBoom->TargetArmLength = 300.0f; // 카메라와의 거리
	CameraBoom->bUsePawnControlRotation = true; // 컨트롤러(마우스)의 회전에 따라 붐이 회전하도록 설정 (매우 중요!)

	// 카메라 생성
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // 카메라를 카메라 붐의 끝에 부착
	FollowCamera->bUsePawnControlRotation = false; // 카메라는 붐의 회전을 따라가므로, 자체적으로 회전하지 않도록 설정

}


void AKDCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// Axis Mappings (축 매핑 - 부드러운 이동)
	PlayerInputComponent->BindAxis("MoveForward", this, &AKDCharacter::MoveForward);
	PlayerInputComponent->BindAxis("MoveBackward", this, &AKDCharacter::MoveBackward);
	PlayerInputComponent->BindAxis("MoveRight", this, &AKDCharacter::MoveRight);
	PlayerInputComponent->BindAxis("MoveLeft", this, &AKDCharacter::MoveLeft);
	PlayerInputComponent->BindAxis("Turn", this, &APawn::AddControllerYawInput); // 마우스 좌우
	PlayerInputComponent->BindAxis("LookUp", this, &APawn::AddControllerPitchInput); // 마우스 상하

	// Action Mappings (액션 매핑 - 한 번의 이벤트)
	PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ACharacter::Jump);
	PlayerInputComponent->BindAction("Jump", IE_Released, this, &ACharacter::StopJumping);

	// 우리의 Dig 액션 바인딩!
	PlayerInputComponent->BindAction("Dig", IE_Pressed, this, &AKDCharacter::Dig);
}

void AKDCharacter::MoveForward(float Value)
{
	if ((Controller != nullptr) && (Value != 0.0f))
	{
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		AddMovementInput(Direction, Value);
	}
}

void AKDCharacter::MoveBackward(float Value)
{
	if ((Controller != nullptr) && (Value != 0.0f))
	{
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);
		const FVector Direction = -FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		AddMovementInput(Direction, Value);
	}
}

void AKDCharacter::MoveRight(float Value)
{
	if ((Controller != nullptr) && (Value != 0.0f))
	{
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		AddMovementInput(Direction, Value);
	}
}

void AKDCharacter::MoveLeft(float Value)
{
	if ((Controller != nullptr) && (Value != 0.0f))
	{
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);
		const FVector Direction = -FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		AddMovementInput(Direction, Value);
	}
}

void AKDCharacter::Dig()
{


	// 1. 트레이스의 시작점과 끝점 계산
	FVector Start = FollowCamera->GetComponentLocation();
	FVector ForwardVector = FollowCamera->GetForwardVector();
	float TraceDistance = 2000.0f; // 트레이스의 최대 거리 (20미터)
	FVector End = Start + (ForwardVector * TraceDistance);


	// 2. 트레이스에 맞은 오브젝트 정보를 담을 변수
	FHitResult HitResult;

	// 3. 트레이스 실행
	// ECC_Visibility 채널과 충돌하는 모든 오브젝트를 검사합니다.
	FCollisionQueryParams CollisionParams;

	CollisionParams.AddIgnoredActor(this); // 자기 자신은 무시

	bool bHit = GetWorld()->LineTraceSingleByChannel(
		HitResult,
		Start,
		End,
		ECollisionChannel::ECC_Visibility,
		CollisionParams
	);

	// 4. (강력 추천) 디버깅을 위해 라인 그리기
	DrawDebugLine(GetWorld(), Start, End, FColor::Green, false, 2.0f, 0, 1.0f);

	ABlock* HitBlock = Cast<ABlock>(HitResult.GetActor());
	// 5. 무언가에 맞았다면?
	if (bHit)
	{
		/*if (HitBlock)
		{
			HitBlock->Destroy();
		}*/

		if (HitBlock)
		{
			// 1. 물리 서브시스템 가져오기
			UPhysicsSubsystem* PhysicsSystem = GetGameInstance()->GetSubsystem<UPhysicsSubsystem>();

			// 2. 나와 블록의 물리 속성 데이터 가져오기 (실제로는 각 객체가 자신의 데이터를 가지고 있어야 함)
			FMaterialProperties MyToolProps = { 5.0f, 100.0e6f }; // 플레이어의 곡괭이 속성
			FMaterialProperties BlockProps = HitBlock->GetMaterialProperties(); // 블록이 자신의 데이터 테이블 값을 반환하는 함수

			// 3. 물리 시스템에 충돌 해결 요청
			PhysicsSystem->ResolveCollision(this, MyToolProps, HitBlock, BlockProps, HitResult);
		}
	}
}