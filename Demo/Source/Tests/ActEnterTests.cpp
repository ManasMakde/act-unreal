#include "ActEnterTests.h"
#include "UObject/StrongObjectPtr.h"
#include "Act.h"
#include "ActTestUtilities.h"


// 1. Are pre enter and post enter delegates being broadcasted with correct arguments?
// 2. Is Enter() being invoked?
// 3. Does returning outcome pending make the act wait until Finish() is invoked?
// 4. Does using Finish() pass accurate outcomes to Exit()?


void FActEnterSpec::Define() {

    Describe("Enter", [this]() {

        It("OnPreAndPostEnter", [this]() {  // 1

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            bool bWasPreEnterInvoked = false;
            UAct* PreEnterArg1 = nullptr;
            bool bWasPostEnterInvoked = false;
            UAct* PostEnterArg1 = nullptr;


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->OnPreEnter.AddLambda([&](UAct* A) { bWasPreEnterInvoked = true; PreEnterArg1 = A; });
            Act->OnPostEnter.AddLambda([&](UAct* A) { bWasPostEnterInvoked = true; PostEnterArg1 = A; });
            Act->Init(ActName);
            Act->Perform();


            // Assertions
            TestTrue(TEXT("OnPreEnter not invoked!"), bWasPreEnterInvoked);
            TestTrue(TEXT("OnPreEnter first argument is invalid! Arg1='") + GetNameSafe(PreEnterArg1) + TEXT("'"), PreEnterArg1 == Act.Get());
            TestTrue(TEXT("OnPostEnter not invoked!"), bWasPostEnterInvoked);
            TestTrue(TEXT("OnPostEnter first argument is invalid! Arg1='") + GetNameSafe(PostEnterArg1) + TEXT("'"), PostEnterArg1 == Act.Get());
        });

        It("Enter", [this]() {  // 2

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            const int32 ExpectedCallCount = 1;


            // Perform Act
            TStrongObjectPtr<UEnterAct> Act(NewObject<UEnterAct>(GetTransientPackage()));
            Act->Init(ActName);
            Act->Perform();


            // Assertions
            TestTrue(TEXT("Enter() not invoked exactly once! Call count='") + FString::FromInt(Act->CallCount) + TEXT("'"), Act->CallCount == ExpectedCallCount);
        });

        It("EnterFinish", [this]() {  // 3

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            const int32 ExpectedPerformCount = 1;


            // Perform Act
            bool bWentThroughExit = false;
            TStrongObjectPtr<UManualFinishAct> Act(NewObject<UManualFinishAct>(GetTransientPackage()));
            Act->OnPreExit.AddLambda([&](UAct*) { bWentThroughExit = true; });
            Act->Init(ActName);
            Act->Perform();

            const EActStatus ActStatus = Act->GetStatus();
            const bool bWasPerforming = Act->IsPerforming();

            Act->ManualFinish();

            const bool bDidComplete = !Act->IsPerforming();


            // Assertions
            TestTrue(TEXT("Act did not have status 'Entering' despite pending outcome! Status='") + FActTestUtilities::ToString(ActStatus) + TEXT("'"), ActStatus == EActStatus::Entering);
            TestTrue(TEXT("Act is not performing despite pending outcome!"), bWasPerforming);
            TestTrue(TEXT("Act is not exit despite calling Finish()! Perform Count=") + FString::FromInt(Act->GetPerformCount()), bDidComplete && Act->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("Act is not go through exit on calling Finish()!"), bWentThroughExit);
        });

        It("FinishPassesAccurateOutcome", [this]() {  // 4

            // Prerequisites
            const FString ActName = TEXT("Test Act");


            // Interrupted outcome
            {
                const EActOutcome GivenOutcome = EActOutcome::Interrupted;
                EActOutcome RecivedOutcome = EActOutcome::Pending;
                TStrongObjectPtr<UManualFinishAct> Act(NewObject<UManualFinishAct>(GetTransientPackage()));
                Act->OnPreExit.AddLambda([&](UAct* A) { RecivedOutcome = A->GetOutcome(); });
                Act->Init(ActName);
                Act->Perform();
                Act->ManualFinish(GivenOutcome);


                // Assertions
                TestTrue(TEXT("Failed to pass 'Interrupted' outcome to Exit()! givenOutcome=") + FActTestUtilities::ToString(GivenOutcome) + TEXT("  recivedOutcome=") + FActTestUtilities::ToString(RecivedOutcome), RecivedOutcome == GivenOutcome);
            }

            // Failure outcome
            {
                const EActOutcome GivenOutcome = EActOutcome::Failure;
                EActOutcome RecivedOutcome = EActOutcome::Pending;
                TStrongObjectPtr<UManualFinishAct> Act(NewObject<UManualFinishAct>(GetTransientPackage()));
                Act->OnPreExit.AddLambda([&](UAct* A) { RecivedOutcome = A->GetOutcome(); });
                Act->Init(ActName);
                Act->Perform();
                Act->ManualFinish(GivenOutcome);


                // Assertions
                TestTrue(TEXT("Failed to pass 'Failure' outcome to Exit()! givenOutcome=") + FActTestUtilities::ToString(GivenOutcome) + TEXT("  recivedOutcome=") + FActTestUtilities::ToString(RecivedOutcome), RecivedOutcome == GivenOutcome);
            }

            // Success outcome
            {
                const EActOutcome GivenOutcome = EActOutcome::Success;
                EActOutcome RecivedOutcome = EActOutcome::Pending;
                TStrongObjectPtr<UManualFinishAct> Act(NewObject<UManualFinishAct>(GetTransientPackage()));
                Act->OnPreExit.AddLambda([&](UAct* A) { RecivedOutcome = A->GetOutcome(); });
                Act->Init(ActName);
                Act->Perform();
                Act->ManualFinish(GivenOutcome);


                // Assertions
                TestTrue(TEXT("Failed to pass 'Success' outcome to Exit()! givenOutcome=") + FActTestUtilities::ToString(GivenOutcome) + TEXT("  recivedOutcome=") + FActTestUtilities::ToString(RecivedOutcome), RecivedOutcome == GivenOutcome);
            }

            // Retry outcome
            {
                const EActOutcome GivenOutcome = EActOutcome::Retry;
                EActOutcome RecivedOutcome = EActOutcome::Pending;
                TStrongObjectPtr<UManualFinishAct> Act(NewObject<UManualFinishAct>(GetTransientPackage()));
                Act->OnPreExit.AddLambda([&](UAct* A) { RecivedOutcome = A->GetOutcome(); });
                Act->Init(ActName);
                Act->Perform();
                Act->ManualFinish(GivenOutcome);


                // Assertions
                TestTrue(TEXT("Failed to pass 'Retry' outcome to Exit()! givenOutcome=") + FActTestUtilities::ToString(GivenOutcome) + TEXT("  recivedOutcome=") + FActTestUtilities::ToString(RecivedOutcome), RecivedOutcome == GivenOutcome);
            }
        });
    });
}
