#include "ActPrologueEdgeTests.h"
#include "UObject/StrongObjectPtr.h"
#include "Components/ActorComponent.h"
#include "Act.h"
#include "Theater.h"
#include "ActTestUtilities.h"


// 1. Does building a prologue chain fail when one of the prologue act in the middle is past prologuing?
// 2. Does building a prologue chain succeed even if one of the prologue act at the end is past prologuing?

// 3. Does failing to build a prologue chain interrupt any of the acts that were going to part of the chain?

// 4. Does adding a duplicate act twice in prologue chain still allow everything perform as intended? and Does the duplicate act only perform once?
// 5. Does adding a duplicate act thrice in prologue chain still allow everything perform as intended? and Does the duplicate act only perform once?
// 6. Does adding multiple duplicate acts in prologue chain still allow everything perform as intended? and Do the duplicate acts only perform once?

// 7. Does the main act blocking the prologue act fail the entire chain?
// 8. Does the prologue act blocking the main act fail the entire chain?

// 9. Does a prologue act performing a sibling act not fail the entire chain?

// 10. Does retrying a prologue in the middle of a chain leave prologues that are not its own unaffected?
// 11. Do completed prologues stay unaffected when their epilogues are aborted or retried?


using FActGroups = TArray<TArray<UAct*>>;
using FBlockMap = TMap<UAct*, EActBlockType>;


void FActPrologueEdgeSpec::Define() {

    Describe("PrologueEdge", [this]() {

        It("BuildFailsWhenMiddleActPastProloguing", [this]() {  // 1

            // Prerequisites
            const int32 ExpectedPerformCount = 1;
            const int32 ExpectedNoPerformCount = 0;


            // Setup acts
            TStrongObjectPtr<UAct> ActA(NewObject<UAct>(GetTransientPackage()));
            ActA->Init(TEXT("ActA"));

            TStrongObjectPtr<UWaitInfiniAct> ActB(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            ActB->Init(TEXT("ActB"));

            TStrongObjectPtr<UAct> ActC(NewObject<UAct>(GetTransientPackage()));
            ActC->Init(TEXT("ActC"));

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA.Get() }, { ActB.Get() }, { ActC.Get() } }; };
            MainAct->Init(TEXT("MainAct"));


            // Push middle act past prologuing then perform main
            ActB->Perform();
            const EActStatus StatusBeforeMain = ActB->GetStatus();

            MainAct->Perform();


            // Assertions
            TestTrue(TEXT("ActB is not past prologuing before main performs! Status=") + FActTestUtilities::ToString(StatusBeforeMain), StatusBeforeMain == EActStatus::Entering);
            TestTrue(TEXT("Main act did not fail despite middle prologue act being past prologuing! Outcome=") + FActTestUtilities::ToString(MainAct->GetOutcome()), MainAct->GetOutcome() == EActOutcome::Failure);
            TestFalse(TEXT("Main act is still performing despite chain build failing!"), MainAct->IsPerforming());
            TestTrue(TEXT("ActA performed despite chain build failing! Perform Count=") + FString::FromInt(ActA->GetPerformCount()), ActA->GetPerformCount() == ExpectedNoPerformCount);
            TestTrue(TEXT("ActC performed despite chain build failing! Perform Count=") + FString::FromInt(ActC->GetPerformCount()), ActC->GetPerformCount() == ExpectedNoPerformCount);
            TestTrue(TEXT("ActB got disturbed by failed chain build! Perform Count=") + FString::FromInt(ActB->GetPerformCount()) + TEXT("  IsPerforming=") + LexToString(ActB->IsPerforming()), ActB->GetPerformCount() == ExpectedPerformCount && ActB->IsPerforming());
        });

        It("BuildSucceedsWhenFirstActPastProloguing", [this]() {  // 2

            // Prerequisites
            const int32 ExpectedPerformCount = 1;
            const TArray<FString> IdealOrder = { TEXT("ActA"), TEXT("ActB"), TEXT("MainAct") };
            TArray<FString> ExecutionOrder;


            // Setup acts
            TStrongObjectPtr<UManualFinishAct> ActA(NewObject<UManualFinishAct>(GetTransientPackage()));
            ActA->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA->Init(TEXT("ActA"));

            TStrongObjectPtr<UAct> ActB(NewObject<UAct>(GetTransientPackage()));
            ActB->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB->Init(TEXT("ActB"));

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA.Get() }, { ActB.Get() } }; };
            MainAct->Init(TEXT("MainAct"));


            // Push first act past prologuing then perform main
            ActA->Perform();
            const EActStatus StatusABeforeMain = ActA->GetStatus();

            MainAct->Perform();

            const EActStatus StatusMainWhileWaiting = MainAct->GetStatus();
            const EActStatus StatusBWhileWaiting = ActB->GetStatus();
            const int32 PerformCountAWhileWaiting = ActA->GetPerformCount();


            // Finish first act so chain continues
            ActA->ManualFinish();


            // Assertions
            TestTrue(TEXT("ActA is not past prologuing before main performs! Status=") + FActTestUtilities::ToString(StatusABeforeMain), StatusABeforeMain == EActStatus::Entering);
            TestTrue(TEXT("Main act did not wait on prologue despite chain build succeeding! Status=") + FActTestUtilities::ToString(StatusMainWhileWaiting), StatusMainWhileWaiting == EActStatus::Prologuing);
            TestTrue(TEXT("ActB did not wait on ActA! Status=") + FActTestUtilities::ToString(StatusBWhileWaiting), StatusBWhileWaiting == EActStatus::Prologuing);
            TestTrue(TEXT("ActA got performed again by the chain! Perform Count=") + FString::FromInt(PerformCountAWhileWaiting), PerformCountAWhileWaiting == ExpectedPerformCount);
            TestTrue(TEXT("ActA did not perform exactly once! Perform Count=") + FString::FromInt(ActA->GetPerformCount()), ActA->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("ActB did not perform exactly once! Perform Count=") + FString::FromInt(ActB->GetPerformCount()), ActB->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("MainAct did not perform exactly once! Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("Main act did not succeed after first act finished! Outcome=") + FActTestUtilities::ToString(MainAct->GetOutcome()), MainAct->GetOutcome() == EActOutcome::Success);
            TestTrue(TEXT("Incorrect execution order\nExpected Order=[") + FString::Join(IdealOrder, TEXT(", ")) + TEXT("]\nOutput Order=[") + FString::Join(ExecutionOrder, TEXT(", ")) + TEXT("]"), ExecutionOrder == IdealOrder);
        });


        It("BuildFailureDoesNotInterruptChainActs", [this]() {  // 3

            // Prerequisites
            const int32 ExpectedPerformCount = 1;
            const int32 ExpectedNoPerformCount = 0;


            // Setup acts
            TStrongObjectPtr<UWaitInfiniAct> ActA(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            ActA->Init(TEXT("ActA"));

            TStrongObjectPtr<UWaitInfiniAct> ActB(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            ActB->Init(TEXT("ActB"));

            TStrongObjectPtr<UWaitInfiniAct> ActC(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            ActC->Init(TEXT("ActC"));

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA.Get() }, { ActB.Get() }, { ActC.Get() } }; };
            MainAct->Init(TEXT("MainAct"));


            // Push middle and last act past prologuing then perform main
            ActB->Perform();
            ActC->Perform();

            MainAct->Perform();


            // Assertions for main act
            TestTrue(TEXT("Main act did not fail despite chain build failing! Outcome=") + FActTestUtilities::ToString(MainAct->GetOutcome()), MainAct->GetOutcome() == EActOutcome::Failure);
            TestFalse(TEXT("Main act is still performing despite chain build failing!"), MainAct->IsPerforming());


            // Assertions for idle chain act
            TestTrue(TEXT("ActA performed despite chain build failing! Perform Count=") + FString::FromInt(ActA->GetPerformCount()), ActA->GetPerformCount() == ExpectedNoPerformCount);
            TestTrue(TEXT("ActA got interrupted by failed chain build! Outcome=") + FActTestUtilities::ToString(ActA->GetOutcome()), ActA->GetOutcome() == EActOutcome::None);


            // Assertions for already performing chain acts
            TestTrue(TEXT("ActB got interrupted by failed chain build! IsPerforming=") + LexToString(ActB->IsPerforming()) + TEXT("  Outcome=") + FActTestUtilities::ToString(ActB->GetOutcome()), ActB->IsPerforming() && ActB->GetOutcome() == EActOutcome::Pending);
            TestTrue(TEXT("ActC got interrupted by failed chain build! IsPerforming=") + LexToString(ActC->IsPerforming()) + TEXT("  Outcome=") + FActTestUtilities::ToString(ActC->GetOutcome()), ActC->IsPerforming() && ActC->GetOutcome() == EActOutcome::Pending);
            TestTrue(TEXT("ActB performed again due to failed chain build! Perform Count=") + FString::FromInt(ActB->GetPerformCount()), ActB->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("ActC performed again due to failed chain build! Perform Count=") + FString::FromInt(ActC->GetPerformCount()), ActC->GetPerformCount() == ExpectedPerformCount);
        });


        It("DuplicateActTwice", [this]() {  // 4

            // Prerequisites
            const int32 ExpectedPerformCount = 1;
            const TArray<FString> IdealOrder = { TEXT("ActA"), TEXT("ActB"), TEXT("MainAct") };
            TArray<FString> ExecutionOrder;


            // Setup acts
            TStrongObjectPtr<UAct> ActA(NewObject<UAct>(GetTransientPackage()));
            ActA->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA->Init(TEXT("ActA"));

            TStrongObjectPtr<UAct> ActB(NewObject<UAct>(GetTransientPackage()));
            ActB->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB->Init(TEXT("ActB"));

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA.Get(), ActA.Get(), ActB.Get() } }; };
            MainAct->Init(TEXT("MainAct"));


            // Perform main
            MainAct->Perform();


            // Assertions
            TestTrue(TEXT("Duplicate ActA did not perform exactly once! Perform Count=") + FString::FromInt(ActA->GetPerformCount()), ActA->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("ActB did not perform exactly once! Perform Count=") + FString::FromInt(ActB->GetPerformCount()), ActB->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("MainAct did not perform exactly once! Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("MainAct did not succeed! Outcome=") + FActTestUtilities::ToString(MainAct->GetOutcome()), MainAct->GetOutcome() == EActOutcome::Success);
            TestTrue(TEXT("Incorrect execution order\nExpected Order=[") + FString::Join(IdealOrder, TEXT(", ")) + TEXT("]\nOutput Order=[") + FString::Join(ExecutionOrder, TEXT(", ")) + TEXT("]"), ExecutionOrder == IdealOrder);
        });

        It("DuplicateActThrice", [this]() {  // 5

            // Prerequisites
            const int32 ExpectedPerformCount = 1;
            const TArray<FString> IdealOrder = { TEXT("ActA"), TEXT("ActB"), TEXT("MainAct") };
            TArray<FString> ExecutionOrder;


            // Setup acts
            TStrongObjectPtr<UAct> ActA(NewObject<UAct>(GetTransientPackage()));
            ActA->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActA->Init(TEXT("ActA"));

            TStrongObjectPtr<UAct> ActB(NewObject<UAct>(GetTransientPackage()));
            ActB->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            ActB->Init(TEXT("ActB"));

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { ExecutionOrder.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA.Get(), ActA.Get(), ActA.Get(), ActB.Get() } }; };
            MainAct->Init(TEXT("MainAct"));


            // Perform main
            MainAct->Perform();


            // Assertions
            TestTrue(TEXT("Triplicate ActA did not perform exactly once! Perform Count=") + FString::FromInt(ActA->GetPerformCount()), ActA->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("ActB did not perform exactly once! Perform Count=") + FString::FromInt(ActB->GetPerformCount()), ActB->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("MainAct did not perform exactly once! Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("MainAct did not succeed! Outcome=") + FActTestUtilities::ToString(MainAct->GetOutcome()), MainAct->GetOutcome() == EActOutcome::Success);
            TestTrue(TEXT("Incorrect execution order\nExpected Order=[") + FString::Join(IdealOrder, TEXT(", ")) + TEXT("]\nOutput Order=[") + FString::Join(ExecutionOrder, TEXT(", ")) + TEXT("]"), ExecutionOrder == IdealOrder);
        });

        It("MultipleDuplicateActs", [this]() {  // 6

            // Prerequisites
            const int32 ExpectedPerformCount = 1;
            const TArray<FString> IdealOrder = { TEXT("ActA1"), TEXT("ActA2"), TEXT("ActB1"), TEXT("ActB2"), TEXT("ActC1"), TEXT("ActC2"), TEXT("MainAct") };
            TArray<FString> ExecutionOrder;


            // Setup acts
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
            MainAct->Prologue = [&](UAct*) {
                return FActGroups{
                    { ActA1.Get(), ActA1.Get(), ActA2.Get(), ActA1.Get() },
                    { ActB1.Get(), ActB2.Get(), ActB2.Get(), ActB1.Get() },
                    { ActC1.Get(), ActC1.Get(), ActC2.Get(), ActC2.Get(), ActC1.Get() }
                };
            };
            MainAct->Init(TEXT("MainAct"));


            // Perform main
            MainAct->Perform();


            // Assertions
            TestTrue(TEXT("Duplicate ActA1 did not perform exactly once! Perform Count=") + FString::FromInt(ActA1->GetPerformCount()), ActA1->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("ActA2 did not perform exactly once! Perform Count=") + FString::FromInt(ActA2->GetPerformCount()), ActA2->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("Duplicate ActB1 did not perform exactly once! Perform Count=") + FString::FromInt(ActB1->GetPerformCount()), ActB1->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("Duplicate ActB2 did not perform exactly once! Perform Count=") + FString::FromInt(ActB2->GetPerformCount()), ActB2->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("Duplicate ActC1 did not perform exactly once! Perform Count=") + FString::FromInt(ActC1->GetPerformCount()), ActC1->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("Duplicate ActC2 did not perform exactly once! Perform Count=") + FString::FromInt(ActC2->GetPerformCount()), ActC2->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("MainAct did not perform exactly once! Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("MainAct did not succeed! Outcome=") + FActTestUtilities::ToString(MainAct->GetOutcome()), MainAct->GetOutcome() == EActOutcome::Success);
            TestTrue(TEXT("Incorrect execution order\nExpected Order=[") + FString::Join(IdealOrder, TEXT(", ")) + TEXT("]\nOutput Order=[") + FString::Join(ExecutionOrder, TEXT(", ")) + TEXT("]"), ExecutionOrder == IdealOrder);
        });


        It("MainBlockingPrologueFailsChain", [this]() {  // 7

            // Prerequisites
            const int32 ExpectedNoPerformCount = 0;
            const int32 ExpectedNoEnterCount = 0;
            TArray<FString> EnteredNames;


            // Setup acts
            TStrongObjectPtr<UAct> PrologueAct(NewObject<UAct>(GetTransientPackage()));
            PrologueAct->OnPreEnter.AddLambda([&](UAct* A) { EnteredNames.Add(A->GetName()); });
            PrologueAct->Init(TEXT("PrologueAct"));

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPreEnter.AddLambda([&](UAct* A) { EnteredNames.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { PrologueAct.Get() } }; };
            MainAct->Block = [&](UAct*) { return FBlockMap{ { PrologueAct.Get(), EActBlockType::Persistent } }; };
            MainAct->Init(TEXT("MainAct"));


            // Perform main
            MainAct->Perform();


            // Assertions
            TestTrue(TEXT("Main act did not fail despite blocking its own prologue act! Outcome=") + FActTestUtilities::ToString(MainAct->GetOutcome()), MainAct->GetOutcome() == EActOutcome::Failure);
            TestFalse(TEXT("Main act is still performing despite blocking its own prologue act!"), MainAct->IsPerforming());
            TestFalse(TEXT("Prologue act is performing despite being blocked by main act!"), PrologueAct->IsPerforming());
            TestTrue(TEXT("Prologue act performed despite being blocked! Perform Count=") + FString::FromInt(PrologueAct->GetPerformCount()), PrologueAct->GetPerformCount() == ExpectedNoPerformCount);
            TestTrue(TEXT("Some act entered despite chain failing! Entered=[") + FString::Join(EnteredNames, TEXT(", ")) + TEXT("]"), EnteredNames.Num() == ExpectedNoEnterCount);
            TestFalse(TEXT("Prologue act is still blocked after main act concluded!"), PrologueAct->IsBlocked());
        });

        It("PrologueBlockingMainFailsChain", [this]() {  // 8

            // Prerequisites
            const int32 ExpectedNoEnterCount = 0;
            TArray<FString> EnteredNames;


            // Setup acts
            TStrongObjectPtr<UAct> PrologueAct(NewObject<UAct>(GetTransientPackage()));
            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));

            PrologueAct->OnPreEnter.AddLambda([&](UAct* A) { EnteredNames.Add(A->GetName()); });
            PrologueAct->Block = [&](UAct*) { return FBlockMap{ { MainAct.Get(), EActBlockType::Persistent } }; };
            PrologueAct->Init(TEXT("PrologueAct"));

            MainAct->OnPreEnter.AddLambda([&](UAct* A) { EnteredNames.Add(A->GetName()); });
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { PrologueAct.Get() } }; };
            MainAct->Init(TEXT("MainAct"));


            // Perform main
            MainAct->Perform();


            // Assertions
            TestTrue(TEXT("Main act succeeded despite being blocked by its prologue act! Outcome=") + FActTestUtilities::ToString(MainAct->GetOutcome()), MainAct->GetOutcome() != EActOutcome::Success);
            TestFalse(TEXT("Main act is still performing despite being blocked by its prologue act!"), MainAct->IsPerforming());
            TestFalse(TEXT("Prologue act is still performing despite chain failing!"), PrologueAct->IsPerforming());
            TestTrue(TEXT("Some act entered despite chain failing! Entered=[") + FString::Join(EnteredNames, TEXT(", ")) + TEXT("]"), EnteredNames.Num() == ExpectedNoEnterCount);
            TestFalse(TEXT("Main act is still blocked after prologue act concluded!"), MainAct->IsBlocked());
        });


        It("PrologueActPerformingSiblingKeepsChain", [this]() {  // 9

            // Prerequisites
            const int32 ExpectedPerformCount = 1;


            // Setup acts
            TStrongObjectPtr<UManualFinishAct> ActB(NewObject<UManualFinishAct>(GetTransientPackage()));
            ActB->Init(TEXT("ActB"));

            TStrongObjectPtr<UAct> ActA(NewObject<UAct>(GetTransientPackage()));
            ActA->OnPreEnter.AddLambda([&](UAct*) { ActB->Perform(); });
            ActA->Init(TEXT("ActA"));

            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->Prologue = [&](UAct*) { return FActGroups{ { ActA.Get(), ActB.Get() } }; };
            MainAct->Init(TEXT("MainAct"));


            // Perform main, sibling should keep chain waiting
            MainAct->Perform();

            const EActStatus StatusMainWhileWaiting = MainAct->GetStatus();
            const bool bIsBPerformingWhileWaiting = ActB->IsPerforming();


            // Finish sibling so chain continues
            ActB->ManualFinish();


            // Assertions
            TestTrue(TEXT("Main act did not wait on sibling prologue act! Status=") + FActTestUtilities::ToString(StatusMainWhileWaiting), StatusMainWhileWaiting == EActStatus::Prologuing);
            TestTrue(TEXT("ActB is not performing despite ActA performing it!"), bIsBPerformingWhileWaiting);
            TestTrue(TEXT("ActA did not perform exactly once! Perform Count=") + FString::FromInt(ActA->GetPerformCount()), ActA->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("ActB did not perform exactly once! Perform Count=") + FString::FromInt(ActB->GetPerformCount()), ActB->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("MainAct did not perform exactly once! Perform Count=") + FString::FromInt(MainAct->GetPerformCount()), MainAct->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("Main act did not succeed despite sibling performing! Outcome=") + FActTestUtilities::ToString(MainAct->GetOutcome()), MainAct->GetOutcome() == EActOutcome::Success);
        });


        It("PrologueRetryIsolatedFromOthers", [this]() {  // 10

            // Prerequisites
            const int32 ExpectedPerformCount = 1;
            const int32 ExpectedRetryPerformCount = 2;
            TStrongObjectPtr<UTheater> Theater(NewObject<UTheater>(GetTransientPackage()));
            UActorComponent* TheaterComp = Theater.Get();
            TheaterComp->Activate();
            TStrongObjectPtr<UManualFinishAct> ActA(NewObject<UManualFinishAct>(GetTransientPackage()));
            TStrongObjectPtr<UManualFinishAct> ActB(NewObject<UManualFinishAct>(GetTransientPackage()));
            TStrongObjectPtr<UManualFinishAct> ActC(NewObject<UManualFinishAct>(GetTransientPackage()));
            TStrongObjectPtr<UManualFinishAct> ActX(NewObject<UManualFinishAct>(GetTransientPackage()));
            TStrongObjectPtr<UManualFinishAct> Head(NewObject<UManualFinishAct>(GetTransientPackage()));
            ActA->Init(TEXT("A"), Theater.Get());
            ActB->Init(TEXT("B"), Theater.Get());
            ActC->Init(TEXT("C"), Theater.Get());
            ActX->Init(TEXT("X"), Theater.Get());
            Head->Init(TEXT("Head"), Theater.Get());
            ActB->Prologue = [&](UAct*) { return FActGroups{ { ActX.Get() } }; };
            Head->Prologue = [&](UAct*) { return FActGroups{ { ActA.Get() }, { ActB.Get() }, { ActC.Get() } }; };


            // Perform Act
            Head->Perform();
            ActA->ManualFinish();
            ActB->Retry();


            // Assertions
            TestTrue(TEXT("A was re-performed by retrying B, count ") + FString::FromInt(ActA->GetPerformCount()), ActA->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("A outcome changed by retrying B, outcome ") + FActTestUtilities::ToString(ActA->GetOutcome()), ActA->GetOutcome() == EActOutcome::Success);
            TestTrue(TEXT("C was re-performed by retrying B, count ") + FString::FromInt(ActC->GetPerformCount()), ActC->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("C status changed by retrying B, status ") + FActTestUtilities::ToString(ActC->GetStatus()), ActC->GetStatus() == EActStatus::Prologuing);
            TestTrue(TEXT("Own prologue X was not re-performed, count ") + FString::FromInt(ActX->GetPerformCount()), ActX->GetPerformCount() == ExpectedRetryPerformCount);
            TestTrue(TEXT("B was not retried, count ") + FString::FromInt(ActB->GetPerformCount()), ActB->GetPerformCount() == ExpectedRetryPerformCount);
            TestTrue(TEXT("Head should still be performing"), Head->IsPerforming());


            // Complete chain
            ActX->ManualFinish();
            ActB->ManualFinish();
            ActC->ManualFinish();
            Head->ManualFinish();
            TestTrue(TEXT("Head did not succeed, outcome ") + FActTestUtilities::ToString(Head->GetOutcome()), Head->GetOutcome() == EActOutcome::Success);
            TestTrue(TEXT("A was re-performed after chain completion, count ") + FString::FromInt(ActA->GetPerformCount()), ActA->GetPerformCount() == ExpectedPerformCount);
        });

        It("CompletedPrologueIgnoresEpilogues", [this]() {  // 11

            // Prerequisites
            const int32 ExpectedPerformCount = 1;
            TStrongObjectPtr<UTheater> Theater(NewObject<UTheater>(GetTransientPackage()));
            UActorComponent* TheaterComp = Theater.Get();
            TheaterComp->Activate();
            TStrongObjectPtr<UManualFinishAct> ActA(NewObject<UManualFinishAct>(GetTransientPackage()));
            TStrongObjectPtr<UManualFinishAct> ActB(NewObject<UManualFinishAct>(GetTransientPackage()));
            TStrongObjectPtr<UManualFinishAct> ActC(NewObject<UManualFinishAct>(GetTransientPackage()));
            TStrongObjectPtr<UManualFinishAct> Head(NewObject<UManualFinishAct>(GetTransientPackage()));
            ActA->Init(TEXT("A"), Theater.Get());
            ActB->Init(TEXT("B"), Theater.Get());
            ActC->Init(TEXT("C"), Theater.Get());
            Head->Init(TEXT("Head"), Theater.Get());
            Head->Prologue = [&](UAct*) { return FActGroups{ { ActA.Get() }, { ActB.Get() }, { ActC.Get() } }; };


            // Perform Act
            Head->Perform();
            ActA->ManualFinish();
            TestTrue(TEXT("A should have completed"), !ActA->IsPerforming());


            // Retry epilogue
            {
                ActB->Retry();
                TestTrue(TEXT("A was re-performed by epilogue retry, count ") + FString::FromInt(ActA->GetPerformCount()), ActA->GetPerformCount() == ExpectedPerformCount);
                TestTrue(TEXT("A outcome changed by epilogue retry, outcome ") + FActTestUtilities::ToString(ActA->GetOutcome()), ActA->GetOutcome() == EActOutcome::Success);
                TestTrue(TEXT("A should not be performing after epilogue retry"), !ActA->IsPerforming());
            }


            // Abort epilogue
            {
                ActB->Abort();
                TestTrue(TEXT("Head should be interrupted, outcome ") + FActTestUtilities::ToString(Head->GetOutcome()), Head->GetOutcome() == EActOutcome::Interrupted);
                TestTrue(TEXT("A was re-performed by epilogue abort, count ") + FString::FromInt(ActA->GetPerformCount()), ActA->GetPerformCount() == ExpectedPerformCount);
                TestTrue(TEXT("A outcome changed by epilogue abort, outcome ") + FActTestUtilities::ToString(ActA->GetOutcome()), ActA->GetOutcome() == EActOutcome::Success);
                TestTrue(TEXT("A should not be performing after epilogue abort"), !ActA->IsPerforming());
            }
        });
    });
}
