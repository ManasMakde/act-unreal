#include "ActTestUtilities.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Components/ActorComponent.h"


// Helpers
void FActTestUtilities::AssertGroupBefore(FAutomationTestBase& Test, const TArray<FString>& Order, const TArray<FString>& BeforeGroup, const TArray<FString>& AfterGroup, const FString& Prefix) {

    const FString OrderText = FString::Join(Order, TEXT(", "));

    for (const FString& Before : BeforeGroup) {
        for (const FString& After : AfterGroup) {
            const int32 BeforeIndex = Order.Find(Before);
            const int32 AfterIndex = Order.Find(After);
            Test.TestTrue(FString::Printf(TEXT("%s%s or %s never executed! Output Order=[%s]"), *Prefix, *Before, *After, *OrderText), BeforeIndex >= 0 && AfterIndex >= 0);
            Test.TestTrue(FString::Printf(TEXT("%s%s did not execute before %s! Output Order=[%s]"), *Prefix, *Before, *After, *OrderText), BeforeIndex < AfterIndex);
        }
    }
}
FString FActTestUtilities::ToString(EActOutcome Outcome) {
    return StaticEnum<EActOutcome>()->GetNameStringByValue(static_cast<int64>(Outcome));
}
FString FActTestUtilities::ToString(EActStatus Status) {
    return StaticEnum<EActStatus>()->GetNameStringByValue(static_cast<int64>(Status));
}
FString FActTestUtilities::ToString(EActBlockType BlockType) {
    return StaticEnum<EActBlockType>()->GetNameStringByValue(static_cast<int64>(BlockType));
}
TStrongObjectPtr<UTheater> FActTestUtilities::MakeTheater() {

    TStrongObjectPtr<UTheater> Theater(NewObject<UTheater>(GetTransientPackage()));

    // Activate through base so IsEnabled() is true
    UActorComponent* Component = Theater.Get();
    Component->Activate();

    return Theater;
}
UTheater* FActTestUtilities::MakeWorldTheater(UWorld* World) {

    if (World == nullptr) {
        UE_LOG(LogTemp, Warning, TEXT("MakeWorldTheater: world is null, theater not created"));
        return nullptr;
    }

    // Owned by actor, destroyed with the world
    AActor* TheaterOwner = World->SpawnActor<AActor>();
    UTheater* Theater = NewObject<UTheater>(TheaterOwner);
    TheaterOwner->AddInstanceComponent(Theater);
    Theater->RegisterComponent();

    // Activate through base so IsEnabled() is true
    UActorComponent* Component = Theater;
    Component->Activate();

    return Theater;
}
void FActTestUtilities::TickTheater(UTheater* Theater, int32 Count, float DeltaTime) {

    if (Theater == nullptr) {
        UE_LOG(LogTemp, Warning, TEXT("TickTheater: theater is null, nothing ticked"));
        return;
    }

    // TickComponent is private on theater, call through base
    UActorComponent* Component = Theater;
    for (int32 i = 0; i < Count; i++) {
        Component->TickComponent(DeltaTime, LEVELTICK_All, &Component->PrimaryComponentTick);
    }
}


void USetupAct::Setup_Implementation() {
    CallCount++;
}


bool UCanPerformAct::CanPerform_Implementation() {
    CallCount++;
    return Super::CanPerform_Implementation();
}


EActOutcome UEnterAct::Enter_Implementation() {
    CallCount++;
    return Super::Enter_Implementation();
}


void UTickAct::Setup_Implementation() {
    TickFlags = EActTickFlags::Tick;
}
EActOutcome UTickAct::Tick_Implementation() {
    CallCount++;
    return EActOutcome::Pending;
}


void UExitAct::Exit_Implementation() {
    CallCount++;
}


void UCleanupAct::Cleanup_Implementation() {
    CallCount++;
}


EActOutcome UWaitInfiniAct::Enter_Implementation() {
    return EActOutcome::Pending;
}


void UReperformableAct::Setup_Implementation() {
    bCanReperform = true;
}


void UNonReperformableInfiAct::Setup_Implementation() {
    bCanReperform = false;
}
EActOutcome UNonReperformableInfiAct::Enter_Implementation() {
    return EActOutcome::Pending;
}


void UReperformableInfiAct::Setup_Implementation() {
    bCanReperform = true;
    TickFlags = OverrideTickFlag;
}
EActOutcome UReperformableInfiAct::Enter_Implementation() {
    return EActOutcome::Pending;
}


bool UFalseCanPerformAct::CanPerform_Implementation() {
    return false;
}
EActOutcome UFalseCanPerformAct::Enter_Implementation() {
    return EActOutcome::Pending;
}


EActOutcome UFailingAct::Enter_Implementation() {
    return EActOutcome::Failure;
}


void USingleTickAct::Setup_Implementation() {
    TickFlags = EActTickFlags::Tick;
}
EActOutcome USingleTickAct::Tick_Implementation() {
    return GetTickCount() >= 1 ? EActOutcome::Success : EActOutcome::Pending;
}


void UManualFinishAct::Setup_Implementation() {
    bCanReperform = bCanReperformOverride;
    TickFlags = OverrideTickFlags;
}
EActOutcome UManualFinishAct::Enter_Implementation() {
    return EActOutcome::Pending;
}


void UNoneTickAct::Setup_Implementation() {
    TickFlags = EActTickFlags::None;
}


void UTickWaitAct::Setup_Implementation() {
    TickFlags = EActTickFlags::Tick;
}
EActOutcome UTickWaitAct::Enter_Implementation() {
    TicksWaited = 0;
    return EActOutcome::Pending;
}
EActOutcome UTickWaitAct::Tick_Implementation() {
    TicksWaited++;
    return TicksWaited >= TicksToWait ? EActOutcome::Success : EActOutcome::Pending;
}


EActOutcome URetryAct::Enter_Implementation() {
    EnterCallCount++;
    return EnterCallCount <= RetryLimit ? EActOutcome::Retry : EActOutcome::Success;
}


EActOutcome URetryOnceThenFailAct::Enter_Implementation() {
    EnterCallCount++;
    return EnterCallCount == 1 ? EActOutcome::Retry : EActOutcome::Success;
}
bool URetryOnceThenFailAct::CanPerform_Implementation() {
    return EnterCallCount == 0;  // block retry attempt after first enter
}


void URetryingCheckAct::Setup_Implementation() {
    bCanReperform = true;
    TickFlags = EActTickFlags::Tick;
    bRetryingInSetup = IsRetrying();
}
EActOutcome URetryingCheckAct::Enter_Implementation() {
    bRetryingInEnter = IsRetrying();
    return EActOutcome::Pending;
}
EActOutcome URetryingCheckAct::Tick_Implementation() {
    bRetryingInTick = IsRetrying();
    return EActOutcome::Pending;
}
void URetryingCheckAct::Exit_Implementation() {
    bRetryingInExit = IsRetrying();
}
void URetryingCheckAct::Cleanup_Implementation() {
    bRetryingInCleanup = IsRetrying();
}


void UPerformingCheckAct::Setup_Implementation() {
    TickFlags = EActTickFlags::Tick;
    bPerformingInSetup = IsPerforming();
}
EActOutcome UPerformingCheckAct::Enter_Implementation() {
    bPerformingInEnter = IsPerforming();
    return EActOutcome::Pending;
}
EActOutcome UPerformingCheckAct::Tick_Implementation() {
    bPerformingInTick = IsPerforming();
    return EActOutcome::Pending;
}
void UPerformingCheckAct::Exit_Implementation() {
    bPerformingInExit = IsPerforming();
}
void UPerformingCheckAct::Cleanup_Implementation() {
    bPerformingInCleanup = IsPerforming();
}


void UOngoingCheckAct::Setup_Implementation() {
    TickFlags = EActTickFlags::Tick;
    bOngoingInSetup = IsOngoing();
}
EActOutcome UOngoingCheckAct::Enter_Implementation() {
    bOngoingInEnter = IsOngoing();
    return EActOutcome::Pending;
}
EActOutcome UOngoingCheckAct::Tick_Implementation() {
    bOngoingInTick = IsOngoing();
    return EActOutcome::Pending;
}
void UOngoingCheckAct::Exit_Implementation() {
    bOngoingInExit = IsOngoing();
}
void UOngoingCheckAct::Cleanup_Implementation() {
    bOngoingInCleanup = IsOngoing();
}


void UStatusCheckAct::Setup_Implementation() {
    TickFlags = EActTickFlags::Tick;
    StatusInSetup = GetStatus();
}
EActOutcome UStatusCheckAct::Enter_Implementation() {
    StatusInEnter = GetStatus();
    return EActOutcome::Pending;
}
EActOutcome UStatusCheckAct::Tick_Implementation() {
    StatusInTick = GetStatus();
    return EActOutcome::Pending;
}
void UStatusCheckAct::Exit_Implementation() {
    StatusInExit = GetStatus();
}
void UStatusCheckAct::Cleanup_Implementation() {
    StatusInCleanup = GetStatus();
}


void UPrevStatusCheckAct::Setup_Implementation() {
    TickFlags = EActTickFlags::Tick;
    PrevStatusInSetup = GetPrevStatus();
}
EActOutcome UPrevStatusCheckAct::Enter_Implementation() {
    PrevStatusInEnter = GetPrevStatus();
    return EActOutcome::Pending;
}
EActOutcome UPrevStatusCheckAct::Tick_Implementation() {
    PrevStatusInTick = GetPrevStatus();
    return EActOutcome::Pending;
}
void UPrevStatusCheckAct::Exit_Implementation() {
    PrevStatusInExit = GetPrevStatus();
}
void UPrevStatusCheckAct::Cleanup_Implementation() {
    PrevStatusInCleanup = GetPrevStatus();
}
