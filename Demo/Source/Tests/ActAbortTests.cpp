#include "ActAbortTests.h"
#include "UObject/StrongObjectPtr.h"
#include "Engine/World.h"
#include "Act.h"
#include "ActTestUtilities.h"


// 1. Does a performing act stop when Abort() is invoked?
// 2. Does abort fail from OnPreSetup?
// 3. Does abort fail from OnPostSetup?
// 4. Does abort succeed from OnPerformStart?
// 5. Does abort succeed from OnPrePrologue?
// 6. Does abort succeed from OnPrologueComplete?
// 7. Does abort succeed from OnPostPrologue?
// 8. Does abort succeed from OnPreEnter?
// 9. Does abort succeed from OnPostEnter?
// 10. Does abort succeed from OnPreTick?
// 11. Does abort succeed from OnPostTick?
// 12. Does abort fail from OnPreExit?
// 13. Does abort fail from OnPostExit?
// 14. Does abort succeed from OnPerformEnd?
// 15. Does abort fail from OnPreCleanup?
// 16. Does abort fail from OnPostCleanup?
// 17. Does abort succeed from OnEnableChanged?
// 18. Does abort succeed from OnBlockChanged?


using FPrologue = TArray<TArray<UAct*>>;
using FBlockMap = TMap<UAct*, EActBlockType>;


void FActAbortSpec::Define() {

    Describe("Abort", [this]() {
        // Theater must be registered to a world to tick
        BeforeEach([this]() {
            World = UWorld::CreateWorld(EWorldType::Game, false);
        });

        AfterEach([this]() {
            if (World != nullptr) {
                World->DestroyWorld(false);
                World = nullptr;
            }
        });

        It("AbortStopsPerformingAct", [this]() {  // 1
            // Prerequisites
            const FString ActName = TEXT("Test Act");


            // Perform Act
            TStrongObjectPtr<UManualFinishAct> Act(NewObject<UManualFinishAct>(GetTransientPackage()));
            Act->Init(ActName);
            Act->Perform();

            const bool bWasPerforming = Act->IsPerforming();

            Act->Abort();


            // Assertions
            TestTrue(TEXT("Act was not performing before Abort()!"), bWasPerforming);
            TestTrue(FString::Printf(TEXT("Act did not stop on Abort()! IsPerforming=%d  Outcome=%s"), Act->IsPerforming(), *FActTestUtilities::ToString(Act->GetOutcome())), !Act->IsPerforming() && Act->GetOutcome() == EActOutcome::Interrupted);
        });

        It("AbortFailsFromOnPreSetup", [this]() {  // 2
            // Prerequisites
            const FString ActName = TEXT("Test Act");


            // Perform Act
            TStrongObjectPtr<UExitAct> Act(NewObject<UExitAct>(GetTransientPackage()));
            Act->OnPreSetup.AddLambda([&](UAct*) { Act->Abort(); });
            Act->Init(ActName);


            // Assertions
            TestTrue(FString::Printf(TEXT("Abort from OnPreSetup calling Exit()! callCount=%d  Outcome=%s"), Act->CallCount, *FActTestUtilities::ToString(Act->GetOutcome())), Act->CallCount == 0 && !Act->IsPerforming());
        });

        It("AbortFailsFromOnPostSetup", [this]() {  // 3
            // Prerequisites
            const FString ActName = TEXT("Test Act");


            // Perform Act
            TStrongObjectPtr<UExitAct> Act(NewObject<UExitAct>(GetTransientPackage()));
            Act->OnPostSetup.AddLambda([&](UAct*) { Act->Abort(); });
            Act->Init(ActName);


            // Assertions
            TestTrue(FString::Printf(TEXT("Abort from OnPostSetup calling Exit()! callCount=%d  Outcome=%s"), Act->CallCount, *FActTestUtilities::ToString(Act->GetOutcome())), Act->CallCount == 0 && !Act->IsPerforming());
        });

        It("AbortSucceedsFromOnPerformStart", [this]() {  // 4
            // Prerequisites
            const FString ActName = TEXT("Test Act");


            // Perform Act
            TStrongObjectPtr<UEnterAct> Act(NewObject<UEnterAct>(GetTransientPackage()));
            Act->OnPerformStart.AddLambda([&](UAct*) { Act->Abort(); });
            Act->Init(ActName);
            Act->Perform();


            // Assertions
            TestTrue(FString::Printf(TEXT("Abort from OnPerformStart did not cut perform short! callCount=%d  Outcome=%s"), Act->CallCount, *FActTestUtilities::ToString(Act->GetOutcome())), Act->CallCount == 0 && Act->GetOutcome() == EActOutcome::Interrupted);
        });

        It("AbortSucceedsFromOnPrePrologue", [this]() {  // 5
            // Prerequisites
            const FString PrologueActName = TEXT("Prologue Act");
            const FString MainActName = TEXT("Main Act");


            // Perform Act
            TStrongObjectPtr<UAct> PrologueAct(NewObject<UAct>(GetTransientPackage()));
            PrologueAct->Init(PrologueActName);

            TStrongObjectPtr<UEnterAct> MainAct(NewObject<UEnterAct>(GetTransientPackage()));
            MainAct->OnPrePrologue.AddLambda([&](UAct*) { MainAct->Abort(); });
            MainAct->Prologue = [&](UAct*) { return FPrologue{TArray<UAct*>{PrologueAct.Get()}}; };
            MainAct->Init(MainActName);

            MainAct->Perform();


            // Assertions
            TestTrue(FString::Printf(TEXT("Abort from OnPrePrologue did not cut prologue short! prologueCount=%d  callCount=%d  Outcome=%s"), PrologueAct->GetPerformCount(), MainAct->CallCount, *FActTestUtilities::ToString(MainAct->GetOutcome())), PrologueAct->GetPerformCount() == 0 && MainAct->CallCount == 0 && MainAct->GetOutcome() == EActOutcome::Interrupted);
        });

        It("AbortSucceedsFromOnPrologueComplete", [this]() {  // 6
            // Prerequisites
            const FString PrologueActName = TEXT("Prologue Act");
            const FString MainActName = TEXT("Main Act");


            // Perform Act
            TStrongObjectPtr<UAct> PrologueAct(NewObject<UAct>(GetTransientPackage()));
            PrologueAct->Init(PrologueActName);

            TStrongObjectPtr<UEnterAct> MainAct(NewObject<UEnterAct>(GetTransientPackage()));
            MainAct->Prologue = [&](UAct*) { return FPrologue{TArray<UAct*>{PrologueAct.Get()}}; };
            MainAct->OnPrologueComplete.AddLambda([&](UAct*, UAct*, EActOutcome) { MainAct->Abort(); });
            MainAct->Init(MainActName);

            MainAct->Perform();


            // Assertions
            TestTrue(FString::Printf(TEXT("Abort from OnPrologueComplete did not cut perform short! callCount=%d  Outcome=%s"), MainAct->CallCount, *FActTestUtilities::ToString(MainAct->GetOutcome())), MainAct->CallCount == 0 && MainAct->GetOutcome() == EActOutcome::Interrupted);
        });

        It("AbortSucceedsFromOnPostPrologue", [this]() {  // 7
            // Prerequisites
            const FString PrologueActName = TEXT("Prologue Act");
            const FString MainActName = TEXT("Main Act");


            // Perform Act
            TStrongObjectPtr<UAct> PrologueAct(NewObject<UAct>(GetTransientPackage()));
            PrologueAct->Init(PrologueActName);

            TStrongObjectPtr<UEnterAct> MainAct(NewObject<UEnterAct>(GetTransientPackage()));
            MainAct->Prologue = [&](UAct*) { return FPrologue{TArray<UAct*>{PrologueAct.Get()}}; };
            MainAct->OnPostPrologue.AddLambda([&](UAct*) { MainAct->Abort(); });
            MainAct->Init(MainActName);

            MainAct->Perform();


            // Assertions
            TestTrue(FString::Printf(TEXT("Abort from OnPostPrologue did not cut perform short! callCount=%d  Outcome=%s"), MainAct->CallCount, *FActTestUtilities::ToString(MainAct->GetOutcome())), MainAct->CallCount == 0 && MainAct->GetOutcome() == EActOutcome::Interrupted);
        });

        It("AbortSucceedsFromOnPreEnter", [this]() {  // 8
            // Prerequisites
            const FString ActName = TEXT("Test Act");


            // Perform Act
            TStrongObjectPtr<UEnterAct> Act(NewObject<UEnterAct>(GetTransientPackage()));
            Act->OnPreEnter.AddLambda([&](UAct*) { Act->Abort(); });
            Act->Init(ActName);
            Act->Perform();


            // Assertions
            TestTrue(FString::Printf(TEXT("Abort from OnPreEnter did not cut Enter() short! callCount=%d  Outcome=%s"), Act->CallCount, *FActTestUtilities::ToString(Act->GetOutcome())), Act->CallCount == 0 && Act->GetOutcome() == EActOutcome::Interrupted);
        });

        It("AbortSucceedsFromOnPostEnter", [this]() {  // 9
            // Prerequisites
            const FString ActName = TEXT("Test Act");


            // Perform Act
            TStrongObjectPtr<UEnterAct> Act(NewObject<UEnterAct>(GetTransientPackage()));
            Act->OnPostEnter.AddLambda([&](UAct*) { Act->Abort(); });
            Act->Init(ActName);
            Act->Perform();


            // Assertions
            TestTrue(FString::Printf(TEXT("Abort from OnPostEnter did not override natural outcome! callCount=%d  Outcome=%s"), Act->CallCount, *FActTestUtilities::ToString(Act->GetOutcome())), Act->CallCount == 1 && Act->GetOutcome() == EActOutcome::Interrupted);
        });

        It("AbortSucceedsFromOnPreTick", [this]() {  // 10
            // Prerequisites
            const FString ActName = TEXT("Test Act");
            const int32 WaitTickCount = 2;


            // Perform Act
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);
            TStrongObjectPtr<UTickAct> Act(NewObject<UTickAct>(GetTransientPackage()));
            Act->OnPreTick.AddLambda([&](UAct*) { Act->Abort(); });
            Act->Init(ActName, Theater);

            Act->Perform();

            FActTestUtilities::TickTheater(Theater, WaitTickCount);


            // Assertions
            TestTrue(FString::Printf(TEXT("Abort from OnPreTick did not cut Tick() short! callCount=%d  Outcome=%s"), Act->CallCount, *FActTestUtilities::ToString(Act->GetOutcome())), Act->CallCount == 0 && Act->GetOutcome() == EActOutcome::Interrupted);
        });

        It("AbortSucceedsFromOnPostTick", [this]() {  // 11
            // Prerequisites
            const FString ActName = TEXT("Test Act");
            const int32 WaitTickCount = 2;


            // Perform Act
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);
            TStrongObjectPtr<UTickAct> Act(NewObject<UTickAct>(GetTransientPackage()));
            Act->OnPostTick.AddLambda([&](UAct*) { Act->Abort(); });
            Act->Init(ActName, Theater);
            Act->Perform();

            FActTestUtilities::TickTheater(Theater, WaitTickCount);


            // Assertions
            TestTrue(FString::Printf(TEXT("Abort from OnPostTick did not override natural outcome! callCount=%d  Outcome=%s"), Act->CallCount, *FActTestUtilities::ToString(Act->GetOutcome())), Act->CallCount == 1 && Act->GetOutcome() == EActOutcome::Interrupted);
        });

        It("AbortFailsFromOnPreExit", [this]() {  // 12
            // Prerequisites
            const FString ActName = TEXT("Test Act");


            // Perform Act
            TStrongObjectPtr<UManualFinishAct> Act(NewObject<UManualFinishAct>(GetTransientPackage()));
            Act->OnPreExit.AddLambda([&](UAct*) { Act->Abort(); });
            Act->Init(ActName);
            Act->Perform();

            Act->ManualFinish(EActOutcome::Success);


            // Assertions
            TestTrue(TEXT("Abort from OnPreExit wrongly overrode outcome! Outcome=") + FActTestUtilities::ToString(Act->GetOutcome()), !Act->IsPerforming() && Act->GetOutcome() == EActOutcome::Success);
        });

        It("AbortFailsFromOnPostExit", [this]() {  // 13
            // Prerequisites
            const FString ActName = TEXT("Test Act");


            // Perform Act
            TStrongObjectPtr<UManualFinishAct> Act(NewObject<UManualFinishAct>(GetTransientPackage()));
            Act->OnPostExit.AddLambda([&](UAct*) { Act->Abort(); });
            Act->Init(ActName);
            Act->Perform();

            Act->ManualFinish(EActOutcome::Success);


            // Assertions
            TestTrue(TEXT("Abort from OnPostExit wrongly overrode outcome! Outcome=") + FActTestUtilities::ToString(Act->GetOutcome()), !Act->IsPerforming() && Act->GetOutcome() == EActOutcome::Success);
        });

        It("AbortSucceedsFromOnPerformEnd", [this]() {  // 14
            // Prerequisites
            const FString MainActName = TEXT("Main Act");


            // Perform Act
            TStrongObjectPtr<UAct> MainAct(NewObject<UAct>(GetTransientPackage()));
            MainAct->OnPerformEnd.AddLambda([&](UAct*) { MainAct->Abort(); });
            MainAct->Init(MainActName);

            MainAct->Perform();


            // Assertions
            TestTrue(FString::Printf(TEXT("Abort from OnPerformEnd overrode outcome! IsPerforming=%d  Outcome=%s"), MainAct->IsPerforming(), *FActTestUtilities::ToString(MainAct->GetOutcome())), !MainAct->IsPerforming() && MainAct->GetOutcome() == EActOutcome::Success);
        });

        It("AbortFailsFromOnPreCleanup", [this]() {  // 15
            // Prerequisites
            const FString ActName = TEXT("Test Act");


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->OnPreCleanup.AddLambda([&](UAct*) { Act->Abort(); });
            Act->Init(ActName);
            Act->Deinit();


            // Assertions
            TestTrue(FString::Printf(TEXT("Abort from OnPreCleanup wronglymade act performing! Performing=%d"), Act->IsPerforming()), !Act->IsPerforming());
        });

        It("AbortFailsFromOnPostCleanup", [this]() {  // 16
            // Prerequisites
            const FString ActName = TEXT("Test Act");


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->OnPostCleanup.AddLambda([&](UAct*) { Act->Abort(); });
            Act->Init(ActName);
            Act->Deinit();


            // Assertions
            TestTrue(FString::Printf(TEXT("Abort from OnPostCleanup wrongly made act performing! Performing=%d"), Act->IsPerforming()), !Act->IsPerforming());
        });

        It("AbortSucceedsFromOnEnableChanged", [this]() {  // 17
            // Prerequisites
            const FString ActName = TEXT("Test Act");


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->OnEnableChanged.AddLambda([&](UAct*, bool) { Act->Abort(); });
            Act->Init(ActName);

            Act->SetEnabled(false);
            const bool bIsPerformingAfterDisable = Act->IsPerforming();
            Act->SetEnabled(true);
            const bool bIsPerformingAfterEnable = Act->IsPerforming();


            // Assertions
            TestTrue(FString::Printf(TEXT("Abort from OnEnableChanged false made act performing! IsPerformingAfterDisable=%d"), bIsPerformingAfterDisable), !bIsPerformingAfterDisable);
            TestTrue(FString::Printf(TEXT("Abort from OnEnableChanged true made act performing! IsPerformingAfterEnable=%d"), bIsPerformingAfterEnable), !bIsPerformingAfterEnable);
        });

        It("AbortSucceedsFromOnBlockChanged", [this]() {  // 18
            // Prerequisites
            const FString BlockedActName = TEXT("Blocked Act");
            const FString BlockerActName = TEXT("Blocker Act");


            // Perform Act
            TStrongObjectPtr<UWaitInfiniAct> BlockedAct(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            BlockedAct->OnBlockChanged.AddLambda([&](UAct*, UAct*, EActBlockType, bool) { BlockedAct->Abort(); });
            BlockedAct->Init(BlockedActName);
            BlockedAct->Perform();

            TStrongObjectPtr<UWaitInfiniAct> BlockerAct(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            BlockerAct->Block = [&](UAct*) { return FBlockMap{{BlockedAct.Get(), EActBlockType::Persistent}}; };
            BlockerAct->Init(BlockerActName);

            BlockerAct->Perform();


            // Assertions
            TestTrue(FString::Printf(TEXT("Abort from OnBlockChanged made act performing! IsPerforming=%d"), BlockedAct->IsPerforming()), !BlockedAct->IsPerforming());
        });
    });
}
