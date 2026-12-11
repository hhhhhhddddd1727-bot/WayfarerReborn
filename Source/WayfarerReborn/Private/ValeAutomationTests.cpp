#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "ValeCharacter.h"
#include "ValeMovementConfig.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "Engine/LocalPlayer.h"
#include "Engine/StaticMeshActor.h"
#include "Components/StaticMeshComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/WorldSettings.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputMappingContext.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FValeContentTest, "Wayfarer.Milestone1.CharacterBindings",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FValeContentTest::RunTest(const FString&)
{
    UClass* Class = LoadClass<AValeCharacter>(nullptr, TEXT("/Game/Wayfarer/Character/BP_ValeCharacter.BP_ValeCharacter_C"));
    if (!TestNotNull(TEXT("Authored character Blueprint exists"), Class)) return false;
    const auto* C = Class->GetDefaultObject<AValeCharacter>();
    TestNotNull(TEXT("Movement profile assigned"), C->MovementConfig.Get());
    TestNotNull(TEXT("Skeletal presentation assigned"), C->GetMesh()->GetSkeletalMeshAsset());
    TestNotNull(TEXT("Animation blueprint assigned"), C->GetMesh()->GetAnimClass());
    TestNotNull(TEXT("Camera-relative movement input assigned"), C->MoveAction.Get());
    TestNotNull(TEXT("Mouse look assigned"), C->MouseLookAction.Get());
    TestNotNull(TEXT("Controller look assigned"), C->LookAction.Get());
    TestNotNull(TEXT("Jump input assigned"), C->JumpAction.Get());
    TestNotNull(TEXT("Run input assigned"), C->RunAction.Get());
    TestNotNull(TEXT("Default input mappings assigned"), C->DefaultMapping.Get());
    TestNotNull(TEXT("Mouse input mappings assigned"), C->MouseMapping.Get());
    if (TestNotNull(TEXT("Run mapping assigned"), C->RunMapping.Get()))
    {
        bool Shift = false, Gamepad = false;
        for (const auto& M : C->RunMapping->GetMappings())
            if (M.Action == C->RunAction)
            {
                Shift |= M.Key == EKeys::LeftShift;
                Gamepad |= M.Key == EKeys::Gamepad_LeftThumbstick;
            }
        TestTrue(TEXT("Keyboard run binding"), Shift);
        TestTrue(TEXT("Controller run binding"), Gamepad);
    }
    TestTrue(TEXT("Spring arm performs collision sweeps"), C->CameraBoom->bDoCollisionTest);
    TestTrue(TEXT("Camera follows control rotation"), C->CameraBoom->bUsePawnControlRotation);
    if (C->MovementConfig)
    {
        TestTrue(TEXT("Running is faster than walking"), C->MovementConfig->RunSpeed > C->MovementConfig->WalkSpeed);
        TestTrue(TEXT("Jump profile has positive velocity"), C->MovementConfig->JumpVelocity > 0);
    }
    return true;
}

/** Physics fixture tests movement/collision directly, not physical keyboard input or visual animation quality. */
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FValeMovementTest, "Wayfarer.Milestone1.PhysicalLocomotion",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FValeMovementTest::RunTest(const FString&)
{
    const auto IV = UWorld::InitializationValues().AllowAudioPlayback(false).CreatePhysicsScene(true)
        .RequiresHitProxies(false).CreateNavigation(false).CreateAISystem(false).ShouldSimulatePhysics(true).SetTransactional(false);
    UWorld* W = UWorld::CreateWorld(EWorldType::Game, false, FName(TEXT("ValeMovementFixture")), nullptr, true, ERHIFeatureLevel::Num, &IV);
    if (!TestNotNull(TEXT("Fixture world"), W)) return false;
    FWorldContext& Context = GEngine->CreateNewWorldContext(EWorldType::Game);
    Context.SetCurrentWorld(W);
    auto* Ground = W->SpawnActor<AStaticMeshActor>();
    auto* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
    Ground->GetStaticMeshComponent()->SetStaticMesh(Cube);
    Ground->SetActorScale3D(FVector(100, 100, 1));
    Ground->SetActorLocation(FVector(0, 0, -50));
    Ground->GetStaticMeshComponent()->SetCollisionProfileName(TEXT("BlockAll"));
    auto* P = W->SpawnActor<AValeCharacter>(AValeCharacter::StaticClass(), FVector(0, 0, 96), FRotator::ZeroRotator);
    auto* Controller = W->SpawnActor<APlayerController>();
    // UE 5.8 requires a LocalPlayer even in an isolated standalone world.
    Controller->Player = NewObject<ULocalPlayer>(GEngine);
    Controller->Possess(P);
    TestTrue(TEXT("Fixture pawn has a local controller"), P->IsLocallyControlled());
    W->InitializeActorsForPlay(FURL());
    W->BeginPlay();
    W->GetWorldSettings()->NotifyBeginPlay();
    W->GetWorldSettings()->NotifyMatchStarted();
    // Engine tick tasks are guarded by GFrameCounter; each simulated frame must advance it.
    auto Step = [W](int32 Frames) { for (int32 I=0; I<Frames; ++I) { ++GFrameCounter; W->Tick(LEVELTICK_All, 1.f/60.f); } };
    Step(60);
    TestTrue(TEXT("Capsule settles onto ground"), P->GetCharacterMovement()->IsMovingOnGround());
    TestTrue(TEXT("Capsule remains above floor"), P->GetActorLocation().Z >= 89.f);
    const FVector Start = P->GetActorLocation();
    for (int32 I=0; I<120; ++I) { P->AddMovementInput(FVector::ForwardVector, 1); Step(1); }
    const float WalkVelocity = P->GetVelocity().Size2D();
    TestTrue(TEXT("Walking travels forward"), P->GetActorLocation().X > Start.X + 300);
    TestTrue(TEXT("Walking reaches bounded speed"), WalkVelocity > 220 && WalkVelocity < 260);
    P->SetRunning(true);
    for (int32 I=0; I<120; ++I) { P->AddMovementInput(FVector::ForwardVector, 1); Step(1); }
    TestTrue(TEXT("Running accelerates beyond walking"), P->GetVelocity().Size2D() > WalkVelocity + 200);
    P->SetRunning(false);
    Step(60);
    TestTrue(TEXT("Releasing movement brakes to rest"), P->GetVelocity().Size2D() < 1);
    const float GroundZ = P->GetActorLocation().Z;
    P->Jump();
    Step(12);
    TestTrue(TEXT("Jump leaves ground"), P->GetCharacterMovement()->IsFalling());
    TestTrue(TEXT("Jump raises capsule"), P->GetActorLocation().Z > GroundZ + 40);
    P->StopJumping();
    Step(120);
    TestTrue(TEXT("Jump lands"), P->GetCharacterMovement()->IsMovingOnGround());
    TestTrue(TEXT("Landing returns to floor height"), FMath::Abs(P->GetActorLocation().Z-GroundZ) < 3);
    Controller->UnPossess();
    W->EndPlay(EEndPlayReason::Quit);
    GEngine->DestroyWorldContext(W);
    W->DestroyWorld(false);
    return true;
}
#endif
