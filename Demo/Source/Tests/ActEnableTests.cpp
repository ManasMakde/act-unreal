#include "ActEnableTests.h"
#include "UObject/StrongObjectPtr.h"
#include "Act.h"
#include "ActTestUtilities.h"


// 1. Is enable changed delegate broadcasted with correct arguments when enabled disabled?
// 2. Does disabling abort the act?


void FActEnableSpec::Define() {

    Describe("Enable", [this]() {

        It("OnEnableChanged", [this]() {  // 1

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            bool bWasEnableChangedInvoked = false;
            UAct* EnableChangedArg1 = nullptr;
            bool bEnableChangedArg2 = true;


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->OnEnableChanged.AddLambda([&](UAct* A, bool bNewIsEnabled) {
                bWasEnableChangedInvoked = true;
                EnableChangedArg1 = A;
                bEnableChangedArg2 = bNewIsEnabled;
            });
            Act->Init(ActName);
            Act->SetEnabled(false);


            // Assertions disable
            TestTrue(TEXT("OnEnableChanged not invoked on disable!"), bWasEnableChangedInvoked);
            TestTrue(TEXT("OnEnableChanged first argument is invalid! Arg1='") + GetNameSafe(EnableChangedArg1) + TEXT("'"), EnableChangedArg1 == Act.Get());
            TestTrue(TEXT("OnEnableChanged second argument is invalid on disable! Arg2='") + LexToString(bEnableChangedArg2) + TEXT("'"), bEnableChangedArg2 == false);


            // Reset and enable back
            bWasEnableChangedInvoked = false;
            Act->SetEnabled(true);


            // Assertions enable
            TestTrue(TEXT("OnEnableChanged not invoked on enable!"), bWasEnableChangedInvoked);
            TestTrue(TEXT("OnEnableChanged second argument is invalid on enable! Arg2='") + LexToString(bEnableChangedArg2) + TEXT("'"), bEnableChangedArg2 == true);
        });

        It("DisablingAbortsAct", [this]() {  // 2

            // Prerequisites
            const FString ActName = TEXT("Test Act");


            // Perform Act
            TStrongObjectPtr<UWaitInfiniAct> Act(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            Act->Init(ActName);
            Act->Perform();

            const bool bWasPerforming = Act->IsPerforming();

            Act->SetEnabled(false);

            const bool bIsPerformingAfterDisable = Act->IsPerforming();


            // Assertions
            TestTrue(TEXT("Act was not performing before disable!"), bWasPerforming);
            TestFalse(TEXT("Act was not aborted on disable!"), bIsPerformingAfterDisable);
        });
    });
}
