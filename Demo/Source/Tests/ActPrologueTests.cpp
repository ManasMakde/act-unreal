#include "ActPrologueTests.h"
#include "UObject/StrongObjectPtr.h"
#include "Act.h"
#include "ActTestUtilities.h"


// 1. Is "pre prologue" delegate being broadcasted (with correct arguments)?
// 1. Is "pre prologue" delegate not being broadcasted when no prologue acts assigned?
// 1. Is "pre prologue" delegate not being broadcasted when assigned empty prologue acts list?

// 1. Is "post prologue" delegate being broadcasted (with correct arguments)?
// 1. Is "post prologue" delegate not being broadcasted when no prologue acts assigned?
// 1. Is "post prologue" delegate not being broadcasted when assigned empty prologue acts list?
// 1. Is "post prologue" delegate not being broadcasted when null passed to prologue?
// 1. Is "post prologue" delegate not being broadcasted when any prologue act fails?

// 1. Is "prologue complete" delegate being broadcasted (with correct arguments)?
// 1. Is "prologue complete" delegate not being broadcasted when no prologue acts assigned?
// 1. Is "prologue complete" delegate not being broadcasted when assigned empty prologue acts list?
// 1. Is "prologue complete" delegate not being broadcasted when null passed to prologue?
// 1. Is "prologue complete" delegate not being broadcasted when any prologue act fails?

// 1. Does an act calling itself as one of the prologues get skipped?
// 1. Does an act only calling itself as prologue get skipped?

// 1. Does Seq() {{null}}, {null} & null all fail the act? (Only {{null}} applicable, arrays cannot be null)


using FActGroups = TArray<TArray<UAct*>>;


void FActPrologueSpec::Define() {

    Describe("Prologue", [this]() {

        It("OnPrePrologue", [this]() {

            // Prerequisites
            bool bWasPrePrologueInvoked = false;
            UAct* PrePrologueArg1 = nullptr;


            // Perform Act
            TStrongObjectPtr<UAct> PAct(NewObject<UAct>(GetTransientPackage()));
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->Prologue = [&](UAct*) { return FActGroups{ { PAct.Get() } }; };
            Act->OnPrePrologue.AddLambda([&](UAct* A) { bWasPrePrologueInvoked = true; PrePrologueArg1 = A; });
            Act->Init(TEXT("Test Act"));
            Act->Perform();


            // Assertions
            TestTrue(TEXT("OnPrePrologue not invoked!"), bWasPrePrologueInvoked);
            TestTrue(TEXT("OnPrePrologue first argument is invalid! Arg1=`") + GetNameSafe(PrePrologueArg1) + TEXT("`"), PrePrologueArg1 == Act.Get());
        });

        It("OnPrePrologueBroadcastWithNoPrologues", [this]() {

            // Prerequisites
            bool bWasPrePrologueInvoked = false;


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->OnPrePrologue.AddLambda([&](UAct*) { bWasPrePrologueInvoked = true; });
            Act->Init(TEXT("Test Act"));
            Act->Perform();


            // Assertions
            TestTrue(TEXT("OnPrePrologue invoked despite no prologue acts assigned!"), !bWasPrePrologueInvoked);
        });

        It("OnPrePrologueBroadcastWithEmptyPrologues", [this]() {

            // Prerequisites
            bool bWasPrePrologueInvoked = false;


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->Prologue = [&](UAct*) { return FActGroups{ TArray<UAct*>() }; };
            Act->OnPrePrologue.AddLambda([&](UAct*) { bWasPrePrologueInvoked = true; });
            Act->Init(TEXT("Test Act"));
            Act->Perform();


            // Assertions
            TestTrue(TEXT("OnPrePrologue invoked despite empty prologue list assigned!"), !bWasPrePrologueInvoked);
        });



        It("OnPostPrologue", [this]() {

            // Prerequisites
            bool bWasPostPrologueInvoked = false;
            UAct* PostPrologueArg1 = nullptr;


            // Perform Act
            TStrongObjectPtr<UAct> PAct(NewObject<UAct>(GetTransientPackage()));
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->Prologue = [&](UAct*) { return FActGroups{ { PAct.Get() } }; };
            Act->OnPostPrologue.AddLambda([&](UAct* A) { bWasPostPrologueInvoked = true; PostPrologueArg1 = A; });
            Act->Init(TEXT("Test Act"));
            Act->Perform();


            // Assertions
            TestTrue(TEXT("OnPostPrologue not invoked!"), bWasPostPrologueInvoked);
            TestTrue(TEXT("OnPostPrologue first argument is invalid! Arg1=`") + GetNameSafe(PostPrologueArg1) + TEXT("`"), PostPrologueArg1 == Act.Get());
        });

        It("OnPostPrologueWithNoPrologues", [this]() {

            // Prerequisites
            bool bWasPostPrologueInvoked = false;


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->OnPostPrologue.AddLambda([&](UAct*) { bWasPostPrologueInvoked = true; });
            Act->Init(TEXT("Test Act"));
            Act->Perform();


            // Assertions
            TestTrue(TEXT("OnPostPrologue invoked despite no prologue acts assigned!"), !bWasPostPrologueInvoked);
        });

        It("OnPostPrologueWithEmptyPrologues", [this]() {

            // Prerequisites
            bool bWasPostPrologueInvoked = false;


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->Prologue = [&](UAct*) { return FActGroups{}; };
            Act->OnPostPrologue.AddLambda([&](UAct*) { bWasPostPrologueInvoked = true; });
            Act->Init(TEXT("Test Act"));
            Act->Perform();


            // Assertions
            TestTrue(TEXT("OnPostPrologue invoked despite empty prologue list assigned!"), !bWasPostPrologueInvoked);
        });

        It("OnPostPrologueWithNullPrologue", [this]() {

            // Prerequisites
            bool bWasPostPrologueInvoked = false;


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->Prologue = [&](UAct*) { return FActGroups{ { static_cast<UAct*>(nullptr) } }; };
            Act->OnPostPrologue.AddLambda([&](UAct*) { bWasPostPrologueInvoked = true; });
            Act->Init(TEXT("Test Act"));
            Act->Perform();


            // Assertions
            TestTrue(TEXT("OnPostPrologue invoked despite null prologue act!"), !bWasPostPrologueInvoked);
            TestTrue(TEXT("Act outcome is not failure despite null prologue act! Outcome=") + FActTestUtilities::ToString(Act->GetOutcome()), Act->GetOutcome() == EActOutcome::Failure);
        });

        It("OnPostPrologueWhenPrologueFails", [this]() {

            // Prerequisites
            bool bWasPostPrologueInvoked = false;


            // Perform Act
            TStrongObjectPtr<UFailingAct> PAct(NewObject<UFailingAct>(GetTransientPackage()));
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->Prologue = [&](UAct*) { return FActGroups{ { PAct.Get() } }; };
            Act->OnPostPrologue.AddLambda([&](UAct*) { bWasPostPrologueInvoked = true; });
            Act->Init(TEXT("Test Act"));
            Act->Perform();


            // Assertions
            TestTrue(TEXT("OnPostPrologue invoked despite prologue act failing!"), !bWasPostPrologueInvoked);
            TestTrue(TEXT("Act outcome is not failure despite prologue act failing! Outcome=") + FActTestUtilities::ToString(Act->GetOutcome()), Act->GetOutcome() == EActOutcome::Failure);
        });



        It("OnPrologueComplete", [this]() {

            // Prerequisites
            bool bWasPrologueCompleteInvoked = false;
            UAct* PrologueCompleteArg1 = nullptr;
            UAct* PrologueCompleteArg2 = nullptr;
            EActOutcome PrologueCompleteArg3 = EActOutcome::Pending;


            // Prologue Act
            TStrongObjectPtr<UAct> PAct(NewObject<UAct>(GetTransientPackage()));
            PAct->Init(TEXT("Prologue Act"));


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->Prologue = [&](UAct*) { return FActGroups{ { PAct.Get() } }; };
            Act->OnPrologueComplete.AddLambda([&](UAct* A, UAct* P, EActOutcome O) { bWasPrologueCompleteInvoked = true; PrologueCompleteArg1 = A; PrologueCompleteArg2 = P; PrologueCompleteArg3 = O; });
            Act->Init(TEXT("Test Act"));
            Act->Perform();


            // Assertions
            TestTrue(TEXT("OnPrologueComplete not invoked!"), bWasPrologueCompleteInvoked);
            TestTrue(TEXT("OnPrologueComplete first argument is invalid! Arg1=`") + GetNameSafe(PrologueCompleteArg1) + TEXT("`"), PrologueCompleteArg1 == Act.Get());
            TestTrue(TEXT("OnPrologueComplete second argument is invalid! Arg2=`") + GetNameSafe(PrologueCompleteArg2) + TEXT("`"), PrologueCompleteArg2 == PAct.Get());
            TestTrue(TEXT("OnPrologueComplete third argument is invalid! Arg3=`") + FActTestUtilities::ToString(PrologueCompleteArg3) + TEXT("`"), PrologueCompleteArg3 == EActOutcome::Success);
        });

        It("OnPrologueCompleteWithNoPrologues", [this]() {

            // Prerequisites
            bool bWasPrologueCompleteInvoked = false;


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->OnPrologueComplete.AddLambda([&](UAct*, UAct*, EActOutcome) { bWasPrologueCompleteInvoked = true; });
            Act->Init(TEXT("Test Act"));
            Act->Perform();


            // Assertions
            TestTrue(TEXT("OnPrologueComplete invoked despite no prologue acts assigned!"), !bWasPrologueCompleteInvoked);
        });

        It("OnPrologueCompleteWithEmptyPrologues", [this]() {

            // Prerequisites
            bool bWasPrologueCompleteInvoked = false;


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->Prologue = [&](UAct*) { return FActGroups{}; };
            Act->OnPrologueComplete.AddLambda([&](UAct*, UAct*, EActOutcome) { bWasPrologueCompleteInvoked = true; });
            Act->Init(TEXT("Test Act"));
            Act->Perform();


            // Assertions
            TestTrue(TEXT("OnPrologueComplete invoked despite empty prologue list assigned!"), !bWasPrologueCompleteInvoked);
        });

        It("OnPrologueCompleteWithNullPrologue", [this]() {

            // Prerequisites
            bool bWasPrologueCompleteInvoked = false;


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->Prologue = [&](UAct*) { return FActGroups{ { static_cast<UAct*>(nullptr) } }; };
            Act->OnPrologueComplete.AddLambda([&](UAct*, UAct*, EActOutcome) { bWasPrologueCompleteInvoked = true; });
            Act->Init(TEXT("Test Act"));
            Act->Perform();


            // Assertions
            TestTrue(TEXT("OnPrologueComplete invoked despite null prologue act!"), !bWasPrologueCompleteInvoked);
            TestTrue(TEXT("Act outcome is not failure despite null prologue act! Outcome=") + FActTestUtilities::ToString(Act->GetOutcome()), Act->GetOutcome() == EActOutcome::Failure);
        });

        It("OnPrologueCompleteWhenPrologueFails", [this]() {

            // Prerequisites
            bool bWasPrologueCompleteInvoked = false;
            EActOutcome PrologueCompleteOutcome = EActOutcome::Pending;


            // Perform Act
            TStrongObjectPtr<UFailingAct> PAct(NewObject<UFailingAct>(GetTransientPackage()));
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->Prologue = [&](UAct*) { return FActGroups{ { PAct.Get() } }; };
            Act->OnPrologueComplete.AddLambda([&](UAct*, UAct*, EActOutcome O) { bWasPrologueCompleteInvoked = true; PrologueCompleteOutcome = O; });
            Act->Init(TEXT("Test Act"));
            Act->Perform();


            // Assertions
            TestTrue(TEXT("OnPrologueComplete not invoked despite prologue act failing!"), bWasPrologueCompleteInvoked);
            TestTrue(TEXT("OnPrologueComplete outcome is not failure! Outcome=") + FActTestUtilities::ToString(PrologueCompleteOutcome), PrologueCompleteOutcome == EActOutcome::Failure);
            TestTrue(TEXT("Act outcome is not failure despite prologue act failing! Outcome=") + FActTestUtilities::ToString(Act->GetOutcome()), Act->GetOutcome() == EActOutcome::Failure);
        });


        // It("SelfAsOnlyPrologueSkipped", [this]() {

        //     // Perform Act
        //     TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
        //     Act->Prologue = [&](UAct* A) { return FActGroups{ { A } }; };
        //     Act->Init(TEXT("Test Act"));
        //     Act->Perform();


        //     // Assertions
        //     TestTrue(TEXT("Act could not perform when passing only itself as prologue!"), Act->GetOutcome() == EActOutcome::Success);
        // });
        // It("SelfAsPrologueSkipped", [this]() {

        //     // Prologue Act
        //     bool bDidProloguePerform = false;
        //     TStrongObjectPtr<UAct> PAct(NewObject<UAct>(GetTransientPackage()));
        //     PAct->OnPreEnter.AddLambda([&](UAct*) {
        //         bDidProloguePerform = true;
        //     });
        //     PAct->Init(TEXT("Prologue Act"));


        //     // Perform Act
        //     bool bDidEnter = false;
        //     TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
        //     Act->Prologue = [&](UAct* A) { return FActGroups{ { A, PAct.Get() } }; };
        //     Act->OnPreEnter.AddLambda([&](UAct*) {
        //         bDidEnter = true;
        //     });
        //     Act->Init(TEXT("Test Act"));
        //     Act->Perform();


        //     // Assertions
        //     TestTrue(TEXT("Act could not perform when passing itself as one of the prologues!"), bDidEnter);
        //     TestTrue(TEXT("Passing self as prologue interfered with other prologue"), bDidProloguePerform);
        // });



        It("SeqPrologueNull", [this]() {

            // Seq with inner list containing null
            {
                TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
                Act->Prologue = [&](UAct*) { return FActGroups{ { static_cast<UAct*>(nullptr) } }; };
                Act->Init(TEXT("Test Act"));
                Act->Perform();

                // Assertions
                TestTrue(TEXT("Act did not fail for Seq() with inner null! Outcome=") + FActTestUtilities::ToString(Act->GetOutcome()), Act->GetOutcome() == EActOutcome::Failure);
            }
        });
    });
}
