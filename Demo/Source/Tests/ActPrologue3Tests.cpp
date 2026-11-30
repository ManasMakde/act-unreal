#include "ActPrologue3Tests.h"
#include "UObject/StrongObjectPtr.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Components/ActorComponent.h"
#include "Act.h"
#include "Theater.h"
#include "ActTestUtilities.h"


// 1. Does prologue chain {{actA, actA1, actA3}} work?
// 1. Does prologue chain {{actA, actA1, actA3}, {actB1, actB2, actB3}} work?
// 1. Does prologue chain {{actA, actA1, actA3}, {actB1, actB2, actB3}, {actC1, actC2, actC3}} work?


using FActGroups = TArray<TArray<UAct*>>;


void FActPrologue3Spec::Define() {

    Describe("Prologue3", [this]() {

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

        It("PrologueInstant3", [this]() {

            TArray<FString> ExecutionOrder;
            TStrongObjectPtr<UAct> ActA1(NewObject<UAct>(GetTransientPackage()));
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("ActA1"));

            TStrongObjectPtr<UAct> ActA2(NewObject<UAct>(GetTransientPackage()));
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("ActA2"));

            TStrongObjectPtr<UAct> ActA3(NewObject<UAct>(GetTransientPackage()));
            ActA3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA3->Init(TEXT("ActA3"));

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get(), ActA3.Get() } }; };
            MainAct->Init(TEXT("MainAct"));

            MainAct->Perform();

            TestTrue(TEXT("ActA1 did not perform exactly once, Perform Count=") + FString::FromInt(ActA1->GetPerformCount()), ActA1->GetPerformCount() == 1);
            TestTrue(TEXT("ActA2 did not perform exactly once, Perform Count=") + FString::FromInt(ActA2->GetPerformCount()), ActA2->GetPerformCount() == 1);
            TestTrue(TEXT("ActA3 did not perform exactly once, Perform Count=") + FString::FromInt(ActA3->GetPerformCount()), ActA3->GetPerformCount() == 1);
            TestTrue(TEXT("MainAct did not perform exactly once, Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == 1);
            TestTrue(TEXT("MainAct performed before ActA1"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("MainAct performed before ActA2"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("MainAct performed before ActA3"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActA3")));
        });

        It("PrologueSeqInstant3", [this]() {

            TArray<FString> ExecutionOrder;
            TStrongObjectPtr<UAct> ActA1(NewObject<UAct>(GetTransientPackage()));
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("ActA1"));

            TStrongObjectPtr<UAct> ActA2(NewObject<UAct>(GetTransientPackage()));
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("ActA2"));

            TStrongObjectPtr<UAct> ActA3(NewObject<UAct>(GetTransientPackage()));
            ActA3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA3->Init(TEXT("ActA3"));

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get(), ActA3.Get() } }; };
            MainAct->Init(TEXT("MainAct"));

            MainAct->Perform();

            TestTrue(TEXT("ActA1 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActA1->GetPerformCount()), ActA1->GetPerformCount() == 1);
            TestTrue(TEXT("ActA2 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActA2->GetPerformCount()), ActA2->GetPerformCount() == 1);
            TestTrue(TEXT("ActA3 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActA3->GetPerformCount()), ActA3->GetPerformCount() == 1);
            TestTrue(TEXT("MainAct did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == 1);
            TestTrue(TEXT("MainAct performed before ActA1 in Seq() variation"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("MainAct performed before ActA2 in Seq() variation"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("MainAct performed before ActA3 in Seq() variation"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActA3")));
        });

        It("PrologueInstant3x3", [this]() {

            TArray<FString> ExecutionOrder;
            TStrongObjectPtr<UAct> ActA1(NewObject<UAct>(GetTransientPackage()));
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("ActA1"));

            TStrongObjectPtr<UAct> ActA2(NewObject<UAct>(GetTransientPackage()));
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("ActA2"));

            TStrongObjectPtr<UAct> ActA3(NewObject<UAct>(GetTransientPackage()));
            ActA3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA3->Init(TEXT("ActA3"));

            TStrongObjectPtr<UAct> ActB1(NewObject<UAct>(GetTransientPackage()));
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get(), ActA3.Get() } }; };
            ActB1->Init(TEXT("ActB1"));

            TStrongObjectPtr<UAct> ActB2(NewObject<UAct>(GetTransientPackage()));
            ActB2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB2->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get(), ActA3.Get() } }; };
            ActB2->Init(TEXT("ActB2"));

            TStrongObjectPtr<UAct> ActB3(NewObject<UAct>(GetTransientPackage()));
            ActB3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB3->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get(), ActA3.Get() } }; };
            ActB3->Init(TEXT("ActB3"));

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActB1.Get(), ActB2.Get(), ActB3.Get() } }; };
            MainAct->Init(TEXT("MainAct"));

            MainAct->Perform();

            TestTrue(TEXT("Instant: ActA1 did not perform exactly once, Perform Count=") + FString::FromInt(ActA1->GetPerformCount()), ActA1->GetPerformCount() == 3);
            TestTrue(TEXT("Instant: ActA2 did not perform exactly once, Perform Count=") + FString::FromInt(ActA2->GetPerformCount()), ActA2->GetPerformCount() == 3);
            TestTrue(TEXT("Instant: ActA3 did not perform exactly once, Perform Count=") + FString::FromInt(ActA3->GetPerformCount()), ActA3->GetPerformCount() == 3);
            TestTrue(TEXT("Instant: ActB1 did not perform exactly once, Perform Count=") + FString::FromInt(ActB1->GetPerformCount()), ActB1->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActB2 did not perform exactly once, Perform Count=") + FString::FromInt(ActB2->GetPerformCount()), ActB2->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActB3 did not perform exactly once, Perform Count=") + FString::FromInt(ActB3->GetPerformCount()), ActB3->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: MainAct did not perform exactly once, Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActB1 performed before ActA1"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Instant: ActB1 performed before ActA2"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Instant: ActB1 performed before ActA3"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA3")));
            TestTrue(TEXT("Instant: ActB2 performed before ActA1"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Instant: ActB2 performed before ActA2"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Instant: ActB2 performed before ActA3"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA3")));
            TestTrue(TEXT("Instant: ActB3 performed before ActA1"), ExecutionOrder.Find(TEXT("ActB3")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Instant: ActB3 performed before ActA2"), ExecutionOrder.Find(TEXT("ActB3")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Instant: ActB3 performed before ActA3"), ExecutionOrder.Find(TEXT("ActB3")) > ExecutionOrder.Find(TEXT("ActA3")));
            TestTrue(TEXT("Instant: MainAct performed before ActB1"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActB1")));
            TestTrue(TEXT("Instant: MainAct performed before ActB2"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActB2")));
            TestTrue(TEXT("Instant: MainAct performed before ActB3"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActB3")));
        });

        It("PrologueTimed3x3", [this]() {

            const float TickDeltaTime = 0.016f;
            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();
            TArray<FString> ExecutionOrder;
            TStrongObjectPtr<USingleTickAct> ActA1(NewObject<USingleTickAct>(GetTransientPackage()));
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("ActA1"), Theater);

            TStrongObjectPtr<USingleTickAct> ActA2(NewObject<USingleTickAct>(GetTransientPackage()));
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("ActA2"), Theater);

            TStrongObjectPtr<USingleTickAct> ActA3(NewObject<USingleTickAct>(GetTransientPackage()));
            ActA3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA3->Init(TEXT("ActA3"), Theater);

            TStrongObjectPtr<USingleTickAct> ActB1(NewObject<USingleTickAct>(GetTransientPackage()));
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get(), ActA3.Get() } }; };
            ActB1->Init(TEXT("ActB1"), Theater);

            TStrongObjectPtr<USingleTickAct> ActB2(NewObject<USingleTickAct>(GetTransientPackage()));
            ActB2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB2->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get(), ActA3.Get() } }; };
            ActB2->Init(TEXT("ActB2"), Theater);

            TStrongObjectPtr<USingleTickAct> ActB3(NewObject<USingleTickAct>(GetTransientPackage()));
            ActB3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB3->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get(), ActA3.Get() } }; };
            ActB3->Init(TEXT("ActB3"), Theater);

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActB1.Get(), ActB2.Get(), ActB3.Get() } }; };
            MainAct->Init(TEXT("MainAct"), Theater);

            MainAct->Perform();

            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);
            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);
            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);

            TestTrue(TEXT("Timed: ActA1 did not perform exactly once, Perform Count=") + FString::FromInt(ActA1->GetPerformCount()), ActA1->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActA2 did not perform exactly once, Perform Count=") + FString::FromInt(ActA2->GetPerformCount()), ActA2->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActA3 did not perform exactly once, Perform Count=") + FString::FromInt(ActA3->GetPerformCount()), ActA3->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActB1 did not perform exactly once, Perform Count=") + FString::FromInt(ActB1->GetPerformCount()), ActB1->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActB2 did not perform exactly once, Perform Count=") + FString::FromInt(ActB2->GetPerformCount()), ActB2->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActB3 did not perform exactly once, Perform Count=") + FString::FromInt(ActB3->GetPerformCount()), ActB3->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: MainAct did not perform exactly once, Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActB1 performed before ActA1"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Timed: ActB1 performed before ActA2"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Timed: ActB1 performed before ActA3"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA3")));
            TestTrue(TEXT("Timed: ActB2 performed before ActA1"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Timed: ActB2 performed before ActA2"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Timed: ActB2 performed before ActA3"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA3")));
            TestTrue(TEXT("Timed: ActB3 performed before ActA1"), ExecutionOrder.Find(TEXT("ActB3")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Timed: ActB3 performed before ActA2"), ExecutionOrder.Find(TEXT("ActB3")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Timed: ActB3 performed before ActA3"), ExecutionOrder.Find(TEXT("ActB3")) > ExecutionOrder.Find(TEXT("ActA3")));
            TestTrue(TEXT("Timed: MainAct performed before ActB1"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActB1")));
            TestTrue(TEXT("Timed: MainAct performed before ActB2"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActB2")));
            TestTrue(TEXT("Timed: MainAct performed before ActB3"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActB3")));
        });

        It("PrologueSeqInstant3x3", [this]() {

            TArray<FString> ExecutionOrder;
            TStrongObjectPtr<UAct> ActA1(NewObject<UAct>(GetTransientPackage()));
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("ActA1"));

            TStrongObjectPtr<UAct> ActA2(NewObject<UAct>(GetTransientPackage()));
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("ActA2"));

            TStrongObjectPtr<UAct> ActA3(NewObject<UAct>(GetTransientPackage()));
            ActA3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA3->Init(TEXT("ActA3"));

            TStrongObjectPtr<UAct> ActB1(NewObject<UAct>(GetTransientPackage()));
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Init(TEXT("ActB1"));

            TStrongObjectPtr<UAct> ActB2(NewObject<UAct>(GetTransientPackage()));
            ActB2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB2->Init(TEXT("ActB2"));

            TStrongObjectPtr<UAct> ActB3(NewObject<UAct>(GetTransientPackage()));
            ActB3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB3->Init(TEXT("ActB3"));

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get(), ActA3.Get() }, { ActB1.Get(), ActB2.Get(), ActB3.Get() } }; };
            MainAct->Init(TEXT("MainAct"));

            MainAct->Perform();

            TestTrue(TEXT("Instant: ActA1 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActA1->GetPerformCount()), ActA1->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActA2 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActA2->GetPerformCount()), ActA2->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActA3 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActA3->GetPerformCount()), ActA3->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActB1 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActB1->GetPerformCount()), ActB1->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActB2 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActB2->GetPerformCount()), ActB2->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActB3 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActB3->GetPerformCount()), ActB3->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: MainAct did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActB1 performed before ActA1 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Instant: ActB1 performed before ActA2 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Instant: ActB1 performed before ActA3 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA3")));
            TestTrue(TEXT("Instant: ActB2 performed before ActA1 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Instant: ActB2 performed before ActA2 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Instant: ActB2 performed before ActA3 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA3")));
            TestTrue(TEXT("Instant: ActB3 performed before ActA1 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB3")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Instant: ActB3 performed before ActA2 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB3")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Instant: ActB3 performed before ActA3 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB3")) > ExecutionOrder.Find(TEXT("ActA3")));
            TestTrue(TEXT("Instant: MainAct performed before ActB1 in Seq() variation"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActB1")));
            TestTrue(TEXT("Instant: MainAct performed before ActB2 in Seq() variation"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActB2")));
            TestTrue(TEXT("Instant: MainAct performed before ActB3 in Seq() variation"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActB3")));
        });

        It("PrologueSeqTimed3x3", [this]() {

            const float TickDeltaTime = 0.016f;
            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();
            TArray<FString> ExecutionOrder;
            TStrongObjectPtr<USingleTickAct> ActA1(NewObject<USingleTickAct>(GetTransientPackage()));
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("ActA1"), Theater);

            TStrongObjectPtr<USingleTickAct> ActA2(NewObject<USingleTickAct>(GetTransientPackage()));
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("ActA2"), Theater);

            TStrongObjectPtr<USingleTickAct> ActA3(NewObject<USingleTickAct>(GetTransientPackage()));
            ActA3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA3->Init(TEXT("ActA3"), Theater);

            TStrongObjectPtr<USingleTickAct> ActB1(NewObject<USingleTickAct>(GetTransientPackage()));
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Init(TEXT("ActB1"), Theater);

            TStrongObjectPtr<USingleTickAct> ActB2(NewObject<USingleTickAct>(GetTransientPackage()));
            ActB2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB2->Init(TEXT("ActB2"), Theater);

            TStrongObjectPtr<USingleTickAct> ActB3(NewObject<USingleTickAct>(GetTransientPackage()));
            ActB3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB3->Init(TEXT("ActB3"), Theater);

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get(), ActA3.Get() }, { ActB1.Get(), ActB2.Get(), ActB3.Get() } }; };
            MainAct->Init(TEXT("MainAct"), Theater);

            MainAct->Perform();

            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);
            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);
            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);

            TestTrue(TEXT("Timed: ActA1 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActA1->GetPerformCount()), ActA1->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActA2 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActA2->GetPerformCount()), ActA2->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActA3 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActA3->GetPerformCount()), ActA3->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActB1 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActB1->GetPerformCount()), ActB1->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActB2 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActB2->GetPerformCount()), ActB2->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActB3 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActB3->GetPerformCount()), ActB3->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: MainAct did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActB1 performed before ActA1 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Timed: ActB1 performed before ActA2 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Timed: ActB1 performed before ActA3 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA3")));
            TestTrue(TEXT("Timed: ActB2 performed before ActA1 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Timed: ActB2 performed before ActA2 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Timed: ActB2 performed before ActA3 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA3")));
            TestTrue(TEXT("Timed: ActB3 performed before ActA1 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB3")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Timed: ActB3 performed before ActA2 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB3")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Timed: ActB3 performed before ActA3 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB3")) > ExecutionOrder.Find(TEXT("ActA3")));
            TestTrue(TEXT("Timed: MainAct performed before ActB1 in Seq() variation"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActB1")));
            TestTrue(TEXT("Timed: MainAct performed before ActB2 in Seq() variation"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActB2")));
            TestTrue(TEXT("Timed: MainAct performed before ActB3 in Seq() variation"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActB3")));
        });

        It("PrologueInstant3x3x3", [this]() {

            TArray<FString> ExecutionOrder;
            TStrongObjectPtr<UAct> ActA1(NewObject<UAct>(GetTransientPackage()));
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("ActA1"));

            TStrongObjectPtr<UAct> ActA2(NewObject<UAct>(GetTransientPackage()));
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("ActA2"));

            TStrongObjectPtr<UAct> ActA3(NewObject<UAct>(GetTransientPackage()));
            ActA3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA3->Init(TEXT("ActA3"));

            TStrongObjectPtr<UAct> ActB1(NewObject<UAct>(GetTransientPackage()));
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get(), ActA3.Get() } }; };
            ActB1->Init(TEXT("ActB1"));

            TStrongObjectPtr<UAct> ActB2(NewObject<UAct>(GetTransientPackage()));
            ActB2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB2->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get(), ActA3.Get() } }; };
            ActB2->Init(TEXT("ActB2"));

            TStrongObjectPtr<UAct> ActB3(NewObject<UAct>(GetTransientPackage()));
            ActB3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB3->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get(), ActA3.Get() } }; };
            ActB3->Init(TEXT("ActB3"));

            TStrongObjectPtr<UAct> ActC1(NewObject<UAct>(GetTransientPackage()));
            ActC1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC1->Prologue = [&](UAct*) { return FActGroups{ { ActB1.Get(), ActB2.Get(), ActB3.Get() } }; };
            ActC1->Init(TEXT("ActC1"));

            TStrongObjectPtr<UAct> ActC2(NewObject<UAct>(GetTransientPackage()));
            ActC2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC2->Prologue = [&](UAct*) { return FActGroups{ { ActB1.Get(), ActB2.Get(), ActB3.Get() } }; };
            ActC2->Init(TEXT("ActC2"));

            TStrongObjectPtr<UAct> ActC3(NewObject<UAct>(GetTransientPackage()));
            ActC3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC3->Prologue = [&](UAct*) { return FActGroups{ { ActB1.Get(), ActB2.Get(), ActB3.Get() } }; };
            ActC3->Init(TEXT("ActC3"));

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActC1.Get(), ActC2.Get(), ActC3.Get() } }; };
            MainAct->Init(TEXT("MainAct"));

            MainAct->Perform();

            TestTrue(TEXT("Instant: ActA1 did not perform exactly once, Perform Count=") + FString::FromInt(ActA1->GetPerformCount()), ActA1->GetPerformCount() == 9);
            TestTrue(TEXT("Instant: ActA2 did not perform exactly once, Perform Count=") + FString::FromInt(ActA2->GetPerformCount()), ActA2->GetPerformCount() == 9);
            TestTrue(TEXT("Instant: ActA3 did not perform exactly once, Perform Count=") + FString::FromInt(ActA3->GetPerformCount()), ActA3->GetPerformCount() == 9);
            TestTrue(TEXT("Instant: ActB1 did not perform exactly once, Perform Count=") + FString::FromInt(ActB1->GetPerformCount()), ActB1->GetPerformCount() == 3);
            TestTrue(TEXT("Instant: ActB2 did not perform exactly once, Perform Count=") + FString::FromInt(ActB2->GetPerformCount()), ActB2->GetPerformCount() == 3);
            TestTrue(TEXT("Instant: ActB3 did not perform exactly once, Perform Count=") + FString::FromInt(ActB3->GetPerformCount()), ActB3->GetPerformCount() == 3);
            TestTrue(TEXT("Instant: ActC1 did not perform exactly once, Perform Count=") + FString::FromInt(ActC1->GetPerformCount()), ActC1->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActC2 did not perform exactly once, Perform Count=") + FString::FromInt(ActC2->GetPerformCount()), ActC2->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActC3 did not perform exactly once, Perform Count=") + FString::FromInt(ActC3->GetPerformCount()), ActC3->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: MainAct did not perform exactly once, Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActB1 performed before ActA1"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Instant: ActB1 performed before ActA2"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Instant: ActB1 performed before ActA3"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA3")));
            TestTrue(TEXT("Instant: ActB2 performed before ActA1"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Instant: ActB2 performed before ActA2"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Instant: ActB2 performed before ActA3"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA3")));
            TestTrue(TEXT("Instant: ActB3 performed before ActA1"), ExecutionOrder.Find(TEXT("ActB3")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Instant: ActB3 performed before ActA2"), ExecutionOrder.Find(TEXT("ActB3")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Instant: ActB3 performed before ActA3"), ExecutionOrder.Find(TEXT("ActB3")) > ExecutionOrder.Find(TEXT("ActA3")));
            TestTrue(TEXT("Instant: ActC1 performed before ActB1"), ExecutionOrder.Find(TEXT("ActC1")) > ExecutionOrder.Find(TEXT("ActB1")));
            TestTrue(TEXT("Instant: ActC1 performed before ActB2"), ExecutionOrder.Find(TEXT("ActC1")) > ExecutionOrder.Find(TEXT("ActB2")));
            TestTrue(TEXT("Instant: ActC1 performed before ActB3"), ExecutionOrder.Find(TEXT("ActC1")) > ExecutionOrder.Find(TEXT("ActB3")));
            TestTrue(TEXT("Instant: ActC2 performed before ActB1"), ExecutionOrder.Find(TEXT("ActC2")) > ExecutionOrder.Find(TEXT("ActB1")));
            TestTrue(TEXT("Instant: ActC2 performed before ActB2"), ExecutionOrder.Find(TEXT("ActC2")) > ExecutionOrder.Find(TEXT("ActB2")));
            TestTrue(TEXT("Instant: ActC2 performed before ActB3"), ExecutionOrder.Find(TEXT("ActC2")) > ExecutionOrder.Find(TEXT("ActB3")));
            TestTrue(TEXT("Instant: ActC3 performed before ActB1"), ExecutionOrder.Find(TEXT("ActC3")) > ExecutionOrder.Find(TEXT("ActB1")));
            TestTrue(TEXT("Instant: ActC3 performed before ActB2"), ExecutionOrder.Find(TEXT("ActC3")) > ExecutionOrder.Find(TEXT("ActB2")));
            TestTrue(TEXT("Instant: ActC3 performed before ActB3"), ExecutionOrder.Find(TEXT("ActC3")) > ExecutionOrder.Find(TEXT("ActB3")));
            TestTrue(TEXT("Instant: MainAct performed before ActC1"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActC1")));
            TestTrue(TEXT("Instant: MainAct performed before ActC2"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActC2")));
            TestTrue(TEXT("Instant: MainAct performed before ActC3"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActC3")));
        });

        It("PrologueTimed3x3x3", [this]() {

            const float TickDeltaTime = 0.016f;
            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();
            TArray<FString> ExecutionOrder;
            TStrongObjectPtr<USingleTickAct> ActA1(NewObject<USingleTickAct>(GetTransientPackage()));
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("ActA1"), Theater);

            TStrongObjectPtr<USingleTickAct> ActA2(NewObject<USingleTickAct>(GetTransientPackage()));
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("ActA2"), Theater);

            TStrongObjectPtr<USingleTickAct> ActA3(NewObject<USingleTickAct>(GetTransientPackage()));
            ActA3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA3->Init(TEXT("ActA3"), Theater);

            TStrongObjectPtr<USingleTickAct> ActB1(NewObject<USingleTickAct>(GetTransientPackage()));
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get(), ActA3.Get() } }; };
            ActB1->Init(TEXT("ActB1"), Theater);

            TStrongObjectPtr<USingleTickAct> ActB2(NewObject<USingleTickAct>(GetTransientPackage()));
            ActB2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB2->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get(), ActA3.Get() } }; };
            ActB2->Init(TEXT("ActB2"), Theater);

            TStrongObjectPtr<USingleTickAct> ActB3(NewObject<USingleTickAct>(GetTransientPackage()));
            ActB3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB3->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get(), ActA3.Get() } }; };
            ActB3->Init(TEXT("ActB3"), Theater);

            TStrongObjectPtr<USingleTickAct> ActC1(NewObject<USingleTickAct>(GetTransientPackage()));
            ActC1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC1->Prologue = [&](UAct*) { return FActGroups{ { ActB1.Get(), ActB2.Get(), ActB3.Get() } }; };
            ActC1->Init(TEXT("ActC1"), Theater);

            TStrongObjectPtr<USingleTickAct> ActC2(NewObject<USingleTickAct>(GetTransientPackage()));
            ActC2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC2->Prologue = [&](UAct*) { return FActGroups{ { ActB1.Get(), ActB2.Get(), ActB3.Get() } }; };
            ActC2->Init(TEXT("ActC2"), Theater);

            TStrongObjectPtr<USingleTickAct> ActC3(NewObject<USingleTickAct>(GetTransientPackage()));
            ActC3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC3->Prologue = [&](UAct*) { return FActGroups{ { ActB1.Get(), ActB2.Get(), ActB3.Get() } }; };
            ActC3->Init(TEXT("ActC3"), Theater);

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActC1.Get(), ActC2.Get(), ActC3.Get() } }; };
            MainAct->Init(TEXT("MainAct"), Theater);

            MainAct->Perform();

            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);
            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);
            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);
            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);

            TestTrue(TEXT("Timed: ActA1 did not perform exactly once, Perform Count=") + FString::FromInt(ActA1->GetPerformCount()), ActA1->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActA2 did not perform exactly once, Perform Count=") + FString::FromInt(ActA2->GetPerformCount()), ActA2->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActA3 did not perform exactly once, Perform Count=") + FString::FromInt(ActA3->GetPerformCount()), ActA3->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActB1 did not perform exactly once, Perform Count=") + FString::FromInt(ActB1->GetPerformCount()), ActB1->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActB2 did not perform exactly once, Perform Count=") + FString::FromInt(ActB2->GetPerformCount()), ActB2->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActB3 did not perform exactly once, Perform Count=") + FString::FromInt(ActB3->GetPerformCount()), ActB3->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActC1 did not perform exactly once, Perform Count=") + FString::FromInt(ActC1->GetPerformCount()), ActC1->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActC2 did not perform exactly once, Perform Count=") + FString::FromInt(ActC2->GetPerformCount()), ActC2->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActC3 did not perform exactly once, Perform Count=") + FString::FromInt(ActC3->GetPerformCount()), ActC3->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: MainAct did not perform exactly once, Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActB1 performed before ActA1"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Timed: ActB1 performed before ActA2"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Timed: ActB1 performed before ActA3"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA3")));
            TestTrue(TEXT("Timed: ActB2 performed before ActA1"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Timed: ActB2 performed before ActA2"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Timed: ActB2 performed before ActA3"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA3")));
            TestTrue(TEXT("Timed: ActB3 performed before ActA1"), ExecutionOrder.Find(TEXT("ActB3")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Timed: ActB3 performed before ActA2"), ExecutionOrder.Find(TEXT("ActB3")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Timed: ActB3 performed before ActA3"), ExecutionOrder.Find(TEXT("ActB3")) > ExecutionOrder.Find(TEXT("ActA3")));
            TestTrue(TEXT("Timed: ActC1 performed before ActB1"), ExecutionOrder.Find(TEXT("ActC1")) > ExecutionOrder.Find(TEXT("ActB1")));
            TestTrue(TEXT("Timed: ActC1 performed before ActB2"), ExecutionOrder.Find(TEXT("ActC1")) > ExecutionOrder.Find(TEXT("ActB2")));
            TestTrue(TEXT("Timed: ActC1 performed before ActB3"), ExecutionOrder.Find(TEXT("ActC1")) > ExecutionOrder.Find(TEXT("ActB3")));
            TestTrue(TEXT("Timed: ActC2 performed before ActB1"), ExecutionOrder.Find(TEXT("ActC2")) > ExecutionOrder.Find(TEXT("ActB1")));
            TestTrue(TEXT("Timed: ActC2 performed before ActB2"), ExecutionOrder.Find(TEXT("ActC2")) > ExecutionOrder.Find(TEXT("ActB2")));
            TestTrue(TEXT("Timed: ActC2 performed before ActB3"), ExecutionOrder.Find(TEXT("ActC2")) > ExecutionOrder.Find(TEXT("ActB3")));
            TestTrue(TEXT("Timed: ActC3 performed before ActB1"), ExecutionOrder.Find(TEXT("ActC3")) > ExecutionOrder.Find(TEXT("ActB1")));
            TestTrue(TEXT("Timed: ActC3 performed before ActB2"), ExecutionOrder.Find(TEXT("ActC3")) > ExecutionOrder.Find(TEXT("ActB2")));
            TestTrue(TEXT("Timed: ActC3 performed before ActB3"), ExecutionOrder.Find(TEXT("ActC3")) > ExecutionOrder.Find(TEXT("ActB3")));
            TestTrue(TEXT("Timed: MainAct performed before ActC1"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActC1")));
            TestTrue(TEXT("Timed: MainAct performed before ActC2"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActC2")));
            TestTrue(TEXT("Timed: MainAct performed before ActC3"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActC3")));
        });

        It("PrologueSeqInstant3x3x3", [this]() {

            TArray<FString> ExecutionOrder;
            TStrongObjectPtr<UAct> ActA1(NewObject<UAct>(GetTransientPackage()));
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("ActA1"));

            TStrongObjectPtr<UAct> ActA2(NewObject<UAct>(GetTransientPackage()));
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("ActA2"));

            TStrongObjectPtr<UAct> ActA3(NewObject<UAct>(GetTransientPackage()));
            ActA3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA3->Init(TEXT("ActA3"));

            TStrongObjectPtr<UAct> ActB1(NewObject<UAct>(GetTransientPackage()));
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Init(TEXT("ActB1"));

            TStrongObjectPtr<UAct> ActB2(NewObject<UAct>(GetTransientPackage()));
            ActB2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB2->Init(TEXT("ActB2"));

            TStrongObjectPtr<UAct> ActB3(NewObject<UAct>(GetTransientPackage()));
            ActB3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB3->Init(TEXT("ActB3"));

            TStrongObjectPtr<UAct> ActC1(NewObject<UAct>(GetTransientPackage()));
            ActC1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC1->Init(TEXT("ActC1"));

            TStrongObjectPtr<UAct> ActC2(NewObject<UAct>(GetTransientPackage()));
            ActC2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC2->Init(TEXT("ActC2"));

            TStrongObjectPtr<UAct> ActC3(NewObject<UAct>(GetTransientPackage()));
            ActC3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC3->Init(TEXT("ActC3"));

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get(), ActA3.Get() }, { ActB1.Get(), ActB2.Get(), ActB3.Get() }, { ActC1.Get(), ActC2.Get(), ActC3.Get() } }; };
            MainAct->Init(TEXT("MainAct"));

            MainAct->Perform();

            TestTrue(TEXT("Instant: ActA1 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActA1->GetPerformCount()), ActA1->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActA2 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActA2->GetPerformCount()), ActA2->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActA3 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActA3->GetPerformCount()), ActA3->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActB1 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActB1->GetPerformCount()), ActB1->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActB2 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActB2->GetPerformCount()), ActB2->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActB3 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActB3->GetPerformCount()), ActB3->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActC1 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActC1->GetPerformCount()), ActC1->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActC2 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActC2->GetPerformCount()), ActC2->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActC3 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActC3->GetPerformCount()), ActC3->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: MainAct did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActB1 performed before ActA1 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Instant: ActB1 performed before ActA2 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Instant: ActB1 performed before ActA3 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA3")));
            TestTrue(TEXT("Instant: ActB2 performed before ActA1 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Instant: ActB2 performed before ActA2 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Instant: ActB2 performed before ActA3 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA3")));
            TestTrue(TEXT("Instant: ActB3 performed before ActA1 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB3")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Instant: ActB3 performed before ActA2 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB3")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Instant: ActB3 performed before ActA3 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB3")) > ExecutionOrder.Find(TEXT("ActA3")));
            TestTrue(TEXT("Instant: ActC1 performed before ActB1 in Seq() variation"), ExecutionOrder.Find(TEXT("ActC1")) > ExecutionOrder.Find(TEXT("ActB1")));
            TestTrue(TEXT("Instant: ActC1 performed before ActB2 in Seq() variation"), ExecutionOrder.Find(TEXT("ActC1")) > ExecutionOrder.Find(TEXT("ActB2")));
            TestTrue(TEXT("Instant: ActC1 performed before ActB3 in Seq() variation"), ExecutionOrder.Find(TEXT("ActC1")) > ExecutionOrder.Find(TEXT("ActB3")));
            TestTrue(TEXT("Instant: ActC2 performed before ActB1 in Seq() variation"), ExecutionOrder.Find(TEXT("ActC2")) > ExecutionOrder.Find(TEXT("ActB1")));
            TestTrue(TEXT("Instant: ActC2 performed before ActB2 in Seq() variation"), ExecutionOrder.Find(TEXT("ActC2")) > ExecutionOrder.Find(TEXT("ActB2")));
            TestTrue(TEXT("Instant: ActC2 performed before ActB3 in Seq() variation"), ExecutionOrder.Find(TEXT("ActC2")) > ExecutionOrder.Find(TEXT("ActB3")));
            TestTrue(TEXT("Instant: ActC3 performed before ActB1 in Seq() variation"), ExecutionOrder.Find(TEXT("ActC3")) > ExecutionOrder.Find(TEXT("ActB1")));
            TestTrue(TEXT("Instant: ActC3 performed before ActB2 in Seq() variation"), ExecutionOrder.Find(TEXT("ActC3")) > ExecutionOrder.Find(TEXT("ActB2")));
            TestTrue(TEXT("Instant: ActC3 performed before ActB3 in Seq() variation"), ExecutionOrder.Find(TEXT("ActC3")) > ExecutionOrder.Find(TEXT("ActB3")));
            TestTrue(TEXT("Instant: MainAct performed before ActC1 in Seq() variation"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActC1")));
            TestTrue(TEXT("Instant: MainAct performed before ActC2 in Seq() variation"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActC2")));
            TestTrue(TEXT("Instant: MainAct performed before ActC3 in Seq() variation"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActC3")));
        });

        It("PrologueSeqTimed3x3x3", [this]() {

            const float TickDeltaTime = 0.016f;
            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();
            TArray<FString> ExecutionOrder;
            TStrongObjectPtr<USingleTickAct> ActA1(NewObject<USingleTickAct>(GetTransientPackage()));
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("ActA1"), Theater);

            TStrongObjectPtr<USingleTickAct> ActA2(NewObject<USingleTickAct>(GetTransientPackage()));
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("ActA2"), Theater);

            TStrongObjectPtr<USingleTickAct> ActA3(NewObject<USingleTickAct>(GetTransientPackage()));
            ActA3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA3->Init(TEXT("ActA3"), Theater);

            TStrongObjectPtr<USingleTickAct> ActB1(NewObject<USingleTickAct>(GetTransientPackage()));
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Init(TEXT("ActB1"), Theater);

            TStrongObjectPtr<USingleTickAct> ActB2(NewObject<USingleTickAct>(GetTransientPackage()));
            ActB2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB2->Init(TEXT("ActB2"), Theater);

            TStrongObjectPtr<USingleTickAct> ActB3(NewObject<USingleTickAct>(GetTransientPackage()));
            ActB3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB3->Init(TEXT("ActB3"), Theater);

            TStrongObjectPtr<USingleTickAct> ActC1(NewObject<USingleTickAct>(GetTransientPackage()));
            ActC1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC1->Init(TEXT("ActC1"), Theater);

            TStrongObjectPtr<USingleTickAct> ActC2(NewObject<USingleTickAct>(GetTransientPackage()));
            ActC2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC2->Init(TEXT("ActC2"), Theater);

            TStrongObjectPtr<USingleTickAct> ActC3(NewObject<USingleTickAct>(GetTransientPackage()));
            ActC3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC3->Init(TEXT("ActC3"), Theater);

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get(), ActA3.Get() }, { ActB1.Get(), ActB2.Get(), ActB3.Get() }, { ActC1.Get(), ActC2.Get(), ActC3.Get() } }; };
            MainAct->Init(TEXT("MainAct"), Theater);

            MainAct->Perform();

            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);
            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);
            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);
            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);

            TestTrue(TEXT("Timed: ActA1 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActA1->GetPerformCount()), ActA1->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActA2 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActA2->GetPerformCount()), ActA2->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActA3 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActA3->GetPerformCount()), ActA3->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActB1 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActB1->GetPerformCount()), ActB1->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActB2 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActB2->GetPerformCount()), ActB2->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActB3 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActB3->GetPerformCount()), ActB3->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActC1 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActC1->GetPerformCount()), ActC1->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActC2 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActC2->GetPerformCount()), ActC2->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActC3 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActC3->GetPerformCount()), ActC3->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: MainAct did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActB1 performed before ActA1 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Timed: ActB1 performed before ActA2 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Timed: ActB1 performed before ActA3 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA3")));
            TestTrue(TEXT("Timed: ActB2 performed before ActA1 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Timed: ActB2 performed before ActA2 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Timed: ActB2 performed before ActA3 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA3")));
            TestTrue(TEXT("Timed: ActB3 performed before ActA1 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB3")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Timed: ActB3 performed before ActA2 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB3")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Timed: ActB3 performed before ActA3 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB3")) > ExecutionOrder.Find(TEXT("ActA3")));
            TestTrue(TEXT("Timed: ActC1 performed before ActB1 in Seq() variation"), ExecutionOrder.Find(TEXT("ActC1")) > ExecutionOrder.Find(TEXT("ActB1")));
            TestTrue(TEXT("Timed: ActC1 performed before ActB2 in Seq() variation"), ExecutionOrder.Find(TEXT("ActC1")) > ExecutionOrder.Find(TEXT("ActB2")));
            TestTrue(TEXT("Timed: ActC1 performed before ActB3 in Seq() variation"), ExecutionOrder.Find(TEXT("ActC1")) > ExecutionOrder.Find(TEXT("ActB3")));
            TestTrue(TEXT("Timed: ActC2 performed before ActB1 in Seq() variation"), ExecutionOrder.Find(TEXT("ActC2")) > ExecutionOrder.Find(TEXT("ActB1")));
            TestTrue(TEXT("Timed: ActC2 performed before ActB2 in Seq() variation"), ExecutionOrder.Find(TEXT("ActC2")) > ExecutionOrder.Find(TEXT("ActB2")));
            TestTrue(TEXT("Timed: ActC2 performed before ActB3 in Seq() variation"), ExecutionOrder.Find(TEXT("ActC2")) > ExecutionOrder.Find(TEXT("ActB3")));
            TestTrue(TEXT("Timed: ActC3 performed before ActB1 in Seq() variation"), ExecutionOrder.Find(TEXT("ActC3")) > ExecutionOrder.Find(TEXT("ActB1")));
            TestTrue(TEXT("Timed: ActC3 performed before ActB2 in Seq() variation"), ExecutionOrder.Find(TEXT("ActC3")) > ExecutionOrder.Find(TEXT("ActB2")));
            TestTrue(TEXT("Timed: ActC3 performed before ActB3 in Seq() variation"), ExecutionOrder.Find(TEXT("ActC3")) > ExecutionOrder.Find(TEXT("ActB3")));
            TestTrue(TEXT("Timed: MainAct performed before ActC1 in Seq() variation"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActC1")));
            TestTrue(TEXT("Timed: MainAct performed before ActC2 in Seq() variation"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActC2")));
            TestTrue(TEXT("Timed: MainAct performed before ActC3 in Seq() variation"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActC3")));
        });
    });
}
