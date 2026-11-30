#include "ActPrologue1Tests.h"
#include "UObject/StrongObjectPtr.h"
#include "Act.h"
#include "ActTestUtilities.h"


// 1. Does prologue chain {{actA}} work?
// 1. Does prologue chain {{actA}, {actB}} work?
// 1. Does prologue chain {{actA}, {actB}, {actC}} work?


using FActGroups = TArray<TArray<UAct*>>;


void FActPrologue1Spec::Define() {

    Describe("Prologue1", [this]() {

        It("PrologueInstant1", [this]() {

            const TArray<FString> IdealOrder = { TEXT("ActA"), TEXT("MainAct") };
            TArray<FString> ExecutionOrder;
            TStrongObjectPtr<UAct> ActA(NewObject<UAct>(GetTransientPackage()));
            ActA->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA->Init(TEXT("ActA"));

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA.Get() } }; };
            MainAct->Init(TEXT("MainAct"));

            MainAct->Perform();

            const bool bIsInCorrectOrder = ExecutionOrder == IdealOrder;
            TestTrue(TEXT("ActA did not perform, Perform Count=") + FString::FromInt(ActA->GetPerformCount()), ActA->GetPerformCount() == 1);
            TestTrue(TEXT("MainAct did not perform, Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == 1);
            TestTrue(TEXT("Incorrect execution order\nExpected Order=[") + FString::Join(IdealOrder, TEXT(", ")) + TEXT("]\nOutput Order=[") + FString::Join(ExecutionOrder, TEXT(", ")) + TEXT("]"), bIsInCorrectOrder);
        });

        It("PrologueInstant1x1", [this]() {

            TArray<FString> ExecutionOrder;
            TStrongObjectPtr<UAct> ActA(NewObject<UAct>(GetTransientPackage()));
            ActA->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA->Init(TEXT("ActA"));

            TStrongObjectPtr<UAct> ActB(NewObject<UAct>(GetTransientPackage()));
            ActB->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB->Prologue = [&](UAct*) { return FActGroups{ { ActA.Get() } }; };
            ActB->Init(TEXT("ActB"));

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActB.Get() } }; };
            MainAct->Init(TEXT("MainAct"));

            MainAct->Perform();

            TestTrue(TEXT("ActA did not perform, Perform Count=") + FString::FromInt(ActA->GetPerformCount()), ActA->GetPerformCount() == 1);
            TestTrue(TEXT("ActB did not perform, Perform Count=") + FString::FromInt(ActB->GetPerformCount()), ActB->GetPerformCount() == 1);
            TestTrue(TEXT("MainAct did not perform, Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == 1);
            TestTrue(TEXT("Execution order invalid"), ExecutionOrder.Num() == 3 && ExecutionOrder[0] == TEXT("ActA") && ExecutionOrder[1] == TEXT("ActB") && ExecutionOrder[2] == TEXT("MainAct"));
        });

        It("PrologueSeqInstant1x1", [this]() {

            TArray<FString> ExecutionOrder;
            TStrongObjectPtr<UAct> ActA(NewObject<UAct>(GetTransientPackage()));
            ActA->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA->Init(TEXT("ActA"));

            TStrongObjectPtr<UAct> ActB(NewObject<UAct>(GetTransientPackage()));
            ActB->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB->Init(TEXT("ActB"));

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA.Get() }, { ActB.Get() } }; };
            MainAct->Init(TEXT("MainAct"));

            MainAct->Perform();

            TestTrue(TEXT("ActA did not perform in Seq() variation, Perform Count=") + FString::FromInt(ActA->GetPerformCount()), ActA->GetPerformCount() == 1);
            TestTrue(TEXT("ActB did not perform in Seq() variation, Perform Count=") + FString::FromInt(ActB->GetPerformCount()), ActB->GetPerformCount() == 1);
            TestTrue(TEXT("MainAct did not perform in Seq() variation, Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == 1);
            TestTrue(TEXT("Execution order invalid in Seq() variation"), ExecutionOrder.Num() == 3 && ExecutionOrder[0] == TEXT("ActA") && ExecutionOrder[1] == TEXT("ActB") && ExecutionOrder[2] == TEXT("MainAct"));
        });

        It("PrologueInstant1x1x1", [this]() {

            TArray<FString> ExecutionOrder;
            TStrongObjectPtr<UAct> ActA(NewObject<UAct>(GetTransientPackage()));
            ActA->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA->Init(TEXT("ActA"));

            TStrongObjectPtr<UAct> ActB(NewObject<UAct>(GetTransientPackage()));
            ActB->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB->Prologue = [&](UAct*) { return FActGroups{ { ActA.Get() } }; };
            ActB->Init(TEXT("ActB"));

            TStrongObjectPtr<UAct> ActC(NewObject<UAct>(GetTransientPackage()));
            ActC->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC->Prologue = [&](UAct*) { return FActGroups{ { ActB.Get() } }; };
            ActC->Init(TEXT("ActC"));

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActC.Get() } }; };
            MainAct->Init(TEXT("MainAct"));

            MainAct->Perform();

            TestTrue(TEXT("ActA did not perform exactly once, Perform Count=") + FString::FromInt(ActA->GetPerformCount()), ActA->GetPerformCount() == 1);
            TestTrue(TEXT("ActB did not perform exactly once, Perform Count=") + FString::FromInt(ActB->GetPerformCount()), ActB->GetPerformCount() == 1);
            TestTrue(TEXT("ActC did not perform exactly once, Perform Count=") + FString::FromInt(ActC->GetPerformCount()), ActC->GetPerformCount() == 1);
            TestTrue(TEXT("MainAct did not perform exactly once, Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == 1);
            TestTrue(TEXT("Execution order invalid"), ExecutionOrder.Num() == 4 && ExecutionOrder[0] == TEXT("ActA") && ExecutionOrder[1] == TEXT("ActB") && ExecutionOrder[2] == TEXT("ActC") && ExecutionOrder[3] == TEXT("MainAct"));
        });

        It("PrologueSeqInstant1x1x1", [this]() {

            TArray<FString> ExecutionOrder;
            TStrongObjectPtr<UAct> ActA(NewObject<UAct>(GetTransientPackage()));
            ActA->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA->Init(TEXT("ActA"));

            TStrongObjectPtr<UAct> ActB(NewObject<UAct>(GetTransientPackage()));
            ActB->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB->Init(TEXT("ActB"));

            TStrongObjectPtr<UAct> ActC(NewObject<UAct>(GetTransientPackage()));
            ActC->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActC->Init(TEXT("ActC"));

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA.Get() }, { ActB.Get() }, { ActC.Get() } }; };
            MainAct->Init(TEXT("MainAct"));

            MainAct->Perform();

            TestTrue(TEXT("ActA did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActA->GetPerformCount()), ActA->GetPerformCount() == 1);
            TestTrue(TEXT("ActB did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActB->GetPerformCount()), ActB->GetPerformCount() == 1);
            TestTrue(TEXT("ActC did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(ActC->GetPerformCount()), ActC->GetPerformCount() == 1);
            TestTrue(TEXT("MainAct did not perform exactly once in Seq() variation, Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == 1);
            TestTrue(TEXT("Execution order invalid in Seq() variation"), ExecutionOrder.Num() == 4 && ExecutionOrder[0] == TEXT("ActA") && ExecutionOrder[1] == TEXT("ActB") && ExecutionOrder[2] == TEXT("ActC") && ExecutionOrder[3] == TEXT("MainAct"));
        });
    });
}
