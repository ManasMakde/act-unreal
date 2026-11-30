#include "ActInitializeTests.h"
#include "UObject/StrongObjectPtr.h"
#include "Act.h"
#include "Theater.h"
#include "ActTestUtilities.h"


// 1. Are "pre setup" & "post setup" delegates being broadcasted (with correct arguments)?
// 2. Is Setup() being invoked?
// 3. Does calling Init() twice fail?
// 4. Is theater assigned after initialization?
// 5. Is name assigned after initialization?


void FActInitializeSpec::Define() {

    Describe("Initialize", [this]() {

        It("OnPreAndPostSetup", [this]() {  // 1

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            bool bWasPreSetupInvoked = false;
            UAct* PreSetupArg1 = nullptr;
            bool bWasPostSetupInvoked = false;
            UAct* PostSetupArg1 = nullptr;


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->OnPreSetup.AddLambda([&](UAct* A) { bWasPreSetupInvoked = true; PreSetupArg1 = A; });
            Act->OnPostSetup.AddLambda([&](UAct* A) { bWasPostSetupInvoked = true; PostSetupArg1 = A; });
            Act->Init(ActName);


            // Assertions
            TestTrue(TEXT("OnPreSetup not invoked!"), bWasPreSetupInvoked);
            TestTrue(TEXT("OnPreSetup first argument is invalid! Arg1=`") + GetNameSafe(PreSetupArg1) + TEXT("`"), PreSetupArg1 == Act.Get());
            TestTrue(TEXT("OnPostSetup not invoked!"), bWasPostSetupInvoked);
            TestTrue(TEXT("OnPostSetup first argument is invalid! Arg1=`") + GetNameSafe(PreSetupArg1) + TEXT("`"), PostSetupArg1 == Act.Get());
        });

        It("Setup", [this]() {  // 2

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            const int32 ExpectedCallCount = 1;


            // Perform Act
            TStrongObjectPtr<USetupAct> Act(NewObject<USetupAct>(GetTransientPackage()));
            Act->Init(ActName);


            // Assertions
            TestTrue(TEXT("Setup() not invoked exactly once! Call count=") + FString::FromInt(Act->CallCount), Act->CallCount == ExpectedCallCount);
        });

        It("InitCalledTwice", [this]() {  // 3

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            const int32 ExpectedCount = 1;
            int32 PreSetupCount = 0;
            int32 PostSetupCount = 0;

            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->OnPreSetup.AddLambda([&](UAct* A) { PreSetupCount++; });
            Act->OnPostSetup.AddLambda([&](UAct* A) { PostSetupCount++; });
            Act->Init(ActName);
            Act->Init(ActName);


            // Assertions
            TestTrue(TEXT("OnPreSetup invoked more than once despite calling Init() twice! Count=") + FString::FromInt(PreSetupCount), PreSetupCount == ExpectedCount);
            TestTrue(TEXT("OnPostSetup invoked more than once despite calling Init() twice! Count=") + FString::FromInt(PostSetupCount), PostSetupCount == ExpectedCount);
        });

        It("TheaterAfterInit", [this]() {  // 4

            // Prerequisites
            const FString ActName1 = TEXT("Test Act");
            const FString ActName2 = TEXT("Test Act 2");


            // Check if theater is invalid if not assigned in init
            TStrongObjectPtr<UAct> Act1(NewObject<UAct>(GetTransientPackage()));
            Act1->Init(ActName1);
            UTheater* Theater1 = Act1->GetTheater();


            // Check if theater is valid if assigned in init
            TStrongObjectPtr<UTheater> ValidTheater(NewObject<UTheater>(GetTransientPackage()));
            TStrongObjectPtr<UAct> Act2(NewObject<UAct>(GetTransientPackage()));
            Act2->Init(ActName2, ValidTheater.Get());
            UTheater* Theater2 = Act2->GetTheater();


            // Assertions
            TestTrue(TEXT("Theater is not null despite not being passed to Init()! Theater='") + GetNameSafe(Theater1) + TEXT("'"), Theater1 == nullptr);
            TestTrue(TEXT("Theater is null despite being passed to Init()! Theater='") + GetNameSafe(Theater2) + TEXT("'"), Theater2 == ValidTheater.Get());
        });

        It("NameAfterInit", [this]() {  // 5

            // Perform Act
            const FString ActName = TEXT("My Named Act");
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->Init(ActName);


            // Assertions
            TestTrue(TEXT("Name is invalid after Init()! Name='") + Act->GetName() + TEXT("' Original Name='") + ActName + TEXT("'"), Act->GetName() == ActName);
        });
    });
}
