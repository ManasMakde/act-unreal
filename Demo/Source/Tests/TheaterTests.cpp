#include "TheaterTests.h"
#include "UObject/StrongObjectPtr.h"
#include "Algo/AllOf.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Components/ActorComponent.h"
#include "Act.h"
#include "Theater.h"
#include "ActTestUtilities.h"


// 1. Is "enable changed" delegate broadcasted with correct arguments when enabled/disabled?
// 2. Is "enable changed" delegate not broadcasted when reassigning same value?
// 3. Is "enable changed" delegate broadcasted when component is disabled/enabled? (Game object skipped, no unreal equivalent)

// 4. Is "act status change" delegate broadcasted with correct arguments on every status change?
// 5. Is "act status change" delegate not broadcasted for acts without theater?

// 6. Does PerformAll() perform all acts exactly once?
// 7. Does PerformAll() not perform all when theater is disabled?
// 8. Does PerformAll() not perform acts that are disabled, blocked or when theater is disabled?

// 9. Does RetryAll() retry performing acts and perform non performing acts?
// 10. Does RetryAll() not retry acts when theater is disabled?

// 11. Does AbortAll() abort all performing acts with "Interrupted" outcome?
// 12. Does AbortAll() not affect acts of another theater?
// 13. Can all acts perform again after AbortAll()?

// 14. Does SetEnabled() change IsEnabled()?
// 15. Does SetEnabled(false) abort all performing acts?
// 16. Does SetEnabled(false) cancel all deferred performs, retries and aborts?
// 17. Can acts perform again after SetEnabled(true)?

// 18. Does HasAct() return true only for acts added to the theater (false after Deinit(), other theater, null)?

// 19. Does IsEnabled() return false when SetEnabled(false) or component disabled? (Game object skipped, no unreal equivalent)

// 20. Does AreAnyPerforming() return correct state (none, some, all, after finish)?
// 21. Does GetAllPerformingActs() return only performing acts?
// 22. Does GetAllActs() return all acts assigned to theater and drop them after Deinit()?

// 23. Does disabling component or destroying theater abort all acts and cancel deferred operations? (Game object skipped, no unreal equivalent)
// 24. Do acts tick on matching update (Tick) and stop after finish? (Physics tick & late tick skipped, only one tick flag)


using FBlockMap = TMap<UAct*, EActBlockType>;


void FTheaterSpec::Define() {

    Describe("Theater", [this]() {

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

        It("EnabledChanged", [this]() {  // 1

            // Prerequisites
            const int32 ExpectedCount = 2;
            TArray<UTheater*> ReceivedTheaters;
            TArray<bool> ReceivedStates;


            // Setup theater
            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();
            Theater->OnEnableChanged.AddLambda([&](UTheater* T, bool bNewIsEnabled) {
                ReceivedTheaters.Add(T);
                ReceivedStates.Add(bNewIsEnabled);
            });


            // Disable then enable
            Theater->SetEnabled(false);
            Theater->SetEnabled(true);


            // Assertions
            TestTrue(TEXT("OnEnableChanged not invoked exactly ") + FString::FromInt(ExpectedCount) + TEXT(" times! Count=") + FString::FromInt(ReceivedStates.Num()), ReceivedStates.Num() == ExpectedCount);
            TestTrue(TEXT("OnEnableChanged first argument is invalid!"), Algo::AllOf(ReceivedTheaters, [&](UTheater* T) { return T == Theater; }));
            TestTrue(TEXT("OnEnableChanged second argument is not false on disable!"), ReceivedStates.IsValidIndex(0) && !ReceivedStates[0]);
            TestTrue(TEXT("OnEnableChanged second argument is not true on enable!"), ReceivedStates.IsValidIndex(1) && ReceivedStates[1]);
        });

        It("EnabledChangedNotOnSameValue", [this]() {  // 2

            // Prerequisites
            int32 InvokeCount = 0;
            const int32 ExpectedCountAfterFirstChange = 1;


            // Setup theater
            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();
            Theater->OnEnableChanged.AddLambda([&](UTheater*, bool) { InvokeCount++; });


            // Reassign enabled value
            Theater->SetEnabled(true);
            const int32 CountAfterSameEnable = InvokeCount;


            // Disable twice
            Theater->SetEnabled(false);
            Theater->SetEnabled(false);


            // Assertions
            TestTrue(TEXT("OnEnableChanged invoked despite reassigning same value! Count=") + FString::FromInt(CountAfterSameEnable), CountAfterSameEnable == 0);
            TestTrue(TEXT("OnEnableChanged invoked again despite disabling twice! Count=") + FString::FromInt(InvokeCount), InvokeCount == ExpectedCountAfterFirstChange);
        });

        It("EnabledChangedOnComponentOrGameObject", [this]() {  // 3

            // Prerequisites
            const TArray<bool> ExpectedStates = { false, true };
            TArray<bool> ReceivedStates;


            // Setup theater
            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();
            Theater->OnEnableChanged.AddLambda([&](UTheater*, bool bNewIsEnabled) { ReceivedStates.Add(bNewIsEnabled); });


            // Toggle component
            TheaterComp->Deactivate();
            TheaterComp->Activate();


            // Assertions
            TestTrue(TEXT("OnEnableChanged states invalid! Received count=") + FString::FromInt(ReceivedStates.Num()), ReceivedStates == ExpectedStates);
        });



        It("ActStatusChange", [this]() {  // 4

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            const TArray<EActStatus> ExpectedStatuses = {
                EActStatus::Prologuing,
                EActStatus::Entering,
                EActStatus::Exiting,
                EActStatus::Concluding,
                EActStatus::None
            };
            TArray<UTheater*> ReceivedTheaters;
            TArray<UAct*> ReceivedActs;
            TArray<EActStatus> ReceivedStatuses;


            // Setup theater and act, Subscribed after init
            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();
            TStrongObjectPtr<UManualFinishAct> Act(NewObject<UManualFinishAct>(GetTransientPackage()));
            Act->Init(ActName, Theater);
            Theater->OnActStatusChange.AddLambda([&](UTheater* T, UAct* A) {
                ReceivedTheaters.Add(T);
                ReceivedActs.Add(A);
                ReceivedStatuses.Add(A->GetStatus());
            });


            // Perform and finish
            Act->Perform();
            Act->ManualFinish();


            // Assertions
            const auto StatusToString = [](EActStatus S) { return FActTestUtilities::ToString(S); };
            TestTrue(TEXT("OnActStatusChange statuses invalid! Received='") + FString::JoinBy(ReceivedStatuses, TEXT(","), StatusToString) + TEXT("'  Expected='") + FString::JoinBy(ExpectedStatuses, TEXT(","), StatusToString) + TEXT("'"), ReceivedStatuses == ExpectedStatuses);
            TestTrue(TEXT("OnActStatusChange first argument is invalid!"), Algo::AllOf(ReceivedTheaters, [&](UTheater* T) { return T == Theater; }));
            TestTrue(TEXT("OnActStatusChange second argument is invalid!"), Algo::AllOf(ReceivedActs, [&](UAct* A) { return A == Act.Get(); }));
        });

        It("ActStatusChangeNotForActsWithoutTheater", [this]() {  // 5

            // Prerequisites
            const FString ActName = TEXT("Test Act");
            int32 InvokeCount = 0;


            // Setup theater and act without theater
            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();
            Theater->OnActStatusChange.AddLambda([&](UTheater*, UAct*) { InvokeCount++; });

            TStrongObjectPtr<UManualFinishAct> Act(NewObject<UManualFinishAct>(GetTransientPackage()));
            Act->Init(ActName);


            // Perform and finish
            Act->Perform();
            Act->ManualFinish();


            // Assertions
            TestTrue(TEXT("OnActStatusChange invoked for act without theater! Count=") + FString::FromInt(InvokeCount), InvokeCount == 0);
        });



        It("PerformAllPerformsAllOnce", [this]() {  // 6

            // Prerequisites
            const FString ActNamePrefix = TEXT("Test Act ");
            const int32 ActCount = 3;
            const int32 ExpectedPerformCount = 1;


            // Setup theater and acts
            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();
            TArray<TStrongObjectPtr<UAct>> Acts;
            for (int32 i = 0; i < ActCount; i++) {
                TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
                Act->Init(ActNamePrefix + FString::FromInt(i), Theater);
                Acts.Add(Act);
            }


            // Perform all
            Theater->PerformAll();


            // Assertions
            for (const TStrongObjectPtr<UAct>& Act : Acts) {
                TestTrue(Act->GetName() + TEXT(" did not perform exactly once! Perform Count=") + FString::FromInt(Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
            }
        });

        It("PerformAllNotWhenTheaterDisabled", [this]() {  // 7

            // Prerequisites
            const FString ActNamePrefix = TEXT("Test Act ");
            const int32 ActCount = 3;
            const int32 ExpectedPerformCount = 0;


            // Setup disabled theater and acts
            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();
            TArray<TStrongObjectPtr<UAct>> Acts;
            for (int32 i = 0; i < ActCount; i++) {
                TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
                Act->Init(ActNamePrefix + FString::FromInt(i), Theater);
                Acts.Add(Act);
            }
            Theater->SetEnabled(false);


            // Perform all
            Theater->PerformAll();


            // Assertions
            for (const TStrongObjectPtr<UAct>& Act : Acts) {
                TestTrue(Act->GetName() + TEXT(" performed despite theater being disabled! Perform Count=") + FString::FromInt(Act->GetPerformCount()), Act->GetPerformCount() == ExpectedPerformCount);
            }
        });

        It("PerformAllSkipsDisabledAndBlockedActs", [this]() {  // 8

            // Prerequisites
            const int32 ExpectedPerformCount = 1;
            const int32 ExpectedSkippedCount = 0;


            // Setup theater and acts
            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();

            TStrongObjectPtr<UAct> NormalAct(NewObject<UAct>(GetTransientPackage()));
            NormalAct->Init(TEXT("Normal Act"), Theater);

            TStrongObjectPtr<UAct> DisabledAct(NewObject<UAct>(GetTransientPackage()));
            DisabledAct->Init(TEXT("Disabled Act"), Theater);
            DisabledAct->SetEnabled(false);

            TStrongObjectPtr<UAct> BlockedAct(NewObject<UAct>(GetTransientPackage()));
            BlockedAct->Init(TEXT("Blocked Act"), Theater);

            TStrongObjectPtr<UWaitInfiniAct> BlockerAct(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            BlockerAct->Init(TEXT("Blocker Act"));
            BlockerAct->Block = [&](UAct*) { return FBlockMap{ { BlockedAct.Get(), EActBlockType::Persistent } }; };
            BlockerAct->Perform();


            // Perform all
            Theater->PerformAll();


            // Assertions
            TestTrue(TEXT("Blocked act is not blocked!"), BlockedAct->IsBlocked());
            TestTrue(TEXT("Normal act did not perform exactly once! Perform Count=") + FString::FromInt(NormalAct->GetPerformCount()), NormalAct->GetPerformCount() == ExpectedPerformCount);
            TestTrue(TEXT("Disabled act performed! Perform Count=") + FString::FromInt(DisabledAct->GetPerformCount()), DisabledAct->GetPerformCount() == ExpectedSkippedCount);
            TestTrue(TEXT("Blocked act performed! Perform Count=") + FString::FromInt(BlockedAct->GetPerformCount()), BlockedAct->GetPerformCount() == ExpectedSkippedCount);
        });



        It("RetryAllRetriesAndPerforms", [this]() {  // 9

            // Prerequisites
            const int32 ExpectedRetriedCount = 2;
            const int32 ExpectedPerformedCount = 1;


            // Setup theater and acts
            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();

            TStrongObjectPtr<UWaitInfiniAct> PerformingAct(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            PerformingAct->Init(TEXT("Performing Act"), Theater);
            PerformingAct->Perform();

            TStrongObjectPtr<UAct> IdleAct(NewObject<UAct>(GetTransientPackage()));
            IdleAct->Init(TEXT("Idle Act"), Theater);


            // Retry all
            Theater->RetryAll();


            // Assertions
            TestTrue(TEXT("Performing act did not retry! Perform Count=") + FString::FromInt(PerformingAct->GetPerformCount()), PerformingAct->GetPerformCount() == ExpectedRetriedCount);
            TestTrue(TEXT("Performing act did not re enter after retrying! Status=") + FActTestUtilities::ToString(PerformingAct->GetStatus()), PerformingAct->GetStatus() == EActStatus::Entering);
            TestTrue(TEXT("Idle act did not perform on RetryAll()! Perform Count=") + FString::FromInt(IdleAct->GetPerformCount()), IdleAct->GetPerformCount() == ExpectedPerformedCount);
        });

        It("RetryAllNotWhenTheaterDisabled", [this]() {  // 10

            // Prerequisites
            const int32 ExpectedPerformingCount = 1;
            const int32 ExpectedIdleCount = 0;


            // Setup theater and acts
            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();

            TStrongObjectPtr<UWaitInfiniAct> PerformingAct(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            PerformingAct->Init(TEXT("Performing Act"), Theater);
            PerformingAct->Perform();

            TStrongObjectPtr<UAct> IdleAct(NewObject<UAct>(GetTransientPackage()));
            IdleAct->Init(TEXT("Idle Act"), Theater);


            // Disable theater then retry all
            Theater->SetEnabled(false);
            Theater->RetryAll();


            // Assertions
            TestTrue(TEXT("Performing act retried despite theater being disabled! Perform Count=") + FString::FromInt(PerformingAct->GetPerformCount()), PerformingAct->GetPerformCount() == ExpectedPerformingCount);
            TestFalse(TEXT("Performing act is still performing despite theater being disabled!"), PerformingAct->IsPerforming());
            TestTrue(TEXT("Idle act performed despite theater being disabled! Perform Count=") + FString::FromInt(IdleAct->GetPerformCount()), IdleAct->GetPerformCount() == ExpectedIdleCount);
        });



        It("AbortAllInterruptsAllActs", [this]() {  // 11

            // Prerequisites
            const FString ActNamePrefix = TEXT("Test Act ");
            const int32 ActCount = 3;


            // Setup theater and perform acts
            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();
            TArray<TStrongObjectPtr<UWaitInfiniAct>> Acts;
            for (int32 i = 0; i < ActCount; i++) {
                TStrongObjectPtr<UWaitInfiniAct> Act(NewObject<UWaitInfiniAct>(GetTransientPackage()));
                Act->Init(ActNamePrefix + FString::FromInt(i), Theater);
                Act->Perform();
                Acts.Add(Act);
            }


            // Abort all
            Theater->AbortAll();


            // Assertions
            for (const TStrongObjectPtr<UWaitInfiniAct>& Act : Acts) {
                TestFalse(Act->GetName() + TEXT(" still performing despite AbortAll()!"), Act->IsPerforming());
                TestTrue(Act->GetName() + TEXT(" outcome is not 'Interrupted'! Outcome=") + FActTestUtilities::ToString(Act->GetOutcome()), Act->GetOutcome() == EActOutcome::Interrupted);
            }
        });

        It("AbortAllNotAffectOtherTheater", [this]() {  // 12

            // Setup theaters and perform acts
            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();

            AActor* OtherTheaterOwner = World->SpawnActor<AActor>();
            UTheater* OtherTheater = NewObject<UTheater>(OtherTheaterOwner);
            OtherTheaterOwner->AddInstanceComponent(OtherTheater);
            OtherTheater->RegisterComponent();
            UActorComponent* OtherTheaterComp = OtherTheater;
            OtherTheaterComp->Activate();

            TStrongObjectPtr<UWaitInfiniAct> Act(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            Act->Init(TEXT("Test Act"), Theater);
            Act->Perform();

            TStrongObjectPtr<UWaitInfiniAct> OtherAct(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            OtherAct->Init(TEXT("Other Test Act"), OtherTheater);
            OtherAct->Perform();


            // Abort all on first theater
            Theater->AbortAll();


            // Assertions
            TestFalse(TEXT("Act still performing despite AbortAll()!"), Act->IsPerforming());
            TestTrue(TEXT("Act of other theater aborted by AbortAll()!"), OtherAct->IsPerforming());
        });

        It("PerformAfterAbortAll", [this]() {  // 13

            // Prerequisites
            const FString ActNamePrefix = TEXT("Test Act ");
            const int32 ActCount = 3;


            // Setup theater and perform acts
            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();
            TArray<TStrongObjectPtr<UWaitInfiniAct>> Acts;
            for (int32 i = 0; i < ActCount; i++) {
                TStrongObjectPtr<UWaitInfiniAct> Act(NewObject<UWaitInfiniAct>(GetTransientPackage()));
                Act->Init(ActNamePrefix + FString::FromInt(i), Theater);
                Act->Perform();
                Acts.Add(Act);
            }


            // Abort all then reperform
            Theater->AbortAll();
            for (const TStrongObjectPtr<UWaitInfiniAct>& Act : Acts) {
                Act->Perform();
            }


            // Assertions
            for (const TStrongObjectPtr<UWaitInfiniAct>& Act : Acts) {
                TestTrue(Act->GetName() + TEXT(" did not perform after AbortAll()!"), Act->IsPerforming());
            }
        });



        It("SetEnabledChangesIsEnabled", [this]() {  // 14

            // Toggle enabled
            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();

            const bool bIsEnabledByDefault = Theater->IsEnabled();
            Theater->SetEnabled(false);
            const bool bIsEnabledAfterDisable = Theater->IsEnabled();
            Theater->SetEnabled(true);
            const bool bIsEnabledAfterEnable = Theater->IsEnabled();


            // Assertions
            TestTrue(TEXT("IsEnabled() false despite theater being enabled by default!"), bIsEnabledByDefault);
            TestFalse(TEXT("IsEnabled() true despite SetEnabled(false)!"), bIsEnabledAfterDisable);
            TestTrue(TEXT("IsEnabled() false despite SetEnabled(true)!"), bIsEnabledAfterEnable);
        });

        It("SetEnabledFalseAbortsAllActs", [this]() {  // 15

            // Prerequisites
            const FString ActNamePrefix = TEXT("Test Act ");
            const int32 ActCount = 3;


            // Setup theater and perform acts
            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();
            TArray<TStrongObjectPtr<UWaitInfiniAct>> Acts;
            for (int32 i = 0; i < ActCount; i++) {
                TStrongObjectPtr<UWaitInfiniAct> Act(NewObject<UWaitInfiniAct>(GetTransientPackage()));
                Act->Init(ActNamePrefix + FString::FromInt(i), Theater);
                Act->Perform();
                Acts.Add(Act);
            }


            // Disable theater
            Theater->SetEnabled(false);


            // Assertions
            for (const TStrongObjectPtr<UWaitInfiniAct>& Act : Acts) {
                TestFalse(Act->GetName() + TEXT(" still performing despite theater being disabled!"), Act->IsPerforming());
                TestTrue(Act->GetName() + TEXT(" outcome is not 'Interrupted'! Outcome=") + FActTestUtilities::ToString(Act->GetOutcome()), Act->GetOutcome() == EActOutcome::Interrupted);
            }
        });

        It("SetEnabledFalseCancelsDeferred", [this]() {  // 16

            // Prerequisites
            const float TickDeltaTime = 0.016f;
            const EActTickFlags AllFlags = EActTickFlags::Tick;
            const int32 ExpectedPerformDeferCount = 0;
            const int32 ExpectedRetryDeferCount = 2;


            // Setup theater and acts
            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();

            TStrongObjectPtr<UAct> PerformDeferAct(NewObject<UAct>(GetTransientPackage()));
            PerformDeferAct->Init(TEXT("Perform Defer Act"), Theater);

            TStrongObjectPtr<UWaitInfiniAct> RetryDeferAct(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            RetryDeferAct->Init(TEXT("Retry Defer Act"), Theater);
            RetryDeferAct->Perform();

            TStrongObjectPtr<UWaitInfiniAct> AbortDeferAct(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            AbortDeferAct->Init(TEXT("Abort Defer Act"), Theater);
            AbortDeferAct->Perform();


            // Defer operations then disable and enable theater
            PerformDeferAct->PerformDeferred(AllFlags);
            RetryDeferAct->RetryDeferred(AllFlags);
            AbortDeferAct->AbortDeferred(AllFlags);

            Theater->SetEnabled(false);
            Theater->SetEnabled(true);


            // Reperform so leftover deferred operations would be visible
            RetryDeferAct->Perform();
            AbortDeferAct->Perform();

            TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);


            // Assertions
            TestTrue(TEXT("Deferred perform fired despite theater being disabled! Perform Count=") + FString::FromInt(PerformDeferAct->GetPerformCount()), PerformDeferAct->GetPerformCount() == ExpectedPerformDeferCount);
            TestTrue(TEXT("Deferred retry fired despite theater being disabled! Perform Count=") + FString::FromInt(RetryDeferAct->GetPerformCount()), RetryDeferAct->GetPerformCount() == ExpectedRetryDeferCount);
            TestTrue(TEXT("Deferred abort fired despite theater being disabled!"), AbortDeferAct->IsPerforming());
        });

        It("PerformAfterSetEnabledTrue", [this]() {  // 17

            // Setup theater and act
            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();
            TStrongObjectPtr<UWaitInfiniAct> Act(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            Act->Init(TEXT("Test Act"), Theater);


            // Perform while disabled then enabled
            Theater->SetEnabled(false);
            Act->Perform();
            const bool bPerformingWhileDisabled = Act->IsPerforming();

            Theater->SetEnabled(true);
            Act->Perform();


            // Assertions
            TestFalse(TEXT("Act performed while theater was disabled!"), bPerformingWhileDisabled);
            TestTrue(TEXT("Act did not perform after theater was enabled again!"), Act->IsPerforming());
        });



        It("HasActValid", [this]() {  // 18

            // Setup theaters and acts
            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();

            AActor* OtherTheaterOwner = World->SpawnActor<AActor>();
            UTheater* OtherTheater = NewObject<UTheater>(OtherTheaterOwner);
            OtherTheaterOwner->AddInstanceComponent(OtherTheater);
            OtherTheater->RegisterComponent();
            UActorComponent* OtherTheaterComp = OtherTheater;
            OtherTheaterComp->Activate();

            TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
            Act->Init(TEXT("Test Act"), Theater);

            TStrongObjectPtr<UAct> OtherAct(NewObject<UAct>(GetTransientPackage()));
            OtherAct->Init(TEXT("Other Test Act"), OtherTheater);

            TStrongObjectPtr<UAct> NeverAddedAct(NewObject<UAct>(GetTransientPackage()));
            NeverAddedAct->Init(TEXT("Never Added Act"));


            // Check before and after deinit
            const bool bHasActBeforeDeinit = Theater->HasAct(Act.Get());
            Act->Deinit();
            const bool bHasActAfterDeinit = Theater->HasAct(Act.Get());


            // Assertions
            TestTrue(TEXT("HasAct() false for act added to theater!"), bHasActBeforeDeinit);
            TestFalse(TEXT("HasAct() true after Deinit()!"), bHasActAfterDeinit);
            TestFalse(TEXT("HasAct() true for act of other theater!"), Theater->HasAct(OtherAct.Get()));
            TestFalse(TEXT("HasAct() true for act without theater!"), Theater->HasAct(NeverAddedAct.Get()));
            TestFalse(TEXT("HasAct() true for null!"), Theater->HasAct(nullptr));
        });



        It("IsEnabledFalseCases", [this]() {  // 19

            // Toggle each condition one at a time
            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();

            Theater->SetEnabled(false);
            const bool bIsEnabledSetDisabled = Theater->IsEnabled();
            Theater->SetEnabled(true);
            const bool bIsEnabledSetReenabled = Theater->IsEnabled();

            TheaterComp->Deactivate();
            const bool bIsEnabledComponentDisabled = Theater->IsEnabled();
            TheaterComp->Activate();
            const bool bIsEnabledComponentReenabled = Theater->IsEnabled();


            // Assertions
            TestFalse(TEXT("IsEnabled() true despite SetEnabled(false)!"), bIsEnabledSetDisabled);
            TestTrue(TEXT("IsEnabled() false after SetEnabled(true)!"), bIsEnabledSetReenabled);
            TestFalse(TEXT("IsEnabled() true despite component being disabled!"), bIsEnabledComponentDisabled);
            TestTrue(TEXT("IsEnabled() false after component was enabled again!"), bIsEnabledComponentReenabled);
        });



        It("AreAnyPerformingValid", [this]() {  // 20

            // Setup theater and acts
            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();

            TStrongObjectPtr<UWaitInfiniAct> ActA(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            ActA->Init(TEXT("Test Act A"), Theater);

            TStrongObjectPtr<UManualFinishAct> ActB(NewObject<UManualFinishAct>(GetTransientPackage()));
            ActB->Init(TEXT("Test Act B"), Theater);


            // Check at every stage
            const bool bAnyWhenNone = Theater->AreAnyPerforming();

            ActA->Perform();
            const bool bAnyWhenSome = Theater->AreAnyPerforming();

            ActB->Perform();
            const bool bAnyWhenAll = Theater->AreAnyPerforming();

            ActA->Abort();
            ActB->ManualFinish();
            const bool bAnyAfterFinish = Theater->AreAnyPerforming();


            // Assertions
            TestFalse(TEXT("AreAnyPerforming() true despite no acts performing!"), bAnyWhenNone);
            TestTrue(TEXT("AreAnyPerforming() false despite one act performing!"), bAnyWhenSome);
            TestTrue(TEXT("AreAnyPerforming() false despite all acts performing!"), bAnyWhenAll);
            TestFalse(TEXT("AreAnyPerforming() true after all acts finished!"), bAnyAfterFinish);
        });

        It("GetAllPerformingActsValid", [this]() {  // 21

            // Prerequisites
            const int32 ExpectedPerformingCount = 2;
            const int32 ExpectedCountAfterAbort = 1;


            // Setup theater and acts
            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();

            TStrongObjectPtr<UWaitInfiniAct> ActA(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            ActA->Init(TEXT("Test Act A"), Theater);
            ActA->Perform();

            TStrongObjectPtr<UWaitInfiniAct> ActB(NewObject<UWaitInfiniAct>(GetTransientPackage()));
            ActB->Init(TEXT("Test Act B"), Theater);
            ActB->Perform();

            TStrongObjectPtr<UAct> IdleAct(NewObject<UAct>(GetTransientPackage()));
            IdleAct->Init(TEXT("Idle Act"), Theater);


            // Check before and after abort
            const TSet<UAct*> PerformingActs = Theater->GetAllPerformingActs();
            ActA->Abort();
            const TSet<UAct*> PerformingActsAfterAbort = Theater->GetAllPerformingActs();


            // Assertions
            TestTrue(TEXT("GetAllPerformingActs() does not contain Act A!"), PerformingActs.Contains(ActA.Get()));
            TestTrue(TEXT("GetAllPerformingActs() does not contain Act B!"), PerformingActs.Contains(ActB.Get()));
            TestFalse(TEXT("GetAllPerformingActs() contains idle act!"), PerformingActs.Contains(IdleAct.Get()));
            TestTrue(TEXT("GetAllPerformingActs() returned incorrect count! Count=") + FString::FromInt(PerformingActs.Num()), PerformingActs.Num() == ExpectedPerformingCount);
            TestTrue(TEXT("GetAllPerformingActs() invalid after abort! Count=") + FString::FromInt(PerformingActsAfterAbort.Num()), PerformingActsAfterAbort.Num() == ExpectedCountAfterAbort && PerformingActsAfterAbort.Contains(ActB.Get()));
        });

        It("GetAllActsValid", [this]() {  // 22

            // Prerequisites
            const FString ActNamePrefix = TEXT("Test Act ");
            const int32 ActCount = 3;


            // Setup theater and acts
            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();
            TArray<TStrongObjectPtr<UAct>> Acts;
            for (int32 i = 0; i < ActCount; i++) {
                TStrongObjectPtr<UAct> Act(NewObject<UAct>(GetTransientPackage()));
                Act->Init(ActNamePrefix + FString::FromInt(i), Theater);
                Acts.Add(Act);
            }


            // Check before and after deinit
            const TSet<UAct*> AllActs = Theater->GetAllActs();
            TStrongObjectPtr<UAct> DeinitAct = Acts[0];
            DeinitAct->Deinit();
            const TSet<UAct*> AllActsAfterDeinit = Theater->GetAllActs();


            // Assertions
            for (const TStrongObjectPtr<UAct>& Act : Acts) {
                TestTrue(TEXT("GetAllActs() does not contain ") + Act->GetName() + TEXT("!"), AllActs.Contains(Act.Get()));
            }
            TestTrue(TEXT("GetAllActs() returned incorrect count! Count=") + FString::FromInt(AllActs.Num()), AllActs.Num() == ActCount);
            TestFalse(TEXT("GetAllActs() still contains act after Deinit()!"), AllActsAfterDeinit.Contains(DeinitAct.Get()));
            TestTrue(TEXT("GetAllActs() returned incorrect count after Deinit()! Count=") + FString::FromInt(AllActsAfterDeinit.Num()), AllActsAfterDeinit.Num() == ActCount - 1);
        });



        It("LifecycleAbortsAllAndCancelsDeferred", [this]() {  // 23

            // Prerequisites
            const float TickDeltaTime = 0.016f;
            const EActTickFlags AllFlags = EActTickFlags::Tick;
            const int32 ExpectedPerformDeferCount = 0;


            // Component disabled
            {
                AActor* TheaterOwner = World->SpawnActor<AActor>();
                UTheater* Theater = NewObject<UTheater>(TheaterOwner);
                TheaterOwner->AddInstanceComponent(Theater);
                Theater->RegisterComponent();
                UActorComponent* TheaterComp = Theater;
                TheaterComp->Activate();

                TStrongObjectPtr<UWaitInfiniAct> Act(NewObject<UWaitInfiniAct>(GetTransientPackage()));
                Act->Init(TEXT("Component Act"), Theater);
                Act->Perform();
                Act->AbortDeferred(AllFlags);

                TStrongObjectPtr<UAct> DeferAct(NewObject<UAct>(GetTransientPackage()));
                DeferAct->Init(TEXT("Component Defer Act"), Theater);
                DeferAct->PerformDeferred(AllFlags);

                TheaterComp->Deactivate();
                const bool bPerformingAfterDisable = Act->IsPerforming();
                TheaterComp->Activate();

                Act->Perform();

                TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);


                // Assertions
                TestFalse(TEXT("Component: Act still performing after component disabled!"), bPerformingAfterDisable);
                TestTrue(TEXT("Component: Deferred abort fired after component disabled!"), Act->IsPerforming());
                TestTrue(TEXT("Component: Deferred perform fired after component disabled! Perform Count=") + FString::FromInt(DeferAct->GetPerformCount()), DeferAct->GetPerformCount() == ExpectedPerformDeferCount);
            }


            // Theater destroyed
            {
                AActor* TheaterOwner = World->SpawnActor<AActor>();
                UTheater* Theater = NewObject<UTheater>(TheaterOwner);
                TheaterOwner->AddInstanceComponent(Theater);
                Theater->RegisterComponent();
                UActorComponent* TheaterComp = Theater;
                TheaterComp->Activate();

                TStrongObjectPtr<UWaitInfiniAct> Act(NewObject<UWaitInfiniAct>(GetTransientPackage()));
                Act->Init(TEXT("Destroy Act"), Theater);
                Act->Perform();

                TheaterOwner->Destroy();


                // Assertions
                TestFalse(TEXT("Destroy: Act still performing after theater destroyed!"), Act->IsPerforming());
            }
        });

        It("ActsTickOnMatchingUpdates", [this]() {  // 24

            // Prerequisites
            const float TickDeltaTime = 0.016f;
            const int32 WaitFrames = 3;
            const int32 NoTickCount = 0;


            // Setup theater and acts
            AActor* TheaterOwner = World->SpawnActor<AActor>();
            UTheater* Theater = NewObject<UTheater>(TheaterOwner);
            TheaterOwner->AddInstanceComponent(Theater);
            Theater->RegisterComponent();
            UActorComponent* TheaterComp = Theater;
            TheaterComp->Activate();

            TStrongObjectPtr<UTickAct> TickAct(NewObject<UTickAct>(GetTransientPackage()));
            TickAct->Init(TEXT("Tick Act"), Theater);
            TickAct->Perform();


            // Wait for updates
            for (int32 i = 0; i < WaitFrames; i++) {
                TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);
            }


            // Assertions for matching updates
            TestTrue(TEXT("Tick act did not tick on Update!"), TickAct->GetTickCount() > NoTickCount);


            // Finish acts and store counts
            TickAct->Abort();

            const int32 TickCountAfterFinish = TickAct->GetTickCount();

            for (int32 i = 0; i < WaitFrames; i++) {
                TheaterComp->TickComponent(TickDeltaTime, LEVELTICK_All, &TheaterComp->PrimaryComponentTick);
            }


            // Assertions for finished acts
            TestTrue(TEXT("Tick act kept ticking after finish! Count=") + FString::FromInt(TickAct->GetTickCount()), TickAct->GetTickCount() == TickCountAfterFinish);
        });
    });
}
