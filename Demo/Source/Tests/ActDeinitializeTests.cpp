#include "ActDeinitializeTests.h"
#include "UObject/StrongObjectPtr.h"
#include "Act.h"
#include "Theater.h"
#include "ActTestUtilities.h"


// 1. Are "pre cleanup" & "post cleanup" delegates being broadcasted (with correct arguments)?
// 2. Is Cleanup() being invoked?
// 3. Does calling Deinit() twice fail?
// 4. Is theater set to null after deinitialization?
// 5. Does act abort on deinitialization?
// 6. Does prologue act abort on deinitialization?
// 7. Does GetPerformCount() reset to 0 after deinitialization?
// 8. After Deinit() is the act removed from the theater's allActs & performing acts?


void FActDeinitializeSpec::Define() {

    Describe("Deinitialize", [this]() {

        It("OnPreAndPostCleanup", [this]() {  // 1

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            bool bWasPreCleanupInvoked = false;
            UAct* PreCleanupArg1 = nullptr;
            bool bWasPostCleanupInvoked = false;
            UAct* PostCleanupArg1 = nullptr;


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->OnPreCleanup.AddLambda([&](UAct* A) { bWasPreCleanupInvoked = true; PreCleanupArg1 = A; });
            Act->OnPostCleanup.AddLambda([&](UAct* A) { bWasPostCleanupInvoked = true; PostCleanupArg1 = A; });
            Act->Init(ActName);
            Act->Deinit();


            // Assertions
            TestTrue(TEXT("OnPreCleanup not invoked!"), bWasPreCleanupInvoked);
            TestTrue(TEXT("OnPreCleanup first argument is invalid! Arg1=`") + GetNameSafe(PreCleanupArg1) + TEXT("`"), PreCleanupArg1 == Act.Get());
            TestTrue(TEXT("OnPostCleanup not invoked!"), bWasPostCleanupInvoked);
            TestTrue(TEXT("OnPostCleanup first argument is invalid! Arg1=`") + GetNameSafe(PreCleanupArg1) + TEXT("`"), PostCleanupArg1 == Act.Get());
        });

        It("Cleanup", [this]() {  // 2

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            const int32 ExpectedCallCount = 1;


            // Perform Act
            TStrongObjectPtr<UCleanupAct> Act(NewObject<UCleanupAct>(GetTransientPackage()));
            Act->Init(ActName);
            Act->Deinit();


            // Assertions
            TestTrue(TEXT("Cleanup() not invoked exactly once! Call count=") + FString::FromInt(Act->CallCount), Act->CallCount == ExpectedCallCount);
        });

        It("DeinitCalledTwiceFails", [this]() {  // 3

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            const int32 ExpectedCount = 1;
            int32 PreCleanupCount = 0;
            int32 PostCleanupCount = 0;

            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->OnPreCleanup.AddLambda([&](UAct* A) { PreCleanupCount++; });
            Act->OnPostCleanup.AddLambda([&](UAct* A) { PostCleanupCount++; });
            Act->Init(ActName);
            Act->Deinit();
            Act->Deinit();


            // Assertions
            TestTrue(TEXT("OnPreCleanup invoked more than once despite calling Deinit() twice! Count=") + FString::FromInt(PreCleanupCount), PreCleanupCount == ExpectedCount);
            TestTrue(TEXT("OnPostCleanup invoked more than once despite calling Deinit() twice! Count=") + FString::FromInt(PostCleanupCount), PostCleanupCount == ExpectedCount);
        });

        It("TheaterNullAfterDeinit", [this]() {  // 4

            // Prerequisites
            const FString ActName = TEXT("Test Act");


            // Perform Act
            TStrongObjectPtr<UTheater> Theater = FActTestUtilities::MakeTheater();
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->Init(ActName, Theater.Get());
            Act->Deinit();


            // Assertions
            TestTrue(TEXT("Theater is not null after Deinit()! Theater='") + GetNameSafe(Act->GetTheater()) + TEXT("'"), Act->GetTheater() == nullptr);
        });

        It("AbortOnDeinit", [this]() {  // 5

            // Prerequisites
            const FString ActName = TEXT("Test Act");


            // Perform Act
            TStrongObjectPtr<UWaitInfiniAct> Act(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            Act->Init(ActName);
            Act->Perform();
            Act->Deinit();


            // Assertions
            TestTrue(TEXT("Act is still performing after Deinit()!"), !Act->IsPerforming());
        });

        It("AbortPrologueOnDeinit", [this]() {  // 6

            // Prerequisites
            const FString PrologueActName = TEXT("Prologue Act");
            const FString MainActName = TEXT("Main Act");
            TStrongObjectPtr<UWaitInfiniAct> PrologueAct(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            PrologueAct->Init(PrologueActName);


            // Perform Act
            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->Init(MainActName);
            MainAct->Prologue = [&](UAct*) { return TArray<TArray<UAct*>>{ TArray<UAct*>{ PrologueAct.Get() } }; };
            MainAct->Perform();
            PrologueAct->Deinit();


            // Assertions
            TestTrue(TEXT("Main act is still performing after Deinit()!"), !MainAct->IsPerforming());
            TestTrue(TEXT("Prologue act is still performing after Deinit()!"), !PrologueAct->IsPerforming());
        });

        It("PerformCountResetAfterDeinit", [this]() {  // 7

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            const int32 ExpectedCountBeforeDeinit = 1;
            const int32 ExpectedCountAfterDeinit = 0;


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->Init(ActName);
            Act->Perform();
            const int32 PerformCountBeforeDeinit = Act->GetPerformCount();
            Act->Deinit();
            const int32 PerformCountAfterDeinit = Act->GetPerformCount();


            // Assertions
            TestTrue(TEXT("Act did not perform exactly once before deinit, Perform Count=") + FString::FromInt(PerformCountBeforeDeinit), PerformCountBeforeDeinit == ExpectedCountBeforeDeinit);
            TestTrue(TEXT("Perform count did not reset after deinit, Perform Count=") + FString::FromInt(PerformCountAfterDeinit), PerformCountAfterDeinit == ExpectedCountAfterDeinit);
        });

        It("RemovedFromTheaterAfterDeinit", [this]() {  // 8

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            TStrongObjectPtr<UTheater> TheaterObj = FActTestUtilities::MakeTheater();


            // Perform Act
            TStrongObjectPtr<UWaitInfiniAct> Act(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            Act->Init(ActName, TheaterObj.Get());
            Act->Perform();
            const bool bWasInAllActs = TheaterObj->HasAct(Act.Get());
            Act->Deinit();


            // Assertions
            TestTrue(TEXT("Act was never added to theater's allActs!"), bWasInAllActs);
            TestFalse(TEXT("Act still present in theater's allActs after Deinit()!"), TheaterObj->HasAct(Act.Get()));
            TestFalse(TEXT("Theater still reports act as performing after Deinit()!"), TheaterObj->AreAnyPerforming());
        });
    });
}
