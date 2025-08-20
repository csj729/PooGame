// Fill out your copyright notice in the Description page of Project Settings.


#include "MovingPlatform.h"

AMovingPlatform::AMovingPlatform()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AMovingPlatform::BeginPlay()
{
    Super::BeginPlay();
    StartLocation = GetActorLocation();
    StartRotation = GetActorRotation();

    // 이동축 설정
    MoveDirection = FVector(bMoveX ? 1.f : 0.f, bMoveY ? 1.f : 0.f, bMoveZ ? 1.f : 0.f);
    if (!MoveDirection.IsNearlyZero()) MoveDirection.Normalize();
    MoveDirSign = (FMath::RandBool() ? 1 : -1);

    // 회전축 설정 (Pitch=X, Yaw=Y, Roll=Z)
    RotateAxis = FVector(bPitch ? 1.f : 0.f, bYaw ? 1.f : 0.f, bRoll ? 1.f : 0.f);
    if (!RotateAxis.IsNearlyZero()) RotateAxis.Normalize();
    RotateDirSign = (FMath::RandBool() ? 1 : -1);
}

void AMovingPlatform::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // ---------------- 이동 ----------------
    if (!MoveDirection.IsNearlyZero())
    {
        RunningTimeMove += DeltaTime;
        FVector NewLocation = StartLocation;
        float Offset;

        if (bUseSineWaveMove)
        {
            Offset = FMath::Sin(RunningTimeMove * MoveSpeed * 0.01f) * MoveDistance;
            NewLocation = StartLocation + MoveDirection * Offset;
        }
        else
        {
            Offset = MoveDirSign * MoveSpeed * DeltaTime;
            NewLocation = GetActorLocation() + MoveDirection * Offset;

            float DistanceMoved = FVector::Dist(NewLocation, StartLocation);
            if (DistanceMoved >= MoveDistance) MoveDirSign *= -1;
        }

        SetActorLocation(NewLocation);
    }

    // ---------------- 회전 ----------------
    if (!RotateAxis.IsNearlyZero())
    {
        RunningTimeRotate += DeltaTime;

        float Angle = 0.f;

        if (bUseSineWaveRotate)
        {
            // 왕복: sin 함수 기반
            Angle = FMath::Sin(RunningTimeRotate * RotateSpeed * 0.01f) * RotateDistance;
        }
        else
        {
            if (bRotatePingPong)
            {
                // 왕복 회전
                Angle = RotateDirSign * RotateSpeed * DeltaTime;

                CurrentRotationAmount += Angle;
                if (FMath::Abs(CurrentRotationAmount) >= RotateDistance)
                {
                    RotateDirSign *= -1;
                }
            }
            else
            {
                // 한쪽 방향으로 계속 회전
                Angle = RotateSpeed * DeltaTime;
            }
        }

        // 실제 회전 적용
        FRotator DeltaRot = FRotator::ZeroRotator;
        DeltaRot += FRotator(RotateAxis.X * Angle, RotateAxis.Y * Angle, RotateAxis.Z * Angle);

        AddActorLocalRotation(DeltaRot);
    }
}