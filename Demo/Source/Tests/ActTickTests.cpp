#include "ActTickTests.h"
#include "UObject/StrongObjectPtr.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Components/ActorComponent.h"
#include "Act.h"
#include "Theater.h"
#include "ActTestUtilities.h"


// 1. Are all "pre tick" & "post tick" delegates being broadcasted with correct arguments?
// 2. Are all Tick() methods being invoked?
// 3. Is ticking not being invoked when tick flag is set to none?
// 4. Does ticking fail if not theater is assigned?


void FActTickSpec::Define() {

    Describe("Tick", [this]() {

        // Theater must be registered to a world to tick
        BeforeEach([this]() {
            World = UWorld::CreateWorld(EWorldType::Game, false);
        });

        AfterEach([this]() {
            if (World != nullptr) {
                World->DestroyWorld(false);
                World = nullptr;
            }
        });

        It("OnPreAndPostTick", [this]() {  // 1

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            const float TickDeltaTime = 0.016f;


            // Tick
            {
                bool bWasPreTickInvoked = false;
                UAct* PreTickArg1 = nullptr;
                bool bWasPostTickInvoked = false;
                UAct* PostTickArg1 = nullptr;

                AActor* TheaterOwner = World->SpawnActor<AActor>();
                UTheater* Theater = NewObject<UTheater>(TheaterOwner);
                TheaterOwner->AddInstanceComponent(Theater);
                Theater->RegisterComponent();
                UActorComponent* TheaterComp = Theater;
                TheaterComp->Activate();
                TStrongObjectPtr<UTickAct> Act(NewObject<UTickAct>(GetTransientPackage()));
                Act->OnPreTick.AddLambda([&](UAct* A) { bWasPreTickInvoked = true; PreTickArg1 = A; });
                Act->OnPostTick.AddLambda([&](UAct* A) { bWasPostTickInvoked = true; PostTickArg1 = A; });
                Act->Init(ActName, Theater);
                Act->Perform();

                TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);

                // Assertions
                TestTrue(TEXT("OnPreTick not invoked!"), bWasPreTickInvoked);
                TestTrue(TEXT("OnPreTick first argument is invalid! Arg1='") + GetNameSafe(PreTickArg1) + TEXT("'"), PreTickArg1 == Act.Get());
                TestTrue(TEXT("OnPostTick not invoked!"), bWasPostTickInvoked);
                TestTrue(TEXT("OnPostTick first argument is invalid! Arg1='") + GetNameSafe(PostTickArg1) + TEXT("'"), PostTickArg1 == Act.Get());
            }
        });

        It("Tick", [this]() {  // 2

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            const float TickDeltaTime = 0.016f;
            const int32 MinCallCount = 1;


            // Tick
            {
                AActor* TheaterOwner = World->SpawnActor<AActor>();
                UTheater* Theater = NewObject<UTheater>(TheaterOwner);
                TheaterOwner->AddInstanceComponent(Theater);
                Theater->RegisterComponent();
                UActorComponent* TheaterComp = Theater;
                TheaterComp->Activate();
                TStrongObjectPtr<UTickAct> Act(NewObject<UTickAct>(GetTransientPackage()));
                Act->Init(ActName, Theater);
                Act->Perform();

                TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);

                // Assertions
                TestTrue(TEXT("Tick() not invoked! Call count='") + FString::FromInt(Act->CallCount) + TEXT("'"), MinCallCount <= Act->CallCount);
            }
        });

        It("TickWithFlagNone", [this]() {  // 3

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            const float TickDeltaTime = 0.016f;
            bool bWasPreTickInvoked = false;


            // Perform Act
            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();
            TStrongObjectPtr<UNoneTickAct> Act(NewObject<UNoneTickAct>(GetTransientPackage()));
            Act->OnPreTick.AddLambda([&](UAct*) { bWasPreTickInvoked = true; });
            Act->Init(ActName, Theater);
            Act->Perform();

            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);


            // Assertions
            TestTrue(TEXT("Act status is not 'None' despite EActTickFlags::None! Status='") + FActTestUtilities::ToString(Act->GetStatus()) + TEXT("'"), Act->GetStatus() == EActStatus::None);
            TestFalse(TEXT("OnPreTick invoked despite EActTickFlags::None!"), bWasPreTickInvoked);
        });

        It("TickWithoutTheater", [this]() {  // 4

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            const int32 ExpectedCallCount = 0;


            // Tick type
            {
                TStrongObjectPtr<UTickAct> Act(NewObject<UTickAct>(GetTransientPackage()));
                Act->Init(ActName);
                Act->Perform();

                const EActStatus ActStatus = Act->GetStatus();

                // Assertions
                TestTrue(TEXT("Act did not stay 'Entering' when ticking without theater! Status='") + FActTestUtilities::ToString(ActStatus) + TEXT("'"), ActStatus == EActStatus::Entering);
                TestTrue(TEXT("Tick() invoked despite missing theater! Call count='") + FString::FromInt(Act->CallCount) + TEXT("'"), Act->CallCount == ExpectedCallCount);
            }
        });
    });
}
