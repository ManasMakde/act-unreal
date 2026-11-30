#include "ActPerformTests.h"
#include "UObject/StrongObjectPtr.h"
#include "Engine/World.h"
#include "Act.h"
#include "Theater.h"
#include "ActTestUtilities.h"


// 1. Are "pre perform request" & "post perform request" actions being broadcasted (with correct arguments)?
// 2. Are "perform start" & "perform end" actions being broadcasted (with correct arguments)?

// 3. Does perform fail when act disabled?
// 4. Does perform fail when theater disabled?
// 5. Does perform fail when act blocked?
// 6. Does perform fail when already performing and cannot reperform?
// 7. Does perform fail when external condition is false?
// 8. Does perform fail when overriden CanPerform() is false?
// 9. Does perform fail when called while exiting?

// 10. Does perform succeed when act enabled?
// 11. Does perform succeed when theater enabled?
// 12. Does perform succeed when already performing and can reperform?
// 13. Does perform succeed when external condition is true?
// 14. Does perform succeed when overriden CanPerform() is true?

// 15. Does bCanReperform work correctly?

// 16. Does perform fail from OnPreSetup?
// 17. Does perform succeed from OnPostSetup?
// 18. Does reperform succeed from OnPerformStart?
// 19. Does reperform succeed from OnPrePrologue?
// 20. Does reperform succeed from OnPrologueComplete?
// 21. Does reperform succeed from OnPostPrologue?
// 22. Does reperform succeed from OnPreEnter?
// 23. Does reperform succeed from OnPostEnter?
// 24. Does reperform succeed from OnPreTick?
// 25. Does reperform succeed from OnPostTick?
// 26. Does reperform fail from OnPreExit?
// 27. Does reperform fail from OnPostExit?
// 28. Does perform succeed from OnPerformEnd?
// 29. Does reperform fail from OnPreCleanup?
// 30. Does reperform succeed from OnPostCleanup?
// 31. Does perform succeed from OnEnableChanged?
// 32. Does perform succeed from OnBlockChanged?


using FPrologue = TArray<TArray<UAct*>>;
using FBlockMap = TMap<UAct*, EActBlockType>;


void FActPerformSpec::Define() {

    Describe("Perform", [this]() {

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

        It("OnPerformPreAndPostReq", [this]() {  // 1

            // Prerequisites
            const FString PreReqTag = TEXT("PreReq");
            const FString PostReqTag = TEXT("PostReq");
            const FString StartTag = TEXT("Start");
            const TArray<FString> ExpectedOrder = { PreReqTag, PostReqTag, StartTag };
            TArray<FString> EventOrder;


            // Successful perform
            bool bWasPreReqInvoked = false;
            UAct* PreReqArg1 = nullptr;
            bool bWasPostReqInvoked = false;
            UAct* PostReqArg1 = nullptr;
            bool bPostReqArg2 = false;

            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->OnPrePerformReq.AddLambda([&](UAct* A) { bWasPreReqInvoked = true; PreReqArg1 = A; EventOrder.Add(PreReqTag); });
            Act->OnPostPerformReq.AddLambda([&](UAct* A, bool bWillPerform) { bWasPostReqInvoked = true; PostReqArg1 = A; bPostReqArg2 = bWillPerform; EventOrder.Add(PostReqTag); });
            Act->OnPerformStart.AddLambda([&](UAct*) { EventOrder.Add(StartTag); });
            Act->Init(TEXT("Test Act"));
            Act->Perform();


            // Assertions for successful perform
            TestTrue(TEXT("OnPrePerformReq not invoked!"), bWasPreReqInvoked);
            TestTrue(TEXT("OnPrePerformReq first argument is invalid! Arg1='") + GetNameSafe(PreReqArg1) + TEXT("'"), PreReqArg1 == Act.Get());
            TestTrue(TEXT("OnPostPerformReq not invoked!"), bWasPostReqInvoked);
            TestTrue(TEXT("OnPostPerformReq first argument is invalid! Arg1='") + GetNameSafe(PostReqArg1) + TEXT("'"), PostReqArg1 == Act.Get());
            TestTrue(FString::Printf(TEXT("OnPostPerformReq second argument is not true despite act performing! Arg2='%d'"), bPostReqArg2), bPostReqArg2);
            TestTrue(TEXT("Perform request events invalid order! Order='") + FString::Join(EventOrder, TEXT(",")) + TEXT("'"), EventOrder == ExpectedOrder);


            // Failed perform
            bWasPreReqInvoked = false;
            bWasPostReqInvoked = false;
            bPostReqArg2 = true;

            TStrongObjectPtr<UFalseCanPerformAct> FailAct(NewObject<UFalseCanPerformAct>(GetTransientPackage()));
            FailAct->OnPrePerformReq.AddLambda([&](UAct*) { bWasPreReqInvoked = true; });
            FailAct->OnPostPerformReq.AddLambda([&](UAct*, bool bWillPerform) { bWasPostReqInvoked = true; bPostReqArg2 = bWillPerform; });
            FailAct->Init(TEXT("Fail Act"));
            FailAct->Perform();


            // Assertions for failed perform
            TestTrue(TEXT("OnPrePerformReq not invoked despite perform failing!"), bWasPreReqInvoked);
            TestTrue(TEXT("OnPostPerformReq not invoked despite perform failing!"), bWasPostReqInvoked);
            TestFalse(FString::Printf(TEXT("OnPostPerformReq second argument is not false despite perform failing! Arg2='%d'"), bPostReqArg2), bPostReqArg2);
            TestTrue(FString::Printf(TEXT("Act performed despite CanPerform() being false! Perform Count=%d"), FailAct->GetPerformCount()), FailAct->GetPerformCount() == 0);
        });

        It("OnPerformStartAndEnd", [this]() {  // 2

            // Prerequisites
            bool bWasStartInvoked = false;
            UAct* StartArg1 = nullptr;
            bool bWasEndInvoked = false;
            UAct* EndArg1 = nullptr;


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->OnPerformStart.AddLambda([&](UAct* A) { bWasStartInvoked = true; StartArg1 = A; });
            Act->OnPerformEnd.AddLambda([&](UAct* A) { bWasEndInvoked = true; EndArg1 = A; });
            Act->Init(TEXT("Test Act"));
            Act->Perform();


            // Assertions
            TestTrue(TEXT("OnPerformStart not invoked!"), bWasStartInvoked);
            TestTrue(TEXT("OnPerformStart first argument is invalid! Arg1='") + GetNameSafe(StartArg1) + TEXT("'"), StartArg1 == Act.Get());
            TestTrue(TEXT("OnPerformEnd not invoked!"), bWasEndInvoked);
            TestTrue(TEXT("OnPerformEnd first argument is invalid! Arg1='") + GetNameSafe(EndArg1) + TEXT("'"), EndArg1 == Act.Get());
        });



        It("PerformWhenDisabled", [this]() {  // 3

            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->Init(TEXT("Test Act"), nullptr);

            const bool bWasEnabled = Act->IsEnabled();
            Act->SetEnabled(false);
            const bool bWasDisabled = !Act->IsEnabled();
            Act->SetEnabled(true);
            const bool bWasReEnabled = Act->IsEnabled();


            // Assertions
            TestTrue(TEXT("Act not enabled by default!"), bWasEnabled);
            TestTrue(TEXT("Act disabling failed!"), bWasDisabled);
            TestTrue(TEXT("Act re-enabling after disabling failed!"), bWasReEnabled);
        });

        It("PerformWhenTheaterDisabled", [this]() {  // 4

            // Prerequisites
            TStrongObjectPtr<UTheater> Theater = FActTestUtilities::MakeTheater();
            Theater->SetEnabled(false);


            // Perform Act
            TStrongObjectPtr<UWaitInfiniAct> Act(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            Act->Init(TEXT("Test Act"), Theater.Get());
            Act->Perform();


            // Assertions
            TestFalse(TEXT("Act performed despite theater being disabled!"), Act->IsPerforming());
        });

        It("PerformWhenBlocked", [this]() {  // 5

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            const FString BlockingActName = TEXT("Blocking Act");


            // Perform First Block Later
            bool bIsPerformingPFBL = false;
            bool bIsBlockedPFBL = false;
            {
                TStrongObjectPtr<UWaitInfiniAct> Act(NewObject<UWaitInfiniAct>(GetTransientPackage()));
                Act->Init(ActName);
                Act->Perform();

                TStrongObjectPtr<UWaitInfiniAct> BlockingAct(NewObject<UWaitInfiniAct>(GetTransientPackage()));
                BlockingAct->Init(BlockingActName);
                BlockingAct->Block = [&](UAct*) { return FBlockMap{ { Act.Get(), EActBlockType::Persistent } }; };
                BlockingAct->Perform();

                bIsPerformingPFBL = Act->IsPerforming();
                bIsBlockedPFBL = Act->IsBlocked();
            }


            // Block First Perform Later
            bool bIsPerformingBFPL = false;
            bool bIsBlockedBFPL = false;
            {
                TStrongObjectPtr<UWaitInfiniAct> Act(NewObject<UWaitInfiniAct>(GetTransientPackage()));
                Act->Init(ActName);

                TStrongObjectPtr<UWaitInfiniAct> BlockingAct(NewObject<UWaitInfiniAct>(GetTransientPackage()));
                BlockingAct->Init(BlockingActName);
                BlockingAct->Block = [&](UAct*) { return FBlockMap{ { Act.Get(), EActBlockType::Persistent } }; };
                BlockingAct->Perform();

                Act->Perform();

                bIsPerformingBFPL = Act->IsPerforming();
                bIsBlockedBFPL = Act->IsBlocked();
            }


            // Assertions
            TestTrue(TEXT("Act is performing despite being blocked (Perform First Block Later)!"), !bIsPerformingPFBL);
            TestTrue(TEXT("Act is unblocked despite being blocked (Perform First Block Later)!"), bIsBlockedPFBL);
            TestTrue(TEXT("Act is performing despite being blocked (Block First Perform Later)!"), !bIsPerformingBFPL);
            TestTrue(TEXT("Act is unblocked despite being blocked (Block First Perform Later)!"), bIsBlockedBFPL);
        });

        It("PerformWhenCannotReperform", [this]() {  // 6

            // Prerequisites
            const int32 ExpectedEnterCount = 1;
            int32 EnterCount = 0;


            // Perform Act
            TStrongObjectPtr<UNonReperformableInfiAct> Act(NewObject<UNonReperformableInfiAct>(GetTransientPackage()));
            Act->OnPreEnter.AddLambda([&](UAct*) { EnterCount++; });
            Act->Init(TEXT("Test Act"));
            Act->Perform();
            Act->Perform();


            // Assertions
            TestTrue(TEXT("Act reperformed despite bCanReperform being false!"), EnterCount == ExpectedEnterCount);
        });

        It("PerformWhenExternalConditionFalse", [this]() {  // 7

            // Perform Act
            TStrongObjectPtr<UWaitInfiniAct> Act(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            Act->Condition = [](UAct*) { return false; };
            Act->Init(TEXT("Test Act"));
            Act->Perform();


            // Assertions
            TestTrue(TEXT("Act performed despite external condition being false!"), !Act->IsPerforming());
        });

        It("PerformWhenCanPerformFalse", [this]() {  // 8

            // Perform Act
            TStrongObjectPtr<UFalseCanPerformAct> Act(NewObject<UFalseCanPerformAct>(GetTransientPackage()));
            Act->Init(TEXT("Test Act"));
            Act->Perform();


            // Assertions
            TestTrue(TEXT("Act performed despite CanPerform() being false!"), !Act->IsPerforming());
        });

        It("PerformWhenExiting", [this]() {  // 9

            // Prerequisites
            const int32 ExpectedPerformCount = 1;
            bool bPreExitResult = true;
            bool bPostExitResult = true;
            EActStatus StatusInPreExit = EActStatus::None;
            EActStatus StatusInPostExit = EActStatus::None;


            // Perform Act
            TStrongObjectPtr<UManualFinishAct> Act(NewObject<UManualFinishAct>(GetTransientPackage()));
            Act->bCanReperformOverride = true;
            Act->OnPreExit.AddLambda([&](UAct* A) { StatusInPreExit = A->GetStatus(); bPreExitResult = A->Perform(); });
            Act->OnPostExit.AddLambda([&](UAct* A) { StatusInPostExit = A->GetStatus(); bPostExitResult = A->Perform(); });
            Act->Init(TEXT("Test Act"));
            Act->Perform();
            Act->ManualFinish();


            // Assertions
            TestTrue(TEXT("Act not exiting in OnPreExit! Status='") + FActTestUtilities::ToString(StatusInPreExit) + TEXT("'"), StatusInPreExit == EActStatus::Exiting);
            TestTrue(TEXT("Act not exiting in OnPostExit! Status='") + FActTestUtilities::ToString(StatusInPostExit) + TEXT("'"), StatusInPostExit == EActStatus::Exiting);
            TestFalse(TEXT("Perform() succeeded from OnPreExit while exiting!"), bPreExitResult);
            TestFalse(TEXT("Perform() succeeded from OnPostExit while exiting!"), bPostExitResult);
            TestTrue(FString::Printf(TEXT("Act reperformed while exiting! Perform Count=%d"), Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });


        It("PerformWhenEnabled", [this]() {  // 10

            // Perform Act
            TStrongObjectPtr<UWaitInfiniAct> Act(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            Act->Init(TEXT("Test Act"));
            Act->SetEnabled(true);
            Act->Perform();


            // Assertions
            TestTrue(TEXT("Act did not perform despite being enabled!"), Act->IsPerforming());
        });

        It("PerformWhenTheaterEnabled", [this]() {  // 11

            // Prerequisites
            TStrongObjectPtr<UTheater> Theater = FActTestUtilities::MakeTheater();


            // Perform Act
            TStrongObjectPtr<UWaitInfiniAct> Act(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            Act->Init(TEXT("Test Act"), Theater.Get());
            Theater->SetEnabled(true);
            Act->Perform();


            // Assertions
            TestTrue(TEXT("Act did not perform despite theater being enabled!"), Act->IsPerforming());
        });

        It("PerformWhenCanReperform", [this]() {  // 12

            // Prerequisites
            const int32 ExpectedEnterCount = 2;
            int32 EnterCount = 0;


            // Perform Act
            TStrongObjectPtr<UReperformableInfiAct> Act(NewObject<UReperformableInfiAct>(GetTransientPackage()));
            Act->OnPreEnter.AddLambda([&](UAct*) { EnterCount++; });
            Act->Init(TEXT("Test Act"));
            Act->Perform();
            Act->Perform();


            // Assertions
            TestTrue(TEXT("Act did not reperform despite bCanReperform being true!"), EnterCount == ExpectedEnterCount);
        });

        It("PerformWhenExternalConditionTrue", [this]() {  // 13

            // Perform Act
            TStrongObjectPtr<UWaitInfiniAct> Act(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            Act->Condition = [](UAct*) { return true; };
            Act->Init(TEXT("Test Act"));
            Act->Perform();


            // Assertions
            TestTrue(TEXT("Act did not perform despite external condition being true!"), Act->IsPerforming());
        });

        It("PerformWhenCanPerformTrue", [this]() {  // 14

            // Prerequisites
            const int32 ExpectedCount = 1;


            // Perform Act
            TStrongObjectPtr<UCanPerformAct> Act(NewObject<UCanPerformAct>(GetTransientPackage()));
            Act->Init(TEXT("Test Act"));
            Act->Perform();


            // Assertions
            TestTrue(TEXT("CanPerform() not invoked despite performing!"), Act->CallCount == ExpectedCount);
            TestTrue(TEXT("Act did not perform despite CanPerform() being true!"), Act->GetPerformCount() == ExpectedCount);
        });



        It("CanReperformWorksCorrectly", [this]() {  // 15

            // Prerequisites
            const int32 ExpectedCannotCount = 1;
            const int32 ExpectedCanCount = 2;


            // Perform Act
            TStrongObjectPtr<UNonReperformableInfiAct> CannotReperformAct(NewObject<UNonReperformableInfiAct>(GetTransientPackage()));
            CannotReperformAct->Init(TEXT("Cannot Reperform Act"));
            CannotReperformAct->Perform();
            CannotReperformAct->Perform();

            TStrongObjectPtr<UReperformableInfiAct> CanReperformAct(NewObject<UReperformableInfiAct>(GetTransientPackage()));
            CanReperformAct->Init(TEXT("Can Reperform Act"));
            CanReperformAct->Perform();
            CanReperformAct->Perform();


            // Assertions
            TestTrue(FString::Printf(TEXT("Act reperformed despite bCanReperform being false! Count=%d"), CannotReperformAct->GetPerformCount()), CannotReperformAct->GetPerformCount() == ExpectedCannotCount);
            TestTrue(FString::Printf(TEXT("Act did not reperform despite bCanReperform being true! Count=%d"), CanReperformAct->GetPerformCount()), CanReperformAct->GetPerformCount() == ExpectedCanCount);
        });



        It("PerformFromOnPreSetup", [this]() {  // 16

            // Prerequisites
            const int32 ExpectedPerformCount = 0;


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->OnPreSetup.AddLambda([&](UAct* A) { A->Perform(); });
            Act->Init(TEXT("Test Act"));


            // Assertions
            TestTrue(FString::Printf(TEXT("Act performed from OnPreSetup! Perform Count=%d"), Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformFromOnPostSetup", [this]() {  // 17

            // Prerequisites
            const int32 ExpectedPerformCount = 1;


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->OnPostSetup.AddLambda([&](UAct* A) { A->Perform(); });
            Act->Init(TEXT("Test Act"));


            // Assertions
            TestTrue(FString::Printf(TEXT("Act did not perform exactly once from OnPostSetup! Perform Count=%d"), Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformFromOnPerformStart", [this]() {  // 18

            // Prerequisites
            const int32 ReperformLimit = 2;
            const int32 ExpectedPerformCount = 3;


            // Perform Act
            TStrongObjectPtr<UReperformableAct> Act(NewObject<UReperformableAct>(GetTransientPackage()));
            Act->OnPerformStart.AddLambda([&](UAct* A) {
                if (Act->GetPerformCount() <= ReperformLimit) {
                    A->Perform();
                }
            });
            Act->Init(TEXT("Test Act"));
            Act->Perform();


            // Assertions
            TestTrue(FString::Printf(TEXT("Act did not reperform from OnPerformStart! Perform Count=%d"), Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformFromOnPrePrologue", [this]() {  // 19

            // Prerequisites
            const int32 ReperformLimit = 2;
            const int32 ExpectedPerformCount = 3;


            // Prologue act so the prologue signal actually fires
            TStrongObjectPtr<UReperformableAct> PrologueAct(NewObject<UReperformableAct>(GetTransientPackage()));
            PrologueAct->Init(TEXT("Prologue Act"));


            // Perform Act
            TStrongObjectPtr<UReperformableAct> Act(NewObject<UReperformableAct>(GetTransientPackage()));
            Act->Prologue = [&](UAct*) { return FPrologue{ TArray<UAct*>{ PrologueAct.Get() } }; };
            Act->OnPrePrologue.AddLambda([&](UAct* A) {
                if (Act->GetPerformCount() <= ReperformLimit) {
                    A->Perform();
                }
            });
            Act->Init(TEXT("Test Act"));
            Act->Perform();


            // Assertions
            TestTrue(FString::Printf(TEXT("Act did not reperform thrice from OnPrePrologue! Perform Count=%d"), Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformFromOnPrologueComplete", [this]() {  // 20

            // Prerequisites
            const int32 ReperformLimit = 2;
            const int32 ExpectedPerformCount = 3;
            const int32 WaitTickCount = 3;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);


            // Prologue acts
            TStrongObjectPtr<UReperformableAct> Prologue1Act(NewObject<UReperformableAct>(GetTransientPackage()));
            Prologue1Act->Init(TEXT("Prologue 1 Act"));

            TStrongObjectPtr<UReperformableAct> Prologue2Act(NewObject<UReperformableAct>(GetTransientPackage()));
            Prologue2Act->Init(TEXT("Prologue 2 Act"));


            // Perform Act
            TStrongObjectPtr<UReperformableAct> Act(NewObject<UReperformableAct>(GetTransientPackage()));
            Act->Prologue = [&](UAct*) { return FPrologue{ TArray<UAct*>{ Prologue1Act.Get(), Prologue2Act.Get() } }; };
            Act->OnPrologueComplete.AddLambda([&](UAct*, UAct*, EActOutcome POutcome) {
                if (POutcome != EActOutcome::Success) {
                    return;
                }

                if (Act->GetPerformCount() <= ReperformLimit) {
                    Act->Perform();
                }
            });
            Act->Init(TEXT("Test Act"), Theater);
            Act->Perform();

            FActTestUtilities::TickTheater(Theater, WaitTickCount);


            // Assertions
            TestTrue(FString::Printf(TEXT("Act did not reperform thrice from OnPrologueComplete! Perform Count=%d"), Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformFromOnPostPrologue", [this]() {  // 21

            // Prerequisites
            const int32 ReperformLimit = 2;
            const int32 ExpectedPerformCount = 3;


            // Prologue act so the prologue signal actually fires
            TStrongObjectPtr<UReperformableAct> PrologueAct(NewObject<UReperformableAct>(GetTransientPackage()));
            PrologueAct->Init(TEXT("Prologue Act"));


            // Perform Act
            TStrongObjectPtr<UReperformableAct> Act(NewObject<UReperformableAct>(GetTransientPackage()));
            Act->Prologue = [&](UAct*) { return FPrologue{ TArray<UAct*>{ PrologueAct.Get() } }; };
            Act->OnPostPrologue.AddLambda([&](UAct*) {
                if (Act->GetPerformCount() <= ReperformLimit) {
                    Act->Perform();
                }
            });
            Act->Init(TEXT("Test Act"));
            Act->Perform();


            // Assertions
            TestTrue(FString::Printf(TEXT("Act did not reperform thrice from OnPostPrologue! Perform Count=%d"), Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformFromOnPreEnter", [this]() {  // 22

            // Prerequisites
            const int32 ReperformLimit = 2;
            const int32 ExpectedPerformCount = 3;


            // Perform Act
            TStrongObjectPtr<UReperformableAct> Act(NewObject<UReperformableAct>(GetTransientPackage()));
            Act->OnPreEnter.AddLambda([&](UAct* A) {
                if (Act->GetPerformCount() <= ReperformLimit) {
                    A->Perform();
                }
            });
            Act->Init(TEXT("Test Act"));
            Act->Perform();


            // Assertions
            TestTrue(FString::Printf(TEXT("Act did not reperform thrice from OnPreEnter! Perform Count=%d"), Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformFromOnPostEnter", [this]() {  // 23

            // Prerequisites
            const int32 ReperformLimit = 2;
            const int32 ExpectedPerformCount = 3;


            // Perform Act
            TStrongObjectPtr<UReperformableAct> Act(NewObject<UReperformableAct>(GetTransientPackage()));
            Act->OnPostEnter.AddLambda([&](UAct* A) {
                if (Act->GetPerformCount() <= ReperformLimit) {
                    A->Perform();
                }
            });
            Act->Init(TEXT("Test Act"));
            Act->Perform();


            // Assertions
            TestTrue(FString::Printf(TEXT("Act did not reperform thrice from OnPostEnter! Perform Count=%d"), Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformFromOnPreTick", [this]() {  // 24

            // Prerequisites
            const int32 ReperformLimit = 2;
            const int32 ExpectedPerformCount = 3;
            const int32 MaxFrames = 10;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);


            // Perform Act
            TStrongObjectPtr<UReperformableInfiAct> Act(NewObject<UReperformableInfiAct>(GetTransientPackage()));
            Act->OverrideTickFlag = EActTickFlags::Tick;
            Act->OnPreTick.AddLambda([&](UAct* A) {
                if (Act->GetPerformCount() <= ReperformLimit) {
                    A->Perform();
                }
            });
            Act->Init(TEXT("Test Act"), Theater);
            Act->Perform();


            // Wait for tick cascade
            for (int32 Frame = 0; Frame < MaxFrames && Act->GetPerformCount() < ExpectedPerformCount; Frame++) {
                FActTestUtilities::TickTheater(Theater);
            }


            // Assertions
            TestTrue(FString::Printf(TEXT("Act did not reperform thrice from OnPreTick! Perform Count=%d"), Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformFromOnPostTick", [this]() {  // 25

            // Prerequisites
            const int32 ReperformLimit = 2;
            const int32 ExpectedPerformCount = 3;
            const int32 MaxFrames = 10;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);


            // Perform Act
            TStrongObjectPtr<UReperformableInfiAct> Act(NewObject<UReperformableInfiAct>(GetTransientPackage()));
            Act->OverrideTickFlag = EActTickFlags::Tick;
            Act->OnPostTick.AddLambda([&](UAct* A) {
                if (Act->GetPerformCount() <= ReperformLimit) {
                    A->Perform();
                }
            });
            Act->Init(TEXT("Test Act"), Theater);
            Act->Perform();


            // Wait for tick cascade
            for (int32 Frame = 0; Frame < MaxFrames && Act->GetPerformCount() < ExpectedPerformCount; Frame++) {
                FActTestUtilities::TickTheater(Theater);
            }


            // Assertions
            TestTrue(FString::Printf(TEXT("Act did not reperform thrice from OnPostTick! Perform Count=%d"), Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformFromOnPreExit", [this]() {  // 26

            // Prerequisites
            const int32 ReperformLimit = 2;
            const int32 UnexpectedPerformCount = 3;


            // Perform Act
            TStrongObjectPtr<UReperformableAct> Act(NewObject<UReperformableAct>(GetTransientPackage()));
            Act->OnPreExit.AddLambda([&](UAct* A) {
                if (Act->GetPerformCount() <= ReperformLimit) {
                    A->Perform();
                }
            });
            Act->Init(TEXT("Test Act"));
            Act->Perform();


            // Assertions
            TestTrue(FString::Printf(TEXT("Act reperformed from OnPreExit! Perform Count=%d"), Act->GetPerformCount()), Act->GetPerformCount() != UnexpectedPerformCount);
        });

        It("PerformFromOnPostExit", [this]() {  // 27

            // Prerequisites
            const int32 ReperformLimit = 2;
            const int32 UnexpectedPerformCount = 3;


            // Perform Act
            TStrongObjectPtr<UReperformableAct> Act(NewObject<UReperformableAct>(GetTransientPackage()));
            Act->OnPostExit.AddLambda([&](UAct* A) {
                if (Act->GetPerformCount() <= ReperformLimit) {
                    A->Perform();
                }
            });
            Act->Init(TEXT("Test Act"));
            Act->Perform();


            // Assertions
            TestTrue(FString::Printf(TEXT("Act reperformed from OnPostExit! Perform Count=%d"), Act->GetPerformCount()), Act->GetPerformCount() != UnexpectedPerformCount);
        });

        It("PerformFromOnPerformEnd", [this]() {  // 28

            // Prerequisites
            const int32 ReperformLimit = 2;
            const int32 ExpectedPerformCount = 3;


            // Perform Act
            TStrongObjectPtr<UReperformableAct> Act(NewObject<UReperformableAct>(GetTransientPackage()));
            Act->OnPerformEnd.AddLambda([&](UAct* A) {
                if (Act->GetPerformCount() <= ReperformLimit) {
                    A->Perform();
                }
            });
            Act->Init(TEXT("Test Act"));
            Act->Perform();


            // Assertions
            TestTrue(FString::Printf(TEXT("Act did not reperform thrice from OnPerformEnd! Perform Count=%d"), Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformFromOnPreCleanup", [this]() {  // 29

            // Prerequisites
            const int32 ExpectedPerformCount = 0;


            // Perform Act
            TStrongObjectPtr<UReperformableAct> Act(NewObject<UReperformableAct>(GetTransientPackage()));
            Act->OnPreCleanup.AddLambda([&](UAct* A) { A->Perform(); });
            Act->Init(TEXT("Test Act"));
            Act->Deinit();


            // Assertions
            TestTrue(FString::Printf(TEXT("Act performed from OnPreCleanup! Perform Count=%d"), Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformFromOnPostCleanup", [this]() {  // 30

            // Prerequisites
            const int32 ExpectedPerformCount = 1;


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->OnPostCleanup.AddLambda([&](UAct* A) { A->Perform(); });
            Act->Init(TEXT("Test Act"));
            Act->Deinit();


            // Assertions
            TestTrue(FString::Printf(TEXT("Act performed not exactly once from OnPostCleanup! Perform Count=%d"), Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformFromOnEnableChanged", [this]() {  // 31

            // Prerequisites
            const int32 ReperformLimit = 2;
            const int32 ExpectedPerformCount = 3;
            const int32 ToggleCount = 3;


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->OnEnableChanged.AddLambda([&](UAct* A, bool) {
                if (Act->GetPerformCount() <= ReperformLimit) {
                    A->Perform();
                }
            });
            Act->Init(TEXT("Test Act"));
            for (int32 i = 0; i < ToggleCount; i++) {
                Act->SetEnabled(false);
                Act->SetEnabled(true);
            }


            // Assertions
            TestTrue(FString::Printf(TEXT("Act did not reperform thrice from OnEnableChanged! Perform Count=%d"), Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformFromOnBlockChanged", [this]() {  // 32

            // Prerequisites
            const int32 ReperformLimit = 2;
            const int32 ExpectedPerformCount = 3;
            const int32 BlockCycleCount = 3;


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->OnBlockChanged.AddLambda([&](UAct* A, UAct*, EActBlockType, bool) {
                if (Act->GetPerformCount() <= ReperformLimit) {
                    A->Perform();
                }
            });
            Act->Init(TEXT("Test Act"));


            TStrongObjectPtr<UReperformableAct> Blocker(NewObject<UReperformableAct>(GetTransientPackage()));
            Blocker->Init(TEXT("Blocker Act"));
            Blocker->Block = [&](UAct*) { return FBlockMap{ { Act.Get(), EActBlockType::Persistent } }; };
            for (int32 i = 0; i < BlockCycleCount; i++) {
                Blocker->Perform();
                Blocker->Abort();
            }


            // Assertions
            TestTrue(FString::Printf(TEXT("Act did not reperform thrice from OnBlockChanged! Perform Count=%d"), Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });
    });
}
