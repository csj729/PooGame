// Fill out your copyright notice in the Description page of Project Settings.


#include "DoorTrigger.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Actor.h"

ADoorTrigger::ADoorTrigger()
{
    PrimaryActorTick.bCanEverTick = true;

    TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
    RootComponent = TriggerBox;

    TriggerBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    TriggerBox->SetCollisionObjectType(ECollisionChannel::ECC_WorldStatic);
    TriggerBox->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
    TriggerBox->SetCollisionResponseToChannel(ECC_Pawn, ECollisionResponse::ECR_Overlap);

    bShouldOpen = false;
}

void ADoorTrigger::BeginPlay()
{
    Super::BeginPlay();

    TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &ADoorTrigger::OnOverlapBegin);
    TriggerBox->OnComponentEndOverlap.AddDynamic(this, &ADoorTrigger::OnOverlapEnd);

    if (DoorActor)
    {
        DoorClosedLocation = DoorActor->GetActorLocation();
        DoorOpenLocation = DoorClosedLocation;
        DoorOpenLocation.Z -= DoorOpenMaxlocation; // 문이 내려가는 위치
    }
}

void ADoorTrigger::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!DoorActor) return;

    FVector CurrentLocation = DoorActor->GetActorLocation();
    FVector TargetLocation = bShouldOpen ? DoorOpenLocation : DoorClosedLocation;

    // 이동 거리가 거의 0이면 바로 위치 설정
    if (!CurrentLocation.Equals(TargetLocation, 1.f))
    {
        FVector NewLocation = FMath::VInterpConstantTo(CurrentLocation, TargetLocation, DeltaTime, DoorMoveSpeed);
        DoorActor->SetActorLocation(NewLocation);
    }
}

void ADoorTrigger::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
    const FHitResult& SweepResult)
{
    if (OtherActor && OtherActor->ActorHasTag(ActivatorTag))
    {
        bShouldOpen = true;
    }
}

void ADoorTrigger::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
    if (OtherActor && OtherActor->ActorHasTag(ActivatorTag))
    {
        bShouldOpen = false;
    }
}