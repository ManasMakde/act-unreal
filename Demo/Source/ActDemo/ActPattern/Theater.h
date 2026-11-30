// v0.5.0-alpha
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
#include "Components/ActorComponent.h"
#include "Theater.generated.h"


// Forward declarations
class UAct;
enum class EActTickFlags : uint8;


// Delegate signatures
UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnTheaterEnableBP, UTheater*, Theater, bool, bNewIsEnabled);
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnTheaterEnable, UTheater* /* Theater */, bool /* bNewIsEnabled */);

UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnTheaterActBP, UTheater*, Theater, UAct*, Act);
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnTheaterAct, UTheater* /* Theater */, UAct* /* Act */);



// Classes
UCLASS(meta = (BlueprintSpawnableComponent))
class ACTDEMO_API UTheater : public UActorComponent {

    GENERATED_BODY()

   public:
    // Friends
    friend UAct;


    // Constructors
    UTheater();


    // Public Delegates
    UPROPERTY(BlueprintAssignable, Category = "Theater")
    FOnTheaterEnableBP OnEnableChangedBP;

    UPROPERTY(BlueprintAssignable, Category = "Theater")
    FOnTheaterActBP OnActStatusChangeBP;

    FOnTheaterEnable OnEnableChanged;
    FOnTheaterAct OnActStatusChange;



    // Public Methods
    UFUNCTION(BlueprintCallable, Category = "Theater")
    void PerformAll();

    UFUNCTION(BlueprintCallable, Category = "Theater")
    void RetryAll();

    UFUNCTION(BlueprintCallable, Category = "Theater")
    void AbortAll();

    UFUNCTION(BlueprintCallable, Category = "Theater")
    void SetEnabled(bool bNewEnabled);

    UFUNCTION(BlueprintPure, Category = "Theater")
    bool HasAct(UAct* Act) const;

    UFUNCTION(BlueprintPure, Category = "Theater")
    bool IsEnabled() const;

    UFUNCTION(BlueprintPure, Category = "Theater")
    bool AreAnyPerforming() const;

    UFUNCTION(BlueprintPure, Category = "Theater")
    TSet<UAct*> GetAllPerformingActsBP() const;

    UFUNCTION(BlueprintPure, Category = "Theater")
    TSet<UAct*> GetAllActsBP() const;

    const TSet<UAct*>& GetAllPerformingActs() const;
    const TSet<UAct*>& GetAllActs() const;



   private:
    // Private Enums
    enum class EOperation : uint8 {
        Perform,
        Retry,
        Abort
    };



    // Private Properties
    UPROPERTY(VisibleAnywhere, Category = "Theater", meta = (AllowPrivateAccess = "true"))
    TSet<UAct*> AllActs;

    UPROPERTY(VisibleAnywhere, Category = "Theater", meta = (AllowPrivateAccess = "true"))
    TSet<UAct*> PerformingActs;

    UPROPERTY(VisibleAnywhere, Category = "Theater", meta = (AllowPrivateAccess = "true"))
    TArray<UAct*> PerformActs;

    UPROPERTY(VisibleAnywhere, Category = "Theater", meta = (AllowPrivateAccess = "true"))
    TArray<UAct*> RetryActs;

    UPROPERTY(VisibleAnywhere, Category = "Theater", meta = (AllowPrivateAccess = "true"))
    TArray<UAct*> AbortActs;

    UPROPERTY(VisibleAnywhere, Category = "Theater", meta = (AllowPrivateAccess = "true"))
    TMap<UAct*, EActTickFlags> PerformDeferActs;

    UPROPERTY(VisibleAnywhere, Category = "Theater", meta = (AllowPrivateAccess = "true"))
    TMap<UAct*, EActTickFlags> RetryDeferActs;

    UPROPERTY(VisibleAnywhere, Category = "Theater", meta = (AllowPrivateAccess = "true"))
    TMap<UAct*, EActTickFlags> AbortDeferActs;

    UPROPERTY(VisibleAnywhere, Category = "Theater", meta = (AllowPrivateAccess = "true"))
    TSet<UAct*> TickActs;

    UPROPERTY(VisibleAnywhere, Category = "Theater", meta = (AllowPrivateAccess = "true"))
    TArray<UAct*> PerformingDeferActs;

    UPROPERTY(VisibleAnywhere, Category = "Theater", meta = (AllowPrivateAccess = "true"))
    TArray<UAct*> RetryingDeferActs;

    UPROPERTY(VisibleAnywhere, Category = "Theater", meta = (AllowPrivateAccess = "true"))
    TArray<UAct*> AbortingDeferActs;

    UPROPERTY(VisibleAnywhere, Category = "Theater", meta = (AllowPrivateAccess = "true"))
    TArray<UAct*> TickingActs;

    UPROPERTY(VisibleAnywhere, Category = "Theater", meta = (AllowPrivateAccess = "true"))
    bool bIsEnabled = true;



    // Private Staging Methods
    void AddAct(UAct* NewAct);
    void RemoveAct(UAct* OldAct);
    void ActStatusChange(UAct* Act);
    void PerformDeferred(UAct* Act, EActTickFlags Flag);
    void RetryDeferred(UAct* Act, EActTickFlags Flag);
    void AbortDeferred(UAct* Act, EActTickFlags Flag);
    void CancelPerformDeferred(UAct* Act);
    void CancelRetryDeferred(UAct* Act);
    void CancelAbortDeferred(UAct* Act);
    void CancelAllPerformDeferred();
    void CancelAllRetryDeferred();
    void CancelAllAbortDeferred();
    void StageTick(UAct* Act);
    void UnstageTick(UAct* Act);



    // Private Static Methods
    static void WriteLog(const FString& Message);
    static void CopySetToList(const TSet<UAct*>& From, TArray<UAct*>& To);
    static void CopyMapToList(const TMap<UAct*, EActTickFlags>& From, TArray<UAct*>& To);
    static void TickStagedActs(TSet<UAct*>& Acts, TArray<UAct*>& TickingActsInOut, EActTickFlags Flag);
    static void InvokeOnActs(TMap<UAct*, EActTickFlags>& Acts, TArray<UAct*>& InvokingActs, EOperation Operation, EActTickFlags Flag);



    // Private Override Methods
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
    virtual void Activate(bool bReset = false) override;
    virtual void Deactivate() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
    virtual void OnComponentDestroyed(bool bDestroyingHierarchy) override;
};
