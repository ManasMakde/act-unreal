#include "ActPrologueComplexTests.h"
#include "UObject/StrongObjectPtr.h"
#include "Engine/World.h"
#include "Act.h"
#include "Theater.h"
#include "ActTestUtilities.h"


// 1. Does this prologue chain work:   Main.p=[[A1, A2]]   A1.p=[[C1, C2], [B1, B2]]   A2.p=[[C3, C4], [B3, B4]]
// 2. Does above prologue chain work timed?

// 3. Does this prologue chain work:   Main.p=[[A1, A2]]   A1.p=[[D1, D2], [C1, C2], [B1]]   A2.p=[[D1, D2], [C1, C2], [B1]]
// 4. Does above prologue chain work timed?

// 5. Does this prologue chain work:   Main.p=[[A1, A2]]   A1.p=[[D1, D2], [C1, C2], [B1, B2]]   A2.p=[[D1, D2], [C1, C2], [B1, B2]]
// 6. Does above prologue chain work timed?

// 7. Does this prologue chain work:   Main.p=[[A1, A2]]   A1.p=[[B1, B2]]   A2.p=[[B3, B4]]   B1.p=[[Y1, Y2], [X1, X2]]   B2.p=[[Y3, Y4], [X3, X4]]   B3.p=[[Y5, Y6], [X5, X6]]   B4.p=[[Y7, Y8], [X7, X8]]
// 8. Does above prologue chain work timed?

// 9. Does this prologue chain work:   Main.p=[[A1, A2]]   A1.p=[[D1, D2], [C1, C2], [B1, B2]]   A2.p=[[D3, D4], [C3, C4], [B3, B4]]
// 10. Does above prologue chain work timed?

// 11. Does this prologue chain work:   Main.p=[[A1, A2]]   A1.p=[[C1, C2], [B1, B2]]   A2.p=[[C3, C4], [B1, B2]]
// 12. Does above prologue chain work timed?

// 13. Does this prologue chain work:   Main.p=[[A1, A2]]   A1.p=[[D1, D2], [C1, C2], [B1, B2]]   A2.p=[[D3, D4], [C1, C2], [B1, B2]]
// 14. Does above prologue chain work timed?

// 15. Does this prologue chain work:   Main.p=[[A1, A2]]   A1.p=[[D1, D2], [C1, C2], [B1, B2]]   A2.p=[[D1, D2], [C3, C4], [B1, B2]]
// 16. Does above prologue chain work timed?


using FActGroups = TArray<TArray<UAct*>>;


void FActPrologueComplexSpec::Define() {

    Describe("PrologueComplex", [this]() {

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

        It("PrologueComplex1Instant", [this]() {  // 1

            TArray<FString> ExecutionOrder;
            const TArray<FString> IdealOrder = { TEXT("C1"), TEXT("C2"), TEXT("B1"), TEXT("B2"), TEXT("A1"), TEXT("C3"), TEXT("C4"), TEXT("B3"), TEXT("B4"), TEXT("A2"), TEXT("Main") };


            TStrongObjectPtr<UAct> ActC1(NewObject<UAct>(GetTransientPackage()));
            ActC1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC1->Init(TEXT("C1"));

            TStrongObjectPtr<UAct> ActC2(NewObject<UAct>(GetTransientPackage()));
            ActC2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC2->Init(TEXT("C2"));

            TStrongObjectPtr<UAct> ActC3(NewObject<UAct>(GetTransientPackage()));
            ActC3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC3->Init(TEXT("C3"));

            TStrongObjectPtr<UAct> ActC4(NewObject<UAct>(GetTransientPackage()));
            ActC4->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC4->Init(TEXT("C4"));



            TStrongObjectPtr<UAct> ActB1(NewObject<UAct>(GetTransientPackage()));
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Init(TEXT("B1"));

            TStrongObjectPtr<UAct> ActB2(NewObject<UAct>(GetTransientPackage()));
            ActB2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB2->Init(TEXT("B2"));

            TStrongObjectPtr<UAct> ActB3(NewObject<UAct>(GetTransientPackage()));
            ActB3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB3->Init(TEXT("B3"));

            TStrongObjectPtr<UAct> ActB4(NewObject<UAct>(GetTransientPackage()));
            ActB4->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB4->Init(TEXT("B4"));



            TStrongObjectPtr<UAct> ActA1(NewObject<UAct>(GetTransientPackage()));
            ActA1->Prologue = [&](UAct*) { return FActGroups{ { ActC1.Get(), ActC2.Get() }, { ActB1.Get(), ActB2.Get() } }; };
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("A1"));

            TStrongObjectPtr<UAct> ActA2(NewObject<UAct>(GetTransientPackage()));
            ActA2->Prologue = [&](UAct*) { return FActGroups{ { ActC3.Get(), ActC4.Get() }, { ActB3.Get(), ActB4.Get() } }; };
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("A2"));



            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() } }; };
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Init(TEXT("Main"));


            // Perform & check twice
            for (int32 i = 0; i < 2; i++) {
                ExecutionOrder.Empty();
                MainAct->Perform();

                const bool bIsInCorrectOrder = ExecutionOrder == IdealOrder;
                TestTrue(FString::Printf(TEXT("Incorrect execution order in attempt %d\nExpected Order=["), i + 1) + FString::Join(IdealOrder, TEXT(", ")) + TEXT("]\nOutput Order=[") + FString::Join(ExecutionOrder, TEXT(", ")) + TEXT("]"), bIsInCorrectOrder);
            }
        });

        It("PrologueComplex1Timed", [this]() {  // 2

            const int32 MaxFrames = 100;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);
            TArray<FString> ExecutionOrder;


            TStrongObjectPtr<UTickWaitAct> ActC1(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActC1->TicksToWait = 3;
            ActC1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC1->Init(TEXT("C1"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActC2(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActC2->TicksToWait = 1;
            ActC2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC2->Init(TEXT("C2"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActC3(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActC3->TicksToWait = 5;
            ActC3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC3->Init(TEXT("C3"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActC4(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActC4->TicksToWait = 2;
            ActC4->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC4->Init(TEXT("C4"), Theater);



            TStrongObjectPtr<UTickWaitAct> ActB1(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActB1->TicksToWait = 4;
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Init(TEXT("B1"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActB2(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActB2->TicksToWait = 2;
            ActB2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB2->Init(TEXT("B2"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActB3(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActB3->TicksToWait = 1;
            ActB3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB3->Init(TEXT("B3"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActB4(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActB4->TicksToWait = 3;
            ActB4->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB4->Init(TEXT("B4"), Theater);



            TStrongObjectPtr<UTickWaitAct> ActA1(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActA1->TicksToWait = 2;
            ActA1->Prologue = [&](UAct*) { return FActGroups{ { ActC1.Get(), ActC2.Get() }, { ActB1.Get(), ActB2.Get() } }; };
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("A1"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActA2(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActA2->TicksToWait = 4;
            ActA2->Prologue = [&](UAct*) { return FActGroups{ { ActC3.Get(), ActC4.Get() }, { ActB3.Get(), ActB4.Get() } }; };
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("A2"), Theater);



            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() } }; };
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Init(TEXT("Main"), Theater);


            // Groups to compare
            const TArray<FString> GroupC12 = { TEXT("C1"), TEXT("C2") };
            const TArray<FString> GroupC34 = { TEXT("C3"), TEXT("C4") };
            const TArray<FString> GroupB12 = { TEXT("B1"), TEXT("B2") };
            const TArray<FString> GroupB34 = { TEXT("B3"), TEXT("B4") };
            const TArray<FString> GroupA1 = { TEXT("A1") };
            const TArray<FString> GroupA2 = { TEXT("A2") };
            const TArray<FString> GroupA = { TEXT("A1"), TEXT("A2") };
            const TArray<FString> GroupMain = { TEXT("Main") };


            // Perform & check twice
            for (int32 i = 0; i < 2; i++) {
                ExecutionOrder.Empty();
                MainAct->Perform();

                // Wait until main act ends
                int32 Frame = 0;
                while (MainAct->IsPerforming() && Frame < MaxFrames) {
                    FActTestUtilities::TickTheater(Theater);
                    Frame++;
                }

                const FString Prefix = FString::Printf(TEXT("Timed attempt %d: "), i + 1);
                TestFalse(Prefix + TEXT("Main act still performing after ") + FString::FromInt(MaxFrames) + TEXT(" frames!"), MainAct->IsPerforming());

                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupC12, GroupB12, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupB12, GroupA1, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupC34, GroupB34, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupB34, GroupA2, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupA, GroupMain, Prefix);
            }
        });


        It("PrologueComplex2Instant", [this]() {  // 3

            TArray<FString> ExecutionOrder;
            const TArray<FString> IdealOrder = { TEXT("D1"), TEXT("D2"), TEXT("C1"), TEXT("C2"), TEXT("B1"), TEXT("A1"), TEXT("D1"), TEXT("D2"), TEXT("C1"), TEXT("C2"), TEXT("B1"), TEXT("A2"), TEXT("Main") };


            TStrongObjectPtr<UAct> ActD1(NewObject<UAct>(GetTransientPackage()));
            ActD1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActD1->Init(TEXT("D1"));

            TStrongObjectPtr<UAct> ActD2(NewObject<UAct>(GetTransientPackage()));
            ActD2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActD2->Init(TEXT("D2"));



            TStrongObjectPtr<UAct> ActC1(NewObject<UAct>(GetTransientPackage()));
            ActC1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC1->Init(TEXT("C1"));

            TStrongObjectPtr<UAct> ActC2(NewObject<UAct>(GetTransientPackage()));
            ActC2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC2->Init(TEXT("C2"));



            TStrongObjectPtr<UAct> ActB1(NewObject<UAct>(GetTransientPackage()));
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Init(TEXT("B1"));



            TStrongObjectPtr<UAct> ActA1(NewObject<UAct>(GetTransientPackage()));
            ActA1->Prologue = [&](UAct*) { return FActGroups{ { ActD1.Get(), ActD2.Get() }, { ActC1.Get(), ActC2.Get() }, { ActB1.Get() } }; };
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("A1"));

            TStrongObjectPtr<UAct> ActA2(NewObject<UAct>(GetTransientPackage()));
            ActA2->Prologue = [&](UAct*) { return FActGroups{ { ActD1.Get(), ActD2.Get() }, { ActC1.Get(), ActC2.Get() }, { ActB1.Get() } }; };
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("A2"));



            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() } }; };
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Init(TEXT("Main"));


            // Perform & check twice
            for (int32 i = 0; i < 2; i++) {
                ExecutionOrder.Empty();
                MainAct->Perform();

                const FString Prefix = FString::Printf(TEXT("Instant attempt %d: "), i + 1);
                const bool bIsInCorrectOrder = ExecutionOrder == IdealOrder;
                TestTrue(Prefix + TEXT("Incorrect execution order, Expected Order=[") + FString::Join(IdealOrder, TEXT(", ")) + TEXT("]\nOutput Order=[") + FString::Join(ExecutionOrder, TEXT(", ")) + TEXT("]"), bIsInCorrectOrder);
            }
        });

        It("PrologueComplex2Timed", [this]() {  // 4

            const int32 MaxFrames = 100;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);
            TArray<FString> ExecutionOrder;


            TStrongObjectPtr<UTickWaitAct> ActD1(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActD1->TicksToWait = 2;
            ActD1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActD1->Init(TEXT("D1"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActD2(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActD2->TicksToWait = 4;
            ActD2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActD2->Init(TEXT("D2"), Theater);



            TStrongObjectPtr<UTickWaitAct> ActC1(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActC1->TicksToWait = 3;
            ActC1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC1->Init(TEXT("C1"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActC2(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActC2->TicksToWait = 1;
            ActC2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC2->Init(TEXT("C2"), Theater);



            TStrongObjectPtr<UTickWaitAct> ActB1(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActB1->TicksToWait = 2;
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Init(TEXT("B1"), Theater);



            TStrongObjectPtr<UTickWaitAct> ActA1(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActA1->TicksToWait = 5;
            ActA1->Prologue = [&](UAct*) { return FActGroups{ { ActD1.Get(), ActD2.Get() }, { ActC1.Get(), ActC2.Get() }, { ActB1.Get() } }; };
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("A1"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActA2(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActA2->TicksToWait = 1;
            ActA2->Prologue = [&](UAct*) { return FActGroups{ { ActD1.Get(), ActD2.Get() }, { ActC1.Get(), ActC2.Get() }, { ActB1.Get() } }; };
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("A2"), Theater);



            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() } }; };
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Init(TEXT("Main"), Theater);


            // Groups to compare
            const TArray<FString> GroupD = { TEXT("D1"), TEXT("D2") };
            const TArray<FString> GroupC = { TEXT("C1"), TEXT("C2") };
            const TArray<FString> GroupB = { TEXT("B1") };
            const TArray<FString> GroupA = { TEXT("A1"), TEXT("A2") };
            const TArray<FString> GroupMain = { TEXT("Main") };


            // Perform & check twice
            for (int32 i = 0; i < 2; i++) {
                ExecutionOrder.Empty();
                MainAct->Perform();

                // Wait until main act ends
                int32 Frame = 0;
                while (MainAct->IsPerforming() && Frame < MaxFrames) {
                    FActTestUtilities::TickTheater(Theater);
                    Frame++;
                }

                const FString Prefix = FString::Printf(TEXT("Timed attempt %d: "), i + 1);
                TestFalse(Prefix + TEXT("Main act still performing after ") + FString::FromInt(MaxFrames) + TEXT(" frames!"), MainAct->IsPerforming());

                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupD, GroupC, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupC, GroupB, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupB, GroupA, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupA, GroupMain, Prefix);
            }
        });


        It("PrologueComplex3Instant", [this]() {  // 5

            TArray<FString> ExecutionOrder;
            const TArray<FString> IdealOrder = { TEXT("D1"), TEXT("D2"), TEXT("C1"), TEXT("C2"), TEXT("B1"), TEXT("B2"), TEXT("A1"), TEXT("D1"), TEXT("D2"), TEXT("C1"), TEXT("C2"), TEXT("B1"), TEXT("B2"), TEXT("A2"), TEXT("Main") };


            TStrongObjectPtr<UAct> ActD1(NewObject<UAct>(GetTransientPackage()));
            ActD1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActD1->Init(TEXT("D1"));

            TStrongObjectPtr<UAct> ActD2(NewObject<UAct>(GetTransientPackage()));
            ActD2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActD2->Init(TEXT("D2"));



            TStrongObjectPtr<UAct> ActC1(NewObject<UAct>(GetTransientPackage()));
            ActC1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC1->Init(TEXT("C1"));

            TStrongObjectPtr<UAct> ActC2(NewObject<UAct>(GetTransientPackage()));
            ActC2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC2->Init(TEXT("C2"));



            TStrongObjectPtr<UAct> ActB1(NewObject<UAct>(GetTransientPackage()));
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Init(TEXT("B1"));

            TStrongObjectPtr<UAct> ActB2(NewObject<UAct>(GetTransientPackage()));
            ActB2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB2->Init(TEXT("B2"));



            TStrongObjectPtr<UAct> ActA1(NewObject<UAct>(GetTransientPackage()));
            ActA1->Prologue = [&](UAct*) { return FActGroups{ { ActD1.Get(), ActD2.Get() }, { ActC1.Get(), ActC2.Get() }, { ActB1.Get(), ActB2.Get() } }; };
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("A1"));

            TStrongObjectPtr<UAct> ActA2(NewObject<UAct>(GetTransientPackage()));
            ActA2->Prologue = [&](UAct*) { return FActGroups{ { ActD1.Get(), ActD2.Get() }, { ActC1.Get(), ActC2.Get() }, { ActB1.Get(), ActB2.Get() } }; };
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("A2"));



            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() } }; };
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Init(TEXT("Main"));


            // Perform & check twice
            for (int32 i = 0; i < 2; i++) {
                ExecutionOrder.Empty();
                MainAct->Perform();

                const FString Prefix = FString::Printf(TEXT("Instant attempt %d: "), i + 1);
                const bool bIsInCorrectOrder = ExecutionOrder == IdealOrder;
                TestTrue(Prefix + TEXT("Incorrect execution order, Expected Order=[") + FString::Join(IdealOrder, TEXT(", ")) + TEXT("]\nOutput Order=[") + FString::Join(ExecutionOrder, TEXT(", ")) + TEXT("]"), bIsInCorrectOrder);
            }
        });

        It("PrologueComplex3Timed", [this]() {  // 6

            const int32 MaxFrames = 100;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);
            TArray<FString> ExecutionOrder;


            TStrongObjectPtr<UTickWaitAct> ActD1(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActD1->TicksToWait = 2;
            ActD1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActD1->Init(TEXT("D1"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActD2(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActD2->TicksToWait = 4;
            ActD2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActD2->Init(TEXT("D2"), Theater);



            TStrongObjectPtr<UTickWaitAct> ActC1(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActC1->TicksToWait = 3;
            ActC1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC1->Init(TEXT("C1"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActC2(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActC2->TicksToWait = 1;
            ActC2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC2->Init(TEXT("C2"), Theater);



            TStrongObjectPtr<UTickWaitAct> ActB1(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActB1->TicksToWait = 2;
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Init(TEXT("B1"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActB2(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActB2->TicksToWait = 5;
            ActB2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB2->Init(TEXT("B2"), Theater);



            TStrongObjectPtr<UTickWaitAct> ActA1(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActA1->TicksToWait = 5;
            ActA1->Prologue = [&](UAct*) { return FActGroups{ { ActD1.Get(), ActD2.Get() }, { ActC1.Get(), ActC2.Get() }, { ActB1.Get(), ActB2.Get() } }; };
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("A1"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActA2(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActA2->TicksToWait = 1;
            ActA2->Prologue = [&](UAct*) { return FActGroups{ { ActD1.Get(), ActD2.Get() }, { ActC1.Get(), ActC2.Get() }, { ActB1.Get(), ActB2.Get() } }; };
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("A2"), Theater);



            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() } }; };
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Init(TEXT("Main"), Theater);


            // Groups to compare
            const TArray<FString> GroupD = { TEXT("D1"), TEXT("D2") };
            const TArray<FString> GroupC = { TEXT("C1"), TEXT("C2") };
            const TArray<FString> GroupB = { TEXT("B1"), TEXT("B2") };
            const TArray<FString> GroupA = { TEXT("A1"), TEXT("A2") };
            const TArray<FString> GroupMain = { TEXT("Main") };


            // Perform & check twice
            for (int32 i = 0; i < 2; i++) {
                ExecutionOrder.Empty();
                MainAct->Perform();

                // Wait until main act ends
                int32 Frame = 0;
                while (MainAct->IsPerforming() && Frame < MaxFrames) {
                    FActTestUtilities::TickTheater(Theater);
                    Frame++;
                }

                const FString Prefix = FString::Printf(TEXT("Timed attempt %d: "), i + 1);
                TestFalse(Prefix + TEXT("Main act still performing after ") + FString::FromInt(MaxFrames) + TEXT(" frames!"), MainAct->IsPerforming());

                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupD, GroupC, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupC, GroupB, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupB, GroupA, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupA, GroupMain, Prefix);
            }
        });


        It("PrologueComplex4Instant", [this]() {  // 7

            TArray<FString> ExecutionOrder;
            const TArray<FString> IdealOrder = {
                TEXT("Y1"), TEXT("Y2"), TEXT("X1"), TEXT("X2"), TEXT("B1"),
                TEXT("Y3"), TEXT("Y4"), TEXT("X3"), TEXT("X4"), TEXT("B2"),
                TEXT("A1"),
                TEXT("Y5"), TEXT("Y6"), TEXT("X5"), TEXT("X6"), TEXT("B3"),
                TEXT("Y7"), TEXT("Y8"), TEXT("X7"), TEXT("X8"), TEXT("B4"),
                TEXT("A2"),
                TEXT("Main")
            };


            // Local helper to create acts
            auto MakeAct = [&](const FString& ActName) {
                TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
                Act->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
                Act->Init(ActName);
                return Act;
            };


            TStrongObjectPtr<UAct> ActX1 = MakeAct(TEXT("X1"));
            TStrongObjectPtr<UAct> ActX2 = MakeAct(TEXT("X2"));
            TStrongObjectPtr<UAct> ActX3 = MakeAct(TEXT("X3"));
            TStrongObjectPtr<UAct> ActX4 = MakeAct(TEXT("X4"));
            TStrongObjectPtr<UAct> ActX5 = MakeAct(TEXT("X5"));
            TStrongObjectPtr<UAct> ActX6 = MakeAct(TEXT("X6"));
            TStrongObjectPtr<UAct> ActX7 = MakeAct(TEXT("X7"));
            TStrongObjectPtr<UAct> ActX8 = MakeAct(TEXT("X8"));

            TStrongObjectPtr<UAct> ActY1 = MakeAct(TEXT("Y1"));
            TStrongObjectPtr<UAct> ActY2 = MakeAct(TEXT("Y2"));
            TStrongObjectPtr<UAct> ActY3 = MakeAct(TEXT("Y3"));
            TStrongObjectPtr<UAct> ActY4 = MakeAct(TEXT("Y4"));
            TStrongObjectPtr<UAct> ActY5 = MakeAct(TEXT("Y5"));
            TStrongObjectPtr<UAct> ActY6 = MakeAct(TEXT("Y6"));
            TStrongObjectPtr<UAct> ActY7 = MakeAct(TEXT("Y7"));
            TStrongObjectPtr<UAct> ActY8 = MakeAct(TEXT("Y8"));



            TStrongObjectPtr<UAct> ActB1 = MakeAct(TEXT("B1"));
            ActB1->Prologue = [&](UAct*) { return FActGroups{ { ActY1.Get(), ActY2.Get() }, { ActX1.Get(), ActX2.Get() } }; };

            TStrongObjectPtr<UAct> ActB2 = MakeAct(TEXT("B2"));
            ActB2->Prologue = [&](UAct*) { return FActGroups{ { ActY3.Get(), ActY4.Get() }, { ActX3.Get(), ActX4.Get() } }; };

            TStrongObjectPtr<UAct> ActB3 = MakeAct(TEXT("B3"));
            ActB3->Prologue = [&](UAct*) { return FActGroups{ { ActY5.Get(), ActY6.Get() }, { ActX5.Get(), ActX6.Get() } }; };

            TStrongObjectPtr<UAct> ActB4 = MakeAct(TEXT("B4"));
            ActB4->Prologue = [&](UAct*) { return FActGroups{ { ActY7.Get(), ActY8.Get() }, { ActX7.Get(), ActX8.Get() } }; };



            TStrongObjectPtr<UAct> ActA1 = MakeAct(TEXT("A1"));
            ActA1->Prologue = [&](UAct*) { return FActGroups{ { ActB1.Get(), ActB2.Get() } }; };

            TStrongObjectPtr<UAct> ActA2 = MakeAct(TEXT("A2"));
            ActA2->Prologue = [&](UAct*) { return FActGroups{ { ActB3.Get(), ActB4.Get() } }; };



            TStrongObjectPtr<UAct> MainAct = MakeAct(TEXT("Main"));
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() } }; };


            // Perform & check twice
            for (int32 i = 0; i < 2; i++) {
                ExecutionOrder.Empty();
                MainAct->Perform();

                const FString Prefix = FString::Printf(TEXT("Instant attempt %d: "), i + 1);
                const bool bIsInCorrectOrder = ExecutionOrder == IdealOrder;
                TestTrue(Prefix + TEXT("Incorrect execution order, Expected Order=[") + FString::Join(IdealOrder, TEXT(", ")) + TEXT("]\nOutput Order=[") + FString::Join(ExecutionOrder, TEXT(", ")) + TEXT("]"), bIsInCorrectOrder);
            }
        });

        It("PrologueComplex4Timed", [this]() {  // 8

            const int32 MaxFrames = 200;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);
            TArray<FString> ExecutionOrder;


            // Local helper to create acts
            auto MakeAct = [&](const FString& ActName, int32 Ticks) {
                TStrongObjectPtr<UTickWaitAct> Act(NewObject<UTickWaitAct>(GetTransientPackage()));
                Act->TicksToWait = Ticks;
                Act->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
                Act->Init(ActName, Theater);
                return Act;
            };


            TStrongObjectPtr<UTickWaitAct> ActX1 = MakeAct(TEXT("X1"), 2);
            TStrongObjectPtr<UTickWaitAct> ActX2 = MakeAct(TEXT("X2"), 4);
            TStrongObjectPtr<UTickWaitAct> ActX3 = MakeAct(TEXT("X3"), 1);
            TStrongObjectPtr<UTickWaitAct> ActX4 = MakeAct(TEXT("X4"), 3);
            TStrongObjectPtr<UTickWaitAct> ActX5 = MakeAct(TEXT("X5"), 5);
            TStrongObjectPtr<UTickWaitAct> ActX6 = MakeAct(TEXT("X6"), 2);
            TStrongObjectPtr<UTickWaitAct> ActX7 = MakeAct(TEXT("X7"), 3);
            TStrongObjectPtr<UTickWaitAct> ActX8 = MakeAct(TEXT("X8"), 1);

            TStrongObjectPtr<UTickWaitAct> ActY1 = MakeAct(TEXT("Y1"), 3);
            TStrongObjectPtr<UTickWaitAct> ActY2 = MakeAct(TEXT("Y2"), 1);
            TStrongObjectPtr<UTickWaitAct> ActY3 = MakeAct(TEXT("Y3"), 4);
            TStrongObjectPtr<UTickWaitAct> ActY4 = MakeAct(TEXT("Y4"), 2);
            TStrongObjectPtr<UTickWaitAct> ActY5 = MakeAct(TEXT("Y5"), 1);
            TStrongObjectPtr<UTickWaitAct> ActY6 = MakeAct(TEXT("Y6"), 5);
            TStrongObjectPtr<UTickWaitAct> ActY7 = MakeAct(TEXT("Y7"), 2);
            TStrongObjectPtr<UTickWaitAct> ActY8 = MakeAct(TEXT("Y8"), 3);



            TStrongObjectPtr<UTickWaitAct> ActB1 = MakeAct(TEXT("B1"), 2);
            ActB1->Prologue = [&](UAct*) { return FActGroups{ { ActY1.Get(), ActY2.Get() }, { ActX1.Get(), ActX2.Get() } }; };

            TStrongObjectPtr<UTickWaitAct> ActB2 = MakeAct(TEXT("B2"), 4);
            ActB2->Prologue = [&](UAct*) { return FActGroups{ { ActY3.Get(), ActY4.Get() }, { ActX3.Get(), ActX4.Get() } }; };

            TStrongObjectPtr<UTickWaitAct> ActB3 = MakeAct(TEXT("B3"), 1);
            ActB3->Prologue = [&](UAct*) { return FActGroups{ { ActY5.Get(), ActY6.Get() }, { ActX5.Get(), ActX6.Get() } }; };

            TStrongObjectPtr<UTickWaitAct> ActB4 = MakeAct(TEXT("B4"), 3);
            ActB4->Prologue = [&](UAct*) { return FActGroups{ { ActY7.Get(), ActY8.Get() }, { ActX7.Get(), ActX8.Get() } }; };



            TStrongObjectPtr<UTickWaitAct> ActA1 = MakeAct(TEXT("A1"), 2);
            ActA1->Prologue = [&](UAct*) { return FActGroups{ { ActB1.Get(), ActB2.Get() } }; };

            TStrongObjectPtr<UTickWaitAct> ActA2 = MakeAct(TEXT("A2"), 4);
            ActA2->Prologue = [&](UAct*) { return FActGroups{ { ActB3.Get(), ActB4.Get() } }; };



            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() } }; };
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Init(TEXT("Main"), Theater);


            // Groups to compare
            const TArray<FString> GroupY12 = { TEXT("Y1"), TEXT("Y2") };
            const TArray<FString> GroupX12 = { TEXT("X1"), TEXT("X2") };
            const TArray<FString> GroupY34 = { TEXT("Y3"), TEXT("Y4") };
            const TArray<FString> GroupX34 = { TEXT("X3"), TEXT("X4") };
            const TArray<FString> GroupY56 = { TEXT("Y5"), TEXT("Y6") };
            const TArray<FString> GroupX56 = { TEXT("X5"), TEXT("X6") };
            const TArray<FString> GroupY78 = { TEXT("Y7"), TEXT("Y8") };
            const TArray<FString> GroupX78 = { TEXT("X7"), TEXT("X8") };
            const TArray<FString> GroupB1 = { TEXT("B1") };
            const TArray<FString> GroupB2 = { TEXT("B2") };
            const TArray<FString> GroupB3 = { TEXT("B3") };
            const TArray<FString> GroupB4 = { TEXT("B4") };
            const TArray<FString> GroupB12 = { TEXT("B1"), TEXT("B2") };
            const TArray<FString> GroupB34 = { TEXT("B3"), TEXT("B4") };
            const TArray<FString> GroupA1 = { TEXT("A1") };
            const TArray<FString> GroupA2 = { TEXT("A2") };
            const TArray<FString> GroupA = { TEXT("A1"), TEXT("A2") };
            const TArray<FString> GroupMain = { TEXT("Main") };


            // Perform & check twice
            for (int32 i = 0; i < 2; i++) {
                ExecutionOrder.Empty();
                MainAct->Perform();

                // Wait until main act ends
                int32 Frame = 0;
                while (MainAct->IsPerforming() && Frame < MaxFrames) {
                    FActTestUtilities::TickTheater(Theater);
                    Frame++;
                }

                const FString Prefix = FString::Printf(TEXT("Timed attempt %d: "), i + 1);
                TestFalse(Prefix + TEXT("Main act still performing after ") + FString::FromInt(MaxFrames) + TEXT(" frames!"), MainAct->IsPerforming());

                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupY12, GroupX12, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupX12, GroupB1, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupY34, GroupX34, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupX34, GroupB2, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupY56, GroupX56, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupX56, GroupB3, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupY78, GroupX78, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupX78, GroupB4, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupB12, GroupA1, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupB34, GroupA2, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupA, GroupMain, Prefix);
            }
        });


        It("PrologueComplex5Instant", [this]() {  // 9

            TArray<FString> ExecutionOrder;
            const TArray<FString> IdealOrder = { TEXT("D1"), TEXT("D2"), TEXT("C1"), TEXT("C2"), TEXT("B1"), TEXT("B2"), TEXT("A1"), TEXT("D3"), TEXT("D4"), TEXT("C3"), TEXT("C4"), TEXT("B3"), TEXT("B4"), TEXT("A2"), TEXT("Main") };


            TStrongObjectPtr<UAct> ActD1(NewObject<UAct>(GetTransientPackage()));
            ActD1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActD1->Init(TEXT("D1"));

            TStrongObjectPtr<UAct> ActD2(NewObject<UAct>(GetTransientPackage()));
            ActD2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActD2->Init(TEXT("D2"));

            TStrongObjectPtr<UAct> ActD3(NewObject<UAct>(GetTransientPackage()));
            ActD3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActD3->Init(TEXT("D3"));

            TStrongObjectPtr<UAct> ActD4(NewObject<UAct>(GetTransientPackage()));
            ActD4->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActD4->Init(TEXT("D4"));



            TStrongObjectPtr<UAct> ActC1(NewObject<UAct>(GetTransientPackage()));
            ActC1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC1->Init(TEXT("C1"));

            TStrongObjectPtr<UAct> ActC2(NewObject<UAct>(GetTransientPackage()));
            ActC2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC2->Init(TEXT("C2"));

            TStrongObjectPtr<UAct> ActC3(NewObject<UAct>(GetTransientPackage()));
            ActC3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC3->Init(TEXT("C3"));

            TStrongObjectPtr<UAct> ActC4(NewObject<UAct>(GetTransientPackage()));
            ActC4->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC4->Init(TEXT("C4"));



            TStrongObjectPtr<UAct> ActB1(NewObject<UAct>(GetTransientPackage()));
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Init(TEXT("B1"));

            TStrongObjectPtr<UAct> ActB2(NewObject<UAct>(GetTransientPackage()));
            ActB2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB2->Init(TEXT("B2"));

            TStrongObjectPtr<UAct> ActB3(NewObject<UAct>(GetTransientPackage()));
            ActB3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB3->Init(TEXT("B3"));

            TStrongObjectPtr<UAct> ActB4(NewObject<UAct>(GetTransientPackage()));
            ActB4->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB4->Init(TEXT("B4"));



            TStrongObjectPtr<UAct> ActA1(NewObject<UAct>(GetTransientPackage()));
            ActA1->Prologue = [&](UAct*) { return FActGroups{ { ActD1.Get(), ActD2.Get() }, { ActC1.Get(), ActC2.Get() }, { ActB1.Get(), ActB2.Get() } }; };
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("A1"));

            TStrongObjectPtr<UAct> ActA2(NewObject<UAct>(GetTransientPackage()));
            ActA2->Prologue = [&](UAct*) { return FActGroups{ { ActD3.Get(), ActD4.Get() }, { ActC3.Get(), ActC4.Get() }, { ActB3.Get(), ActB4.Get() } }; };
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("A2"));



            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() } }; };
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Init(TEXT("Main"));


            // Perform & check twice
            for (int32 i = 0; i < 2; i++) {
                ExecutionOrder.Empty();
                MainAct->Perform();

                const FString Prefix = FString::Printf(TEXT("Instant attempt %d: "), i + 1);
                const bool bIsInCorrectOrder = ExecutionOrder == IdealOrder;
                TestTrue(Prefix + TEXT("Incorrect execution order, Expected Order=[") + FString::Join(IdealOrder, TEXT(", ")) + TEXT("]\nOutput Order=[") + FString::Join(ExecutionOrder, TEXT(", ")) + TEXT("]"), bIsInCorrectOrder);
            }
        });

        It("PrologueComplex5Timed", [this]() {  // 10

            const int32 MaxFrames = 100;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);
            TArray<FString> ExecutionOrder;


            TStrongObjectPtr<UTickWaitAct> ActD1(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActD1->TicksToWait = 2;
            ActD1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActD1->Init(TEXT("D1"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActD2(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActD2->TicksToWait = 4;
            ActD2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActD2->Init(TEXT("D2"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActD3(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActD3->TicksToWait = 1;
            ActD3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActD3->Init(TEXT("D3"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActD4(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActD4->TicksToWait = 3;
            ActD4->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActD4->Init(TEXT("D4"), Theater);



            TStrongObjectPtr<UTickWaitAct> ActC1(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActC1->TicksToWait = 3;
            ActC1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC1->Init(TEXT("C1"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActC2(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActC2->TicksToWait = 1;
            ActC2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC2->Init(TEXT("C2"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActC3(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActC3->TicksToWait = 5;
            ActC3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC3->Init(TEXT("C3"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActC4(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActC4->TicksToWait = 2;
            ActC4->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC4->Init(TEXT("C4"), Theater);



            TStrongObjectPtr<UTickWaitAct> ActB1(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActB1->TicksToWait = 4;
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Init(TEXT("B1"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActB2(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActB2->TicksToWait = 2;
            ActB2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB2->Init(TEXT("B2"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActB3(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActB3->TicksToWait = 1;
            ActB3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB3->Init(TEXT("B3"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActB4(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActB4->TicksToWait = 3;
            ActB4->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB4->Init(TEXT("B4"), Theater);



            TStrongObjectPtr<UTickWaitAct> ActA1(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActA1->TicksToWait = 2;
            ActA1->Prologue = [&](UAct*) { return FActGroups{ { ActD1.Get(), ActD2.Get() }, { ActC1.Get(), ActC2.Get() }, { ActB1.Get(), ActB2.Get() } }; };
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("A1"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActA2(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActA2->TicksToWait = 4;
            ActA2->Prologue = [&](UAct*) { return FActGroups{ { ActD3.Get(), ActD4.Get() }, { ActC3.Get(), ActC4.Get() }, { ActB3.Get(), ActB4.Get() } }; };
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("A2"), Theater);



            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() } }; };
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Init(TEXT("Main"), Theater);


            // Groups to compare
            const TArray<FString> GroupD12 = { TEXT("D1"), TEXT("D2") };
            const TArray<FString> GroupD34 = { TEXT("D3"), TEXT("D4") };
            const TArray<FString> GroupC12 = { TEXT("C1"), TEXT("C2") };
            const TArray<FString> GroupC34 = { TEXT("C3"), TEXT("C4") };
            const TArray<FString> GroupB12 = { TEXT("B1"), TEXT("B2") };
            const TArray<FString> GroupB34 = { TEXT("B3"), TEXT("B4") };
            const TArray<FString> GroupA1 = { TEXT("A1") };
            const TArray<FString> GroupA2 = { TEXT("A2") };
            const TArray<FString> GroupA = { TEXT("A1"), TEXT("A2") };
            const TArray<FString> GroupMain = { TEXT("Main") };


            // Perform & check twice
            for (int32 i = 0; i < 2; i++) {
                ExecutionOrder.Empty();
                MainAct->Perform();

                // Wait until main act ends
                int32 Frame = 0;
                while (MainAct->IsPerforming() && Frame < MaxFrames) {
                    FActTestUtilities::TickTheater(Theater);
                    Frame++;
                }

                const FString Prefix = FString::Printf(TEXT("Timed attempt %d: "), i + 1);
                TestFalse(Prefix + TEXT("Main act still performing after ") + FString::FromInt(MaxFrames) + TEXT(" frames!"), MainAct->IsPerforming());

                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupD12, GroupC12, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupC12, GroupB12, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupB12, GroupA1, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupD34, GroupC34, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupC34, GroupB34, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupB34, GroupA2, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupA, GroupMain, Prefix);
            }
        });


        It("PrologueComplex6Instant", [this]() {  // 11

            TArray<FString> ExecutionOrder;
            const TArray<FString> IdealOrder = { TEXT("C1"), TEXT("C2"), TEXT("B1"), TEXT("B2"), TEXT("A1"), TEXT("C3"), TEXT("C4"), TEXT("B1"), TEXT("B2"), TEXT("A2"), TEXT("Main") };


            TStrongObjectPtr<UAct> ActC1(NewObject<UAct>(GetTransientPackage()));
            ActC1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC1->Init(TEXT("C1"));

            TStrongObjectPtr<UAct> ActC2(NewObject<UAct>(GetTransientPackage()));
            ActC2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC2->Init(TEXT("C2"));

            TStrongObjectPtr<UAct> ActC3(NewObject<UAct>(GetTransientPackage()));
            ActC3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC3->Init(TEXT("C3"));

            TStrongObjectPtr<UAct> ActC4(NewObject<UAct>(GetTransientPackage()));
            ActC4->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC4->Init(TEXT("C4"));



            TStrongObjectPtr<UAct> ActB1(NewObject<UAct>(GetTransientPackage()));
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Init(TEXT("B1"));

            TStrongObjectPtr<UAct> ActB2(NewObject<UAct>(GetTransientPackage()));
            ActB2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB2->Init(TEXT("B2"));



            TStrongObjectPtr<UAct> ActA1(NewObject<UAct>(GetTransientPackage()));
            ActA1->Prologue = [&](UAct*) { return FActGroups{ { ActC1.Get(), ActC2.Get() }, { ActB1.Get(), ActB2.Get() } }; };
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("A1"));

            TStrongObjectPtr<UAct> ActA2(NewObject<UAct>(GetTransientPackage()));
            ActA2->Prologue = [&](UAct*) { return FActGroups{ { ActC3.Get(), ActC4.Get() }, { ActB1.Get(), ActB2.Get() } }; };
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("A2"));



            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() } }; };
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Init(TEXT("Main"));


            // Perform & check twice
            for (int32 i = 0; i < 2; i++) {
                ExecutionOrder.Empty();
                MainAct->Perform();

                const FString Prefix = FString::Printf(TEXT("Instant attempt %d: "), i + 1);
                const bool bIsInCorrectOrder = ExecutionOrder == IdealOrder;
                TestTrue(Prefix + TEXT("Incorrect execution order, Expected Order=[") + FString::Join(IdealOrder, TEXT(", ")) + TEXT("]\nOutput Order=[") + FString::Join(ExecutionOrder, TEXT(", ")) + TEXT("]"), bIsInCorrectOrder);
            }
        });

        It("PrologueComplex6Timed", [this]() {  // 12

            const int32 MaxFrames = 100;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);
            TArray<FString> ExecutionOrder;


            TStrongObjectPtr<UTickWaitAct> ActC1(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActC1->TicksToWait = 3;
            ActC1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC1->Init(TEXT("C1"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActC2(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActC2->TicksToWait = 1;
            ActC2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC2->Init(TEXT("C2"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActC3(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActC3->TicksToWait = 5;
            ActC3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC3->Init(TEXT("C3"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActC4(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActC4->TicksToWait = 2;
            ActC4->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC4->Init(TEXT("C4"), Theater);



            TStrongObjectPtr<UTickWaitAct> ActB1(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActB1->TicksToWait = 4;
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Init(TEXT("B1"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActB2(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActB2->TicksToWait = 2;
            ActB2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB2->Init(TEXT("B2"), Theater);



            TStrongObjectPtr<UTickWaitAct> ActA1(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActA1->TicksToWait = 2;
            ActA1->Prologue = [&](UAct*) { return FActGroups{ { ActC1.Get(), ActC2.Get() }, { ActB1.Get(), ActB2.Get() } }; };
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("A1"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActA2(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActA2->TicksToWait = 4;
            ActA2->Prologue = [&](UAct*) { return FActGroups{ { ActC3.Get(), ActC4.Get() }, { ActB1.Get(), ActB2.Get() } }; };
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("A2"), Theater);



            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() } }; };
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Init(TEXT("Main"), Theater);


            // Groups to compare
            const TArray<FString> GroupC12 = { TEXT("C1"), TEXT("C2") };
            const TArray<FString> GroupC34 = { TEXT("C3"), TEXT("C4") };
            const TArray<FString> GroupB = { TEXT("B1"), TEXT("B2") };
            const TArray<FString> GroupA1 = { TEXT("A1") };
            const TArray<FString> GroupA2 = { TEXT("A2") };
            const TArray<FString> GroupA = { TEXT("A1"), TEXT("A2") };
            const TArray<FString> GroupMain = { TEXT("Main") };


            // Perform & check twice
            for (int32 i = 0; i < 2; i++) {
                ExecutionOrder.Empty();
                MainAct->Perform();

                // Wait until main act ends
                int32 Frame = 0;
                while (MainAct->IsPerforming() && Frame < MaxFrames) {
                    FActTestUtilities::TickTheater(Theater);
                    Frame++;
                }

                const FString Prefix = FString::Printf(TEXT("Timed attempt %d: "), i + 1);
                TestFalse(Prefix + TEXT("Main act still performing after ") + FString::FromInt(MaxFrames) + TEXT(" frames!"), MainAct->IsPerforming());

                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupC12, GroupB, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupC34, GroupB, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupB, GroupA1, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupB, GroupA2, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupA, GroupMain, Prefix);
            }
        });


        It("PrologueComplex7Instant", [this]() {  // 13

            TArray<FString> ExecutionOrder;
            const TArray<FString> IdealOrder = { TEXT("D1"), TEXT("D2"), TEXT("C1"), TEXT("C2"), TEXT("B1"), TEXT("B2"), TEXT("A1"), TEXT("D3"), TEXT("D4"), TEXT("C1"), TEXT("C2"), TEXT("B1"), TEXT("B2"), TEXT("A2"), TEXT("Main") };


            TStrongObjectPtr<UAct> ActD1(NewObject<UAct>(GetTransientPackage()));
            ActD1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActD1->Init(TEXT("D1"));

            TStrongObjectPtr<UAct> ActD2(NewObject<UAct>(GetTransientPackage()));
            ActD2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActD2->Init(TEXT("D2"));

            TStrongObjectPtr<UAct> ActD3(NewObject<UAct>(GetTransientPackage()));
            ActD3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActD3->Init(TEXT("D3"));

            TStrongObjectPtr<UAct> ActD4(NewObject<UAct>(GetTransientPackage()));
            ActD4->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActD4->Init(TEXT("D4"));



            TStrongObjectPtr<UAct> ActC1(NewObject<UAct>(GetTransientPackage()));
            ActC1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC1->Init(TEXT("C1"));

            TStrongObjectPtr<UAct> ActC2(NewObject<UAct>(GetTransientPackage()));
            ActC2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC2->Init(TEXT("C2"));



            TStrongObjectPtr<UAct> ActB1(NewObject<UAct>(GetTransientPackage()));
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Init(TEXT("B1"));

            TStrongObjectPtr<UAct> ActB2(NewObject<UAct>(GetTransientPackage()));
            ActB2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB2->Init(TEXT("B2"));



            TStrongObjectPtr<UAct> ActA1(NewObject<UAct>(GetTransientPackage()));
            ActA1->Prologue = [&](UAct*) { return FActGroups{ { ActD1.Get(), ActD2.Get() }, { ActC1.Get(), ActC2.Get() }, { ActB1.Get(), ActB2.Get() } }; };
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("A1"));

            TStrongObjectPtr<UAct> ActA2(NewObject<UAct>(GetTransientPackage()));
            ActA2->Prologue = [&](UAct*) { return FActGroups{ { ActD3.Get(), ActD4.Get() }, { ActC1.Get(), ActC2.Get() }, { ActB1.Get(), ActB2.Get() } }; };
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("A2"));



            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() } }; };
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Init(TEXT("Main"));


            // Perform & check twice
            for (int32 i = 0; i < 2; i++) {
                ExecutionOrder.Empty();
                MainAct->Perform();

                const FString Prefix = FString::Printf(TEXT("Instant attempt %d: "), i + 1);
                const bool bIsInCorrectOrder = ExecutionOrder == IdealOrder;
                TestTrue(Prefix + TEXT("Incorrect execution order, Expected Order=[") + FString::Join(IdealOrder, TEXT(", ")) + TEXT("]\nOutput Order=[") + FString::Join(ExecutionOrder, TEXT(", ")) + TEXT("]"), bIsInCorrectOrder);
            }
        });

        It("PrologueComplex7Timed", [this]() {  // 14

            const int32 MaxFrames = 100;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);
            TArray<FString> ExecutionOrder;


            TStrongObjectPtr<UTickWaitAct> ActD1(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActD1->TicksToWait = 2;
            ActD1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActD1->Init(TEXT("D1"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActD2(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActD2->TicksToWait = 4;
            ActD2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActD2->Init(TEXT("D2"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActD3(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActD3->TicksToWait = 1;
            ActD3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActD3->Init(TEXT("D3"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActD4(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActD4->TicksToWait = 3;
            ActD4->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActD4->Init(TEXT("D4"), Theater);



            TStrongObjectPtr<UTickWaitAct> ActC1(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActC1->TicksToWait = 3;
            ActC1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC1->Init(TEXT("C1"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActC2(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActC2->TicksToWait = 1;
            ActC2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC2->Init(TEXT("C2"), Theater);



            TStrongObjectPtr<UTickWaitAct> ActB1(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActB1->TicksToWait = 4;
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Init(TEXT("B1"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActB2(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActB2->TicksToWait = 2;
            ActB2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB2->Init(TEXT("B2"), Theater);



            TStrongObjectPtr<UTickWaitAct> ActA1(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActA1->TicksToWait = 2;
            ActA1->Prologue = [&](UAct*) { return FActGroups{ { ActD1.Get(), ActD2.Get() }, { ActC1.Get(), ActC2.Get() }, { ActB1.Get(), ActB2.Get() } }; };
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("A1"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActA2(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActA2->TicksToWait = 4;
            ActA2->Prologue = [&](UAct*) { return FActGroups{ { ActD3.Get(), ActD4.Get() }, { ActC1.Get(), ActC2.Get() }, { ActB1.Get(), ActB2.Get() } }; };
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("A2"), Theater);



            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() } }; };
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Init(TEXT("Main"), Theater);


            // Groups to compare
            const TArray<FString> GroupD12 = { TEXT("D1"), TEXT("D2") };
            const TArray<FString> GroupD34 = { TEXT("D3"), TEXT("D4") };
            const TArray<FString> GroupC = { TEXT("C1"), TEXT("C2") };
            const TArray<FString> GroupB = { TEXT("B1"), TEXT("B2") };
            const TArray<FString> GroupA1 = { TEXT("A1") };
            const TArray<FString> GroupA2 = { TEXT("A2") };
            const TArray<FString> GroupA = { TEXT("A1"), TEXT("A2") };
            const TArray<FString> GroupMain = { TEXT("Main") };


            // Perform & check twice
            for (int32 i = 0; i < 2; i++) {
                ExecutionOrder.Empty();
                MainAct->Perform();

                // Wait until main act ends
                int32 Frame = 0;
                while (MainAct->IsPerforming() && Frame < MaxFrames) {
                    FActTestUtilities::TickTheater(Theater);
                    Frame++;
                }

                const FString Prefix = FString::Printf(TEXT("Timed attempt %d: "), i + 1);
                TestFalse(Prefix + TEXT("Main act still performing after ") + FString::FromInt(MaxFrames) + TEXT(" frames!"), MainAct->IsPerforming());

                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupD12, GroupC, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupD34, GroupC, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupC, GroupB, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupB, GroupA1, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupB, GroupA2, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupA, GroupMain, Prefix);
            }
        });


        It("PrologueComplex8Instant", [this]() {  // 15

            TArray<FString> ExecutionOrder;
            const TArray<FString> IdealOrder = { TEXT("D1"), TEXT("D2"), TEXT("C1"), TEXT("C2"), TEXT("B1"), TEXT("B2"), TEXT("A1"), TEXT("D1"), TEXT("D2"), TEXT("C3"), TEXT("C4"), TEXT("B1"), TEXT("B2"), TEXT("A2"), TEXT("Main") };


            TStrongObjectPtr<UAct> ActD1(NewObject<UAct>(GetTransientPackage()));
            ActD1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActD1->Init(TEXT("D1"));

            TStrongObjectPtr<UAct> ActD2(NewObject<UAct>(GetTransientPackage()));
            ActD2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActD2->Init(TEXT("D2"));



            TStrongObjectPtr<UAct> ActC1(NewObject<UAct>(GetTransientPackage()));
            ActC1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC1->Init(TEXT("C1"));

            TStrongObjectPtr<UAct> ActC2(NewObject<UAct>(GetTransientPackage()));
            ActC2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC2->Init(TEXT("C2"));

            TStrongObjectPtr<UAct> ActC3(NewObject<UAct>(GetTransientPackage()));
            ActC3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC3->Init(TEXT("C3"));

            TStrongObjectPtr<UAct> ActC4(NewObject<UAct>(GetTransientPackage()));
            ActC4->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC4->Init(TEXT("C4"));



            TStrongObjectPtr<UAct> ActB1(NewObject<UAct>(GetTransientPackage()));
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Init(TEXT("B1"));

            TStrongObjectPtr<UAct> ActB2(NewObject<UAct>(GetTransientPackage()));
            ActB2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB2->Init(TEXT("B2"));



            TStrongObjectPtr<UAct> ActA1(NewObject<UAct>(GetTransientPackage()));
            ActA1->Prologue = [&](UAct*) { return FActGroups{ { ActD1.Get(), ActD2.Get() }, { ActC1.Get(), ActC2.Get() }, { ActB1.Get(), ActB2.Get() } }; };
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("A1"));

            TStrongObjectPtr<UAct> ActA2(NewObject<UAct>(GetTransientPackage()));
            ActA2->Prologue = [&](UAct*) { return FActGroups{ { ActD1.Get(), ActD2.Get() }, { ActC3.Get(), ActC4.Get() }, { ActB1.Get(), ActB2.Get() } }; };
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("A2"));



            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() } }; };
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Init(TEXT("Main"));


            // Perform & check twice
            for (int32 i = 0; i < 2; i++) {
                ExecutionOrder.Empty();
                MainAct->Perform();

                const FString Prefix = FString::Printf(TEXT("Instant attempt %d: "), i + 1);
                const bool bIsInCorrectOrder = ExecutionOrder == IdealOrder;
                TestTrue(Prefix + TEXT("Incorrect execution order, Expected Order=[") + FString::Join(IdealOrder, TEXT(", ")) + TEXT("]\nOutput Order=[") + FString::Join(ExecutionOrder, TEXT(", ")) + TEXT("]"), bIsInCorrectOrder);
            }
        });

        It("PrologueComplex8Timed", [this]() {  // 16

            const int32 MaxFrames = 100;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);
            TArray<FString> ExecutionOrder;


            TStrongObjectPtr<UTickWaitAct> ActD1(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActD1->TicksToWait = 2;
            ActD1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActD1->Init(TEXT("D1"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActD2(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActD2->TicksToWait = 4;
            ActD2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActD2->Init(TEXT("D2"), Theater);



            TStrongObjectPtr<UTickWaitAct> ActC1(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActC1->TicksToWait = 3;
            ActC1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC1->Init(TEXT("C1"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActC2(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActC2->TicksToWait = 1;
            ActC2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC2->Init(TEXT("C2"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActC3(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActC3->TicksToWait = 5;
            ActC3->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC3->Init(TEXT("C3"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActC4(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActC4->TicksToWait = 2;
            ActC4->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC4->Init(TEXT("C4"), Theater);



            TStrongObjectPtr<UTickWaitAct> ActB1(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActB1->TicksToWait = 4;
            ActB1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB1->Init(TEXT("B1"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActB2(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActB2->TicksToWait = 2;
            ActB2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB2->Init(TEXT("B2"), Theater);



            TStrongObjectPtr<UTickWaitAct> ActA1(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActA1->TicksToWait = 2;
            ActA1->Prologue = [&](UAct*) { return FActGroups{ { ActD1.Get(), ActD2.Get() }, { ActC1.Get(), ActC2.Get() }, { ActB1.Get(), ActB2.Get() } }; };
            ActA1->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA1->Init(TEXT("A1"), Theater);

            TStrongObjectPtr<UTickWaitAct> ActA2(NewObject<UTickWaitAct>(GetTransientPackage()));
            ActA2->TicksToWait = 4;
            ActA2->Prologue = [&](UAct*) { return FActGroups{ { ActD1.Get(), ActD2.Get() }, { ActC3.Get(), ActC4.Get() }, { ActB1.Get(), ActB2.Get() } }; };
            ActA2->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA2->Init(TEXT("A2"), Theater);



            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA1.Get(), ActA2.Get() } }; };
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Init(TEXT("Main"), Theater);


            // Groups to compare
            const TArray<FString> GroupD = { TEXT("D1"), TEXT("D2") };
            const TArray<FString> GroupC12 = { TEXT("C1"), TEXT("C2") };
            const TArray<FString> GroupC34 = { TEXT("C3"), TEXT("C4") };
            const TArray<FString> GroupB = { TEXT("B1"), TEXT("B2") };
            const TArray<FString> GroupA1 = { TEXT("A1") };
            const TArray<FString> GroupA2 = { TEXT("A2") };
            const TArray<FString> GroupA = { TEXT("A1"), TEXT("A2") };
            const TArray<FString> GroupMain = { TEXT("Main") };


            // Perform & check twice
            for (int32 i = 0; i < 2; i++) {
                ExecutionOrder.Empty();
                MainAct->Perform();

                // Wait until main act ends
                int32 Frame = 0;
                while (MainAct->IsPerforming() && Frame < MaxFrames) {
                    FActTestUtilities::TickTheater(Theater);
                    Frame++;
                }

                const FString Prefix = FString::Printf(TEXT("Timed attempt %d: "), i + 1);
                TestFalse(Prefix + TEXT("Main act still performing after ") + FString::FromInt(MaxFrames) + TEXT(" frames!"), MainAct->IsPerforming());

                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupD, GroupC12, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupD, GroupC34, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupC12, GroupB, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupC34, GroupB, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupB, GroupA1, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupB, GroupA2, Prefix);
                FActTestUtilities::AssertGroupBefore(*this, ExecutionOrder, GroupA, GroupMain, Prefix);
            }
        });
    });
}
