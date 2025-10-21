// ItemPickup.cpp

#include "ItemPickup.h" // 자기 자신의 설계도(헤더 파일)를 가장 먼저 포함합니다.
#include "Components/SphereComponent.h" // USphereComponent의 모든 기능을 가져옵니다.
#include "Components/StaticMeshComponent.h" // UStaticMeshComponent의 모든 기능을 가져옵니다.

// AItemPickup 클래스의 생성자 함수를 구현합니다.
AItemPickup::AItemPickup()
{
    // 1. 틱(Tick) 비활성화: 매 프레임마다 업데이트할 필요가 없으므로 꺼서 성능을 최적화합니다.
    PrimaryActorTick.bCanEverTick = false;

    // 2. SphereComponent 생성 및 루트 컴포넌트로 설정
    // CreateDefaultSubobject: 액터에 부착될 컴포넌트를 생성하는 표준적인 방법입니다.
    SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
    // RootComponent는 이 액터의 기준점이 됩니다. 다른 모든 컴포넌트는 여기에 붙습니다.
    RootComponent = SphereComponent;
    // 충돌 프로파일 설정: 나중에 플레이어가 겹쳤을 때 이벤트를 발생시키기 위한 설정입니다.
    SphereComponent->SetCollisionProfileName(FName("OverlapAllDynamic"));


    // 3. MeshComponent 생성 및 SphereComponent에 부착
    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
    // SetupAttachment: MeshComponent를 RootComponent(SphereComponent)의 자식으로 붙입니다.
    MeshComponent->SetupAttachment(RootComponent);
    // 물리 시뮬레이션 활성화: 중력의 영향을 받아 땅에 떨어지게 만듭니다.
    MeshComponent->SetSimulatePhysics(true);
    // 물리 시뮬레이션을 위한 충돌 프로파일 설정
    MeshComponent->SetCollisionProfileName(FName("PhysicsActor"));
}