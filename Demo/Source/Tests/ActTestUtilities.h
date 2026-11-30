#pragma once

#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"
#include "Act.h"
#include "UObject/Class.h"
#include "UObject/StrongObjectPtr.h"
#include "Theater.h"
#include "ActTestUtilities.generated.h"


// Helpers
class UWorld;
struct FActTestUtilities {
    static constexpr float DefaultTickDeltaTime = 0.016f;

    static void AssertGroupBefore(FAutomationTestBase& Test, const TArray<FString>& Order, const TArray<FString>& BeforeGroup, const TArray<FString>& AfterGroup, const FString& Prefix = TEXT(""));
    static FString ToString(EActOutcome Outcome);
    static FString ToString(EActStatus Status);
    static FString ToString(EActBlockType BlockType);
    static TStrongObjectPtr<UTheater> MakeTheater();
    static UTheater* MakeWorldTheater(UWorld* World);
    static void TickTheater(UTheater* Theater, int32 Count = 1, float DeltaTime = DefaultTickDeltaTime);
};
UCLASS()
class USetupAct : public UAct {

    GENERATED_BODY()

   public:
    int32 CallCount = 0;

   protected:
    virtual void Setup_Implementation() override;
};

UCLASS()
class UCanPerformAct : public UAct {

    GENERATED_BODY()

   public:
    int32 CallCount = 0;

   protected:
    virtual bool CanPerform_Implementation() override;
};

UCLASS()
class UEnterAct : public UAct {

    GENERATED_BODY()

   public:
    int32 CallCount = 0;

   protected:
    virtual EActOutcome Enter_Implementation() override;
};

UCLASS()
class UTickAct : public UAct {

    GENERATED_BODY()

   public:
    int32 CallCount = 0;

   protected:
    virtual void Setup_Implementation() override;
    virtual EActOutcome Tick_Implementation() override;
};

UCLASS()
class UExitAct : public UAct {

    GENERATED_BODY()

   public:
    int32 CallCount = 0;

   protected:
    virtual void Exit_Implementation() override;
};

UCLASS()
class UCleanupAct : public UAct {

    GENERATED_BODY()

   public:
    int32 CallCount = 0;

   protected:
    virtual void Cleanup_Implementation() override;
};

UCLASS()
class UWaitInfiniAct : public UAct {

    GENERATED_BODY()

   protected:
    virtual EActOutcome Enter_Implementation() override;
};

UCLASS()
class UReperformableAct : public UAct {

    GENERATED_BODY()

   protected:
    virtual void Setup_Implementation() override;
};

UCLASS()
class UNonReperformableInfiAct : public UAct {

    GENERATED_BODY()

   protected:
    virtual void Setup_Implementation() override;
    virtual EActOutcome Enter_Implementation() override;
};

UCLASS()
class UReperformableInfiAct : public UAct {

    GENERATED_BODY()

   public:
    EActTickFlags OverrideTickFlag = EActTickFlags::None;

   protected:
    virtual void Setup_Implementation() override;
    virtual EActOutcome Enter_Implementation() override;
};

UCLASS()
class UFalseCanPerformAct : public UAct {

    GENERATED_BODY()

   protected:
    virtual bool CanPerform_Implementation() override;
    virtual EActOutcome Enter_Implementation() override;
};

UCLASS()
class UFailingAct : public UAct {

    GENERATED_BODY()

   protected:
    virtual EActOutcome Enter_Implementation() override;
};

UCLASS()
class USingleTickAct : public UAct {

    GENERATED_BODY()

   protected:
    virtual void Setup_Implementation() override;
    virtual EActOutcome Tick_Implementation() override;
};

UCLASS()
class UManualFinishAct : public UAct {

    GENERATED_BODY()

   public:
    bool bCanReperformOverride = false;
    EActTickFlags OverrideTickFlags = EActTickFlags::None;

    void ManualFinish(EActOutcome NewOutcome = EActOutcome::Success) {
        Finish(NewOutcome);
    }

   protected:
    virtual void Setup_Implementation() override;
    virtual EActOutcome Enter_Implementation() override;
};

UCLASS()
class UNoneTickAct : public UAct {

    GENERATED_BODY()

   protected:
    virtual void Setup_Implementation() override;
};

UCLASS()
class UTickWaitAct : public UAct {

    GENERATED_BODY()

   public:
    int32 TicksToWait = 1;

   protected:
    virtual void Setup_Implementation() override;
    virtual EActOutcome Enter_Implementation() override;
    virtual EActOutcome Tick_Implementation() override;

   private:
    int32 TicksWaited = 0;
};

UCLASS()
class URetryAct : public UAct {

    GENERATED_BODY()

   public:
    int32 EnterCallCount = 0;
    int32 RetryLimit = 1;

   protected:
    virtual EActOutcome Enter_Implementation() override;
};

UCLASS()
class URetryOnceThenFailAct : public UAct {

    GENERATED_BODY()

   public:
    int32 EnterCallCount = 0;

   protected:
    virtual EActOutcome Enter_Implementation() override;
    virtual bool CanPerform_Implementation() override;
};

UCLASS()
class URetryingCheckAct : public UAct {

    GENERATED_BODY()

   public:
    bool bRetryingInSetup = false;
    bool bRetryingInEnter = false;
    bool bRetryingInTick = false;
    bool bRetryingInExit = false;
    bool bRetryingInCleanup = false;

   protected:
    virtual void Setup_Implementation() override;
    virtual EActOutcome Enter_Implementation() override;
    virtual EActOutcome Tick_Implementation() override;
    virtual void Exit_Implementation() override;
    virtual void Cleanup_Implementation() override;
};

UCLASS()
class UPerformingCheckAct : public UAct {

    GENERATED_BODY()

   public:
    bool bPerformingInSetup = false;
    bool bPerformingInEnter = false;
    bool bPerformingInTick = false;
    bool bPerformingInExit = false;
    bool bPerformingInCleanup = false;

    void ForceFinish(EActOutcome NewOutcome = EActOutcome::Success) {
        Finish(NewOutcome);
    }

   protected:
    virtual void Setup_Implementation() override;
    virtual EActOutcome Enter_Implementation() override;
    virtual EActOutcome Tick_Implementation() override;
    virtual void Exit_Implementation() override;
    virtual void Cleanup_Implementation() override;
};

UCLASS()
class UOngoingCheckAct : public UAct {

    GENERATED_BODY()

   public:
    bool bOngoingInSetup = false;
    bool bOngoingInEnter = false;
    bool bOngoingInTick = false;
    bool bOngoingInExit = false;
    bool bOngoingInCleanup = false;

    void ForceFinish(EActOutcome NewOutcome = EActOutcome::Success) {
        Finish(NewOutcome);
    }

   protected:
    virtual void Setup_Implementation() override;
    virtual EActOutcome Enter_Implementation() override;
    virtual EActOutcome Tick_Implementation() override;
    virtual void Exit_Implementation() override;
    virtual void Cleanup_Implementation() override;
};

UCLASS()
class UStatusCheckAct : public UAct {

    GENERATED_BODY()

   public:
    EActStatus StatusInSetup = EActStatus::None;
    EActStatus StatusInEnter = EActStatus::None;
    EActStatus StatusInTick = EActStatus::None;
    EActStatus StatusInExit = EActStatus::None;
    EActStatus StatusInCleanup = EActStatus::None;

    void ForceFinish(EActOutcome NewOutcome = EActOutcome::Success) {
        Finish(NewOutcome);
    }

   protected:
    virtual void Setup_Implementation() override;
    virtual EActOutcome Enter_Implementation() override;
    virtual EActOutcome Tick_Implementation() override;
    virtual void Exit_Implementation() override;
    virtual void Cleanup_Implementation() override;
};

UCLASS()
class UPrevStatusCheckAct : public UAct {

    GENERATED_BODY()

   public:
    EActStatus PrevStatusInSetup = EActStatus::None;
    EActStatus PrevStatusInEnter = EActStatus::None;
    EActStatus PrevStatusInTick = EActStatus::None;
    EActStatus PrevStatusInExit = EActStatus::None;
    EActStatus PrevStatusInCleanup = EActStatus::None;

    void ForceFinish(EActOutcome NewOutcome = EActOutcome::Success) {
        Finish(NewOutcome);
    }

   protected:
    virtual void Setup_Implementation() override;
    virtual EActOutcome Enter_Implementation() override;
    virtual EActOutcome Tick_Implementation() override;
    virtual void Exit_Implementation() override;
    virtual void Cleanup_Implementation() override;
};
