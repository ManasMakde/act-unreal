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


#include "Act.h"
#include "Theater.h"


void UAct::Init(FString NewName, class UTheater* NewTheater) {
    InitName = NewName;
    InitTheater = NewTheater;
    Redirect(EActStatus::Initializing);
}
void UAct::Deinit() {
    Abort();
    Redirect(EActStatus::Deinitializing);
}
bool UAct::Perform() {
    return PerformImpl();
}
void UAct::Retry() {

    if (IsPerforming()) {
        Finish(EActOutcome::Retry);
    }
    else {
        Perform();
    }
}
void UAct::Abort() {
    Finish(EActOutcome::Interrupted);
}
void UAct::PerformDeferred(EActTickFlags TickFlag) {

    // Warn if null theater
    if (!IsValid(Theater)) {
        WriteLog("Cannot perform deferred, Assign a theater first!");
        return;
    }


    // Warn if theater disabled
    if (!Theater->IsEnabled()) {
        WriteLog("Cannot perform deferred, Theater is disabled!");
        return;
    }

    Theater->PerformDeferred(this, TickFlag);
}
void UAct::RetryDeferred(EActTickFlags TickFlag) {

    // Warn if null theater
    if (!IsValid(Theater)) {
        WriteLog("Cannot retry deferred, Assign a theater first!");
        return;
    }


    // Warn if theater disabled
    if (!Theater->IsEnabled()) {
        WriteLog("Cannot retry deferred, Theater is disabled!");
        return;
    }

    Theater->RetryDeferred(this, TickFlag);
}
void UAct::AbortDeferred(EActTickFlags TickFlag) {

    // Warn if null theater
    if (!IsValid(Theater)) {
        WriteLog("Cannot abort deferred, Assign a theater first!");
        return;
    }


    // Warn if theater disabled
    if (!Theater->IsEnabled()) {
        WriteLog("Cannot abort deferred, Theater is disabled!");
        return;
    }

    Theater->AbortDeferred(this, TickFlag);
}
void UAct::CancelPerformDeferred() {

    // Warn if null theater provided
    if (!IsValid(Theater)) {
        WriteLog("Cannot cancel perform deferred, Assign a theater first!");
        return;
    }

    Theater->CancelPerformDeferred(this);
}
void UAct::CancelRetryDeferred() {

    // Warn if null theater provided
    if (!IsValid(Theater)) {
        WriteLog("Cannot cancel retry deferred, Assign a theater first!");
        return;
    }

    Theater->CancelRetryDeferred(this);
}
void UAct::CancelAbortDeferred() {

    // Warn if null theater provided
    if (!IsValid(Theater)) {
        WriteLog("Cannot cancel abort deferred, Assign a theater first!");
        return;
    }

    Theater->CancelAbortDeferred(this);
}
void UAct::SetEnabled(bool bNewIsEnabled) {

    // Return if trying to reassign
    if (bNewIsEnabled == bIsEnabled) {
        return;
    }


    // Assign new value
    bIsEnabled = bNewIsEnabled;


    // Interrupt act if ongoing
    if (!bNewIsEnabled) {
        Finish(EActOutcome::Interrupted);
    }


    // Broadcast enabled disabled
    OnEnableChanged.Broadcast(this, bIsEnabled);
    OnEnableChangedBP.Broadcast(this, bIsEnabled);
}
bool UAct::IsPerforming() const {
    return Status != EActStatus::Initializing && Status != EActStatus::Deinitializing && Status != EActStatus::None;
}
bool UAct::IsOngoing() const {
    return Status != EActStatus::Initializing && Status != EActStatus::Deinitializing && Status != EActStatus::None && Status != EActStatus::Prologuing;
}
bool UAct::IsRetrying() const {
    return bIsRetrying;
}
bool UAct::IsEnabled() const {
    return bIsEnabled;
}
bool UAct::IsBlocked() const {
    return BlockedByActs.Num() != 0;
}
bool UAct::IsBlockedBy(UAct* ByAct) const {
    return BlockedByActs.Contains(ByAct);
}
bool UAct::HasInitialized() const {
    return bHasInitialized;
}
bool UAct::CanTick(EActTickFlags Type) const {
    return EnumHasAnyFlags(TickFlags, Type);
}
FString UAct::GetName() const {
    return Name;
}
EActStatus UAct::GetStatus() const {
    return Status;
}
EActStatus UAct::GetPrevStatus() const {
    return PrevStatus;
}
EActOutcome UAct::GetOutcome() const {
    return Outcome;
}
EActTickFlags UAct::GetTickFlags() const {
    return TickFlags;
}
TSet<UAct*> UAct::GetBlockedByActsBP() const {
    return TSet<UAct*>(BlockedByActs);
}
TMap<UAct*, EActBlockType> UAct::GetActsToBlockBP() const {
    return TMap<UAct*, EActBlockType>(ActsToBlock);
}
int32 UAct::GetPerformCount() const {
    return PerformCount;
}
int32 UAct::GetTickCount() const {
    return TickCount;
}
int32 UAct::GetLifetimePerformCount() const {
    return LifetimePerformCount;
}
int32 UAct::GetLifetimeTickCount() const {
    return LifetimeTickCount;
}
class UTheater* UAct::GetTheater() const {
    return Theater;
}
const TSet<UAct*>& UAct::GetBlockedByActs() const {
    return BlockedByActs;
}
const TMap<UAct*, EActBlockType>& UAct::GetActsToBlock() const {
    return ActsToBlock;
}



// Protected
void UAct::Setup_Implementation() {
}
bool UAct::CanPerform_Implementation() {
    return true;
}
EActOutcome UAct::Enter_Implementation() {
    return TickFlags != EActTickFlags::None ? EActOutcome::Pending : EActOutcome::Success;
}
EActOutcome UAct::Tick_Implementation() {
    return EActOutcome::Success;
}
void UAct::Exit_Implementation() {
}
void UAct::Cleanup_Implementation() {
}
void UAct::Finish(EActOutcome NewOutcome) {
    Redirect(Status == EActStatus::Prologuing ? EActStatus::Concluding : EActStatus::Exiting, NewOutcome);
}
void UAct::BlockSelf_Implementation(class UAct* ByAct, EActBlockType BlockType) {

    // Return incase null act
    if (ByAct == nullptr) {
        WriteLog("Cannot block, null act provided!");
        return;
    }


    // Return if already blocked
    if (BlockedByActs.Contains(ByAct)) {
        return;
    }


    // Add to blocked by list if persistent
    if (BlockType == EActBlockType::Persistent) {
        BlockedByActs.Add(ByAct);
    }


    // Finish interrupted incase performing
    Finish(EActOutcome::Interrupted);


    // Broadcast blocked
    OnBlockChanged.Broadcast(this, ByAct, BlockType, true);
    OnBlockChangedBP.Broadcast(this, ByAct, BlockType, true);
}
void UAct::UnblockSelf_Implementation(UAct* ByAct) {

    // Return incase null act
    if (ByAct == nullptr) {
        WriteLog("Cannot unblock, null act provided!");
        return;
    }


    // Return if not currently blocked by act
    if (!BlockedByActs.Contains(ByAct)) {
        return;
    }


    // Persistent unblocking
    BlockedByActs.Remove(ByAct);


    // Broadcast unblocked
    OnBlockChanged.Broadcast(this, ByAct, EActBlockType::Persistent, false);
    OnBlockChangedBP.Broadcast(this, ByAct, EActBlockType::Persistent, false);
}
void UAct::BlockOthers_Implementation() {

    // Return if no block assigned
    if (!BlockBP.IsBound() && !Block) {
        return;
    }


    // Get acts to block
    if (BlockBP.IsBound()) {
        ActsToBlock = BlockBP.Execute(this).Acts;
    }
    else {
        ActsToBlock = Block(this);
    }


    // Iterate and block others
    const int32 CurrLifetimePerformCount = LifetimePerformCount;
    for (auto& Pair : ActsToBlock) {
        if (Pair.Key == this) {
            continue;
        }

        Pair.Key->BlockSelf(this, Pair.Value);
        if (Status != EActStatus::Prologuing || CurrLifetimePerformCount != LifetimePerformCount) { return; }  // Guard
    }
}
void UAct::UnblockOthers_Implementation() {

    // Return if nothing to unblock
    if (ActsToBlock.Num() == 0) {
        return;
    }


    // Iterate and unblock others
    for (auto& Pair : ActsToBlock) {
        if (Pair.Key == this) {
            continue;
        }

        Pair.Key->UnblockSelf(this);
    }


    // Reset acts to block
    ActsToBlock.Empty();
}
void UAct::WriteLog_Implementation(const FString& Message) {

    if (!bIsVerbose) {
        return;
    }

    UTheater::WriteLog(FString::Printf(TEXT("[%s] %s"), *Name, *Message));
}



// Private
bool UAct::BuildPrologueChain(UAct* OfAct) {

    // Return if no prologue assigned
    if (!OfAct->PrologueBP.IsBound() && !OfAct->Prologue) {
        return true;
    }


    // Get prologue
    TArray<TArray<UAct*>> PrologueOut;
    if (OfAct->PrologueBP.IsBound()) {
        for (const FActArray& PrologueGroup : OfAct->PrologueBP.Execute(OfAct)) {
            PrologueOut.Add(PrologueGroup.Acts);
        }
    }
    else {
        PrologueOut = OfAct->Prologue(OfAct);
    }


    // Return if any null in prologue
    bool bIsEmpty = true;
    int32 LastGroupIndex = -1;
    for (int32 i = PrologueOut.Num() - 1; i >= 0; i--) {

        // Return if any null
        const TArray<UAct*>& PArray = PrologueOut[i];
        if (PArray.Contains(nullptr)) {
            OfAct->WriteLog(FString::Printf(TEXT("Failed to build prologue chain, List of index %d contains a null!"), i));
            return false;
        }


        // Skip if empty list
        if (PArray.Num() != 0) {
            bIsEmpty = false;
            LastGroupIndex = i;
        }
    }


    // Return if prologue
    if (bIsEmpty) {
        return true;
    }


    // Create chain
    const TArray<UAct*>* PrevArray = nullptr;
    for (int32 i = PrologueOut.Num() - 1; i >= 0; i--) {

        // Skip empty lists
        const TArray<UAct*>& PArray = PrologueOut[i];
        if (PArray.Num() == 0) {
            continue;
        }


        // Make groups for linking
        FActArray PGroup;
        PGroup.Acts = PArray;

        FActArray EGroup;
        if (PrevArray != nullptr) {
            EGroup.Acts = *PrevArray;
        }


        // Link self
        if (PrevArray == nullptr) {
            OfAct->PrologueGroups.Add(OfAct, PGroup);
        }


        // Link prologues
        const int32 PrevCount = PrevArray != nullptr ? PrevArray->Num() : 0;
        for (int32 j = 0; j < PrevCount; j++) {
            UAct* PrevAct = (*PrevArray)[j];
            if (!PrevAct->PrologueGroups.Contains(OfAct)) {
                PrevAct->PrologueGroups.Add(OfAct, PGroup);
            }
        }


        // Link epilogues
        for (int32 j = 0; j < PArray.Num(); j++) {

            // Return if already past prologuing phase
            UAct* PAct = PArray[j];
            if (PAct->IsOngoing() && i != LastGroupIndex) {
                OfAct->WriteLog(FString::Printf(TEXT("Failed to build prologue chain, Prologue %s in list %d index %d is already past prologuing!"), *PAct->GetName(), i, j));
                ClearPrologueChain(OfAct);
                return false;
            }


            // Skip if already added
            if (PAct->EpilogueGroups.Contains(OfAct)) {
                continue;
            }

            PAct->EpilogueGroups.Add(OfAct, EGroup);
        }


        // Store previous array
        PrevArray = &PArray;
    }


    // Add self to request
    OfAct->RequestedBy.Add(OfAct, false);


    return true;
}
void UAct::ClearPrologueChain(UAct* OfAct) {

    // Return if no self prologues
    if (!OfAct->PrologueGroups.Contains(OfAct)) {
        return;
    }


    // Remove self from request
    OfAct->RequestedBy.Remove(OfAct);


    // Store and unlink self
    TArray<UAct*> PArray = OfAct->PrologueGroups[OfAct].Acts;
    OfAct->PrologueGroups.Remove(OfAct);


    // Iterate through groups
    while (PArray.Num() != 0) {

        // Iterate through prologues of groups
        TArray<UAct*> NextArray;
        for (UAct* PAct : PArray) {

            // Get next group
            if (NextArray.Num() == 0 && PAct->PrologueGroups.Contains(OfAct)) {
                NextArray = PAct->PrologueGroups[OfAct].Acts;
            }


            // Unlink prologue, epilogue & request
            PAct->PrologueGroups.Remove(OfAct);
            PAct->EpilogueGroups.Remove(OfAct);
            PAct->RequestedBy.Remove(OfAct);

            PAct->bHasModPrologues = true;
            PAct->bHasModRequest = true;
        }


        // Move onto next
        PArray = MoveTemp(NextArray);
    }
}
bool UAct::AreProloguesCompleted(UAct* OfAct) {

    // Iterate over all prologues of requested
    for (const auto& Pair : OfAct->RequestedBy) {

        // Skip if no prologues for head
        UAct* HeadAct = Pair.Key;
        const FActArray* PGroup = OfAct->PrologueGroups.Find(HeadAct);
        if (PGroup == nullptr) {
            continue;
        }


        // Return false if any not completed
        for (UAct* PAct : PGroup->Acts) {
            const bool* bDidComplete = PAct->RequestedBy.Find(HeadAct);
            if (bDidComplete == nullptr || !*bDidComplete) {
                return false;
            }
        }
    }


    return true;
}
void UAct::FinishPrologues(UAct* OfAct, bool bSelfOnly) {

    // Return if no self prologues
    if (bSelfOnly && !OfAct->PrologueGroups.Contains(OfAct)) {
        return;
    }


    // Reset mod flag
    OfAct->bHasModPrologues = false;


    // Iterate prologues
    const EActOutcome POutcome = OfAct->Outcome == EActOutcome::Retry ? EActOutcome::Interrupted : OfAct->Outcome;
    for (const auto& Pair : OfAct->PrologueGroups) {

        // Skip if self only
        UAct* HeadAct = Pair.Key;
        if (bSelfOnly && HeadAct != OfAct) {
            continue;
        }


        // Finish prologues of requested
        for (UAct* PAct : Pair.Value.Acts) {

            // Skip if not requested or has already completed request
            const bool* bDidComplete = PAct->RequestedBy.Find(HeadAct);
            if (bDidComplete == nullptr || *bDidComplete) {
                continue;
            }

            PAct->Finish(POutcome);
        }


        // Restart if prologues modified
        if (OfAct->bHasModPrologues) {
            FinishPrologues(OfAct, bSelfOnly);
            return;
        }
    }
}
void UAct::ShiftEpilogues(UAct* OfAct) {

    for (const auto& Pair : OfAct->RequestedBy) {

        // Skip if already completed
        UAct* HeadAct = Pair.Key;
        bool bDidComplete = Pair.Value;
        if (bDidComplete) {
            continue;
        }


        // Add head itself
        const FActArray& EGroup = OfAct->EpilogueGroups[HeadAct];
        if (EGroup.Acts.Num() == 0) {
            if (OfAct->EpilogueOutcomes.Contains(HeadAct)) {
                continue;
            }

            OfAct->ContinueEpilogues.Add(HeadAct);
            OfAct->EpilogueOutcomes.Add(HeadAct, OfAct->Outcome);

            continue;
        }


        // Add epilogues
        for (UAct* EAct : EGroup.Acts) {
            if (OfAct->EpilogueOutcomes.Contains(EAct)) {
                continue;
            }

            OfAct->ContinueEpilogues.Add(EAct);
            OfAct->EpilogueOutcomes.Add(EAct, OfAct->Outcome);
        }
    }
}
void UAct::SetStatus(EActStatus NewStatus) {

    // Return if reassigning same status
    if (NewStatus == Status) {
        return;
    }


    // Store previous status & Assign new
    PrevStatus = Status;
    Status = NewStatus;


    // Let theater know act status has changed
    if (IsValid(Theater)) {
        Theater->ActStatusChange(this);
    }
}
bool UAct::CanPerformImpl(bool bNewIsRetrying) {

    // Return if in between initialization
    if (Status == EActStatus::Initializing || Status == EActStatus::Deinitializing) {
        WriteLog("Cannot perform, act is in between initializing or deinitializing!");
        return false;
    }


    // Return if exiting or concluding
    if (!bNewIsRetrying && (Status == EActStatus::Exiting || Status == EActStatus::Concluding)) {
        WriteLog("Cannot perform, act is between exiting or concluding!");
        return false;
    }


    // Return if disabled
    if (!bIsEnabled) {
        WriteLog("Cannot perform, act is disabled!");
        return false;
    }


    // Return if theater is disabled
    if (IsValid(Theater) && !Theater->IsEnabled()) {
        WriteLog("Cannot perform, theater is disabled!");
        return false;
    }


    // Return if blocked
    if (IsBlocked()) {
        WriteLog("Cannot perform, act is blocked!");
        return false;
    }


    // Return if already performing
    if (!bNewIsRetrying && !bCanReperform && IsPerforming()) {
        WriteLog("Cannot perform, act is performing!");
        return false;
    }


    // Return if any external condition is false
    if (ConditionBP.IsBound() && !ConditionBP.Execute(this)) {
        return false;
    }
    if (Condition && !Condition(this)) {
        return false;
    }


    return CanPerform();
}
bool UAct::PerformImpl(bool bNewIsRetrying) {

    // Store retrying status
    const bool bWasRetrying = bIsRetrying;
    bIsRetrying = bNewIsRetrying;


    // Broadcast pre & post perform requested
    OnPrePerformReq.Broadcast(this);
    OnPrePerformReqBP.Broadcast(this); 
    const bool bWillPerform = CanPerformImpl(bNewIsRetrying);
    OnPostPerformReq.Broadcast(this, bWillPerform);
    OnPostPerformReqBP.Broadcast(this, bWillPerform);


    // Return if perform condition failed
    if (!bWillPerform) {
        bIsRetrying = bWasRetrying;
        return false;
    }


    // Finish if in between performing
    Finish(EActOutcome::Interrupted);


    // Increment perform count & lifetime perform count
    PerformCount++;
    LifetimePerformCount++;


    // Start prologuing
    Redirect(EActStatus::Prologuing, bNewIsRetrying ? EActOutcome::Retry : EActOutcome::Pending);


    return true;
}
void UAct::PrologueImpl() {

    // Guard
    if (Status != EActStatus::Prologuing) {
        return;
    }


    // Broadcast performing started
    const int32 CurrLifetimePerformCount = LifetimePerformCount;
    OnPerformStart.Broadcast(this);
    if (Status != EActStatus::Prologuing || CurrLifetimePerformCount != LifetimePerformCount) { return; }  // Guard

    OnPerformStartBP.Broadcast(this);
    if (Status != EActStatus::Prologuing || CurrLifetimePerformCount != LifetimePerformCount) { return; }  // Guard


    // Create chain
    if (!BuildPrologueChain(this)) {
        Redirect(EActStatus::Concluding, EActOutcome::Failure);
        return;
    }
    if (Status != EActStatus::Prologuing || CurrLifetimePerformCount != LifetimePerformCount) { return; }


    // Block all other acts
    BlockOthers();
    if (Status != EActStatus::Prologuing || CurrLifetimePerformCount != LifetimePerformCount) { return; }


    // Skip if no act requested prologues
    if (RequestedBy.Num() == 0) {
        Redirect(EActStatus::Entering);  // Intentionally before pre prologue signal
        return;
    }


    // Broadcast pre prologue
    OnPrePrologue.Broadcast(this);
    if (Status != EActStatus::Prologuing || CurrLifetimePerformCount != LifetimePerformCount) { return; }

    OnPrePrologueBP.Broadcast(this);
    if (Status != EActStatus::Prologuing || CurrLifetimePerformCount != LifetimePerformCount) { return; }


    // Perform all prologues
    PerformPrologues();
}
void UAct::PerformPrologues() {

    // Guard
    if (Status != EActStatus::Prologuing) {
        return;
    }


    // Save life time count & Reset modified request
    const int32 CurrLifetimePerformCount = LifetimePerformCount;
    bHasModRequest = false;
    bHasModPrologues = false;


    // Iterate all head acts
    for (const auto& Pair : RequestedBy) {

        // Skip if no prologues
        UAct* HeadAct = Pair.Key;
        const FActArray* PGroup = PrologueGroups.Find(HeadAct);
        if (PGroup == nullptr) {
            continue;
        }


        // Iterate all prologue acts of head
        for (UAct* PAct : PGroup->Acts) {
            bool bDidPerform = true;
            if (PAct->RequestedBy.Contains(HeadAct)) {  // Skip if already performed
            }
            else if (PAct->IsPerforming()) {  // Cascade if already performing
                PAct->RequestedBy.Add(HeadAct, false);
                PAct->PerformPrologues();
                PAct->bHasModRequest = true;
            }
            else {  // Perform
                PAct->bHasModRequest = true;
                PAct->RequestedBy.Add(HeadAct, false);
                bDidPerform = PAct->PerformImpl();
            }


            // Guard
            if (Status != EActStatus::Prologuing || CurrLifetimePerformCount != LifetimePerformCount) { return; }


            // Fail if prologue could not perform
            if (!bDidPerform) {
                Redirect(EActStatus::Concluding, EActOutcome::Failure);
                return;
            }


            // Break if prologue modified
            if (bHasModPrologues) {
                PerformPrologues();
                return;
            }


            // Break if request modified
            if (bHasModRequest) {
                return;
            }
        }
    }


    // Try entering
    ContinuePrologue(this, EActOutcome::Success);
    if (Status != EActStatus::Prologuing || CurrLifetimePerformCount != LifetimePerformCount) { return; }  // Guard
}
void UAct::ContinuePrologue(UAct* PAct, EActOutcome POutcome) {

    // Guard
    if (Status != EActStatus::Prologuing) {
        return;
    }


    // Save life time count
    const int32 CurrLifetimePerformCount = LifetimePerformCount;


    // Broadcast prologue completed
    if (PAct != this) {
        OnPrologueComplete.Broadcast(this, PAct, POutcome);
        if (Status != EActStatus::Prologuing || CurrLifetimePerformCount != LifetimePerformCount) { return; }  // Guard

        OnPrologueCompleteBP.Broadcast(this, PAct, POutcome);
        if (Status != EActStatus::Prologuing || CurrLifetimePerformCount != LifetimePerformCount) { return; }  // Guard
    }


    // Conclude if prologue act did not succeed
    if (POutcome != EActOutcome::Success) {
        Redirect(EActStatus::Concluding, POutcome);
        return;
    }


    // Wait for all prologues to complete
    if (!AreProloguesCompleted(this)) {
        return;
    }


    // Broadcast post prologue
    OnPostPrologue.Broadcast(this);
    if (Status != EActStatus::Prologuing || CurrLifetimePerformCount != LifetimePerformCount) { return; }  // Guard

    OnPostPrologueBP.Broadcast(this);
    if (Status != EActStatus::Prologuing || CurrLifetimePerformCount != LifetimePerformCount) { return; }  // Guard


    // Redirect to enter
    Redirect(EActStatus::Entering);
}
void UAct::EnterImpl() {

    // Guard
    if (Status != EActStatus::Entering) {
        return;
    }


    // Broadcast pre enter
    const int32 CurrLifetimePerformCount = LifetimePerformCount;
    OnPreEnter.Broadcast(this);
    if (Status != EActStatus::Entering || CurrLifetimePerformCount != LifetimePerformCount) { return; }  // Guard

    OnPreEnterBP.Broadcast(this);
    if (Status != EActStatus::Entering || CurrLifetimePerformCount != LifetimePerformCount) { return; }  // Guard


    // Core enter
    EActOutcome NewOutcome = Enter();
    if (Status != EActStatus::Entering || CurrLifetimePerformCount != LifetimePerformCount) { return; }  // Guard


    // Broadcast post enter
    OnPostEnter.Broadcast(this);
    if (Status != EActStatus::Entering || CurrLifetimePerformCount != LifetimePerformCount) { return; }  // Guard

    OnPostEnterBP.Broadcast(this);
    if (Status != EActStatus::Entering || CurrLifetimePerformCount != LifetimePerformCount) { return; }  // Guard


    // Redirect to exit
    if (NewOutcome != EActOutcome::Pending) {
        Redirect(EActStatus::Exiting, NewOutcome);
        return;
    }


    // Return if no ticking
    if (TickFlags == EActTickFlags::None) {
        return;
    }


    // Return if no theater assigned for ticking
    if (!IsValid(Theater)) {
        WriteLog("Cannot tick, Assign a theater first!");
        return;
    }


    // Redirect to ticking
    Redirect(EActStatus::Ticking);
}
void UAct::TickImpl() {

    // Guard
    if (Status != EActStatus::Ticking) {
        return;
    }


    // Increment tick count
    TickCount++;
    LifetimeTickCount++;


    // Save life time count
    const int32 CurrLifetimePerformCount = LifetimePerformCount;


    // Broadcast pre tick
    OnPreTick.Broadcast(this);
    if (Status != EActStatus::Ticking || CurrLifetimePerformCount != LifetimePerformCount) { return; }  // Guard

    OnPreTickBP.Broadcast(this);
    if (Status != EActStatus::Ticking || CurrLifetimePerformCount != LifetimePerformCount) { return; }  // Guard


    // Core tick
    EActOutcome NewOutcome = Tick();
    if (Status != EActStatus::Ticking || CurrLifetimePerformCount != LifetimePerformCount) { return; }  // Guard


    // Broadcast post tick
    OnPostTick.Broadcast(this);
    if (Status != EActStatus::Ticking || CurrLifetimePerformCount != LifetimePerformCount) { return; }  // Guard

    OnPostTickBP.Broadcast(this);
    if (Status != EActStatus::Ticking || CurrLifetimePerformCount != LifetimePerformCount) { return; }  // Guard


    // Check if exit was requested
    if (NewOutcome != EActOutcome::Pending) {
        Redirect(EActStatus::Exiting, NewOutcome);
    }
}
void UAct::ExitImpl() {

    // Stop ticking
    if (IsValid(Theater)) {
        Theater->UnstageTick(this);
    }


    // Broadcast pre exit
    OnPreExit.Broadcast(this);
    OnPreExitBP.Broadcast(this);


    // Core exit
    Exit();


    // Broadcast post exit
    OnPostExit.Broadcast(this);
    OnPostExitBP.Broadcast(this);


    // Redirect to concluding
    Redirect(EActStatus::Concluding);
}
void UAct::ConcludingImpl() {

    // Finish self prologues
    FinishPrologues(this, true);


    // Clear chain this act created
    ClearPrologueChain(this);


    // Unblock all other acts
    UnblockOthers();


    // Retry
    if (Outcome == EActOutcome::Retry) {

        // Retry performing
        if (PerformImpl(true)) {
            return;
        }


        // Change outcome to failure
        Outcome = EActOutcome::Failure;
    }


    // Finish all other prologues
    FinishPrologues(this);


    // Shift all epilogues
    ShiftEpilogues(this);


    // Mark requests as completed
    for (const auto& Pair : EpilogueGroups) {
        bool* bDidComplete = RequestedBy.Find(Pair.Key);
        if (bDidComplete != nullptr) {
            *bDidComplete = true;
        }
    }


    // Redirect to None
    Redirect(EActStatus::None);
}
void UAct::Redirect(EActStatus NewStatus, EActOutcome NewOutcome) {

    // None/Retrying Conclude -> prologue
    if ((Status == EActStatus::None || (Status == EActStatus::Concluding && NewOutcome == EActOutcome::Retry)) && NewStatus == EActStatus::Prologuing) {
        Outcome = EActOutcome::Pending;
        SetStatus(EActStatus::Prologuing);
        PrologueImpl();
    }

    // Prologue -> Enter
    else if (Status == EActStatus::Prologuing && NewStatus == EActStatus::Entering) {
        SetStatus(EActStatus::Entering);
        EnterImpl();
    }

    // Enter -> Tick
    else if (Status == EActStatus::Entering && NewStatus == EActStatus::Ticking) {
        SetStatus(EActStatus::Ticking);
        Theater->StageTick(this);
    }

    // Enter/Tick -> Exit
    else if ((Status == EActStatus::Entering || Status == EActStatus::Ticking) && NewStatus == EActStatus::Exiting) {
        Outcome = NewOutcome;
        SetStatus(EActStatus::Exiting);
        ExitImpl();
    }

    // Prologue/Exit -> Conclude
    else if ((Status == EActStatus::Prologuing || Status == EActStatus::Exiting) && NewStatus == EActStatus::Concluding) {
        Outcome = Status == EActStatus::Prologuing ? NewOutcome : Outcome;
        SetStatus(EActStatus::Concluding);
        ConcludingImpl();
    }

    // Conclude -> None
    else if (Status == EActStatus::Concluding && NewStatus == EActStatus::None) {
        SetStatus(EActStatus::None);
        bIsRetrying = false;


        // Broadcast perform end
        OnPerformEnd.Broadcast(this);
        OnPerformEndBP.Broadcast(this);


        // Continue all epilogues
        while (ContinueEpilogues.Num() != 0) {
            const int32 LastIndex = ContinueEpilogues.Num() - 1;
            UAct* EAct = ContinueEpilogues[LastIndex];
            const EActOutcome EOutcome = EpilogueOutcomes.FindChecked(EAct);
            ContinueEpilogues.RemoveAt(LastIndex);
            EpilogueOutcomes.Remove(EAct);
            EAct->ContinuePrologue(this, EOutcome);
        }
    }



    // None -> Initialize
    else if (Status == EActStatus::None && NewStatus == EActStatus::Initializing && !bHasInitialized) {
        SetStatus(EActStatus::Initializing);


        // Assign new name
        if (!InitName.IsEmpty()) {
            Name = InitName;
        }


        // Assign new owning theater
        if (IsValid(InitTheater)) {
            Theater = InitTheater;
            Theater->AddAct(this);
        }


        // Broadcast pre setup
        OnPreSetup.Broadcast(this);
        OnPreSetupBP.Broadcast(this);


        // Core setup
        Setup();


        // Mark as initialized
        bHasInitialized = true;


        // Reset status
        SetStatus(EActStatus::None);


        // Broadcast post setup
        OnPostSetup.Broadcast(this);
        OnPostSetupBP.Broadcast(this);
    }

    // None -> Deinitialize
    else if (Status == EActStatus::None && NewStatus == EActStatus::Deinitializing && bHasInitialized) {
        SetStatus(EActStatus::Deinitializing);


        // Broadcast pre cleanup
        OnPreCleanup.Broadcast(this);
        OnPreCleanupBP.Broadcast(this);


        // Core cleanup
        Cleanup();


        // Unassign owning theater
        if (IsValid(Theater)) {
            Theater->RemoveAct(this);
        }


        // Reset all
        Condition = nullptr;
        ConditionBP.Unbind();
        Prologue = nullptr;
        PrologueBP.Unbind();
        Block = nullptr;
        BlockBP.Unbind();
        Name = "";
        Theater = nullptr;
        Outcome = EActOutcome::None;

        bHasInitialized = false;
        bIsRetrying = false;

        ActsToBlock.Empty();

        PerformCount = 0;
        TickCount = 0;

        bHasModRequest = false;
        bHasModPrologues = false;


        // Reset status
        SetStatus(EActStatus::None);


        // Broadcast post cleanup
        OnPostCleanup.Broadcast(this);
        OnPostCleanupBP.Broadcast(this);
    }
}
