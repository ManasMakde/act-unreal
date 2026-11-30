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


#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Act.generated.h"



// Forward declarations
class UTheater;


// Enums
UENUM(BlueprintType)
enum class EActTickFlags : uint8 {
    None = 0,
    Tick = 1 << 0
};
ENUM_CLASS_FLAGS(EActTickFlags)

UENUM(BlueprintType)
enum class EActStatus : uint8 {
    None,
    Initializing,
    Prologuing,
    Entering,
    Ticking,
    Exiting,
    Concluding,
    Deinitializing
};

UENUM(BlueprintType)
enum class EActOutcome : uint8 {
    None,
    Interrupted,
    Failure,
    Pending,
    Success,
    Retry
};

UENUM(BlueprintType)
enum class EActBlockType : uint8 {
    Interrupt,
    Persistent
};



// Structs
USTRUCT(BlueprintType)
struct FActArray {
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite, Category = "Act")
    TArray<class UAct*> Acts;
};

USTRUCT(BlueprintType)
struct FActBlockMap {
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite, Category = "Act")
    TMap<class UAct*, EActBlockType> Acts;
};



// Delegate signatures
UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnActBP, UAct*, Act);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnAct, UAct* /* Act */);

UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPerformReqBP, UAct*, Act, bool, bWillPerform);
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnPerformReq, UAct* /* Act */, bool /* bWillPerform */);

UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnPrologueCompleteBP, UAct*, Act, UAct*, PrologueAct, EActOutcome, Outcome);
DECLARE_MULTICAST_DELEGATE_ThreeParams(FOnPrologueComplete, UAct* /* Act */, UAct* /* PrologueAct */, EActOutcome /* Outcome */);

UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnEnableChangedBP, UAct*, Act, bool, bNewIsEnabled);
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnEnableChanged, UAct* /* Act */, bool /* bNewIsEnabled */);

UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FOnBlockChangedBP, UAct*, Act, UAct*, BlockingAct, EActBlockType, BlockType, bool, bDidBlock);
DECLARE_MULTICAST_DELEGATE_FourParams(FOnBlockChanged, UAct* /* Act */, UAct* /* BlockingAct */, EActBlockType /* BlockType */, bool /* bDidBlock */);

UDELEGATE()
DECLARE_DYNAMIC_DELEGATE_RetVal_OneParam(TArray<FActArray>, FPrologueBP, UAct*, Act);

UDELEGATE()
DECLARE_DYNAMIC_DELEGATE_RetVal_OneParam(FActBlockMap, FBlockBP, UAct*, Act);

UDELEGATE()
DECLARE_DYNAMIC_DELEGATE_RetVal_OneParam(bool, FPerformConditionBP, UAct*, Act);



// Classes
UCLASS(Blueprintable, BlueprintType, DefaultToInstanced)
class ACTDEMO_API UAct : public UObject {

    GENERATED_BODY()

   public:
    // Friends
    friend class UTheater;


    // Public Delegates
    UPROPERTY(BlueprintAssignable, Category = "Act")
    FOnActBP OnPreSetupBP;

    UPROPERTY(BlueprintAssignable, Category = "Act")
    FOnActBP OnPostSetupBP;

    UPROPERTY(BlueprintAssignable, Category = "Act")
    FOnActBP OnPrePerformReqBP;

    UPROPERTY(BlueprintAssignable, Category = "Act")
    FOnPerformReqBP OnPostPerformReqBP;

    UPROPERTY(BlueprintAssignable, Category = "Act")
    FOnActBP OnPerformStartBP;

    UPROPERTY(BlueprintAssignable, Category = "Act")
    FOnActBP OnPrePrologueBP;

    UPROPERTY(BlueprintAssignable, Category = "Act")
    FOnPrologueCompleteBP OnPrologueCompleteBP;

    UPROPERTY(BlueprintAssignable, Category = "Act")
    FOnActBP OnPostPrologueBP;

    UPROPERTY(BlueprintAssignable, Category = "Act")
    FOnActBP OnPreEnterBP;

    UPROPERTY(BlueprintAssignable, Category = "Act")
    FOnActBP OnPostEnterBP;

    UPROPERTY(BlueprintAssignable, Category = "Act")
    FOnActBP OnPreTickBP;

    UPROPERTY(BlueprintAssignable, Category = "Act")
    FOnActBP OnPostTickBP;

    UPROPERTY(BlueprintAssignable, Category = "Act")
    FOnActBP OnPreExitBP;

    UPROPERTY(BlueprintAssignable, Category = "Act")
    FOnActBP OnPostExitBP;

    UPROPERTY(BlueprintAssignable, Category = "Act")
    FOnActBP OnPerformEndBP;

    UPROPERTY(BlueprintAssignable, Category = "Act")
    FOnActBP OnPreCleanupBP;

    UPROPERTY(BlueprintAssignable, Category = "Act")
    FOnActBP OnPostCleanupBP;

    UPROPERTY(BlueprintAssignable, Category = "Act")
    FOnEnableChangedBP OnEnableChangedBP;

    UPROPERTY(BlueprintAssignable, Category = "Act")
    FOnBlockChangedBP OnBlockChangedBP;

    FOnAct OnPreSetup;
    FOnAct OnPostSetup;
    FOnAct OnPrePerformReq;
    FOnPerformReq OnPostPerformReq;
    FOnAct OnPerformStart;
    FOnAct OnPrePrologue;
    FOnPrologueComplete OnPrologueComplete;
    FOnAct OnPostPrologue;
    FOnAct OnPreEnter;
    FOnAct OnPostEnter;
    FOnAct OnPreTick;
    FOnAct OnPostTick;
    FOnAct OnPreExit;
    FOnAct OnPostExit;
    FOnAct OnPerformEnd;
    FOnAct OnPreCleanup;
    FOnAct OnPostCleanup;
    FOnEnableChanged OnEnableChanged;
    FOnBlockChanged OnBlockChanged;



    // Public Properties
    UPROPERTY(BlueprintReadWrite, Category = "Act")
    FPerformConditionBP ConditionBP;

    UPROPERTY(BlueprintReadWrite, Category = "Act")
    FPrologueBP PrologueBP;

    UPROPERTY(BlueprintReadWrite, Category = "Act")
    FBlockBP BlockBP;

    TFunction<bool(UAct*)> Condition = nullptr;
    TFunction<TArray<TArray<UAct*>>(UAct*)> Prologue = nullptr;
    TFunction<TMap<UAct*, EActBlockType>(UAct*)> Block = nullptr;

    UPROPERTY(BlueprintReadWrite, Category = "Act")
    bool bIsVerbose = false;



    // Public Methods
    UFUNCTION(BlueprintCallable, Category = "Act")
    void Init(FString NewName = TEXT(""), class UTheater* NewTheater = nullptr);

    UFUNCTION(BlueprintCallable, Category = "Act")
    void Deinit();

    UFUNCTION(BlueprintCallable, Category = "Act")
    bool Perform();

    UFUNCTION(BlueprintCallable, Category = "Act")
    void Retry();

    UFUNCTION(BlueprintCallable, Category = "Act")
    void Abort();

    UFUNCTION(BlueprintCallable, Category = "Act")
    void PerformDeferred(EActTickFlags TickFlag = EActTickFlags::Tick);

    UFUNCTION(BlueprintCallable, Category = "Act")
    void RetryDeferred(EActTickFlags TickFlag = EActTickFlags::Tick);

    UFUNCTION(BlueprintCallable, Category = "Act")
    void AbortDeferred(EActTickFlags TickFlag = EActTickFlags::Tick);

    UFUNCTION(BlueprintCallable, Category = "Act")
    void CancelPerformDeferred();

    UFUNCTION(BlueprintCallable, Category = "Act")
    void CancelRetryDeferred();

    UFUNCTION(BlueprintCallable, Category = "Act")
    void CancelAbortDeferred();

    UFUNCTION(BlueprintCallable, Category = "Act")
    void SetEnabled(bool bNewIsEnabled);

    UFUNCTION(BlueprintPure, Category = "Act")
    bool IsPerforming() const;

    UFUNCTION(BlueprintPure, Category = "Act")
    bool IsOngoing() const;

    UFUNCTION(BlueprintPure, Category = "Act")
    bool IsRetrying() const;

    UFUNCTION(BlueprintPure, Category = "Act")
    bool IsEnabled() const;

    UFUNCTION(BlueprintPure, Category = "Act")
    bool IsBlocked() const;

    UFUNCTION(BlueprintPure, Category = "Act")
    bool IsBlockedBy(UAct* ByAct) const;

    UFUNCTION(BlueprintPure, Category = "Act")
    bool HasInitialized() const;

    UFUNCTION(BlueprintPure, Category = "Act")
    bool CanTick(EActTickFlags Type = EActTickFlags::Tick) const;

    UFUNCTION(BlueprintPure, Category = "Act")
    FString GetName() const;

    UFUNCTION(BlueprintPure, Category = "Act")
    EActStatus GetStatus() const;

    UFUNCTION(BlueprintPure, Category = "Act")
    EActStatus GetPrevStatus() const;

    UFUNCTION(BlueprintPure, Category = "Act")
    EActOutcome GetOutcome() const;

    UFUNCTION(BlueprintPure, Category = "Act")
    EActTickFlags GetTickFlags() const;

    UFUNCTION(BlueprintPure, Category = "Act")
    TSet<UAct*> GetBlockedByActsBP() const;

    UFUNCTION(BlueprintPure, Category = "Act")
    TMap<UAct*, EActBlockType> GetActsToBlockBP() const;

    UFUNCTION(BlueprintPure, Category = "Act")
    int32 GetPerformCount() const;

    UFUNCTION(BlueprintPure, Category = "Act")
    int32 GetTickCount() const;

    UFUNCTION(BlueprintPure, Category = "Act")
    int32 GetLifetimePerformCount() const;

    UFUNCTION(BlueprintPure, Category = "Act")
    int32 GetLifetimeTickCount() const;

    UFUNCTION(BlueprintPure, Category = "Act")
    class UTheater* GetTheater() const;

    const TSet<UAct*>& GetBlockedByActs() const;
    const TMap<UAct*, EActBlockType>& GetActsToBlock() const;



   protected:
    // Protected Properties
    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Act")
    FString Name = "";

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Act")
    bool bCanReperform = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Act")
    EActTickFlags TickFlags = EActTickFlags::None;



    // Protected Methods
    UFUNCTION(BlueprintNativeEvent, Category = "Act")
    void Setup();

    UFUNCTION(BlueprintNativeEvent, Category = "Act")
    bool CanPerform();

    UFUNCTION(BlueprintNativeEvent, Category = "Act")
    EActOutcome Enter();

    UFUNCTION(BlueprintNativeEvent, Category = "Act")
    EActOutcome Tick();

    UFUNCTION(BlueprintNativeEvent, Category = "Act")
    void Exit();

    UFUNCTION(BlueprintNativeEvent, Category = "Act")
    void Cleanup();

    UFUNCTION(BlueprintCallable, Category = "Act")
    void Finish(EActOutcome NewOutcome = EActOutcome::Success);

    UFUNCTION(BlueprintNativeEvent, Category = "Act")
    void BlockSelf(class UAct* ByAct, EActBlockType BlockType);

    UFUNCTION(BlueprintNativeEvent, Category = "Act")
    void UnblockSelf(UAct* ByAct);

    UFUNCTION(BlueprintNativeEvent, Category = "Act")
    void BlockOthers();

    UFUNCTION(BlueprintNativeEvent, Category = "Act")
    void UnblockOthers();

    UFUNCTION(BlueprintNativeEvent, Category = "Act")
    void WriteLog(const FString& Message);



   private:
    // Private Properties
    UPROPERTY(VisibleAnywhere, Category = "Act", meta = (AllowPrivateAccess = "true"))
    class UTheater* Theater = nullptr;

    UPROPERTY(VisibleAnywhere, Category = "Act", meta = (AllowPrivateAccess = "true"))
    EActStatus Status = EActStatus::None;

    UPROPERTY(VisibleAnywhere, Category = "Act", meta = (AllowPrivateAccess = "true"))
    EActStatus PrevStatus = EActStatus::None;

    UPROPERTY(VisibleAnywhere, Category = "Act", meta = (AllowPrivateAccess = "true"))
    EActOutcome Outcome = EActOutcome::None;

    UPROPERTY(Transient)
    FString InitName = "";

    UPROPERTY(Transient)
    class UTheater* InitTheater = nullptr;

    UPROPERTY(VisibleAnywhere, Category = "Act", meta = (AllowPrivateAccess = "true"))
    bool bHasInitialized = false;

    UPROPERTY(VisibleAnywhere, Category = "Act", meta = (AllowPrivateAccess = "true"))
    bool bIsEnabled = true;

    UPROPERTY(VisibleAnywhere, Category = "Act", meta = (AllowPrivateAccess = "true"))
    bool bIsRetrying = false;

    UPROPERTY(VisibleAnywhere, Category = "Act", meta = (AllowPrivateAccess = "true"))
    TMap<UAct*, EActBlockType> ActsToBlock;

    UPROPERTY(VisibleAnywhere, Category = "Act", meta = (AllowPrivateAccess = "true"))
    TSet<UAct*> BlockedByActs;

    UPROPERTY(VisibleAnywhere, Category = "Act", meta = (AllowPrivateAccess = "true"))
    TMap<UAct* /* HeadAct */, bool /* bDidComplete */> RequestedBy;

    UPROPERTY(VisibleAnywhere, Category = "Act", meta = (AllowPrivateAccess = "true"))
    TMap<UAct* /* HeadAct */, FActArray> PrologueGroups;

    UPROPERTY(VisibleAnywhere, Category = "Act", meta = (AllowPrivateAccess = "true"))
    TMap<UAct* /* HeadAct */, FActArray> EpilogueGroups;  // Empty group means head itself

    UPROPERTY(VisibleAnywhere, Transient, Category = "Act", meta = (AllowPrivateAccess = "true"))
    TArray<UAct*> ContinueEpilogues;

    UPROPERTY(VisibleAnywhere, Category = "Act", meta = (AllowPrivateAccess = "true"))
    TMap<UAct*, EActOutcome> EpilogueOutcomes;

    bool bHasModRequest = false;
    bool bHasModPrologues = false;

    UPROPERTY(VisibleAnywhere, Category = "Act", meta = (AllowPrivateAccess = "true"))
    int32 PerformCount = 0;

    UPROPERTY(VisibleAnywhere, Category = "Act", meta = (AllowPrivateAccess = "true"))
    int32 TickCount = 0;

    UPROPERTY(VisibleAnywhere, Category = "Act", meta = (AllowPrivateAccess = "true"))
    int32 LifetimePerformCount = 0;

    UPROPERTY(VisibleAnywhere, Category = "Act", meta = (AllowPrivateAccess = "true"))
    int32 LifetimeTickCount = 0;



    // Private Methods
    static bool BuildPrologueChain(UAct* OfAct);
    static void ClearPrologueChain(UAct* OfAct);
    static bool AreProloguesCompleted(UAct* OfAct);
    static void FinishPrologues(UAct* OfAct, bool bSelfOnly = false);
    static void ShiftEpilogues(UAct* OfAct);

    void SetStatus(EActStatus NewStatus);
    bool CanPerformImpl(bool bIsRetrying = false);
    bool PerformImpl(bool bIsRetrying = false);
    void PrologueImpl();
    void PerformPrologues();
    void ContinuePrologue(UAct* PAct, EActOutcome POutcome);
    void EnterImpl();
    void TickImpl();
    void ExitImpl();
    void ConcludingImpl();
    void Redirect(EActStatus NewStatus, EActOutcome NewOutcome = EActOutcome::Pending);
};
