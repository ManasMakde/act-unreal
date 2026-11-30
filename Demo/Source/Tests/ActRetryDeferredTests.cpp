#include "ActRetryDeferredTests.h"
#include "UObject/StrongObjectPtr.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Components/ActorComponent.h"
#include "Act.h"
#include "Theater.h"
#include "ActTestUtilities.h"


// 1. Does retry deferred work?
// 2. Does retry deferred fail without theater?
// 3. Does retry deferred not immediately retry the act?
// 4. Does act retry once when deferred twice?
// 5. Does retry deferred combined tick flags fire once only for whichever comes first? (Skipped, only one tick flag)
// 6. Does cancel retry deferred work?


using FActGroups = TArray<TArray<UAct*>>;


// Checks epilogue survived the retry
static void AssertEpilogueKept(FAutomationTestBase& Test, UAct* PAct, UAct* EAct, const FString& Prefix = TEXT("")) {

    const int32 ExpectedPerformCount = 1;

    // var epilogueActs = Act.Friend.GetEpilogueActs(pAct);
    // Assert.IsTrue(epilogueActs.ContainsKey(eAct), $"{prefix}Prologue act lost its epilogue after retry! Epilogue count={epilogueActs.Count}");
    Test.TestTrue(Prefix + TEXT("Epilogue act stopped performing after prologue retried!"), EAct->IsPerforming());
    Test.TestTrue(Prefix + TEXT("Epilogue act did not stay 'Prologuing' after prologue retried! Status=") + FActTestUtilities::ToString(EAct->GetStatus()), EAct->GetStatus() == EActStatus::Prologuing);
    Test.TestTrue(Prefix + TEXT("Epilogue act performed again after prologue retried! Perform Count=") + FString::FromInt(EAct->GetPerformCount()), EAct->GetPerformCount() == ExpectedPerformCount);
}


void FActRetryDeferredSpec::Define() {

    Describe("RetryDeferred", [this]() {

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

        It("RetryDeferredWorks", [this]() {  // 1

            // Prerequisites
            const float TickDeltaTime = 0.016f;
            const int32 ExpectedPerformCount = 2;

            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();


            // Tick deferred retry
            {
                TStrongObjectPtr<UWaitInfiniAct> PAct(NewObject<UWaitInfiniAct>(GetTransientPackage()));
                PAct->Init(TEXT("Tick Prologue Act"), Theater);

                TStrongObjectPtr<UWaitInfiniAct> MainAct(NewObject<UWaitInfiniAct>(GetTransientPackage()));
                MainAct->Prologue = [&](UAct*) { return FActGroups{ { PAct.Get() } }; };
                MainAct->Init(TEXT("Tick Main Act"), Theater);
                MainAct->Perform();

                PAct->RetryDeferred(EActTickFlags::Tick);
                TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);
                TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);


                // Assertions
                TestTrue(TEXT("Tick: Act did not retry after tick! Perform Count=") + FString::FromInt(PAct->GetPerformCount()), PAct->GetPerformCount() == ExpectedPerformCount);
                TestTrue(TEXT("Tick: Act did not re enter after retrying! Status=") + FActTestUtilities::ToString(PAct->GetStatus()), PAct->GetStatus() == EActStatus::Entering);
                AssertEpilogueKept(*this, PAct.Get(), MainAct.Get(), TEXT("Tick: "));
            }
        });

        It("RetryDeferWithoutTheater", [this]() {  // 2

            // Prerequisites
            const int32 ExpectedPerformCount = 1;


            // Perform Acts
            TStrongObjectPtr<UWaitInfiniAct> PAct(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            PAct->Init(TEXT("Prologue Act"));

            TStrongObjectPtr<UWaitInfiniAct> MainAct(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { PAct.Get() } }; };
            MainAct->Init(TEXT("Main Act"));
            MainAct->Perform();

            PAct->RetryDeferred();


            // Assertions
            TestTrue(TEXT("Act retried despite missing theater! Perform Count=") + FString::FromInt(PAct->GetPerformCount()), PAct->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("Act did not stay 'Entering' when retry deferred without theater! Status=") + FActTestUtilities::ToString(PAct->GetStatus()), PAct->GetStatus() == EActStatus::Entering);
            AssertEpilogueKept(*this, PAct.Get(), MainAct.Get());
        });

        It("RetryDeferredNotImmediatelyRetry", [this]() {  // 3

            // Prerequisites
            const int32 ExpectedPerformCount = 1;

            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();


            // Perform Acts
            TStrongObjectPtr<UWaitInfiniAct> PAct(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            PAct->Init(TEXT("Prologue Act"), Theater);

            TStrongObjectPtr<UWaitInfiniAct> MainAct(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { PAct.Get() } }; };
            MainAct->Init(TEXT("Main Act"), Theater);
            MainAct->Perform();

            PAct->RetryDeferred(EActTickFlags::Tick);


            // Assertions
            TestTrue(TEXT("Act retried immediately despite being deferred! Perform Count=") + FString::FromInt(PAct->GetPerformCount()), PAct->GetPerformCount() == ExpectedPerformCount);
            AssertEpilogueKept(*this, PAct.Get(), MainAct.Get());
        });

        It("RetriesOnceWhenDeferredTwice", [this]() {  // 4

            // Prerequisites
            const float TickDeltaTime = 0.016f;
            const int32 ExpectedPerformCount = 2;

            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();


            // Tick deferred twice
            {
                TStrongObjectPtr<UWaitInfiniAct> PAct(NewObject<UWaitInfiniAct>(GetTransientPackage()));
                PAct->Init(TEXT("Tick Prologue Act"), Theater);

                TStrongObjectPtr<UWaitInfiniAct> MainAct(NewObject<UWaitInfiniAct>(GetTransientPackage()));
                MainAct->Prologue = [&](UAct*) { return FActGroups{ { PAct.Get() } }; };
                MainAct->Init(TEXT("Tick Main Act"), Theater);
                MainAct->Perform();

                PAct->RetryDeferred(EActTickFlags::Tick);
                PAct->RetryDeferred(EActTickFlags::Tick);
                TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);
                TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);


                // Assertions
                TestTrue(TEXT("Tick: Act did not retry once despite being deferred twice! Perform Count=") + FString::FromInt(PAct->GetPerformCount()), PAct->GetPerformCount() == ExpectedPerformCount);
                AssertEpilogueKept(*this, PAct.Get(), MainAct.Get(), TEXT("Tick: "));
            }
        });

        It("CancelRetryDeferredWorks", [this]() {  // 6

            // Prerequisites
            const float TickDeltaTime = 0.016f;
            const int32 ExpectedPerformCount = 1;

            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();


            // Tick deferred retry cancelled
            {
                TStrongObjectPtr<UWaitInfiniAct> PAct(NewObject<UWaitInfiniAct>(GetTransientPackage()));
                PAct->Init(TEXT("Tick Prologue Act"), Theater);

                TStrongObjectPtr<UWaitInfiniAct> MainAct(NewObject<UWaitInfiniAct>(GetTransientPackage()));
                MainAct->Prologue = [&](UAct*) { return FActGroups{ { PAct.Get() } }; };
                MainAct->Init(TEXT("Tick Main Act"), Theater);
                MainAct->Perform();

                PAct->RetryDeferred(EActTickFlags::Tick);
                PAct->CancelRetryDeferred();

                TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);
                TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);


                // Assertions
                TestTrue(TEXT("Tick: Act retried despite deferred retry being cancelled! Perform Count=") + FString::FromInt(PAct->GetPerformCount()), PAct->GetPerformCount() == ExpectedPerformCount);
                AssertEpilogueKept(*this, PAct.Get(), MainAct.Get(), TEXT("Tick: "));
            }
        });
    });
}
