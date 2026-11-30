#include "ActAbortDeferredTests.h"
#include "UObject/StrongObjectPtr.h"
#include "Engine/World.h"
#include "Act.h"
#include "Theater.h"
#include "ActTestUtilities.h"


// 1. Does abort deferred work?
// 2. Does abort deferred fail without theater?
// 3. Does abort deferred not immediately abort the act?
// 4. Does cancel abort deferred work?


void FActAbortDeferredSpec::Define() {

    Describe("AbortDeferred", [this]() {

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

        It("AbortDeferredWorks", [this]() {  // 1

            // Prerequisites
            const FString ActName = TEXT("Tick Act");
            const int32 WaitTickCount = 2;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);


            // Tick deferred abort
            {
                TStrongObjectPtr<UWaitInfiniAct> Act(NewObject<UWaitInfiniAct>(GetTransientPackage()));
                Act->Init(ActName, Theater);
                Act->Perform();
                Act->AbortDeferred(EActTickFlags::Tick);

                FActTestUtilities::TickTheater(Theater, WaitTickCount);


                // Assertions
                TestFalse(TEXT("Tick: Act did not abort after tick!"), Act->IsPerforming());
                TestTrue(TEXT("Tick: Act outcome is not 'Interrupted' after deferred abort! Outcome=") + FActTestUtilities::ToString(Act->GetOutcome()), Act->GetOutcome() == EActOutcome::Interrupted);
            }
        });

        It("AbortDeferWithoutTheater", [this]() {  // 2

            // Prerequisites
            const FString ActName = TEXT("Test Act");


            // Perform Act
            TStrongObjectPtr<UWaitInfiniAct> Act(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            Act->Init(ActName);
            Act->Perform();
            Act->AbortDeferred();


            // Assertions
            TestTrue(TEXT("Act aborted despite missing theater!"), Act->IsPerforming());
            TestTrue(TEXT("Act outcome changed despite missing theater! Outcome=") + FActTestUtilities::ToString(Act->GetOutcome()), Act->GetOutcome() == EActOutcome::Pending);
        });

        It("AbortDeferredDoesNotImmediatelyAbort", [this]() {  // 3

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);


            // Perform Act
            TStrongObjectPtr<UWaitInfiniAct> Act(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            Act->Init(ActName, Theater);
            Act->Perform();
            Act->AbortDeferred(EActTickFlags::Tick);


            // Assertions
            TestTrue(TEXT("Act aborted immediately despite being deferred!"), Act->IsPerforming());
            TestTrue(TEXT("Act outcome changed immediately despite being deferred! Outcome=") + FActTestUtilities::ToString(Act->GetOutcome()), Act->GetOutcome() == EActOutcome::Pending);
        });

        It("CancelAbortDeferredWorks", [this]() {  // 4

            // Prerequisites
            const FString ActName = TEXT("Tick Act");
            const int32 WaitTickCount = 2;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);


            // Tick deferred abort cancelled
            {
                TStrongObjectPtr<UWaitInfiniAct> Act(NewObject<UWaitInfiniAct>(GetTransientPackage()));
                Act->Init(ActName, Theater);
                Act->Perform();
                Act->AbortDeferred(EActTickFlags::Tick);
                Act->CancelAbortDeferred();

                FActTestUtilities::TickTheater(Theater, WaitTickCount);


                // Assertions
                TestTrue(TEXT("Tick: Act aborted despite deferred abort being cancelled!"), Act->IsPerforming());
                TestTrue(TEXT("Tick: Act outcome changed despite deferred abort being cancelled! Outcome=") + FActTestUtilities::ToString(Act->GetOutcome()), Act->GetOutcome() == EActOutcome::Pending);
            }
        });
    });
}
