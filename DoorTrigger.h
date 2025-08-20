// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DoorTrigger.generated.h"

class UBoxComponent;

UCLASS()
class ADoorTrigger : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ADoorTrigger();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    // Trigger 영역
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Trigger")
    UBoxComponent* TriggerBox;

    // 열고 닫을 문
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
    AActor* DoorActor;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
    float DoorOpenMaxlocation = 500.f;


    // 문 위치
    FVector DoorClosedLocation;
    FVector DoorOpenLocation;

    // 문 이동 속도
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
    float DoorMoveSpeed = 200.f; // 1초당 이동 거리

    // 문 상태
    bool bShouldOpen;

    // 특정 태그
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trigger")
    FName ActivatorTag;

    // Overlap 이벤트
    UFUNCTION()
    void OnOverlapBegin(class UPrimitiveComponent* OverlappedComp, class AActor* OtherActor,
        class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);

    UFUNCTION()
    void OnOverlapEnd(class UPrimitiveComponent* OverlappedComp, class AActor* OtherActor,
        class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

};
