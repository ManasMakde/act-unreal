#include "ActPerformDeferredTests.h"
#include "UObject/StrongObjectPtr.h"
#include "Engine/World.h"
#include "Act.h"
#include "Theater.h"
#include "ActTestUtilities.h"


// 1. Does perform deferred work?
// 2. Does perform deferred fail without theater?
// 3. Does perform deferred not immediately perform the act?
// 4. Does act perform once when deferred twice?
// 5. Does perform deferred combined tick flags fire once only for whichever comes first? (Skipped, only one tick flag)
// 6. Does perform deferred with tick flag as none do nothing?
// 7. Does cancel perform deferred work?

// 8. Does perform deferred succeed from OnPreSetup?
// 9. Does perform deferred succeed from OnPostSetup?
// 10. Does reperform deferred succeed from OnPerformStart?
// 11. Does reperform deferred succeed from OnPrePrologue?
// 12. Does reperform deferred succeed from OnPrologueComplete?
// 13. Does reperform deferred succeed from OnPostPrologue?
// 14. Does reperform deferred succeed from OnPreEnter?
// 15. Does reperform deferred succeed from OnPostEnter?
// 16. Does reperform deferred succeed from OnPreTick?
// 17. Does reperform deferred succeed from OnPostTick?
// 18. Does reperform deferred succeed from OnPrePhysicsTick? (Skipped, only one tick flag)
// 19. Does reperform deferred succeed from OnPostPhysicsTick? (Skipped, only one tick flag)
// 20. Does reperform deferred succeed from OnPreLateTick? (Skipped, only one tick flag)
// 21. Does reperform deferred succeed from OnPostLateTick? (Skipped, only one tick flag)
// 22. Does reperform deferred succeed from OnPreExit?
// 23. Does reperform deferred succeed from OnPostExit?
// 24. Does perform deferred succeed from OnPerformEnd?
// 25. Does reperform deferred fail from OnPreCleanup?
// 26. Does reperform deferred fail from OnPostCleanup?
// 27. Does perform deferred succeed from OnEnableChanged?
// 28. Does perform deferred succeed from OnBlockChanged?


using FPrologue = TArray<TArray<UAct*>>;
using FBlockMap = TMap<UAct*, EActBlockType>;


void FActPerformDeferredSpec::Define() {

    Describe("PerformDeferred", [this]() {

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

        It("PerformDeferredWorks", [this]() {  // 1

            // Prerequisites
            const int32 WaitTickCount = 2;
            const int32 ExpectedPerformCount = 1;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);


            // Tick Deferr Perform Act
            {
                TStrongObjectPtr<UAct> TickAct(NewObject<UAct>(GetTransientPackage()));
                TickAct->Init(TEXT("Test Tick Act"), Theater);
                TickAct->PerformDeferred(EActTickFlags::Tick);
                FActTestUtilities::TickTheater(Theater, WaitTickCount);


                // Assertions
                TestTrue(TEXT("Deferred act did not perform after tick! Perform Count=") + FString::FromInt(TickAct->GetPerformCount()), TickAct->GetPerformCount() == ExpectedPerformCount);
            }
        });

        It("PerformDeferWithoutTheater", [this]() {  // 2

            // Prerequisites
            const int32 ExpectedPerformCount = 0;


            // Perform Act
            TStrongObjectPtr<UWaitInfiniAct> Act(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            Act->Init(TEXT("Test Act"));
            Act->PerformDeferred();


            // Assertions
            TestTrue(TEXT("Act is performing despite deferred performing without theater!"), !Act->IsPerforming());
            TestTrue(TEXT("Act performed despite missing theater! Perform Count='") + FString::FromInt(Act->GetPerformCount()) + TEXT("'"), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformDeferredDoesNotImmediatelyPerform", [this]() {  // 3

            // Prerequisites
            const int32 ExpectedPerformCount = 0;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->Init(TEXT("Test Act"), Theater);
            Act->PerformDeferred(EActTickFlags::Tick);


            // Assertions
            TestTrue(TEXT("Act performed immediately despite being deferred! Perform Count=") + FString::FromInt(Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformsOnceWhenDeferredTwice", [this]() {  // 4

            // Prerequisites
            const int32 WaitTickCount = 2;
            const int32 ExpectedPerformCount = 1;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);


            // Tick Deferred Perform
            int32 TickDeferredCount = 0;
            {
                TStrongObjectPtr<UReperformableInfiAct> Act(NewObject<UReperformableInfiAct>(GetTransientPackage()));
                Act->Init(TEXT("Test Act"), Theater);
                Act->PerformDeferred(EActTickFlags::Tick);
                Act->PerformDeferred(EActTickFlags::Tick);
                FActTestUtilities::TickTheater(Theater, WaitTickCount);

                TickDeferredCount = Act->GetPerformCount();
            }


            // Assertions
            TestTrue(TEXT("Act did not perform once despite being deferred twice! Count=") + FString::FromInt(TickDeferredCount), TickDeferredCount == ExpectedPerformCount);
        });

        It("PerformDeferredWithNoneFlagDoesNothing", [this]() {  // 6

            // Prerequisites
            const int32 WaitTickCount = 2;
            const int32 ExpectedPerformCount = 0;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->Init(TEXT("Test Act"), Theater);
            Act->PerformDeferred(EActTickFlags::None);
            FActTestUtilities::TickTheater(Theater, WaitTickCount);


            // Assertions
            TestTrue(TEXT("Act performed despite tick flag being none!"), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("CancelPerformDeferredWorks", [this]() {  // 7

            // Prerequisites
            const int32 WaitTickCount = 2;
            const int32 ExpectedPerformCount = 0;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);


            // Tick deferred perform cancelled
            {
                TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
                Act->Init(TEXT("Tick Act"), Theater);
                Act->PerformDeferred(EActTickFlags::Tick);
                Act->CancelPerformDeferred();

                FActTestUtilities::TickTheater(Theater, WaitTickCount);


                // Assertions
                TestTrue(TEXT("Tick: Act performed despite deferred perform being cancelled! Perform Count=") + FString::FromInt(Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
            }
        });

        It("PerformDeferredFromOnPreSetup", [this]() {  // 8

            // Prerequisites
            const int32 WaitTickCount = 2;
            const int32 ExpectedPerformCount = 1;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->OnPreSetup.AddLambda([&](UAct* A) { A->PerformDeferred(); });
            Act->Init(TEXT("Test Act"), Theater);

            FActTestUtilities::TickTheater(Theater, WaitTickCount);


            // Assertions
            TestTrue(TEXT("Act did not perform deferred from OnPreSetup! Perform Count=") + FString::FromInt(Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformDeferredFromOnPostSetup", [this]() {  // 9

            // Prerequisites
            const int32 WaitTickCount = 2;
            const int32 ExpectedPerformCount = 1;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->OnPostSetup.AddLambda([&](UAct* A) { A->PerformDeferred(); });
            Act->Init(TEXT("Test Act"), Theater);

            FActTestUtilities::TickTheater(Theater, WaitTickCount);


            // Assertions
            TestTrue(TEXT("Act did not perform deferred from OnPostSetup! Perform Count=") + FString::FromInt(Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformDeferredFromOnPerformStart", [this]() {  // 10

            // Prerequisites
            const int32 ReperformLimit = 2;
            const int32 ExpectedPerformCount = 3;
            const int32 WaitTickCount = 3;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->OnPerformStart.AddLambda([&](UAct* A) {
                if (Act->GetPerformCount() <= ReperformLimit) {
                    A->PerformDeferred();
                }
            });
            Act->Init(TEXT("Test Act"), Theater);
            Act->Perform();

            FActTestUtilities::TickTheater(Theater, WaitTickCount);


            // Assertions
            TestTrue(TEXT("Act did not reperform deferred thrice from OnPerformStart! Perform Count=") + FString::FromInt(Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformDeferredFromOnPrePrologue", [this]() {  // 11

            // Prerequisites
            const int32 ReperformLimit = 2;
            const int32 ExpectedPerformCount = 3;
            const int32 WaitTickCount = 3;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);


            // Prologue act so the prologue signal actually fires
            TStrongObjectPtr<UReperformableAct> PrologueAct(NewObject<UReperformableAct>(GetTransientPackage()));
            PrologueAct->Init(TEXT("Prologue Act"));


            // Perform Act
            TStrongObjectPtr<UReperformableAct> Act(NewObject<UReperformableAct>(GetTransientPackage()));
            Act->Prologue = [&](UAct*) { return FPrologue{ TArray<UAct*>{ PrologueAct.Get() } }; };
            Act->OnPrePrologue.AddLambda([&](UAct* A) {
                if (Act->GetPerformCount() <= ReperformLimit) {
                    A->PerformDeferred();
                }
            });
            Act->Init(TEXT("Test Act"), Theater);
            Act->Perform();

            FActTestUtilities::TickTheater(Theater, WaitTickCount);


            // Assertions
            TestTrue(TEXT("Act did not reperform deferred thrice from OnPrePrologue! Perform Count=") + FString::FromInt(Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformDeferredFromOnPrologueComplete", [this]() {  // 12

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
                    Act->PerformDeferred();
                }
            });
            Act->Init(TEXT("Test Act"), Theater);
            Act->Perform();

            FActTestUtilities::TickTheater(Theater, WaitTickCount);


            // Assertions
            TestTrue(TEXT("Act did not reperform deferred thrice from OnPrologueComplete! Perform Count=") + FString::FromInt(Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformDeferredFromOnPostPrologue", [this]() {  // 13

            // Prerequisites
            const int32 ReperformLimit = 2;
            const int32 ExpectedPerformCount = 3;
            const int32 WaitTickCount = 3;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);


            // Prologue act so the prologue signal actually fires
            TStrongObjectPtr<UReperformableAct> PrologueAct(NewObject<UReperformableAct>(GetTransientPackage()));
            PrologueAct->Init(TEXT("Prologue Act"));


            // Perform Act
            TStrongObjectPtr<UReperformableAct> Act(NewObject<UReperformableAct>(GetTransientPackage()));
            Act->Prologue = [&](UAct*) { return FPrologue{ TArray<UAct*>{ PrologueAct.Get() } }; };
            Act->OnPostPrologue.AddLambda([&](UAct*) {
                if (Act->GetPerformCount() <= ReperformLimit) {
                    Act->PerformDeferred();
                }
            });
            Act->Init(TEXT("Test Act"), Theater);
            Act->Perform();

            FActTestUtilities::TickTheater(Theater, WaitTickCount);


            // Assertions
            TestTrue(TEXT("Act did not reperform deferred thrice from OnPostPrologue! Perform Count=") + FString::FromInt(Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformDeferredFromOnPreEnter", [this]() {  // 14

            // Prerequisites
            const int32 ReperformLimit = 2;
            const int32 ExpectedPerformCount = 3;
            const int32 WaitTickCount = 3;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);


            // Perform Act
            TStrongObjectPtr<UReperformableAct> Act(NewObject<UReperformableAct>(GetTransientPackage()));
            Act->OnPreEnter.AddLambda([&](UAct* A) {
                if (Act->GetPerformCount() <= ReperformLimit) {
                    A->PerformDeferred();
                }
            });
            Act->Init(TEXT("Test Act"), Theater);
            Act->Perform();

            FActTestUtilities::TickTheater(Theater, WaitTickCount);


            // Assertions
            TestTrue(TEXT("Act did not reperform deferred thrice from OnPreEnter! Perform Count=") + FString::FromInt(Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformDeferredFromOnPostEnter", [this]() {  // 15

            // Prerequisites
            const int32 ReperformLimit = 2;
            const int32 ExpectedPerformCount = 3;
            const int32 WaitTickCount = 3;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);


            // Perform Act
            TStrongObjectPtr<UReperformableAct> Act(NewObject<UReperformableAct>(GetTransientPackage()));
            Act->OnPostEnter.AddLambda([&](UAct* A) {
                if (Act->GetPerformCount() <= ReperformLimit) {
                    A->PerformDeferred();
                }
            });
            Act->Init(TEXT("Test Act"), Theater);
            Act->Perform();

            FActTestUtilities::TickTheater(Theater, WaitTickCount);


            // Assertions
            TestTrue(TEXT("Act did not reperform deferred thrice from OnPostEnter! Perform Count=") + FString::FromInt(Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformDeferredFromOnPreTick", [this]() {  // 16

            // Prerequisites
            const int32 ReperformLimit = 2;
            const int32 ExpectedPerformCount = 3;
            const int32 WaitTickCount = 3;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);


            // Perform Act
            TStrongObjectPtr<UReperformableInfiAct> Act(NewObject<UReperformableInfiAct>(GetTransientPackage()));
            Act->OverrideTickFlag = EActTickFlags::Tick;
            Act->OnPreTick.AddLambda([&](UAct* A) {
                if (Act->GetPerformCount() <= ReperformLimit) {
                    A->PerformDeferred(EActTickFlags::Tick);
                }
            });
            Act->Init(TEXT("Test Act"), Theater);
            Act->Perform();

            FActTestUtilities::TickTheater(Theater, WaitTickCount);


            // Assertions
            TestTrue(TEXT("Act did not reperform deferred thrice from OnPreTick! Perform Count=") + FString::FromInt(Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformDeferredFromOnPostTick", [this]() {  // 17

            // Prerequisites
            const int32 ReperformLimit = 2;
            const int32 ExpectedPerformCount = 3;
            const int32 WaitTickCount = 3;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);


            // Perform Act
            TStrongObjectPtr<UReperformableInfiAct> Act(NewObject<UReperformableInfiAct>(GetTransientPackage()));
            Act->OverrideTickFlag = EActTickFlags::Tick;
            Act->OnPostTick.AddLambda([&](UAct* A) {
                if (Act->GetPerformCount() <= ReperformLimit) {
                    A->PerformDeferred(EActTickFlags::Tick);
                }
            });
            Act->Init(TEXT("Test Act"), Theater);
            Act->Perform();

            FActTestUtilities::TickTheater(Theater, WaitTickCount);


            // Assertions
            TestTrue(TEXT("Act did not reperform deferred thrice from OnPostTick! Perform Count=") + FString::FromInt(Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformDeferredFromOnPreExit", [this]() {  // 22

            // Prerequisites
            const int32 ReperformLimit = 2;
            const int32 ExpectedPerformCount = 3;
            const int32 WaitTickCount = 3;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);


            // Perform Act
            TStrongObjectPtr<UReperformableAct> Act(NewObject<UReperformableAct>(GetTransientPackage()));
            Act->OnPreExit.AddLambda([&](UAct* A) {
                if (Act->GetPerformCount() <= ReperformLimit) {
                    A->PerformDeferred();
                }
            });
            Act->Init(TEXT("Test Act"), Theater);
            Act->Perform();

            FActTestUtilities::TickTheater(Theater, WaitTickCount);


            // Assertions
            TestTrue(TEXT("Act did not reperform deferred thrice from OnPreExit! Perform Count=") + FString::FromInt(Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformDeferredFromOnPostExit", [this]() {  // 23

            // Prerequisites
            const int32 ReperformLimit = 2;
            const int32 ExpectedPerformCount = 3;
            const int32 WaitTickCount = 3;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);


            // Perform Act
            TStrongObjectPtr<UReperformableAct> Act(NewObject<UReperformableAct>(GetTransientPackage()));
            Act->OnPostExit.AddLambda([&](UAct* A) {
                if (Act->GetPerformCount() <= ReperformLimit) {
                    A->PerformDeferred();
                }
            });
            Act->Init(TEXT("Test Act"), Theater);
            Act->Perform();

            FActTestUtilities::TickTheater(Theater, WaitTickCount);


            // Assertions
            TestTrue(TEXT("Act did not reperform deferred thrice from OnPostExit! Perform Count=") + FString::FromInt(Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformDeferredFromOnPerformEnd", [this]() {  // 24

            // Prerequisites
            const int32 ReperformLimit = 2;
            const int32 ExpectedPerformCount = 3;
            const int32 WaitTickCount = 3;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);


            // Perform Act
            TStrongObjectPtr<UReperformableAct> Act(NewObject<UReperformableAct>(GetTransientPackage()));
            Act->OnPerformEnd.AddLambda([&](UAct* A) {
                if (Act->GetPerformCount() <= ReperformLimit) {
                    A->PerformDeferred();
                }
            });
            Act->Init(TEXT("Test Act"), Theater);
            Act->Perform();

            FActTestUtilities::TickTheater(Theater, WaitTickCount);


            // Assertions
            TestTrue(TEXT("Act did not reperform deferred thrice from OnPerformEnd! Perform Count=") + FString::FromInt(Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformDeferredFromOnPreCleanup", [this]() {  // 25

            // Prerequisites
            const int32 WaitTickCount = 2;
            const int32 ExpectedPerformCount = 0;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);


            // Perform Act
            TStrongObjectPtr<UReperformableAct> Act(NewObject<UReperformableAct>(GetTransientPackage()));
            Act->OnPreCleanup.AddLambda([&](UAct* A) { A->PerformDeferred(); });
            Act->Init(TEXT("Test Act"), Theater);
            Act->Deinit();

            FActTestUtilities::TickTheater(Theater, WaitTickCount);


            // Assertions
            TestTrue(TEXT("Act performed from OnPreCleanup! Perform Count=") + FString::FromInt(Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformDeferredFromOnPostCleanup", [this]() {  // 26

            // Prerequisites
            const int32 WaitTickCount = 2;
            const int32 ExpectedPerformCount = 0;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);


            // Perform Act
            TStrongObjectPtr<UReperformableAct> Act(NewObject<UReperformableAct>(GetTransientPackage()));
            Act->OnPostCleanup.AddLambda([&](UAct* A) { A->PerformDeferred(); });
            Act->Init(TEXT("Test Act"), Theater);
            Act->Deinit();

            FActTestUtilities::TickTheater(Theater, WaitTickCount);


            // Assertions
            TestTrue(TEXT("Act performed from OnPostCleanup! Perform Count=") + FString::FromInt(Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformDeferredFromOnEnableChanged", [this]() {  // 27

            // Prerequisites
            const int32 ReperformLimit = 2;
            const int32 ExpectedPerformCount = 3;
            const int32 WaitTickCount = 2;
            const int32 ToggleCount = 3;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->OnEnableChanged.AddLambda([&](UAct* A, bool) {
                if (Act->GetPerformCount() <= ReperformLimit) {
                    A->PerformDeferred();
                }
            });
            Act->Init(TEXT("Test Act"), Theater);


            // Toggle with a wait between each, so all deferred performs should happen before next toggle
            for (int32 i = 0; i < ToggleCount; i++) {
                Act->SetEnabled(false);
                FActTestUtilities::TickTheater(Theater, WaitTickCount);
                Act->SetEnabled(true);
                FActTestUtilities::TickTheater(Theater, WaitTickCount);
            }


            // Assertions
            TestTrue(TEXT("Act did not reperform deferred thrice from OnEnableChanged! Perform Count=") + FString::FromInt(Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });

        It("PerformDeferredFromOnBlockChanged", [this]() {  // 28

            // Prerequisites
            const int32 ReperformLimit = 2;
            const int32 ExpectedPerformCount = 3;
            const int32 WaitTickCount = 2;
            const int32 BlockCycleCount = 3;
            UTheater* Theater = FActTestUtilities::MakeWorldTheater(World);


            // Perform Act
            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->OnBlockChanged.AddLambda([&](UAct* A, UAct*, EActBlockType, bool) {
                if (Act->GetPerformCount() <= ReperformLimit) {
                    A->PerformDeferred();
                }
            });
            Act->Init(TEXT("Test Act"), Theater);


            TStrongObjectPtr<UReperformableAct> Blocker(NewObject<UReperformableAct>(GetTransientPackage()));
            Blocker->Init(TEXT("Blocker Act"));
            Blocker->Block = [&](UAct*) { return FBlockMap{ { Act.Get(), EActBlockType::Persistent } }; };


            // Toggle with a wait between each, so all deferred performs should happen before next toggle
            for (int32 i = 0; i < BlockCycleCount; i++) {
                Blocker->Perform();
                FActTestUtilities::TickTheater(Theater, WaitTickCount);
                Blocker->Abort();
                FActTestUtilities::TickTheater(Theater, WaitTickCount);
            }


            // Assertions
            TestTrue(TEXT("Act did not reperform deferred thrice from OnBlockChanged! Perform Count=") + FString::FromInt(Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
        });
    });
}
