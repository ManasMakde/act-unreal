#include "ActPrologue2Tests.h"
#include "UObject/StrongObjectPtr.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Components/ActorComponent.h"
#include "Act.h"
#include "Theater.h"
#include "ActTestUtilities.h"


// 1. Does prologue chain {{actA1, actA2}} work?
// 1. Does prologue chain {{actA1, actA2}, {actB1, actB2}} work?
// 1. Does prologue chain {{actA1, actA2}, {actB1, actB2}, {actC1, actC2}} work?


using FActGroups = TArray<TArray<UAct*>>;


void FActPrologue2Spec::Define() {

    Describe("Prologue2", [this]() {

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

        It("PrologueInstant2", [this]() {

            TArray<FString> ExecutionOrder;
            TStrongObjectPtr<UAct> ActA1(NewObject<UAct>(GetTransientPackage()));
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("ActA1"));

            TStrongObjectPtr<UAct> ActA2(NewObject<UAct>(GetTransientPackage()));
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("ActA2"));

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() } }; };
            MainAct->Init(TEXT("MainAct"));

            MainAct->Perform();

            TestTrue(TEXT("ActA1 did not perform, Perform Count=") + FString::FromInt(ActA1->GetPerformCount()), ActA1->GetPerformCount() == 1);
            TestTrue(TEXT("ActA2 did not perform, Perform Count=") + FString::FromInt(ActA2->GetPerformCount()), ActA2->GetPerformCount() == 1);
            TestTrue(TEXT("MainAct did not perform, Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == 1);
            TestTrue(TEXT("MainAct performed before ActA1"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("MainAct performed before ActA2"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActA2")));
        });

        It("PrologueSeqInstant2", [this]() {

            TArray<FString> ExecutionOrder;
            TStrongObjectPtr<UAct> ActA1(NewObject<UAct>(GetTransientPackage()));
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("ActA1"));

            TStrongObjectPtr<UAct> ActA2(NewObject<UAct>(GetTransientPackage()));
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("ActA2"));

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() } }; };
            MainAct->Init(TEXT("MainAct"));

            MainAct->Perform();

            TestTrue(TEXT("ActA1 did not perform in Seq() variation, Perform Count=") + FString::FromInt(ActA1->GetPerformCount()), ActA1->GetPerformCount() == 1);
            TestTrue(TEXT("ActA2 did not perform in Seq() variation, Perform Count=") + FString::FromInt(ActA2->GetPerformCount()), ActA2->GetPerformCount() == 1);
            TestTrue(TEXT("MainAct did not perform in Seq() variation, Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == 1);
            TestTrue(TEXT("MainAct performed before ActA1 in Seq() variation"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("MainAct performed before ActA2 in Seq() variation"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActA2")));
        });

        It("PrologueInstant2x2", [this]() {

            TArray<FString> ExecutionOrder;
            TStrongObjectPtr<UAct> ActA1(NewObject<UAct>(GetTransientPackage()));
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("ActA1"));

            TStrongObjectPtr<UAct> ActA2(NewObject<UAct>(GetTransientPackage()));
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("ActA2"));

            TStrongObjectPtr<UAct> ActB1(NewObject<UAct>(GetTransientPackage()));
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() } }; };
            ActB1->Init(TEXT("ActB1"));

            TStrongObjectPtr<UAct> ActB2(NewObject<UAct>(GetTransientPackage()));
            ActB2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB2->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() } }; };
            ActB2->Init(TEXT("ActB2"));

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActB1.Get(), ActB2.Get() } }; };
            MainAct->Init(TEXT("MainAct"));

            MainAct->Perform();

            TestTrue(TEXT("Instant: ActA1 did not perform exactly twice, Perform Count=") + FString::FromInt(ActA1->GetPerformCount()), ActA1->GetPerformCount() == 2);
            TestTrue(TEXT("Instant: ActA2 did not perform exactly twice, Perform Count=") + FString::FromInt(ActA2->GetPerformCount()), ActA2->GetPerformCount() == 2);
            TestTrue(TEXT("Instant: ActB1 did not perform exactly once, Perform Count=") + FString::FromInt(ActB1->GetPerformCount()), ActB1->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActB2 did not perform exactly once, Perform Count=") + FString::FromInt(ActB2->GetPerformCount()), ActB2->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: MainAct did not perform exactly once, Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActB1 performed before ActA1"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Instant: ActB1 performed before ActA2"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Instant: ActB2 performed before ActA1"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Instant: ActB2 performed before ActA2"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Instant: MainAct performed before ActB1"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActB1")));
            TestTrue(TEXT("Instant: MainAct performed before ActB2"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActB2")));
        });

        It("PrologueTimed2x2", [this]() {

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

            TStrongObjectPtr<USingleTickAct> ActB1(NewObject<USingleTickAct>(GetTransientPackage()));
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() } }; };
            ActB1->Init(TEXT("ActB1"), Theater);

            TStrongObjectPtr<USingleTickAct> ActB2(NewObject<USingleTickAct>(GetTransientPackage()));
            ActB2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB2->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() } }; };
            ActB2->Init(TEXT("ActB2"), Theater);

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActB1.Get(), ActB2.Get() } }; };
            MainAct->Init(TEXT("MainAct"), Theater);

            MainAct->Perform();

            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);
            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);
            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);

            UE_LOG(LogTemp, Log, TEXT("execution order=>%s"), *FString::Join(ExecutionOrder, TEXT(", ")));

            TestTrue(TEXT("Timed: ActA1 did not perform exactly once, Perform Count=") + FString::FromInt(ActA1->GetPerformCount()), ActA1->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActA2 did not perform exactly once, Perform Count=") + FString::FromInt(ActA2->GetPerformCount()), ActA2->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActB1 did not perform exactly once, Perform Count=") + FString::FromInt(ActB1->GetPerformCount()), ActB1->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActB2 did not perform exactly once, Perform Count=") + FString::FromInt(ActB2->GetPerformCount()), ActB2->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: MainAct did not perform exactly once, Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActB1 performed before ActA1"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Timed: ActB1 performed before ActA2"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Timed: ActB2 performed before ActA1"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Timed: ActB2 performed before ActA2"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Timed: MainAct performed before ActB1"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActB1")));
            TestTrue(TEXT("Timed: MainAct performed before ActB2"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActB2")));
        });

        It("PrologueSeqInstant2x2", [this]() {

            const TArray<FString> IdealOrder = { TEXT("ActA1"), TEXT("ActA2"), TEXT("ActB1"), TEXT("ActB2"), TEXT("MainAct") };
            TArray<FString> ExecutionOrder;
            TStrongObjectPtr<UAct> ActA1(NewObject<UAct>(GetTransientPackage()));
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("ActA1"));

            TStrongObjectPtr<UAct> ActA2(NewObject<UAct>(GetTransientPackage()));
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("ActA2"));

            TStrongObjectPtr<UAct> ActB1(NewObject<UAct>(GetTransientPackage()));
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Init(TEXT("ActB1"));

            TStrongObjectPtr<UAct> ActB2(NewObject<UAct>(GetTransientPackage()));
            ActB2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB2->Init(TEXT("ActB2"));

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() }, { ActB1.Get(), ActB2.Get() } }; };
            MainAct->Init(TEXT("MainAct"));

            MainAct->Perform();

            const bool bIsInCorrectOrder = ExecutionOrder == IdealOrder;
            TestTrue(TEXT("Incorrect execution order\nExpected Order=[") + FString::Join(IdealOrder, TEXT(", ")) + TEXT("]\nOutput Order=[") + FString::Join(ExecutionOrder, TEXT(", ")) + TEXT("]"), bIsInCorrectOrder);

            TestTrue(TEXT("Instant: ActA1 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActA1->GetPerformCount()), ActA1->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActA2 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActA2->GetPerformCount()), ActA2->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActB1 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActB1->GetPerformCount()), ActB1->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActB2 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActB2->GetPerformCount()), ActB2->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: MainAct did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == 1);
        });

        It("PrologueSeqTimed2x2", [this]() {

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

            TStrongObjectPtr<USingleTickAct> ActB1(NewObject<USingleTickAct>(GetTransientPackage()));
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Init(TEXT("ActB1"), Theater);

            TStrongObjectPtr<USingleTickAct> ActB2(NewObject<USingleTickAct>(GetTransientPackage()));
            ActB2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB2->Init(TEXT("ActB2"), Theater);

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() }, { ActB1.Get(), ActB2.Get() } }; };
            MainAct->Init(TEXT("MainAct"), Theater);

            MainAct->Perform();

            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);
            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);
            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);

            TestTrue(TEXT("Timed: ActA1 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActA1->GetPerformCount()), ActA1->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActA2 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActA2->GetPerformCount()), ActA2->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActB1 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActB1->GetPerformCount()), ActB1->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActB2 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActB2->GetPerformCount()), ActB2->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: MainAct did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActB1 performed before ActA1 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Timed: ActB1 performed before ActA2 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Timed: ActB2 performed before ActA1 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Timed: ActB2 performed before ActA2 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB2")) > ExecutionOrder.Find(TEXT("ActA2")));
            TestTrue(TEXT("Timed: MainAct performed before ActB1 in Seq() variation"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActB1")));
            TestTrue(TEXT("Timed: MainAct performed before ActB2 in Seq() variation"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActB2")));
        });

        It("PrologueInstant2x2x2", [this]() {

            TArray<FString> ExecutionOrder;
            TStrongObjectPtr<UAct> ActA1(NewObject<UAct>(GetTransientPackage()));
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("ActA1"));

            TStrongObjectPtr<UAct> ActA2(NewObject<UAct>(GetTransientPackage()));
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("ActA2"));

            TStrongObjectPtr<UAct> ActB1(NewObject<UAct>(GetTransientPackage()));
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() } }; };
            ActB1->Init(TEXT("ActB1"));

            TStrongObjectPtr<UAct> ActB2(NewObject<UAct>(GetTransientPackage()));
            ActB2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB2->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() } }; };
            ActB2->Init(TEXT("ActB2"));

            TStrongObjectPtr<UAct> ActC1(NewObject<UAct>(GetTransientPackage()));
            ActC1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC1->Prologue = [&](UAct*) { return FActGroups{ { ActB1.Get(), ActB2.Get() } }; };
            ActC1->Init(TEXT("ActC1"));

            TStrongObjectPtr<UAct> ActC2(NewObject<UAct>(GetTransientPackage()));
            ActC2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC2->Prologue = [&](UAct*) { return FActGroups{ { ActB1.Get(), ActB2.Get() } }; };
            ActC2->Init(TEXT("ActC2"));

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActC1.Get(), ActC2.Get() } }; };
            MainAct->Init(TEXT("MainAct"));

            MainAct->Perform();

            TestTrue(TEXT("Instant: ActA1 did not perform exactly 4 times, Perform Count=") + FString::FromInt(ActA1->GetPerformCount()), ActA1->GetPerformCount() == 4);
            TestTrue(TEXT("Instant: ActA2 did not perform exactly 4 times, Perform Count=") + FString::FromInt(ActA2->GetPerformCount()), ActA2->GetPerformCount() == 4);
            TestTrue(TEXT("Instant: ActB1 did not perform exactly 2 times, Perform Count=") + FString::FromInt(ActB1->GetPerformCount()), ActB1->GetPerformCount() == 2);
            TestTrue(TEXT("Instant: ActB2 did not perform exactly 2 times, Perform Count=") + FString::FromInt(ActB2->GetPerformCount()), ActB2->GetPerformCount() == 2);
            TestTrue(TEXT("Instant: ActC1 did not perform exactly once, Perform Count=") + FString::FromInt(ActC1->GetPerformCount()), ActC1->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActC2 did not perform exactly once, Perform Count=") + FString::FromInt(ActC2->GetPerformCount()), ActC2->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: MainAct did not perform exactly once, Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActB1 performed before ActA1"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Instant: ActC1 performed before ActB1"), ExecutionOrder.Find(TEXT("ActC1")) > ExecutionOrder.Find(TEXT("ActB1")));
            TestTrue(TEXT("Instant: MainAct performed before ActC1"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActC1")));
        });

        It("PrologueTimed2x2x2", [this]() {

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

            TStrongObjectPtr<USingleTickAct> ActB1(NewObject<USingleTickAct>(GetTransientPackage()));
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() } }; };
            ActB1->Init(TEXT("ActB1"), Theater);

            TStrongObjectPtr<USingleTickAct> ActB2(NewObject<USingleTickAct>(GetTransientPackage()));
            ActB2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB2->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() } }; };
            ActB2->Init(TEXT("ActB2"), Theater);

            TStrongObjectPtr<USingleTickAct> ActC1(NewObject<USingleTickAct>(GetTransientPackage()));
            ActC1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC1->Prologue = [&](UAct*) { return FActGroups{ { ActB1.Get(), ActB2.Get() } }; };
            ActC1->Init(TEXT("ActC1"), Theater);

            TStrongObjectPtr<USingleTickAct> ActC2(NewObject<USingleTickAct>(GetTransientPackage()));
            ActC2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC2->Prologue = [&](UAct*) { return FActGroups{ { ActB1.Get(), ActB2.Get() } }; };
            ActC2->Init(TEXT("ActC2"), Theater);

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActC1.Get(), ActC2.Get() } }; };
            MainAct->Init(TEXT("MainAct"), Theater);

            MainAct->Perform();

            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);
            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);
            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);
            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);

            TestTrue(TEXT("Timed: ActA1 did not perform exactly once, Perform Count=") + FString::FromInt(ActA1->GetPerformCount()), ActA1->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActA2 did not perform exactly once, Perform Count=") + FString::FromInt(ActA2->GetPerformCount()), ActA2->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActB1 did not perform exactly once, Perform Count=") + FString::FromInt(ActB1->GetPerformCount()), ActB1->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActB2 did not perform exactly once, Perform Count=") + FString::FromInt(ActB2->GetPerformCount()), ActB2->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActC1 did not perform exactly once, Perform Count=") + FString::FromInt(ActC1->GetPerformCount()), ActC1->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActC2 did not perform exactly once, Perform Count=") + FString::FromInt(ActC2->GetPerformCount()), ActC2->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: MainAct did not perform exactly once, Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActB1 performed before ActA1"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Timed: ActC1 performed before ActB1"), ExecutionOrder.Find(TEXT("ActC1")) > ExecutionOrder.Find(TEXT("ActB1")));
            TestTrue(TEXT("Timed: MainAct performed before ActC1"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActC1")));
        });

        It("PrologueSeqInstant2x2x2", [this]() {

            TArray<FString> ExecutionOrder;
            TStrongObjectPtr<UAct> ActA1(NewObject<UAct>(GetTransientPackage()));
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("ActA1"));

            TStrongObjectPtr<UAct> ActA2(NewObject<UAct>(GetTransientPackage()));
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("ActA2"));

            TStrongObjectPtr<UAct> ActB1(NewObject<UAct>(GetTransientPackage()));
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Init(TEXT("ActB1"));

            TStrongObjectPtr<UAct> ActB2(NewObject<UAct>(GetTransientPackage()));
            ActB2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB2->Init(TEXT("ActB2"));

            TStrongObjectPtr<UAct> ActC1(NewObject<UAct>(GetTransientPackage()));
            ActC1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC1->Init(TEXT("ActC1"));

            TStrongObjectPtr<UAct> ActC2(NewObject<UAct>(GetTransientPackage()));
            ActC2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC2->Init(TEXT("ActC2"));

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() }, { ActB1.Get(), ActB2.Get() }, { ActC1.Get(), ActC2.Get() } }; };
            MainAct->Init(TEXT("MainAct"));

            MainAct->Perform();

            TestTrue(TEXT("Instant: ActA1 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActA1->GetPerformCount()), ActA1->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActA2 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActA2->GetPerformCount()), ActA2->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActB1 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActB1->GetPerformCount()), ActB1->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActB2 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActB2->GetPerformCount()), ActB2->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActC1 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActC1->GetPerformCount()), ActC1->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActC2 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActC2->GetPerformCount()), ActC2->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: MainAct did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == 1);
            TestTrue(TEXT("Instant: ActB1 performed before ActA1 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Instant: ActC1 performed before ActB1 in Seq() variation"), ExecutionOrder.Find(TEXT("ActC1")) > ExecutionOrder.Find(TEXT("ActB1")));
            TestTrue(TEXT("Instant: MainAct performed before ActC1 in Seq() variation"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActC1")));
        });

        It("PrologueSeqTimed2x2x2", [this]() {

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

            TStrongObjectPtr<USingleTickAct> ActB1(NewObject<USingleTickAct>(GetTransientPackage()));
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Init(TEXT("ActB1"), Theater);

            TStrongObjectPtr<USingleTickAct> ActB2(NewObject<USingleTickAct>(GetTransientPackage()));
            ActB2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB2->Init(TEXT("ActB2"), Theater);

            TStrongObjectPtr<USingleTickAct> ActC1(NewObject<USingleTickAct>(GetTransientPackage()));
            ActC1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC1->Init(TEXT("ActC1"), Theater);

            TStrongObjectPtr<USingleTickAct> ActC2(NewObject<USingleTickAct>(GetTransientPackage()));
            ActC2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC2->Init(TEXT("ActC2"), Theater);

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() }, { ActB1.Get(), ActB2.Get() }, { ActC1.Get(), ActC2.Get() } }; };
            MainAct->Init(TEXT("MainAct"), Theater);

            MainAct->Perform();

            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);
            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);
            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);
            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);

            TestTrue(TEXT("Timed: ActA1 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActA1->GetPerformCount()), ActA1->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActA2 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActA2->GetPerformCount()), ActA2->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActB1 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActB1->GetPerformCount()), ActB1->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActB2 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActB2->GetPerformCount()), ActB2->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActC1 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActC1->GetPerformCount()), ActC1->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActC2 did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActC2->GetPerformCount()), ActC2->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: MainAct did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == 1);
            TestTrue(TEXT("Timed: ActB1 performed before ActA1 in Seq() variation"), ExecutionOrder.Find(TEXT("ActB1")) > ExecutionOrder.Find(TEXT("ActA1")));
            TestTrue(TEXT("Timed: ActC1 performed before ActB1 in Seq() variation"), ExecutionOrder.Find(TEXT("ActC1")) > ExecutionOrder.Find(TEXT("ActB1")));
            TestTrue(TEXT("Timed: MainAct performed before ActC1 in Seq() variation"), ExecutionOrder.Find(TEXT("MainAct")) > ExecutionOrder.Find(TEXT("ActC1")));
        });
    });
}
