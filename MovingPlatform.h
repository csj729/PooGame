// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MovingPlatform.generated.h"

UENUM(BlueprintType)
enum class EMoveAxis : uint8
{
    X UMETA(DisplayName = "X Axis"),
    Y UMETA(DisplayName = "Y Axis"),
    Z UMETA(DisplayName = "Z Axis")
};

UCLASS()      
class AMovingPlatform : public AActor
{
    GENERATED_BODY()

public:
    AMovingPlatform();

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

private:
    FVector StartLocation;

    UPROPERTY(EditAnywhere, Category = "Platform|Move")
    float MoveDistance = 300.f;

    UPROPERTY(EditAnywhere, Category = "Platform|Move")
    float MoveSpeed = 100.f;

    UPROPERTY(EditAnywhere, Category = "Platform|Move")
    bool bUseSineWaveMove = true;

    UPROPERTY(EditAnywhere, Category = "Platform|Move|Axis")
    bool bMoveX = false;

    UPROPERTY(EditAnywhere, Category = "Platform|Move|Axis")
    bool bMoveY = false;

    UPROPERTY(EditAnywhere, Category = "Platform|Move|Axis")
    bool bMoveZ = false;

    // 움직이는 방향 단위 벡터
    FVector MoveDirection;
    int MoveDirSign = 1;
    float RunningTimeMove = 0.f;

    // 회전 -----------------------------
    FRotator StartRotation;

    UPROPERTY(EditAnywhere, Category = "Platform|Rotate")
    float RotateDistance = 90.f;   // 회전 각도 제한 (도 단위)

    UPROPERTY(EditAnywhere, Category = "Platform|Rotate")
    float RotateSpeed = 50.f;      // 초당 회전 속도

    UPROPERTY(EditAnywhere, Category = "Platform|Rotate")
    bool bUseSineWaveRotate = true;
    UPROPERTY(EditAnywhere, Category = "Platform|Rotate")
    bool bRotatePingPong = true; // true = 왕복, false = 같은 방향

    UPROPERTY(EditAnywhere, Category = "Platform|Rotate|Axis")
    bool bPitch = false;

    UPROPERTY(EditAnywhere, Category = "Platform|Rotate|Axis")
    bool bYaw = false;

    UPROPERTY(EditAnywhere, Category = "Platform|Rotate|Axis")
    bool bRoll = false;
    

    FVector RotateAxis;  // 단위 벡터
    int RotateDirSign = 1;
    float RunningTimeRotate = 0.f;
    float CurrentRotationAmount = 0.0f;
};