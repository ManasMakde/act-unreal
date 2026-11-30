// v0.5.1-alpha
//
// MIT License
//
// Copyright (c) 2025-present Manas Ravindra Makde
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.


#include "Theater.h"
#include "Act.h"


// Constructors
UTheater::UTheater() {
    PrimaryComponentTick.bCanEverTick = true;
    bAutoActivate = true;
}


// Public Methods
void UTheater::PerformAll() {

    // Copy all acts
    CopySetToList(AllActs, PerformActs);


    // Perform all acts
    while (PerformActs.Num() != 0) {
        const int32 LastIndex = PerformActs.Num() - 1;
        UAct* Act = PerformActs[LastIndex];
        PerformActs.RemoveAt(LastIndex);
        Act->Perform();
    }


    // Clear acts
    PerformActs.Reset();
}
void UTheater::RetryAll() {

    // Copy all acts
    CopySetToList(AllActs, RetryActs);


    // Retry all acts
    while (RetryActs.Num() != 0) {
        const int32 LastIndex = RetryActs.Num() - 1;
        UAct* Act = RetryActs[LastIndex];
        RetryActs.RemoveAt(LastIndex);
        Act->Retry();
    }


    // Clear acts
    RetryActs.Reset();
}
void UTheater::AbortAll() {

    // Copy all acts
    CopySetToList(AllActs, AbortActs);


    // Abort all acts
    while (AbortActs.Num() != 0) {
        const int32 LastIndex = AbortActs.Num() - 1;
        UAct* Act = AbortActs[LastIndex];
        AbortActs.RemoveAt(LastIndex);
        Act->Abort();
    }


    // Clear acts
    AbortActs.Reset();
}
void UTheater::SetEnabled(bool bNewEnabled) {

    // Return if reassigning same value
    if (bNewEnabled == bIsEnabled) {
        return;
    }


    // Assign new value
    const bool bOldIsEnabled = IsEnabled();
    bIsEnabled = bNewEnabled;


    // Return if final value not changed
    const bool bNewIsEnabled = IsEnabled();
    if (bOldIsEnabled == bNewIsEnabled) {
        return;
    }


    // Abort all if disabled
    if (!bNewIsEnabled) {
        AbortAll();
        CancelAllPerformDeferred();
        CancelAllRetryDeferred();
        CancelAllAbortDeferred();
    }


    // Broadcast
    OnEnableChanged.Broadcast(this, bNewIsEnabled);
    OnEnableChangedBP.Broadcast(this, bNewIsEnabled);
}
bool UTheater::HasAct(UAct* Act) const {
    return AllActs.Contains(Act);
}
bool UTheater::IsEnabled() const {
    return bIsEnabled && IsActive();
}
bool UTheater::AreAnyPerforming() const {
    return PerformingActs.Num() != 0;
}
TSet<UAct*> UTheater::GetAllPerformingActsBP() const {
    return TSet<UAct*>(PerformingActs);
}
TSet<UAct*> UTheater::GetAllActsBP() const {
    return TSet<UAct*>(AllActs);
}
const TSet<UAct*>& UTheater::GetAllPerformingActs() const {
    return PerformingActs;
}
const TSet<UAct*>& UTheater::GetAllActs() const {
    return AllActs;
}



// Private Staging Methods
void UTheater::AddAct(UAct* NewAct) {

    // Return if null act
    if (NewAct == nullptr) {
        return;
    }

    AllActs.Add(NewAct);
}
void UTheater::RemoveAct(UAct* OldAct) {

    // Return if null act
    if (OldAct == nullptr) {
        return;
    }


    // Unstage everything
    UnstageTick(OldAct);
    CancelPerformDeferred(OldAct);
    CancelRetryDeferred(OldAct);
    CancelAbortDeferred(OldAct);
    PerformingActs.Remove(OldAct);
    PerformActs.Remove(OldAct);
    RetryActs.Remove(OldAct);
    AbortActs.Remove(OldAct);
    AllActs.Remove(OldAct);
}
void UTheater::ActStatusChange(UAct* Act) {

    if (Act->IsPerforming()) {
        PerformingActs.Add(Act);
    }
    else {
        PerformingActs.Remove(Act);
    }

    OnActStatusChange.Broadcast(this, Act);
    OnActStatusChangeBP.Broadcast(this, Act);
}
void UTheater::PerformDeferred(UAct* Act, EActTickFlags Flag) {

    // Return if invalid act or Invalid flag or Reassigning
    if (Act == nullptr || Flag == EActTickFlags::None || (PerformDeferActs.Contains(Act) && PerformDeferActs[Act] == Flag)) {
        return;
    }

    PerformDeferActs.Add(Act, Flag);
}
void UTheater::RetryDeferred(UAct* Act, EActTickFlags Flag) {

    // Return if invalid act or Invalid flag or Reassigning
    if (Act == nullptr || Flag == EActTickFlags::None || (RetryDeferActs.Contains(Act) && RetryDeferActs[Act] == Flag)) {
        return;
    }

    RetryDeferActs.Add(Act, Flag);
}
void UTheater::AbortDeferred(UAct* Act, EActTickFlags Flag) {

    // Return if invalid act or Invalid flag or Reassigning
    if (Act == nullptr || Flag == EActTickFlags::None || (AbortDeferActs.Contains(Act) && AbortDeferActs[Act] == Flag)) {
        return;
    }

    AbortDeferActs.Add(Act, Flag);
}
void UTheater::CancelPerformDeferred(UAct* Act) {

    if (Act == nullptr) {
        return;
    }

    PerformDeferActs.Remove(Act);
}
void UTheater::CancelRetryDeferred(UAct* Act) {

    if (Act == nullptr) {
        return;
    }

    RetryDeferActs.Remove(Act);
}
void UTheater::CancelAbortDeferred(UAct* Act) {

    if (Act == nullptr) {
        return;
    }

    AbortDeferActs.Remove(Act);
}
void UTheater::CancelAllPerformDeferred() {
    PerformDeferActs.Empty();
    PerformingDeferActs.Empty();
}
void UTheater::CancelAllRetryDeferred() {
    RetryDeferActs.Empty();
    RetryingDeferActs.Empty();
}
void UTheater::CancelAllAbortDeferred() {
    AbortDeferActs.Empty();
    AbortingDeferActs.Empty();
}
void UTheater::StageTick(UAct* Act) {

    if (Act == nullptr || Act->GetStatus() != EActStatus::Ticking) {
        return;
    }

    TickActs.Add(Act);
}
void UTheater::UnstageTick(UAct* Act) {

    if (Act == nullptr) {
        return;
    }

    TickActs.Remove(Act);
}



// Private Static Methods
void UTheater::WriteLog(const FString& Message) {
    UE_LOG(LogTemp, Warning, TEXT("%s"), *Message);
}
void UTheater::CopySetToList(const TSet<UAct*>& From, TArray<UAct*>& To) {

    To.Reset();

    for (UAct* Act : From) {
        To.Add(Act);
    }
}
void UTheater::CopyMapToList(const TMap<UAct*, EActTickFlags>& From, TArray<UAct*>& To) {

    To.Reset();

    for (const auto& Pair : From) {
        To.Add(Pair.Key);
    }
}
void UTheater::TickStagedActs(TSet<UAct*>& Acts, TArray<UAct*>& TickingActsInOut, EActTickFlags Flag) {

    // Copy all acts
    CopySetToList(Acts, TickingActsInOut);


    // Return if no acts to tick
    if (TickingActsInOut.Num() == 0) {
        return;
    }


    // Iterate and invoke ticks
    while (TickingActsInOut.Num() != 0) {

        // Get act
        const int32 LastIndex = TickingActsInOut.Num() - 1;
        UAct* Act = TickingActsInOut[LastIndex];
        TickingActsInOut.RemoveAt(LastIndex);


        // Skip if no longer staged
        if (!Acts.Contains(Act)) {
            continue;
        }


        // Skip if cannot tick
        if (!Act->CanTick(Flag)) {
            continue;
        }


        // Invoke tick
        if (EnumHasAnyFlags(Flag, EActTickFlags::Tick)) {
            Act->TickImpl();
        }
    }
}
void UTheater::InvokeOnActs(TMap<UAct*, EActTickFlags>& Acts, TArray<UAct*>& InvokingActs, EOperation Operation, EActTickFlags Flag) {

    // Copy all acts
    CopyMapToList(Acts, InvokingActs);


    // Return if no acts to operate
    if (InvokingActs.Num() == 0) {
        return;
    }


    // Iterate and invoke operations
    while (InvokingActs.Num() != 0) {

        // Get act
        const int32 LastIndex = InvokingActs.Num() - 1;
        UAct* Act = InvokingActs[LastIndex];
        InvokingActs.RemoveAt(LastIndex);


        // Skip if no longer staged
        const EActTickFlags* ActFlag = Acts.Find(Act);
        if (ActFlag == nullptr) {
            continue;
        }


        // Skip if not to invoke
        if (!EnumHasAnyFlags(*ActFlag, Flag)) {
            continue;
        }


        // Remove from acts
        Acts.Remove(Act);  // Intentionally before invoke to avoid tick type re-defer being lost


        // Invoke operation
        if (Operation == EOperation::Perform) {
            Act->Perform();
        }
        else if (Operation == EOperation::Retry) {
            Act->Retry();
        }
        else if (Operation == EOperation::Abort) {
            Act->Abort();
        }
    }
}



// Private Override Methods
void UTheater::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) {
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    TickStagedActs(TickActs, TickingActs, EActTickFlags::Tick);
    InvokeOnActs(PerformDeferActs, PerformingDeferActs, EOperation::Perform, EActTickFlags::Tick);
    InvokeOnActs(RetryDeferActs, RetryingDeferActs, EOperation::Retry, EActTickFlags::Tick);
    InvokeOnActs(AbortDeferActs, AbortingDeferActs, EOperation::Abort, EActTickFlags::Tick);
}
void UTheater::Activate(bool bReset) {

    const bool bWasActive = IsActive();

    Super::Activate(bReset);

    if (!bWasActive && IsActive() && bIsEnabled) {
        OnEnableChanged.Broadcast(this, IsEnabled());
        OnEnableChangedBP.Broadcast(this, IsEnabled());
    }
}
void UTheater::Deactivate() {

    const bool bWasActive = IsActive();

    Super::Deactivate();

    if (!bWasActive) {
        return;
    }

    AbortAll();
    CancelAllPerformDeferred();
    CancelAllRetryDeferred();
    CancelAllAbortDeferred();

    if (bIsEnabled) {
        OnEnableChanged.Broadcast(this, false);
        OnEnableChangedBP.Broadcast(this, false);
    }
}
void UTheater::EndPlay(const EEndPlayReason::Type EndPlayReason) {

    AbortAll();
    CancelAllPerformDeferred();
    CancelAllRetryDeferred();
    CancelAllAbortDeferred();

    Super::EndPlay(EndPlayReason);
}
void UTheater::OnComponentDestroyed(bool bDestroyingHierarchy) {

    // Abort and cancel everything on destroy
    AbortAll();
    CancelAllPerformDeferred();
    CancelAllRetryDeferred();
    CancelAllAbortDeferred();

    Super::OnComponentDestroyed(bDestroyingHierarchy);
}
