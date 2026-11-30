#include "ActRetryTests.h"
#include "UObject/StrongObjectPtr.h"
#include "Act.h"
#include "ActTestUtilities.h"


// 1. Does retry outcome make the act retry perform?
// 2. Does Retry() work externally?
// 3. Does retry cancel prologues?
// 4. Does retry not cancel epilogues?
// 5. Does Retry() perform the act even if not performing?
// 6. Does failing to retry change the outcome to failure?


using FActGroups = TArray<TArray<UAct*>>;


void FActRetrySpec::Define() {

    Describe("Retry", [this]() {

        It("RetryOutcome", [this]() {  // 1

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            const int32 RetryLimit = 1;
            const int32 ExpectedEnterCallCount = 2;
            const int32 ExpectedPerformCount = 2;


            // Perform Act
            TStrongObjectPtr<URetryAct> Act(NewObject<URetryAct>(GetTransientPackage()));
            Act->bIsVerbose = true;
            Act->RetryLimit = RetryLimit;
            Act->Init(ActName);
            Act->Perform();


            // Assertions
            TestTrue(TEXT("Enter() did not run again after internal retry! Call count=") + FString::FromInt(Act->EnterCallCount), Act->EnterCallCount == ExpectedEnterCallCount);
            TestTrue(TEXT("Act did not perform again after internal retry! Perform Count=") + FString::FromInt(Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("Act did not end with success after retrying! Outcome=") + FActTestUtilities::ToString(Act->GetOutcome()), Act->GetOutcome() == EActOutcome::Success);
        });

        It("RetryExternal", [this]() {  // 2

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            const int32 ExpectedPerformCount = 2;


            // Perform Act
            TStrongObjectPtr<UWaitInfiniAct> Act(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            Act->Init(ActName);
            Act->Perform();
            Act->Retry();


            // Assertions
            TestTrue(TEXT("Act did not perform again after calling Retry() externally! Perform Count=") + FString::FromInt(Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("Act did not re enter after retrying! Status=") + FActTestUtilities::ToString(Act->GetStatus()), Act->GetStatus() == EActStatus::Entering);
        });

        It("RetryCancelsPrologues", [this]() {  // 3

            // Prerequisites
            const FString PrologueActName = TEXT("Prologue Act");
            const FString ActName = TEXT("Test Act");
            const int32 ExpectedPerformCount = 1;


            // Perform Act
            bool bDidPrologue = false;
            TStrongObjectPtr<UManualFinishAct> PrologueAct(NewObject<UManualFinishAct>(GetTransientPackage()));
            PrologueAct->Init(PrologueActName);
            TStrongObjectPtr<UWaitInfiniAct> Act(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            Act->Prologue = [&](UAct*) {
                if (bDidPrologue) {
                    return FActGroups{};
                }
                bDidPrologue = true;
                return FActGroups{ { PrologueAct.Get() } };
            };
            Act->Init(ActName);
            Act->Perform();
            Act->Retry();


            // Assertions
            TestTrue(TEXT("Prologue act did not exactly once! Perform Count=") + FString::FromInt(PrologueAct->GetPerformCount()), PrologueAct->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("Prologue act was not interrupted after retry! Outcome=") + FActTestUtilities::ToString(PrologueAct->GetOutcome()), PrologueAct->GetOutcome() == EActOutcome::Interrupted);
            TestFalse(TEXT("Prologue act is still performing after retry cancelled it!"), PrologueAct->IsPerforming());
            TestTrue(TEXT("Act did not skip cancelled prologue and enter! Status=") + FActTestUtilities::ToString(Act->GetStatus()), Act->GetStatus() == EActStatus::Entering);
        });

        It("RetryDoesNotCancelEpilogues", [this]() {  // 4

            // Prerequisites
            const FString PrologueActName = TEXT("Prologue Act");
            const FString ActName = TEXT("Test Act");


            // Perform Act
            TStrongObjectPtr<UWaitInfiniAct> PrologueAct(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            PrologueAct->Init(PrologueActName);
            TStrongObjectPtr<UWaitInfiniAct> Act(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            Act->Prologue = [&](UAct*) { return FActGroups{ { PrologueAct.Get() } }; };
            Act->Init(ActName);
            Act->Perform();

            const EActStatus StatusBeforeRetry = Act->GetStatus();
            PrologueAct->Retry();
            const EActStatus StatusAfterRetry = Act->GetStatus();


            // Assertions
            TestTrue(TEXT("Act did not wait on prologue before retry! Status=") + FActTestUtilities::ToString(StatusBeforeRetry), StatusBeforeRetry == EActStatus::Prologuing);
            TestTrue(TEXT("Act got cancelled after prologue retried! Status=") + FActTestUtilities::ToString(StatusAfterRetry), StatusAfterRetry == EActStatus::Prologuing);
            TestTrue(TEXT("Act stopped being performing after prologue retried!"), Act->IsPerforming());
        });

        It("RetryPerformsWhenNotPerforming", [this]() {  // 5

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            const int32 ExpectedPerformCount = 1;
            const int32 ExpectedCallCount = 1;


            // Perform Act
            TStrongObjectPtr<UEnterAct> Act(NewObject<UEnterAct>(GetTransientPackage()));
            Act->Init(ActName);
            Act->Retry();


            // Assertions
            TestTrue(TEXT("Act did not perform after calling Retry() while not performing! Perform Count=") + FString::FromInt(Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("Enter() was not invoked after Retry() while not performing! Call count=") + FString::FromInt(Act->CallCount), Act->CallCount == ExpectedCallCount);
        });

        It("RetryFailureChangesOutcome", [this]() {  // 6

            // Prerequisites
            const FString ActName = TEXT("Test Act");


            // Perform Act
            TStrongObjectPtr<URetryOnceThenFailAct> Act(NewObject<URetryOnceThenFailAct>(GetTransientPackage()));
            Act->Init(ActName);
            Act->Perform();


            // Assertions
            TestTrue(TEXT("Outcome did not change to failure after failing to retry! Outcome=") + FActTestUtilities::ToString(Act->GetOutcome()), Act->GetOutcome() == EActOutcome::Failure);
            TestFalse(TEXT("Act is still performing despite failing to retry!"), Act->IsPerforming());
        });
    });
}
