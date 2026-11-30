#include "ActBlockTests.h"
#include "UObject/StrongObjectPtr.h"
#include "Act.h"
#include "ActTestUtilities.h"


// 1. Is "block changed" delegate being broadcasted (with correct arguments) when blocked/unblocked?
// 2. Is "block changed" delegate not being broadcasted when enabled/disabled?
// 3. Does blocking abort the act?
// 4. Can a persistantly unblocked act perform?

// 5. Does interrupt block stop the act's performing perform?
// 6. Can a interrupt blocked act perform despite blocker act still performing?

// 7. Does persistent blocking fail when adding self act to block?


using FBlockMap = TMap<UAct*, EActBlockType>;


void FActBlockSpec::Define() {

    Describe("Block", [this]() {

        It("OnBlockChanged", [this]() {  // 1

            // Prerequisites
            const FString MainActName = TEXT("Main Act");
            const FString TargetActName = TEXT("Target Act");
            bool bWasBlockChangedInvoked = false;
            UAct* BlockChangedArg1 = nullptr;
            UAct* BlockChangedArg2 = nullptr;
            EActBlockType BlockChangedArg3 = EActBlockType::Interrupt;
            bool bBlockChangedArg4 = false;


            // Setup main and target act
            TStrongObjectPtr<UManualFinishAct> MainAct(NewObject<UManualFinishAct>(GetTransientPackage()));
            TStrongObjectPtr<UAct> TargetAct(NewObject<UAct>(GetTransientPackage()));
            TargetAct->OnBlockChanged.AddLambda([&](UAct* A, UAct* BAct, EActBlockType BType, bool bDidBlock) {
                bWasBlockChangedInvoked = true;
                BlockChangedArg1 = A;
                BlockChangedArg2 = BAct;
                BlockChangedArg3 = BType;
                bBlockChangedArg4 = bDidBlock;
            });
            MainAct->Init(MainActName);
            TargetAct->Init(TargetActName);
            MainAct->Block = [&](UAct*) { return FBlockMap{ { TargetAct.Get(), EActBlockType::Persistent } }; };


            // Perform main act, Should block target act
            MainAct->Perform();


            // Assertions for block
            TestTrue(TEXT("OnBlockChanged not invoked on block!"), bWasBlockChangedInvoked);
            TestTrue(TEXT("OnBlockChanged first argument is invalid! Arg1='") + GetNameSafe(BlockChangedArg1) + TEXT("'"), BlockChangedArg1 == TargetAct.Get());
            TestTrue(TEXT("OnBlockChanged second argument is invalid! Arg2='") + GetNameSafe(BlockChangedArg2) + TEXT("'"), BlockChangedArg2 == MainAct.Get());
            TestTrue(TEXT("OnBlockChanged third argument is invalid! Arg3='") + FActTestUtilities::ToString(BlockChangedArg3) + TEXT("'"), BlockChangedArg3 == EActBlockType::Persistent);
            TestTrue(TEXT("OnBlockChanged fourth argument is not true on block!"), bBlockChangedArg4 == true);


            // Reset and finish main act, Should unblock target act
            bWasBlockChangedInvoked = false;
            MainAct->ManualFinish();


            // Assertions for unblock
            TestTrue(TEXT("OnBlockChanged not invoked on unblock!"), bWasBlockChangedInvoked);
            TestTrue(TEXT("OnBlockChanged first argument is invalid! Arg1='") + GetNameSafe(BlockChangedArg1) + TEXT("'"), BlockChangedArg1 == TargetAct.Get());
            TestTrue(TEXT("OnBlockChanged second argument is invalid! Arg2='") + GetNameSafe(BlockChangedArg2) + TEXT("'"), BlockChangedArg2 == MainAct.Get());
            TestTrue(TEXT("OnBlockChanged third argument is invalid! Arg3='") + FActTestUtilities::ToString(BlockChangedArg3) + TEXT("'"), BlockChangedArg3 == EActBlockType::Persistent);
            TestTrue(TEXT("OnBlockChanged fourth argument is not false on unblock!"), bBlockChangedArg4 == false);
        });

        It("BlockChangeNotOnEnableDisable", [this]() {  // 2

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            bool bWasBlockChangedInvoked = false;


            // Setup act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->OnBlockChanged.AddLambda([&](UAct* A, UAct* BAct, EActBlockType BType, bool bDidBlock) {
                bWasBlockChangedInvoked = true;
            });
            Act->Init(ActName);


            // Disable and enable act
            Act->SetEnabled(false);
            Act->SetEnabled(true);


            // Assertions
            TestTrue(TEXT("OnBlockChanged invoked despite enable disable!"), !bWasBlockChangedInvoked);
        });

        It("BlockingAbortsAct", [this]() {  // 3

            // Prerequisites
            const FString MainActName = TEXT("Main Act");
            const FString TargetActName = TEXT("Target Act");
            bool bWasAborted = false;
            EActOutcome RecivedOutcome = EActOutcome::Pending;


            // Setup main and target act
            TStrongObjectPtr<UManualFinishAct> MainAct(NewObject<UManualFinishAct>(GetTransientPackage()));
            TStrongObjectPtr<UManualFinishAct> TargetAct(NewObject<UManualFinishAct>(GetTransientPackage()));
            TargetAct->OnPreExit.AddLambda([&](UAct* A) {
                bWasAborted = true;
                RecivedOutcome = A->GetOutcome();
            });
            MainAct->Init(MainActName);
            TargetAct->Init(TargetActName);
            MainAct->Block = [&](UAct*) { return FBlockMap{ { TargetAct.Get(), EActBlockType::Persistent } }; };


            // Perform target then main, Main should abort target
            TargetAct->Perform();
            MainAct->Perform();


            // Assertions
            TestTrue(TEXT("Target act did not go through exit despite getting blocked!"), bWasAborted);
            TestTrue(TEXT("Target act did not recieve 'Interrupted' outcome on block! recivedOutcome=") + FActTestUtilities::ToString(RecivedOutcome), RecivedOutcome == EActOutcome::Interrupted);
            TestTrue(TEXT("Target act is still performing despite getting blocked!"), !TargetAct->IsPerforming());
        });

        It("UnblockedActCanPerform", [this]() {  // 4

            // Prerequisites
            const FString MainActName = TEXT("Main Act");
            const FString TargetActName = TEXT("Target Act");
            const int32 ExpectedPerformCount = 1;


            // Setup main and target act
            TStrongObjectPtr<UManualFinishAct> MainAct(NewObject<UManualFinishAct>(GetTransientPackage()));
            TStrongObjectPtr<UAct> TargetAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->Init(MainActName);
            TargetAct->Init(TargetActName);
            MainAct->Block = [&](UAct*) { return FBlockMap{ { TargetAct.Get(), EActBlockType::Persistent } }; };


            // Perform main act, Should block target act
            MainAct->Perform();


            // Finish main act, Should unblock target act
            MainAct->ManualFinish();
            TargetAct->Perform();


            // Assertions
            TestTrue(TEXT("Target act is still blocked despite main act finishing!"), !TargetAct->IsBlocked());
            TestTrue(TEXT("Target act did not perform despite getting unblocked! Perform Count=") + FString::FromInt(TargetAct->GetPerformCount()), TargetAct->GetPerformCount() == ExpectedPerformCount);
        });


        It("InterruptBlockedActEndsPerform", [this]() {  // 5

            // Prerequisites
            const FString MainActName = TEXT("Main Act");
            const FString TargetActName = TEXT("Target Act");
            bool bWasAborted = false;


            // Setup main and target act
            TStrongObjectPtr<UManualFinishAct> MainAct(NewObject<UManualFinishAct>(GetTransientPackage()));
            TStrongObjectPtr<UManualFinishAct> TargetAct(NewObject<UManualFinishAct>(GetTransientPackage()));
            TargetAct->OnPreExit.AddLambda([&](UAct*) { bWasAborted = true; });
            MainAct->Init(MainActName);
            TargetAct->Init(TargetActName);
            MainAct->Block = [&](UAct*) { return FBlockMap{ { TargetAct.Get(), EActBlockType::Interrupt } }; };


            // Perform target then main, Main should end target via interrupt block
            TargetAct->Perform();
            MainAct->Perform();


            // Assertions
            TestTrue(TEXT("Target act did not go through exit despite interrupt block!"), bWasAborted);
            TestTrue(TEXT("Target act is still performing despite interrupt block!"), !TargetAct->IsPerforming());
        });

        It("InterruptBlockedActCanReperform", [this]() {  // 6

            // Prerequisites
            const FString MainActName = TEXT("Main Act");
            const FString TargetActName = TEXT("Target Act");
            const int32 ExpectedPerformCount = 1;


            // Setup main and target act
            TStrongObjectPtr<UManualFinishAct> MainAct(NewObject<UManualFinishAct>(GetTransientPackage()));
            TStrongObjectPtr<UAct> TargetAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->Init(MainActName);
            TargetAct->Init(TargetActName);
            MainAct->Block = [&](UAct*) { return FBlockMap{ { TargetAct.Get(), EActBlockType::Interrupt } }; };


            // Perform main act, Should interrupt block target act once
            MainAct->Perform();
            TargetAct->Perform();


            // Assertions
            TestTrue(TEXT("Main act is not performing!"), MainAct->IsPerforming());
            TestTrue(TEXT("Target act is still blocked despite interrupt block!"), !TargetAct->IsBlocked());
            TestTrue(TEXT("Target act did not perform despite interrupt block being one time only! Perform Count=") + FString::FromInt(TargetAct->GetPerformCount()), TargetAct->GetPerformCount() == ExpectedPerformCount);
        });


        It("AddSelfToBlock", [this]() {  // 7

            // Prerequisites
            const FString MainActName = TEXT("Main Act");


            // Setup main act
            TStrongObjectPtr<UManualFinishAct> MainAct(NewObject<UManualFinishAct>(GetTransientPackage()));
            MainAct->Init(MainActName);


            // Try adding self to block list
            MainAct->Block = [&](UAct*) { return FBlockMap{ { MainAct.Get(), EActBlockType::Persistent } }; };
            MainAct->Perform();


            // Assertions
            TestTrue(TEXT("Main act did not perform despite trying to add self to block being a no op!"), MainAct->IsPerforming());
            TestTrue(TEXT("Main act got blocked despite trying to add self to block being reserved for enable disable!"), !MainAct->IsBlocked());
        });
    });
}
