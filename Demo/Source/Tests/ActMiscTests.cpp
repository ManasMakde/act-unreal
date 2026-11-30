#include "ActMiscTests.h"
#include "UObject/StrongObjectPtr.h"
#include "Engine/World.h"
#include "Act.h"
#include "Theater.h"
#include "ActTestUtilities.h"


// 1. Is IsRetrying() valid everywhere?
// 2. Is IsPerforming() valid everywhere?
// 3. Is IsOngoing() valid everywhere?
// 4. Is IsEnabled() valid in every combination?
// 5. Is IsBlocked() valid in every combination?

// 6. Is CanTick() valid in every combination?
// 7. Is CanTick() false when no tick flags?

// 8. Is GetTheater() return accurate theater?
// 9. Is GetTheater() return null when no theater is assigned?

// 10. Is GetBlockedByActs() return accurate acts?
// 11. Is GetActsToBlock() return accurate acts?

// 12. Is GetStatus() valid everywhere?
// 13. Is GetStatus() return None before & after perform?

// 14. Is GetOutcome() return accurate outcome after exiting? (Check for all outcomes)

// 15. Is GetPerformCount() give accurate perform counts?
// 16. Is GetTickCount() give accurate tick counts?
// 17. Is GetPhysicsTickCount() give accurate tick counts? (Skipped, only one tick flag)
// 18. Is GetLateTickCount() give accurate tick counts? (Skipped, only one tick flag)

// 19. GetName() return accurate value?

// 20. Is IsBlockedBy() true only for the acts actually blocking?
// 21. Is IsBlockedBy() false after unblock?
// 22. Is IsBlockedBy(self) false when act is disabled?

// 23. Is HasInitialized() false before Init(), true after Init(), false after Deinit()?

// 24. Is GetPrevStatus() valid everywhere?

// 25. Is GetTickFlags() accurate for every flag combination?

// 26. Is GetLifetimePerformCount() accurate?
// 27. Is GetLifetimeTickCount() accurate?
// 28. Is GetLifetimePhysicsTickCount() accurate? (Skipped, only one tick flag)
// 29. Is GetLifetimeLateTickCount() accurate? (Skipped, only one tick flag)
// 30. Do lifetime counts persist after Deinit() while normal counts reset?


using FPrologue = TArray<TArray<UAct*>>;
using FBlockMap = TMap<UAct*, EActBlockType>;


void FActMiscSpec::Define() {

    Describe("Misc", [this]() {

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

        It("IsRetryingValid", [this]() {  // 1

            // Prerequisites
            const int32 WaitTickCount = 2;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);
            TStrongObjectPtr<UAct> PrologueAct(NewObject<UAct>(GetTransientPackage()));
            PrologueAct->Init(TEXT("Prologue Act"));

            bool bRetryingInPreSetup = false;
            bool bRetryingInPostSetup = false;
            bool bRetryingInPerformStart = false;
            bool bRetryingInPrePrologue = false;
            bool bRetryingInPrologueComplete = false;
            bool bRetryingInPostPrologue = false;
            bool bRetryingInPreEnter = false;
            bool bRetryingInPostEnter = false;
            bool bRetryingInPreTick = false;
            bool bRetryingInPostTick = false;
            bool bRetryingInPreExit = false;
            bool bRetryingInPostExit = false;
            bool bRetryingInPerformEnd = false;
            bool bRetryingInPreCleanup = false;
            bool bRetryingInPostCleanup = false;
            bool bRetryingInEnableChanged = false;
            bool bRetryingInBlockChanged = false;


            // Perform Act
            TStrongObjectPtr<URetryingCheckAct> Act(NewObject<URetryingCheckAct>(GetTransientPackage()));
            Act->OnPreSetup.AddLambda([&](UAct* A) { bRetryingInPreSetup = A->IsRetrying(); });
            Act->OnPostSetup.AddLambda([&](UAct* A) { bRetryingInPostSetup = A->IsRetrying(); });
            Act->OnPerformStart.AddLambda([&](UAct* A) { bRetryingInPerformStart = A->IsRetrying(); });
            Act->OnPrePrologue.AddLambda([&](UAct* A) { bRetryingInPrePrologue = A->IsRetrying(); });
            Act->OnPrologueComplete.AddLambda([&](UAct* A, UAct*, EActOutcome) { bRetryingInPrologueComplete = A->IsRetrying(); });
            Act->OnPostPrologue.AddLambda([&](UAct* A) { bRetryingInPostPrologue = A->IsRetrying(); });
            Act->OnPreEnter.AddLambda([&](UAct* A) { bRetryingInPreEnter = A->IsRetrying(); });
            Act->OnPostEnter.AddLambda([&](UAct* A) { bRetryingInPostEnter = A->IsRetrying(); });
            Act->OnPreTick.AddLambda([&](UAct* A) { bRetryingInPreTick = A->IsRetrying(); });
            Act->OnPostTick.AddLambda([&](UAct* A) { bRetryingInPostTick = A->IsRetrying(); });
            Act->OnPreExit.AddLambda([&](UAct* A) { bRetryingInPreExit = A->IsRetrying(); });
            Act->OnPostExit.AddLambda([&](UAct* A) { bRetryingInPostExit = A->IsRetrying(); });
            Act->OnPerformEnd.AddLambda([&](UAct* A) { bRetryingInPerformEnd = A->IsRetrying(); });
            Act->OnPreCleanup.AddLambda([&](UAct* A) { bRetryingInPreCleanup = A->IsRetrying(); });
            Act->OnPostCleanup.AddLambda([&](UAct* A) { bRetryingInPostCleanup = A->IsRetrying(); });
            Act->OnEnableChanged.AddLambda([&](UAct* A, bool) { bRetryingInEnableChanged = A->IsRetrying(); });
            Act->OnBlockChanged.AddLambda([&](UAct* A, UAct*, EActBlockType, bool) { bRetryingInBlockChanged = A->IsRetrying(); });
            Act->Prologue = [&](UAct*) { return FPrologue{ TArray<UAct*>{ PrologueAct.Get() } }; };
            Act->Init(TEXT("Misc Retrying Act"), Theater);

            Act->Perform();

            FActTestUtilities::TickTheater(Theater, WaitTickCount);

            Act->Retry();

            FActTestUtilities::TickTheater(Theater, WaitTickCount);

            Act->Abort();

            FActTestUtilities::TickTheater(Theater, WaitTickCount);

            const bool bRetryingAfterFinish = Act->IsRetrying();

            Act->Deinit();


            // Assertions
            TestTrue(TEXT("IsRetrying() true in OnPreSetup!"), !bRetryingInPreSetup);
            TestTrue(TEXT("IsRetrying() true in Setup()!"), !Act->bRetryingInSetup);
            TestTrue(TEXT("IsRetrying() true in OnPostSetup!"), !bRetryingInPostSetup);

            TestTrue(TEXT("IsRetrying() false in OnPerformStart!"), bRetryingInPerformStart);
            TestTrue(TEXT("IsRetrying() false in OnPrePrologue!"), bRetryingInPrePrologue);
            TestTrue(TEXT("IsRetrying() false in OnPrologueComplete!"), bRetryingInPrologueComplete);
            TestTrue(TEXT("IsRetrying() false in OnPostPrologue!"), bRetryingInPostPrologue);

            TestTrue(TEXT("IsRetrying() false in OnPreEnter!"), bRetryingInPreEnter);
            TestTrue(TEXT("IsRetrying() false in Enter()!"), Act->bRetryingInEnter);
            TestTrue(TEXT("IsRetrying() false in OnPostEnter!"), bRetryingInPostEnter);

            TestTrue(TEXT("IsRetrying() false in OnPreTick!"), bRetryingInPreTick);
            TestTrue(TEXT("IsRetrying() false in Tick()!"), Act->bRetryingInTick);
            TestTrue(TEXT("IsRetrying() false in OnPostTick!"), bRetryingInPostTick);

            TestTrue(TEXT("IsRetrying() false in OnPreExit!"), bRetryingInPreExit);
            TestTrue(TEXT("IsRetrying() false in Exit()!"), Act->bRetryingInExit);
            TestTrue(TEXT("IsRetrying() false in OnPostExit!"), bRetryingInPostExit);

            TestTrue(TEXT("IsRetrying() true in OnPerformEnd!"), !bRetryingInPerformEnd);

            TestTrue(TEXT("IsRetrying() true even after act has finished perform!"), !bRetryingAfterFinish);

            TestTrue(TEXT("IsRetrying() true in OnPreCleanup!"), !bRetryingInPreCleanup);
            TestTrue(TEXT("IsRetrying() true in Cleanup()!"), !Act->bRetryingInCleanup);
            TestTrue(TEXT("IsRetrying() true in OnPostCleanup!"), !bRetryingInPostCleanup);

            TestTrue(TEXT("IsRetrying() true in OnEnableChanged!"), !bRetryingInEnableChanged);
            TestTrue(TEXT("IsRetrying() true in OnBlockChanged!"), !bRetryingInBlockChanged);
        });

        It("IsPerformingValid", [this]() {  // 2

            // Prerequisites
            const int32 WaitTickCount = 2;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);
            TStrongObjectPtr<UAct> PrologueAct(NewObject<UAct>(GetTransientPackage()));
            PrologueAct->Init(TEXT("Prologue Act"));

            bool bPerformingInPreSetup = false;
            bool bPerformingInPostSetup = false;
            bool bPerformingInPerformStart = false;
            bool bPerformingInPrePrologue = false;
            bool bPerformingInPrologueComplete = false;
            bool bPerformingInPostPrologue = false;
            bool bPerformingInPreEnter = false;
            bool bPerformingInPostEnter = false;
            bool bPerformingInPreTick = false;
            bool bPerformingInPostTick = false;
            bool bPerformingInPreExit = false;
            bool bPerformingInPostExit = false;
            bool bPerformingInPerformEnd = false;
            bool bPerformingInPreCleanup = false;
            bool bPerformingInPostCleanup = false;
            bool bPerformingInEnableChanged = false;
            bool bPerformingInBlockChanged = false;


            // Perform Act
            TStrongObjectPtr<UPerformingCheckAct> Act(NewObject<UPerformingCheckAct>(GetTransientPackage()));
            Act->OnPreSetup.AddLambda([&](UAct* A) { bPerformingInPreSetup = A->IsPerforming(); });
            Act->OnPostSetup.AddLambda([&](UAct* A) { bPerformingInPostSetup = A->IsPerforming(); });
            Act->OnPerformStart.AddLambda([&](UAct* A) { bPerformingInPerformStart = A->IsPerforming(); });
            Act->OnPrePrologue.AddLambda([&](UAct* A) { bPerformingInPrePrologue = A->IsPerforming(); });
            Act->OnPrologueComplete.AddLambda([&](UAct* A, UAct*, EActOutcome) { bPerformingInPrologueComplete = A->IsPerforming(); });
            Act->OnPostPrologue.AddLambda([&](UAct* A) { bPerformingInPostPrologue = A->IsPerforming(); });
            Act->OnPreEnter.AddLambda([&](UAct* A) { bPerformingInPreEnter = A->IsPerforming(); });
            Act->OnPostEnter.AddLambda([&](UAct* A) { bPerformingInPostEnter = A->IsPerforming(); });
            Act->OnPreTick.AddLambda([&](UAct* A) { bPerformingInPreTick = A->IsPerforming(); });
            Act->OnPostTick.AddLambda([&](UAct* A) { bPerformingInPostTick = A->IsPerforming(); });
            Act->OnPreExit.AddLambda([&](UAct* A) { bPerformingInPreExit = A->IsPerforming(); });
            Act->OnPostExit.AddLambda([&](UAct* A) { bPerformingInPostExit = A->IsPerforming(); });
            Act->OnPerformEnd.AddLambda([&](UAct* A) { bPerformingInPerformEnd = A->IsPerforming(); });
            Act->OnPreCleanup.AddLambda([&](UAct* A) { bPerformingInPreCleanup = A->IsPerforming(); });
            Act->OnPostCleanup.AddLambda([&](UAct* A) { bPerformingInPostCleanup = A->IsPerforming(); });
            Act->OnEnableChanged.AddLambda([&](UAct* A, bool) { bPerformingInEnableChanged = A->IsPerforming(); });
            Act->OnBlockChanged.AddLambda([&](UAct* A, UAct*, EActBlockType, bool) { bPerformingInBlockChanged = A->IsPerforming(); });
            Act->Prologue = [&](UAct*) { return FPrologue{ TArray<UAct*>{ PrologueAct.Get() } }; };
            Act->Init(TEXT("Misc Performing Act"), Theater);

            Act->Perform();

            FActTestUtilities::TickTheater(Theater, WaitTickCount);

            Act->ForceFinish();
            const bool bPerformingAfterFinish = Act->IsPerforming();

            Act->Deinit();


            // Assertions
            TestTrue(TEXT("IsPerforming() true in OnPreSetup!"), !bPerformingInPreSetup);
            TestTrue(TEXT("IsPerforming() true in Setup()!"), !Act->bPerformingInSetup);
            TestTrue(TEXT("IsPerforming() true in OnPostSetup!"), !bPerformingInPostSetup);

            TestTrue(TEXT("IsPerforming() false in OnPerformStart!"), bPerformingInPerformStart);
            TestTrue(TEXT("IsPerforming() false in OnPrePrologue!"), bPerformingInPrePrologue);
            TestTrue(TEXT("IsPerforming() false in OnPrologueComplete!"), bPerformingInPrologueComplete);
            TestTrue(TEXT("IsPerforming() false in OnPostPrologue!"), bPerformingInPostPrologue);

            TestTrue(TEXT("IsPerforming() false in OnPreEnter!"), bPerformingInPreEnter);
            TestTrue(TEXT("IsPerforming() false in Enter()!"), Act->bPerformingInEnter);
            TestTrue(TEXT("IsPerforming() false in OnPostEnter!"), bPerformingInPostEnter);

            TestTrue(TEXT("IsPerforming() false in OnPreTick!"), bPerformingInPreTick);
            TestTrue(TEXT("IsPerforming() false in Tick()!"), Act->bPerformingInTick);
            TestTrue(TEXT("IsPerforming() false in OnPostTick!"), bPerformingInPostTick);

            TestTrue(TEXT("IsPerforming() false in OnPreExit!"), bPerformingInPreExit);
            TestTrue(TEXT("IsPerforming() false in Exit()!"), Act->bPerformingInExit);
            TestTrue(TEXT("IsPerforming() false in OnPostExit!"), bPerformingInPostExit);

            TestTrue(TEXT("IsPerforming() true in OnPerformEnd!"), !bPerformingInPerformEnd);

            TestTrue(TEXT("IsPerforming() true even after act has finished perform!"), !bPerformingAfterFinish);

            TestTrue(TEXT("IsPerforming() true in OnPreCleanup!"), !bPerformingInPreCleanup);
            TestTrue(TEXT("IsPerforming() true in Cleanup()!"), !Act->bPerformingInCleanup);
            TestTrue(TEXT("IsPerforming() true in OnPostCleanup!"), !bPerformingInPostCleanup);

            TestTrue(TEXT("IsPerforming() true in OnEnableChanged!"), !bPerformingInEnableChanged);
            TestTrue(TEXT("IsPerforming() true in OnBlockChanged!"), !bPerformingInBlockChanged);
        });

        It("IsOngoingValid", [this]() {  // 3

            // Prerequisites
            const int32 WaitTickCount = 2;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);
            TStrongObjectPtr<UAct> PrologueAct(NewObject<UAct>(GetTransientPackage()));
            PrologueAct->Init(TEXT("Prologue Act"));

            bool bOngoingInPreSetup = false;
            bool bOngoingInPostSetup = false;
            bool bOngoingInPerformStart = false;
            bool bOngoingInPrePrologue = false;
            bool bOngoingInPrologueComplete = false;
            bool bOngoingInPostPrologue = false;
            bool bOngoingInPreEnter = false;
            bool bOngoingInPostEnter = false;
            bool bOngoingInPreTick = false;
            bool bOngoingInPostTick = false;
            bool bOngoingInPreExit = false;
            bool bOngoingInPostExit = false;
            bool bOngoingInPerformEnd = false;
            bool bOngoingInPreCleanup = false;
            bool bOngoingInPostCleanup = false;
            bool bOngoingInEnableChanged = false;
            bool bOngoingInBlockChanged = false;


            // Perform Act
            TStrongObjectPtr<UOngoingCheckAct> Act(NewObject<UOngoingCheckAct>(GetTransientPackage()));
            Act->OnPreSetup.AddLambda([&](UAct* A) { bOngoingInPreSetup = A->IsOngoing(); });
            Act->OnPostSetup.AddLambda([&](UAct* A) { bOngoingInPostSetup = A->IsOngoing(); });
            Act->OnPerformStart.AddLambda([&](UAct* A) { bOngoingInPerformStart = A->IsOngoing(); });
            Act->OnPrePrologue.AddLambda([&](UAct* A) { bOngoingInPrePrologue = A->IsOngoing(); });
            Act->OnPrologueComplete.AddLambda([&](UAct* A, UAct*, EActOutcome) { bOngoingInPrologueComplete = A->IsOngoing(); });
            Act->OnPostPrologue.AddLambda([&](UAct* A) { bOngoingInPostPrologue = A->IsOngoing(); });
            Act->OnPreEnter.AddLambda([&](UAct* A) { bOngoingInPreEnter = A->IsOngoing(); });
            Act->OnPostEnter.AddLambda([&](UAct* A) { bOngoingInPostEnter = A->IsOngoing(); });
            Act->OnPreTick.AddLambda([&](UAct* A) { bOngoingInPreTick = A->IsOngoing(); });
            Act->OnPostTick.AddLambda([&](UAct* A) { bOngoingInPostTick = A->IsOngoing(); });
            Act->OnPreExit.AddLambda([&](UAct* A) { bOngoingInPreExit = A->IsOngoing(); });
            Act->OnPostExit.AddLambda([&](UAct* A) { bOngoingInPostExit = A->IsOngoing(); });
            Act->OnPerformEnd.AddLambda([&](UAct* A) { bOngoingInPerformEnd = A->IsOngoing(); });
            Act->OnPreCleanup.AddLambda([&](UAct* A) { bOngoingInPreCleanup = A->IsOngoing(); });
            Act->OnPostCleanup.AddLambda([&](UAct* A) { bOngoingInPostCleanup = A->IsOngoing(); });
            Act->OnEnableChanged.AddLambda([&](UAct* A, bool) { bOngoingInEnableChanged = A->IsOngoing(); });
            Act->OnBlockChanged.AddLambda([&](UAct* A, UAct*, EActBlockType, bool) { bOngoingInBlockChanged = A->IsOngoing(); });
            Act->Prologue = [&](UAct*) { return FPrologue{ TArray<UAct*>{ PrologueAct.Get() } }; };
            Act->Init(TEXT("Misc Ongoing Act"), Theater);

            Act->Perform();

            FActTestUtilities::TickTheater(Theater, WaitTickCount);

            Act->ForceFinish();
            const bool bOngoingAfterFinish = Act->IsOngoing();

            Act->Deinit();


            // Assertions
            TestTrue(TEXT("IsOngoing() true in OnPreSetup!"), !bOngoingInPreSetup);
            TestTrue(TEXT("IsOngoing() true in Setup()!"), !Act->bOngoingInSetup);
            TestTrue(TEXT("IsOngoing() true in OnPostSetup!"), !bOngoingInPostSetup);

            TestTrue(TEXT("IsOngoing() true in OnPerformStart!"), !bOngoingInPerformStart);
            TestTrue(TEXT("IsOngoing() true in OnPrePrologue!"), !bOngoingInPrePrologue);
            TestTrue(TEXT("IsOngoing() true in OnPrologueComplete!"), !bOngoingInPrologueComplete);
            TestTrue(TEXT("IsOngoing() true in OnPostPrologue!"), !bOngoingInPostPrologue);

            TestTrue(TEXT("IsOngoing() false in OnPreEnter!"), bOngoingInPreEnter);
            TestTrue(TEXT("IsOngoing() false in Enter()!"), Act->bOngoingInEnter);
            TestTrue(TEXT("IsOngoing() false in OnPostEnter!"), bOngoingInPostEnter);

            TestTrue(TEXT("IsOngoing() false in OnPreTick!"), bOngoingInPreTick);
            TestTrue(TEXT("IsOngoing() false in Tick()!"), Act->bOngoingInTick);
            TestTrue(TEXT("IsOngoing() false in OnPostTick!"), bOngoingInPostTick);

            TestTrue(TEXT("IsOngoing() false in OnPreExit!"), bOngoingInPreExit);
            TestTrue(TEXT("IsOngoing() false in Exit()!"), Act->bOngoingInExit);
            TestTrue(TEXT("IsOngoing() false in OnPostExit!"), bOngoingInPostExit);

            TestTrue(TEXT("IsOngoing() true in OnPerformEnd!"), !bOngoingInPerformEnd);

            TestTrue(TEXT("IsOngoing() true even after act has finished perform!"), !bOngoingAfterFinish);

            TestTrue(TEXT("IsOngoing() true in OnPreCleanup!"), !bOngoingInPreCleanup);
            TestTrue(TEXT("IsOngoing() true in Cleanup()!"), !Act->bOngoingInCleanup);
            TestTrue(TEXT("IsOngoing() true in OnPostCleanup!"), !bOngoingInPostCleanup);

            TestTrue(TEXT("IsOngoing() true in OnEnableChanged!"), !bOngoingInEnableChanged);
            TestTrue(TEXT("IsOngoing() true in OnBlockChanged!"), !bOngoingInBlockChanged);
        });

        It("IsEnabledValid", [this]() {  // 4

            // Enabled by default
            {
                TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
                Act->Init(TEXT("Enabled Act"));
                Act->SetEnabled(true);


                // Assertions
                TestTrue(TEXT("IsEnabled() false despite never being disabled!"), Act->IsEnabled());
            }


            // Disabled
            {
                TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
                Act->Init(TEXT("Misc Disabled Act"));
                Act->SetEnabled(false);


                // Assertions
                TestFalse(TEXT("IsEnabled() true despite being disabled!"), Act->IsEnabled());
            }


            // Disabled then enabled
            {
                TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
                Act->Init(TEXT("Misc Reenabled Act"));
                Act->SetEnabled(false);
                Act->SetEnabled(true);


                // Assertions
                TestTrue(TEXT("IsEnabled() false despite being reenabled!"), Act->IsEnabled());
            }
        });

        It("IsBlockedValid", [this]() {  // 5

            // Prerequisites
            TStrongObjectPtr<UAct> BlockedAct(NewObject<UAct>(GetTransientPackage()));
            BlockedAct->Init(TEXT("Misc Target Act"));

            TStrongObjectPtr<UManualFinishAct> Blocker(NewObject<UManualFinishAct>(GetTransientPackage()));
            Blocker->Block = [&](UAct*) { return FBlockMap{ { BlockedAct.Get(), EActBlockType::Persistent } }; };
            Blocker->Init(TEXT("Misc Blocker Act"));


            // Perform Act
            Blocker->Perform();

            const bool bIsBlockedWhileBlocking = BlockedAct->IsBlocked();
            Blocker->ManualFinish();
            const bool bIsBlockedAfterUnblock = BlockedAct->IsBlocked();


            // Assertions
            TestTrue(TEXT("IsBlocked() false while persistently blocked!"), bIsBlockedWhileBlocking);
            TestTrue(TEXT("IsBlocked() true after persistently unblocked!"), !bIsBlockedAfterUnblock);
        });



        It("CanTickFlagCombos", [this]() {  // 6

            // Prerequisites
            const TArray<EActTickFlags> AllCombos = {
                EActTickFlags::Tick,
            };


            // Perform Act
            for (const EActTickFlags Combo : AllCombos) {
                TStrongObjectPtr<UReperformableInfiAct> Act(NewObject<UReperformableInfiAct>(GetTransientPackage()));
                Act->OverrideTickFlag = Combo;
                Act->Init(TEXT("Misc Tick Flag Act"));

                const bool bExpectTick = EnumHasAnyFlags(Combo, EActTickFlags::Tick);


                // Assertions
                TestTrue(TEXT("CanTick(Tick) wrong for combo='") + FString::FromInt(static_cast<int32>(Combo)) + TEXT("'"), Act->CanTick(EActTickFlags::Tick) == bExpectTick);
            }
        });

        It("CanTickNoFlags", [this]() {  // 7

            // Perform Act
            TStrongObjectPtr<UReperformableInfiAct> Act(NewObject<UReperformableInfiAct>(GetTransientPackage()));
            Act->OverrideTickFlag = EActTickFlags::None;
            Act->Init(TEXT("Misc No Tick Flag Act"));


            // Assertions
            TestFalse(TEXT("CanTick(Tick) true despite no flags assigned!"), Act->CanTick(EActTickFlags::Tick));
        });



        It("GetTheaterAccurate", [this]() {  // 8

            // Prerequisites
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->Init(TEXT("Misc Theater Act"), Theater);


            // Assertions
            TestTrue(TEXT("GetTheater() did not return assigned theater!"), Act->GetTheater() == Theater);
        });

        It("GetTheaterNullWhenNotAssigned", [this]() {  // 9

            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->Init(TEXT("Misc No Theater Act"));


            // Assertions
            TestTrue(TEXT("GetTheater() not null despite no theater assigned!"), Act->GetTheater() == nullptr);
        });


        It("GetBlockedByActsValid", [this]() {  // 10

            // Prerequisites
            const int32 ExpectedBlockerCount = 2;
            TStrongObjectPtr<UAct> BlockedAct(NewObject<UAct>(GetTransientPackage()));
            TStrongObjectPtr<UManualFinishAct> BlockerAct1(NewObject<UManualFinishAct>(GetTransientPackage()));
            TStrongObjectPtr<UManualFinishAct> BlockerAct2(NewObject<UManualFinishAct>(GetTransientPackage()));

            BlockedAct->Init(TEXT("Blocked Act"));
            BlockerAct1->Init(TEXT("Blocker Act 1"));
            BlockerAct2->Init(TEXT("Blocker Act 2"));
            BlockerAct1->Block = [&](UAct*) { return FBlockMap{ { BlockedAct.Get(), EActBlockType::Persistent } }; };
            BlockerAct2->Block = [&](UAct*) { return FBlockMap{ { BlockedAct.Get(), EActBlockType::Persistent } }; };


            // Perform Act
            BlockerAct1->Perform();
            BlockerAct2->Perform();

            const TSet<UAct*>& BlockedByActs = BlockedAct->GetBlockedByActs();


            // Assertions
            TestTrue(TEXT("GetBlockedByActs() does not contain blockerAct1!"), BlockedByActs.Contains(BlockerAct1.Get()));
            TestTrue(TEXT("GetBlockedByActs() does not contain blockerAct2!"), BlockedByActs.Contains(BlockerAct2.Get()));
            TestTrue(TEXT("GetBlockedByActs() returned incorrect count! Count=") + FString::FromInt(BlockedByActs.Num()), BlockedByActs.Num() == ExpectedBlockerCount);
        });

        It("GetActsToBlockValid", [this]() {  // 11

            // Prerequisites
            const int32 ExpectedTargetCount = 2;
            TStrongObjectPtr<UAct> TargetAct1(NewObject<UAct>(GetTransientPackage()));
            TStrongObjectPtr<UAct> TargetAct2(NewObject<UAct>(GetTransientPackage()));
            TStrongObjectPtr<UManualFinishAct> MainAct(NewObject<UManualFinishAct>(GetTransientPackage()));

            TargetAct1->Init(TEXT("Target Act 1"));
            TargetAct2->Init(TEXT("Target Act 2"));
            MainAct->Init(TEXT("Main Act"));
            MainAct->Block = [&](UAct*) {
                return FBlockMap{
                    { TargetAct1.Get(), EActBlockType::Persistent },
                    { TargetAct2.Get(), EActBlockType::Interrupt }
                };
            };


            // Perform Act
            MainAct->Perform();

            const TMap<UAct*, EActBlockType>& ActsToBlock = MainAct->GetActsToBlock();


            // Assertions
            TestTrue(TEXT("GetActsToBlock() invalid for persistent entry!"), ActsToBlock.Contains(TargetAct1.Get()) && ActsToBlock[TargetAct1.Get()] == EActBlockType::Persistent);
            TestTrue(TEXT("GetActsToBlock() invalid for interrupt entry!"), ActsToBlock.Contains(TargetAct2.Get()) && ActsToBlock[TargetAct2.Get()] == EActBlockType::Interrupt);
            TestTrue(TEXT("GetActsToBlock() returned incorrect count! Count=") + FString::FromInt(ActsToBlock.Num()), ActsToBlock.Num() == ExpectedTargetCount);
        });



        It("GetStatus", [this]() {  // 12, 13

            // Prerequisites
            const int32 WaitTickCount = 2;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);

            TStrongObjectPtr<UAct> PrologueAct(NewObject<UAct>(GetTransientPackage()));
            PrologueAct->Init(TEXT("Prologue Act"));

            EActStatus StatusBeforePerform = EActStatus::None;
            EActStatus StatusAfterPerform = EActStatus::None;
            EActStatus StatusInPreSetup = EActStatus::None;
            EActStatus StatusInPostSetup = EActStatus::None;
            EActStatus StatusInPerformStart = EActStatus::None;
            EActStatus StatusInPrePrologue = EActStatus::None;
            EActStatus StatusInPrologueComplete = EActStatus::None;
            EActStatus StatusInPostPrologue = EActStatus::None;
            EActStatus StatusInPreEnter = EActStatus::None;
            EActStatus StatusInPostEnter = EActStatus::None;
            EActStatus StatusInPreTick = EActStatus::None;
            EActStatus StatusInPostTick = EActStatus::None;
            EActStatus StatusInPreExit = EActStatus::None;
            EActStatus StatusInPostExit = EActStatus::None;
            EActStatus StatusInPerformEnd = EActStatus::None;
            EActStatus StatusInPreCleanup = EActStatus::None;
            EActStatus StatusInPostCleanup = EActStatus::None;


            // Setup act
            TStrongObjectPtr<UStatusCheckAct> Act(NewObject<UStatusCheckAct>(GetTransientPackage()));
            Act->OnPreSetup.AddLambda([&](UAct* A) { StatusInPreSetup = A->GetStatus(); });
            Act->OnPostSetup.AddLambda([&](UAct* A) { StatusInPostSetup = A->GetStatus(); });
            Act->OnPerformStart.AddLambda([&](UAct* A) { StatusInPerformStart = A->GetStatus(); });
            Act->OnPrePrologue.AddLambda([&](UAct* A) { StatusInPrePrologue = A->GetStatus(); });
            Act->OnPrologueComplete.AddLambda([&](UAct* A, UAct*, EActOutcome) { StatusInPrologueComplete = A->GetStatus(); });
            Act->OnPostPrologue.AddLambda([&](UAct* A) { StatusInPostPrologue = A->GetStatus(); });
            Act->OnPreEnter.AddLambda([&](UAct* A) { StatusInPreEnter = A->GetStatus(); });
            Act->OnPostEnter.AddLambda([&](UAct* A) { StatusInPostEnter = A->GetStatus(); });
            Act->OnPreTick.AddLambda([&](UAct* A) { StatusInPreTick = A->GetStatus(); });
            Act->OnPostTick.AddLambda([&](UAct* A) { StatusInPostTick = A->GetStatus(); });
            Act->OnPreExit.AddLambda([&](UAct* A) { StatusInPreExit = A->GetStatus(); });
            Act->OnPostExit.AddLambda([&](UAct* A) { StatusInPostExit = A->GetStatus(); });
            Act->OnPerformEnd.AddLambda([&](UAct* A) { StatusInPerformEnd = A->GetStatus(); });
            Act->OnPreCleanup.AddLambda([&](UAct* A) { StatusInPreCleanup = A->GetStatus(); });
            Act->OnPostCleanup.AddLambda([&](UAct* A) { StatusInPostCleanup = A->GetStatus(); });
            Act->Prologue = [&](UAct*) { return FPrologue{ TArray<UAct*>{ PrologueAct.Get() } }; };
            Act->Init(TEXT("Misc Status Act"), Theater);

            StatusBeforePerform = Act->GetStatus();
            Act->Perform();

            FActTestUtilities::TickTheater(Theater, WaitTickCount);

            Act->ForceFinish();

            StatusAfterPerform = Act->GetStatus();

            Act->Deinit();


            // Assertions
            TestTrue(TEXT("Status wrong in OnPreSetup! Status='") + FActTestUtilities::ToString(StatusInPreSetup) + TEXT("'"), StatusInPreSetup == EActStatus::Initializing);
            TestTrue(TEXT("Status wrong in OnPostSetup! Status='") + FActTestUtilities::ToString(StatusInPostSetup) + TEXT("'"), StatusInPostSetup == EActStatus::None);
            TestTrue(TEXT("Status should be None before Perform() is called. Status='") + FActTestUtilities::ToString(StatusBeforePerform) + TEXT("'"), StatusBeforePerform == EActStatus::None);
            TestTrue(TEXT("Status wrong in OnPerformStart! Status='") + FActTestUtilities::ToString(StatusInPerformStart) + TEXT("'"), StatusInPerformStart == EActStatus::Prologuing);
            TestTrue(TEXT("Status wrong in OnPrePrologue! Status='") + FActTestUtilities::ToString(StatusInPrePrologue) + TEXT("'"), StatusInPrePrologue == EActStatus::Prologuing);
            TestTrue(TEXT("Status wrong in OnPrologueComplete! Status='") + FActTestUtilities::ToString(StatusInPrologueComplete) + TEXT("'"), StatusInPrologueComplete == EActStatus::Prologuing);
            TestTrue(TEXT("Status wrong in OnPostPrologue! Status='") + FActTestUtilities::ToString(StatusInPostPrologue) + TEXT("'"), StatusInPostPrologue == EActStatus::Prologuing);
            TestTrue(TEXT("Status wrong in OnPreEnter! Status='") + FActTestUtilities::ToString(StatusInPreEnter) + TEXT("'"), StatusInPreEnter == EActStatus::Entering);
            TestTrue(TEXT("Status wrong in OnPostEnter! Status='") + FActTestUtilities::ToString(StatusInPostEnter) + TEXT("'"), StatusInPostEnter == EActStatus::Entering);
            TestTrue(TEXT("Status wrong in OnPreTick! Status='") + FActTestUtilities::ToString(StatusInPreTick) + TEXT("'"), StatusInPreTick == EActStatus::Ticking);
            TestTrue(TEXT("Status wrong in OnPostTick! Status='") + FActTestUtilities::ToString(StatusInPostTick) + TEXT("'"), StatusInPostTick == EActStatus::Ticking);
            TestTrue(TEXT("Status wrong in OnPreExit! Status='") + FActTestUtilities::ToString(StatusInPreExit) + TEXT("'"), StatusInPreExit == EActStatus::Exiting);
            TestTrue(TEXT("Status wrong in OnPostExit! Status='") + FActTestUtilities::ToString(StatusInPostExit) + TEXT("'"), StatusInPostExit == EActStatus::Exiting);
            TestTrue(TEXT("Status should be None after Perform() has ended. Status='") + FActTestUtilities::ToString(StatusAfterPerform) + TEXT("'"), StatusAfterPerform == EActStatus::None);
            TestTrue(TEXT("Status wrong in OnPreCleanup! Status='") + FActTestUtilities::ToString(StatusInPreCleanup) + TEXT("'"), StatusInPreCleanup == EActStatus::Deinitializing);
            TestTrue(TEXT("Status wrong in OnPostCleanup! Status='") + FActTestUtilities::ToString(StatusInPostCleanup) + TEXT("'"), StatusInPostCleanup == EActStatus::None);
        });

        It("GetOutcomeAccurateForAllOutcomes", [this]() {  // 14

            // Interrupted outcome
            {
                TStrongObjectPtr<UManualFinishAct> Act(NewObject<UManualFinishAct>(GetTransientPackage()));
                Act->Init(TEXT("Misc Outcome Act"));
                Act->Perform();
                Act->ManualFinish(EActOutcome::Interrupted);

                TestTrue(TEXT("GetOutcome() wrong for Interrupted! Outcome='") + FActTestUtilities::ToString(Act->GetOutcome()) + TEXT("'"), Act->GetOutcome() == EActOutcome::Interrupted);
            }

            // Failure outcome
            {
                TStrongObjectPtr<UManualFinishAct> Act(NewObject<UManualFinishAct>(GetTransientPackage()));
                Act->Init(TEXT("Misc Outcome Act"));
                Act->Perform();
                Act->ManualFinish(EActOutcome::Failure);

                TestTrue(TEXT("GetOutcome() wrong for Failure! Outcome='") + FActTestUtilities::ToString(Act->GetOutcome()) + TEXT("'"), Act->GetOutcome() == EActOutcome::Failure);
            }

            // Success outcome
            {
                TStrongObjectPtr<UManualFinishAct> Act(NewObject<UManualFinishAct>(GetTransientPackage()));
                Act->Init(TEXT("Misc Outcome Act"));
                Act->Perform();
                Act->ManualFinish(EActOutcome::Success);

                TestTrue(TEXT("GetOutcome() wrong for Success! Outcome='") + FActTestUtilities::ToString(Act->GetOutcome()) + TEXT("'"), Act->GetOutcome() == EActOutcome::Success);
            }

            // Retry outcome, captured during exit since retry auto reperforms
            {
                EActOutcome RecivedOutcome = EActOutcome::Pending;
                TStrongObjectPtr<UManualFinishAct> Act(NewObject<UManualFinishAct>(GetTransientPackage()));
                Act->OnPreExit.AddLambda([&](UAct* A) { RecivedOutcome = A->GetOutcome(); });
                Act->Init(TEXT("Misc Outcome Act"));
                Act->Perform();
                Act->ManualFinish(EActOutcome::Retry);

                TestTrue(TEXT("GetOutcome() wrong for Retry! Outcome='") + FActTestUtilities::ToString(RecivedOutcome) + TEXT("'"), RecivedOutcome == EActOutcome::Retry);
            }
        });



        It("GetPerformCountAccurate", [this]() {  // 15

            // Prerequisites
            const int32 PerformAttempts = 3;


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->Init(TEXT("Misc Perform Count Act"));

            for (int32 i = 0; i < PerformAttempts; i++) {
                Act->Perform();
            }


            // Assertions
            TestTrue(TEXT("GetPerformCount() inaccurate! Count='") + FString::FromInt(Act->GetPerformCount()) + TEXT("'"), Act->GetPerformCount() == PerformAttempts);
        });

        It("GetTickCountAccurate", [this]() {  // 16

            // Prerequisites
            const int32 WaitTickCount = 3;
            const int32 NoTickCount = 0;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);

            int32 TickEventCount = 0;


            // Perform Act
            TStrongObjectPtr<UManualFinishAct> Act(NewObject<UManualFinishAct>(GetTransientPackage()));
            Act->OverrideTickFlags = EActTickFlags::Tick;
            Act->OnPostTick.AddLambda([&](UAct*) { TickEventCount++; });
            Act->Init(TEXT("Misc Tick Count Act"), Theater);
            Act->Perform();

            FActTestUtilities::TickTheater(Theater, WaitTickCount);

            Act->ManualFinish();


            // Assertions
            TestTrue(TEXT("GetTickCount() inaccurate! Count='") + FString::FromInt(Act->GetTickCount()) + TEXT("' Expected='") + FString::FromInt(TickEventCount) + TEXT("'"), Act->GetTickCount() == TickEventCount && TickEventCount > NoTickCount);
        });



        It("GetNameAccurate", [this]() {  // 19

            // Perform Act
            const FString ActName = TEXT("Misc Name Act");
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->Init(ActName);


            // Assertions
            TestTrue(TEXT("GetName() inaccurate! Name='") + Act->GetName() + TEXT("'  Expected name='") + ActName + TEXT("'"), Act->GetName() == ActName);
        });


        It("IsBlockedByOnlyActualBlockers", [this]() {  // 20

            // Prerequisites
            const FString TargetName = TEXT("Misc Target Act");
            const FString OtherTargetName = TEXT("Misc Other Target Act");
            const FString BlockerName = TEXT("Misc Blocker Act");
            const FString OtherBlockerName = TEXT("Misc Other Blocker Act");
            const FString IdleBlockerName = TEXT("Misc Idle Blocker Act");

            TStrongObjectPtr<UAct> Target(NewObject<UAct>(GetTransientPackage()));
            TStrongObjectPtr<UAct> OtherTarget(NewObject<UAct>(GetTransientPackage()));
            TStrongObjectPtr<UManualFinishAct> Blocker(NewObject<UManualFinishAct>(GetTransientPackage()));
            TStrongObjectPtr<UManualFinishAct> OtherBlocker(NewObject<UManualFinishAct>(GetTransientPackage()));
            TStrongObjectPtr<UManualFinishAct> IdleBlocker(NewObject<UManualFinishAct>(GetTransientPackage()));

            Target->Init(TargetName);
            OtherTarget->Init(OtherTargetName);
            Blocker->Init(BlockerName);
            OtherBlocker->Init(OtherBlockerName);
            IdleBlocker->Init(IdleBlockerName);

            Blocker->Block = [&](UAct*) { return FBlockMap{ { Target.Get(), EActBlockType::Persistent } }; };
            OtherBlocker->Block = [&](UAct*) { return FBlockMap{ { OtherTarget.Get(), EActBlockType::Persistent } }; };
            IdleBlocker->Block = [&](UAct*) { return FBlockMap{ { Target.Get(), EActBlockType::Persistent } }; };


            // Perform blockers, idle blocker never performs
            Blocker->Perform();
            OtherBlocker->Perform();


            // Assertions
            TestTrue(TEXT("IsBlockedBy() false for the act actually blocking!"), Target->IsBlockedBy(Blocker.Get()));
            TestFalse(TEXT("IsBlockedBy() true for an act blocking someone else!"), Target->IsBlockedBy(OtherBlocker.Get()));
            TestFalse(TEXT("IsBlockedBy() true for an act that is not performing!"), Target->IsBlockedBy(IdleBlocker.Get()));
            TestFalse(TEXT("IsBlockedBy() true for self while enabled!"), Target->IsBlockedBy(Target.Get()));
            TestFalse(TEXT("IsBlockedBy() true for blocker of another target!"), OtherTarget->IsBlockedBy(Blocker.Get()));
            TestTrue(TEXT("IsBlockedBy() false for other target's actual blocker!"), OtherTarget->IsBlockedBy(OtherBlocker.Get()));
        });

        It("IsBlockedBySelfFalseWhenDisabled", [this]() {  // 22

            // Prerequisites
            const FString ActName = TEXT("Misc Disabled Act");
            const FString BlockerName = TEXT("Misc Blocker Act");


            // Only disabled
            {
                TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
                Act->Init(ActName);
                Act->SetEnabled(false);


                // Assertions
                TestFalse(TEXT("IsEnabled() true despite being disabled!"), Act->IsEnabled());
                TestFalse(TEXT("IsBlockedBy(self) true when act is disabled!"), Act->IsBlockedBy(Act.Get()));
            }


            // Disabled and blocked by another act
            {
                TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
                TStrongObjectPtr<UManualFinishAct> Blocker(NewObject<UManualFinishAct>(GetTransientPackage()));
                Act->Init(ActName);
                Blocker->Init(BlockerName);
                Blocker->Block = [&](UAct*) { return FBlockMap{ { Act.Get(), EActBlockType::Persistent } }; };

                Act->SetEnabled(false);
                Blocker->Perform();


                // Assertions
                TestFalse(TEXT("IsBlockedBy(self) true when act is disabled and blocked!"), Act->IsBlockedBy(Act.Get()));
                TestTrue(TEXT("IsBlockedBy() false for blocker when act is also disabled!"), Act->IsBlockedBy(Blocker.Get()));
            }
        });



        It("HasInitializedValid", [this]() {  // 23

            // Prerequisites
            const FString ActName = TEXT("Misc Initialized Act");
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));


            // Check at every stage
            const bool bBeforeInit = Act->HasInitialized();
            Act->Init(ActName);
            const bool bAfterInit = Act->HasInitialized();
            Act->Deinit();
            const bool bAfterDeinit = Act->HasInitialized();


            // Assertions
            TestFalse(TEXT("HasInitialized() true before Init()!"), bBeforeInit);
            TestTrue(TEXT("HasInitialized() false after Init()!"), bAfterInit);
            TestFalse(TEXT("HasInitialized() true after Deinit()!"), bAfterDeinit);
        });



        It("GetPrevStatus", [this]() {  // 24

            // Prerequisites
            const FString PrologueName = TEXT("Prologue Act");
            const FString ActName = TEXT("Misc Prev Status Act");
            const int32 WaitFrames = 2;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);

            TStrongObjectPtr<UAct> PrologueAct(NewObject<UAct>(GetTransientPackage()));
            PrologueAct->Init(PrologueName);

            EActStatus PrevInPreSetup = EActStatus::Entering;
            EActStatus PrevInPostSetup = EActStatus::Entering;
            EActStatus PrevInPerformStart = EActStatus::Entering;
            EActStatus PrevInPrePrologue = EActStatus::Entering;
            EActStatus PrevInPrologueComplete = EActStatus::Entering;
            EActStatus PrevInPostPrologue = EActStatus::Entering;
            EActStatus PrevInPreEnter = EActStatus::Entering;
            EActStatus PrevInPostEnter = EActStatus::Entering;
            EActStatus PrevInPreTick = EActStatus::None;
            EActStatus PrevInPostTick = EActStatus::None;
            EActStatus PrevInPreExit = EActStatus::None;
            EActStatus PrevInPostExit = EActStatus::None;
            EActStatus PrevInPerformEnd = EActStatus::None;
            EActStatus PrevInPreCleanup = EActStatus::Entering;
            EActStatus PrevInPostCleanup = EActStatus::Entering;


            // Setup act
            TStrongObjectPtr<UPrevStatusCheckAct> Act(NewObject<UPrevStatusCheckAct>(GetTransientPackage()));
            Act->OnPreSetup.AddLambda([&](UAct* A) { PrevInPreSetup = A->GetPrevStatus(); });
            Act->OnPostSetup.AddLambda([&](UAct* A) { PrevInPostSetup = A->GetPrevStatus(); });
            Act->OnPerformStart.AddLambda([&](UAct* A) { PrevInPerformStart = A->GetPrevStatus(); });
            Act->OnPrePrologue.AddLambda([&](UAct* A) { PrevInPrePrologue = A->GetPrevStatus(); });
            Act->OnPrologueComplete.AddLambda([&](UAct* A, UAct*, EActOutcome) { PrevInPrologueComplete = A->GetPrevStatus(); });
            Act->OnPostPrologue.AddLambda([&](UAct* A) { PrevInPostPrologue = A->GetPrevStatus(); });
            Act->OnPreEnter.AddLambda([&](UAct* A) { PrevInPreEnter = A->GetPrevStatus(); });
            Act->OnPostEnter.AddLambda([&](UAct* A) { PrevInPostEnter = A->GetPrevStatus(); });
            Act->OnPreTick.AddLambda([&](UAct* A) { PrevInPreTick = A->GetPrevStatus(); });
            Act->OnPostTick.AddLambda([&](UAct* A) { PrevInPostTick = A->GetPrevStatus(); });
            Act->OnPreExit.AddLambda([&](UAct* A) { PrevInPreExit = A->GetPrevStatus(); });
            Act->OnPostExit.AddLambda([&](UAct* A) { PrevInPostExit = A->GetPrevStatus(); });
            Act->OnPerformEnd.AddLambda([&](UAct* A) { PrevInPerformEnd = A->GetPrevStatus(); });
            Act->OnPreCleanup.AddLambda([&](UAct* A) { PrevInPreCleanup = A->GetPrevStatus(); });
            Act->OnPostCleanup.AddLambda([&](UAct* A) { PrevInPostCleanup = A->GetPrevStatus(); });
            Act->Prologue = [&](UAct*) { return FPrologue{ TArray<UAct*>{ PrologueAct.Get() } }; };
            Act->Init(ActName, Theater);

            const EActStatus PrevAfterInit = Act->GetPrevStatus();

            Act->Perform();

            FActTestUtilities::TickTheater(Theater, WaitFrames);

            Act->ForceFinish();

            const EActStatus PrevAfterPerform = Act->GetPrevStatus();

            Act->Deinit();


            // Assertions for init
            TestTrue(TEXT("PrevStatus wrong in OnPreSetup! Prev='") + FActTestUtilities::ToString(PrevInPreSetup) + TEXT("'"), PrevInPreSetup == EActStatus::None);
            TestTrue(TEXT("PrevStatus wrong in Setup()! Prev='") + FActTestUtilities::ToString(Act->PrevStatusInSetup) + TEXT("'"), Act->PrevStatusInSetup == EActStatus::None);
            TestTrue(TEXT("PrevStatus wrong in OnPostSetup! Prev='") + FActTestUtilities::ToString(PrevInPostSetup) + TEXT("'"), PrevInPostSetup == EActStatus::Initializing);
            TestTrue(TEXT("PrevStatus wrong after Init()! Prev='") + FActTestUtilities::ToString(PrevAfterInit) + TEXT("'"), PrevAfterInit == EActStatus::Initializing);


            // Assertions for prologue
            TestTrue(TEXT("PrevStatus wrong in OnPerformStart! Prev='") + FActTestUtilities::ToString(PrevInPerformStart) + TEXT("'"), PrevInPerformStart == EActStatus::None);
            TestTrue(TEXT("PrevStatus wrong in OnPrePrologue! Prev='") + FActTestUtilities::ToString(PrevInPrePrologue) + TEXT("'"), PrevInPrePrologue == EActStatus::None);
            TestTrue(TEXT("PrevStatus wrong in OnPrologueComplete! Prev='") + FActTestUtilities::ToString(PrevInPrologueComplete) + TEXT("'"), PrevInPrologueComplete == EActStatus::None);
            TestTrue(TEXT("PrevStatus wrong in OnPostPrologue! Prev='") + FActTestUtilities::ToString(PrevInPostPrologue) + TEXT("'"), PrevInPostPrologue == EActStatus::None);


            // Assertions for enter
            TestTrue(TEXT("PrevStatus wrong in OnPreEnter! Prev='") + FActTestUtilities::ToString(PrevInPreEnter) + TEXT("'"), PrevInPreEnter == EActStatus::Prologuing);
            TestTrue(TEXT("PrevStatus wrong in Enter()! Prev='") + FActTestUtilities::ToString(Act->PrevStatusInEnter) + TEXT("'"), Act->PrevStatusInEnter == EActStatus::Prologuing);
            TestTrue(TEXT("PrevStatus wrong in OnPostEnter! Prev='") + FActTestUtilities::ToString(PrevInPostEnter) + TEXT("'"), PrevInPostEnter == EActStatus::Prologuing);


            // Assertions for ticks
            TestTrue(TEXT("PrevStatus wrong in OnPreTick! Prev='") + FActTestUtilities::ToString(PrevInPreTick) + TEXT("'"), PrevInPreTick == EActStatus::Entering);
            TestTrue(TEXT("PrevStatus wrong in Tick()! Prev='") + FActTestUtilities::ToString(Act->PrevStatusInTick) + TEXT("'"), Act->PrevStatusInTick == EActStatus::Entering);
            TestTrue(TEXT("PrevStatus wrong in OnPostTick! Prev='") + FActTestUtilities::ToString(PrevInPostTick) + TEXT("'"), PrevInPostTick == EActStatus::Entering);


            // Assertions for exit
            TestTrue(TEXT("PrevStatus wrong in OnPreExit! Prev='") + FActTestUtilities::ToString(PrevInPreExit) + TEXT("'"), PrevInPreExit == EActStatus::Ticking);
            TestTrue(TEXT("PrevStatus wrong in Exit()! Prev='") + FActTestUtilities::ToString(Act->PrevStatusInExit) + TEXT("'"), Act->PrevStatusInExit == EActStatus::Ticking);
            TestTrue(TEXT("PrevStatus wrong in OnPostExit! Prev='") + FActTestUtilities::ToString(PrevInPostExit) + TEXT("'"), PrevInPostExit == EActStatus::Ticking);
            TestTrue(TEXT("PrevStatus wrong in OnPerformEnd! Prev='") + FActTestUtilities::ToString(PrevInPerformEnd) + TEXT("'"), PrevInPerformEnd == EActStatus::Concluding);
            TestTrue(TEXT("PrevStatus wrong after perform ended! Prev='") + FActTestUtilities::ToString(PrevAfterPerform) + TEXT("'"), PrevAfterPerform == EActStatus::Concluding);


            // Assertions for cleanup
            TestTrue(TEXT("PrevStatus wrong in OnPreCleanup! Prev='") + FActTestUtilities::ToString(PrevInPreCleanup) + TEXT("'"), PrevInPreCleanup == EActStatus::None);
            TestTrue(TEXT("PrevStatus wrong in Cleanup()! Prev='") + FActTestUtilities::ToString(Act->PrevStatusInCleanup) + TEXT("'"), Act->PrevStatusInCleanup == EActStatus::None);
            TestTrue(TEXT("PrevStatus wrong in OnPostCleanup! Prev='") + FActTestUtilities::ToString(PrevInPostCleanup) + TEXT("'"), PrevInPostCleanup == EActStatus::Deinitializing);
        });



        It("GetTickFlagsAccurate", [this]() {  // 25

            // Prerequisites
            const FString ActName = TEXT("Misc Tick Flags Act");
            const TArray<EActTickFlags> AllCombos = {
                EActTickFlags::None,
                EActTickFlags::Tick,
            };


            // Check every combo
            for (const EActTickFlags Combo : AllCombos) {
                TStrongObjectPtr<UReperformableInfiAct> Act(NewObject<UReperformableInfiAct>(GetTransientPackage()));
                Act->OverrideTickFlag = Combo;
                Act->Init(ActName);


                // Assertions
                TestTrue(TEXT("GetTickFlags() wrong for combo='") + FString::FromInt(static_cast<int32>(Combo)) + TEXT("'! Flags='") + FString::FromInt(static_cast<int32>(Act->GetTickFlags())) + TEXT("'"), Act->GetTickFlags() == Combo);
            }
        });



        It("GetLifetimePerformCountAccurate", [this]() {  // 26

            // Prerequisites
            const FString ActName = TEXT("Misc Lifetime Perform Act");
            const FString FailActName = TEXT("Misc Fail Perform Act");
            const int32 PerformAttempts = 3;
            const int32 ExtraAttempts = 1;
            const int32 ExpectedFailCount = 0;


            // Successful performs
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->Init(ActName);

            for (int32 i = 0; i < PerformAttempts; i++) {
                Act->Perform();
            }

            const int32 LifetimeBeforeDeinit = Act->GetLifetimePerformCount();
            const int32 CountBeforeDeinit = Act->GetPerformCount();


            // Reinit and perform again
            Act->Deinit();
            Act->Init(ActName);

            for (int32 i = 0; i < ExtraAttempts; i++) {
                Act->Perform();
            }


            // Failed performs
            TStrongObjectPtr<UFalseCanPerformAct> FailAct(NewObject<UFalseCanPerformAct>(GetTransientPackage()));
            FailAct->Init(FailActName);

            for (int32 i = 0; i < PerformAttempts; i++) {
                FailAct->Perform();
            }


            // Assertions
            TestTrue(FString::Printf(TEXT("GetLifetimePerformCount() inaccurate! Count=%d  Expected=%d"), LifetimeBeforeDeinit, PerformAttempts), LifetimeBeforeDeinit == PerformAttempts);
            TestTrue(FString::Printf(TEXT("GetLifetimePerformCount() differs from GetPerformCount() before deinit! Lifetime=%d  Normal=%d"), LifetimeBeforeDeinit, CountBeforeDeinit), LifetimeBeforeDeinit == CountBeforeDeinit);
            TestTrue(TEXT("GetLifetimePerformCount() did not accumulate after reinit! Count=") + FString::FromInt(Act->GetLifetimePerformCount()), Act->GetLifetimePerformCount() == PerformAttempts + ExtraAttempts);
            TestTrue(TEXT("GetLifetimePerformCount() counted failed performs! Count=") + FString::FromInt(FailAct->GetLifetimePerformCount()), FailAct->GetLifetimePerformCount() == ExpectedFailCount);
        });

        It("GetLifetimeTickCountAccurate", [this]() {  // 27

            // Prerequisites
            const FString ActName = TEXT("Misc Lifetime Tick Act");
            const int32 WaitFrames = 3;
            const int32 NoTickCount = 0;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);

            int32 TickEventCount = 0;


            // Perform Act
            TStrongObjectPtr<UTickAct> Act(NewObject<UTickAct>(GetTransientPackage()));
            Act->OnPostTick.AddLambda([&](UAct*) { TickEventCount++; });
            Act->Init(ActName, Theater);
            Act->Perform();

            FActTestUtilities::TickTheater(Theater, WaitFrames);

            Act->Abort();


            // Assertions
            TestTrue(TEXT("GetLifetimeTickCount() inaccurate! Count='") + FString::FromInt(Act->GetLifetimeTickCount()) + TEXT("' Expected='") + FString::FromInt(TickEventCount) + TEXT("'"), Act->GetLifetimeTickCount() == TickEventCount && TickEventCount > NoTickCount);
            TestTrue(TEXT("GetLifetimeTickCount() differs from GetTickCount() before deinit! Lifetime='") + FString::FromInt(Act->GetLifetimeTickCount()) + TEXT("' Normal='") + FString::FromInt(Act->GetTickCount()) + TEXT("'"), Act->GetLifetimeTickCount() == Act->GetTickCount());
        });

        It("LifetimeCountsPersistAfterDeinit", [this]() {  // 30

            // Prerequisites
            const FString ActName = TEXT("Misc Lifetime Deinit Act");
            const int32 WaitFrames = 3;
            const int32 ResetCount = 0;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);


            // Perform Act
            TStrongObjectPtr<UPerformingCheckAct> Act(NewObject<UPerformingCheckAct>(GetTransientPackage()));
            Act->Init(ActName, Theater);
            Act->Perform();

            FActTestUtilities::TickTheater(Theater, WaitFrames);


            // Store counts before deinit
            const int32 LifetimePerformBefore = Act->GetLifetimePerformCount();
            const int32 LifetimeTickBefore = Act->GetLifetimeTickCount();

            Act->Deinit();


            // Assertions for lifetime counts
            TestTrue(TEXT("Act did not perform before deinit! Lifetime Perform Count=") + FString::FromInt(LifetimePerformBefore), LifetimePerformBefore > ResetCount);
            TestTrue(TEXT("Act did not tick before deinit! Lifetime Tick Count=") + FString::FromInt(LifetimeTickBefore), LifetimeTickBefore > ResetCount);
            TestTrue(FString::Printf(TEXT("Lifetime perform count changed after Deinit()! Count=%d  Expected=%d"), Act->GetLifetimePerformCount(), LifetimePerformBefore), Act->GetLifetimePerformCount() == LifetimePerformBefore);
            TestTrue(FString::Printf(TEXT("Lifetime tick count changed after Deinit()! Count=%d  Expected=%d"), Act->GetLifetimeTickCount(), LifetimeTickBefore), Act->GetLifetimeTickCount() == LifetimeTickBefore);


            // Assertions for normal counts
            TestTrue(TEXT("Perform count did not reset after Deinit()! Count=") + FString::FromInt(Act->GetPerformCount()), Act->GetPerformCount() == ResetCount);
            TestTrue(TEXT("Tick count did not reset after Deinit()! Count=") + FString::FromInt(Act->GetTickCount()), Act->GetTickCount() == ResetCount);
        });
    });
}
