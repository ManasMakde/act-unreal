#include "ActExitTests.h"
#include "UObject/StrongObjectPtr.h"
#include "Act.h"
#include "ActTestUtilities.h"


// 1. Are pre exit and post exit delegates being broadcasted with correct arguments?
// 2. Is Exit() being invoked?
// 3. Does invoking Abort() while exiting not exit the act again?
// 4. Is the status reset to None after exiting?
// 5. Is perform end delegate being invoked after exiting?


void FActExitSpec::Define() {

    Describe("Exit", [this]() {

        It("OnPreAndPostExit", [this]() {  // 1

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            bool bWasPreExitInvoked = false;
            UAct* PreExitArg1 = nullptr;
            bool bWasPostExitInvoked = false;
            UAct* PostExitArg1 = nullptr;


            // Perform Act
            TStrongObjectPtr<UManualFinishAct> Act(NewObject<UManualFinishAct>(GetTransientPackage()));
            Act->OnPreExit.AddLambda([&](UAct* A) { bWasPreExitInvoked = true; PreExitArg1 = A; });
            Act->OnPostExit.AddLambda([&](UAct* A) { bWasPostExitInvoked = true; PostExitArg1 = A; });
            Act->Init(ActName);
            Act->Perform();
            Act->ManualFinish();


            // Assertions
            TestTrue(TEXT("OnPreExit not invoked!"), bWasPreExitInvoked);
            TestTrue(TEXT("OnPreExit first argument is invalid! Arg1='") + GetNameSafe(PreExitArg1) + TEXT("'"), PreExitArg1 == Act.Get());
            TestTrue(TEXT("OnPostExit not invoked!"), bWasPostExitInvoked);
            TestTrue(TEXT("OnPostExit first argument is invalid! Arg1='") + GetNameSafe(PostExitArg1) + TEXT("'"), PostExitArg1 == Act.Get());
        });

        It("Exit", [this]() {  // 2

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            const int32 ExpectedCallCount = 1;


            // Perform Act
            TStrongObjectPtr<UExitAct> Act(NewObject<UExitAct>(GetTransientPackage()));
            Act->Init(ActName);
            Act->Perform();


            // Assertions
            TestTrue(TEXT("Exit() not invoked exactly once! Call count='") + FString::FromInt(Act->CallCount) + TEXT("'"), Act->CallCount == ExpectedCallCount);
        });

        It("PerformWhileExitingReperformable", [this]() {  // 3

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            const int32 ExpectedPerformCount = 1;


            // Perform Act
            TStrongObjectPtr<UManualFinishAct> Act(NewObject<UManualFinishAct>(GetTransientPackage()));
            Act->bCanReperformOverride = true;
            Act->OnPreExit.AddLambda([&](UAct*) {
                Act->Perform();
            });
            Act->Init(ActName);
            Act->Perform();
            Act->ManualFinish();


            // Assertions
            TestTrue(TEXT("Act reperformed while exiting despite canReperform true! Perform Count=") + FString::FromInt(Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("AbortWhileExiting", [this]() {  // 4

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            const int32 ExpectedPreExitCallCount = 1;


            // Perform Act
            int32 PreExitCallCount = 0;
            TStrongObjectPtr<UManualFinishAct> Act(NewObject<UManualFinishAct>(GetTransientPackage()));
            Act->OnPreExit.AddLambda([&](UAct*) {
                PreExitCallCount++;
                Act->Abort();
            });
            Act->Init(ActName);
            Act->Perform();
            Act->ManualFinish();


            // Assertions
            TestTrue(TEXT("Act exited more than once from calling Abort() while exiting! Call count=") + FString::FromInt(PreExitCallCount), PreExitCallCount == ExpectedPreExitCallCount);
        });

        It("StatusResetAfterExit", [this]() {  // 5

            // Prerequisites
            const FString ActName = TEXT("Test Act");


            // Perform Act
            TStrongObjectPtr<UManualFinishAct> Act(NewObject<UManualFinishAct>(GetTransientPackage()));
            Act->Init(ActName);
            Act->Perform();
            Act->ManualFinish();

            const EActStatus StatusAfterExit = Act->GetStatus();


            // Assertions
            TestTrue(TEXT("Status did not reset to 'None' after exiting! Status='") + FActTestUtilities::ToString(StatusAfterExit) + TEXT("'"), StatusAfterExit == EActStatus::None);
        });

        It("OnPerformEndAfterExit", [this]() {  // 6

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            bool bWasPerformEndInvoked = false;
            UAct* PerformEndArg1 = nullptr;
            EActStatus StatusDuringOnPerformEnd = EActStatus::Entering;


            // Perform Act
            TStrongObjectPtr<UManualFinishAct> Act(NewObject<UManualFinishAct>(GetTransientPackage()));
            Act->OnPerformEnd.AddLambda([&](UAct* A) {
                StatusDuringOnPerformEnd = A->GetStatus();
                bWasPerformEndInvoked = true;
                PerformEndArg1 = A;
            });
            Act->Init(ActName);
            Act->Perform();
            Act->ManualFinish();


            // Assertions
            TestTrue(TEXT("OnPerformEnd not invoked after exiting!"), bWasPerformEndInvoked);
            TestTrue(TEXT("Incorrect status in OnPerformEnd! status=") + FActTestUtilities::ToString(StatusDuringOnPerformEnd) + TEXT("  expected status=") + FActTestUtilities::ToString(EActStatus::None), StatusDuringOnPerformEnd == EActStatus::None);
            TestTrue(TEXT("OnPerformEnd first argument is invalid! Arg1='") + GetNameSafe(PerformEndArg1) + TEXT("'"), PerformEndArg1 == Act.Get());
        });
    });
}
