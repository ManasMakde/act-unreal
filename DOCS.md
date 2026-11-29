# 🎭 Act Unreal Documentation v0.4.0-alpha

## ⚙️ UAct Class

| Enums                           | Constants                                                                                              |
| ------------------------------- | ------------------------------------------------------------------------------------------------------ |
| [EActTickFlags](#eacttickflags) | `None`, `Tick`                                                                                         |
| [EActStatus](#eactstatus)       | `None`, `Initializing`, `Prologuing`, `Entering`, `Ticking`, `Exiting`, `Concluding`, `Deinitializing` |
| [EActOutcome](#eactoutcome)     | `None`, `Interrupted`, `Failure`, `Pending`, `Success`, `Retry`                                        |
| [EActBlockType](#eactblocktype) | `Interrupt`, `Persistent`                                                                              |


| Signature                                                                                              | Events                                    |
| ------------------------------------------------------------------------------------------------------ | ----------------------------------------- |
| \<UAct* Act\>                                                                                          | [OnPreSetup](#onpresetup)                 |
| \<UAct* Act\>                                                                                          | [OnPostSetup](#onpostsetup)               |
| \<UAct* Act\>                                                                                          | [OnPrePerformReq](#onpreperformreq)       |
| \<UAct* Act,<br> bool bWillPerform\>                                                                   | [OnPostPerformReq](#onpostperformreq)     |
| \<UAct* Act\>                                                                                          | [OnPerformStart](#onperformstartact)      |
| \<UAct* Act\>                                                                                          | [OnPrePrologue](#onpreprologue)           |
| \<UAct* Act,<br> UAct* PrologueAct,<br> [EActOutcome](#eactoutcome) Outcome\>                          | [OnPrologueComplete](#onprologuecomplete) |
| \<UAct* Act\>                                                                                          | [OnPostPrologue](#onpostprologue)         |
| \<UAct* Act\>                                                                                          | [OnPreEnter](#onpreenter)                 |
| \<UAct* Act\>                                                                                          | [OnPostEnter](#onpostenter)               |
| \<UAct* Act\>                                                                                          | [OnPreTick](#onpretick)                   |
| \<UAct* Act\>                                                                                          | [OnPostTick](#onposttick)                 |
| \<UAct* Act\>                                                                                          | [OnPreExit](#onpreexit)                   |
| \<UAct* Act\>                                                                                          | [OnPostExit](#onpostexit)                 |
| \<UAct* Act\>                                                                                          | [OnPerformEnd](#onperformendact)          |
| \<UAct* Act\>                                                                                          | [OnPreCleanup](#onprecleanup)             |
| \<UAct* Act\>                                                                                          | [OnPostCleanup](#onpostcleanup)           |
| \<UAct* Act,<br> bool bNewIsEnabled\>                                                                  | [OnEnableChanged](#onenablechanged)       |
| \<UAct* Act,<br> UAct* BlockingAct,<br> [EActBlockType](#eactblocktype) BlockType,<br>bool bDidBlock\> | [OnBlockChanged](#onblockchanged)         |


| Access    | Type                                                               | Properties                      |
| --------- | ------------------------------------------------------------------ | ------------------------------- |
| public    | TFunction\<bool(UAct*)\>                                           | [Condition](#condition)         |
| public    | TFunction\<TArray\<TArray\<UAct*\>\>(UAct*)\>                      | [Prologue](#prologue)           |
| public    | TFunction\<TMap\<UAct*, [EActBlockType](#eactblocktype)\>(UAct*)\> | [Block](#block)                 |
| public    | bool                                                               | [bIsVerbose](#bisverbose)       |
| protected | FString                                                            | [Name](#name)                   |
| protected | bool                                                               | [bCanReperform](#bcanreperform) |
| protected | [EActTickFlags](#eacttickflags)                                    | [TickFlags](#tickflags)         |


| Access                            | Type                                                  | Methods                                                                                                       |
| --------------------------------- | ----------------------------------------------------- | ------------------------------------------------------------------------------------------------------------- |
| public                            | void                                                  | [Init](#init)(FString NewName = "", UTheater* NewTheater = nullptr)                                           |
| public                            | void                                                  | [Deinit](#deinit)()                                                                                           |
| public                            | bool                                                  | [Perform](#perform)()                                                                                         |
| public                            | void                                                  | [Retry](#retry)()                                                                                             |
| public                            | void                                                  | [Abort](#abort)()                                                                                             |
| public                            | void                                                  | [PerformDeferred](#performdeferred)([EActTickFlags](#eacttickflags) TickFlag = EActTickFlags::Tick)           |
| public                            | void                                                  | [RetryDeferred](#retrydeferred)([EActTickFlags](#eacttickflags) TickFlag = EActTickFlags::Tick)               |
| public                            | void                                                  | [AbortDeferred](#abortdeferred)([EActTickFlags](#eacttickflags) TickFlag = EActTickFlags::Tick)               |
| public                            | void                                                  | [CancelPerformDeferred](#cancelperformdeferred)()                                                             |
| public                            | void                                                  | [CancelRetryDeferred](#cancelretrydeferred)()                                                                 |
| public                            | void                                                  | [CancelAbortDeferred](#cancelabortdeferred)()                                                                 |
| public                            | void                                                  | [SetEnabled](#setenabled)(bool bNewIsEnabled)                                                                 |
| public const                      | bool                                                  | [IsPerforming](#isperforming)()                                                                               |
| public const                      | bool                                                  | [IsOngoing](#isongoing)()                                                                                     |
| public const                      | bool                                                  | [IsRetrying](#isretrying)()                                                                                   |
| public const                      | bool                                                  | [IsEnabled](#isenabled)()                                                                                     |
| public const                      | bool                                                  | [IsBlocked](#isblocked)()                                                                                     |
| public const                      | bool                                                  | [IsBlockedBy](#isblockedby)(UAct* ByAct)                                                                      |
| public const                      | bool                                                  | [HasInitialized](#hasinitialized)()                                                                           |
| public const                      | bool                                                  | [CanTick](#cantick)([EActTickFlags](#eacttickflags) Type = EActTickFlags::Tick)                               |
| public const                      | FString                                               | [GetName](#getname)()                                                                                         |
| public const                      | [EActStatus](#eactstatus)                             | [GetStatus](#getstatus)()                                                                                     |
| public const                      | [EActStatus](#eactstatus)                             | [GetPrevStatus](#getprevstatus)()                                                                             |
| public const                      | [EActOutcome](#eactoutcome)                           | [GetOutcome](#getoutcome)()                                                                                   |
| public const                      | [EActTickFlags](#eacttickflags)                       | [GetTickFlags](#gettickflags)()                                                                               |
| public const                      | const TSet\<UAct*\>&                                  | [GetBlockedByActs](#getblockedbyacts)()                                                                       |
| public const                      | const TMap\<UAct*, [EActBlockType](#eactblocktype)\>& | [GetActsToBlock](#getactstoblock)()                                                                           |
| public const                      | int32                                                 | [GetPerformCount](#getperformcount)()                                                                         |
| public const                      | int32                                                 | [GetTickCount](#gettickcount)()                                                                               |
| public const                      | int32                                                 | [GetLifetimePerformCount](#getlifetimeperformcount)()                                                         |
| public const                      | int32                                                 | [GetLifetimeTickCount](#getlifetimetickcount)()                                                               |
| public const                      | UTheater*                                             | [GetTheater](#gettheater)()                                                                                   |
| protected<br>BlueprintNativeEvent | void                                                  | [Setup](#setup)() <abbr title="">Virtual</abbr>                                                               |
| protected<br>BlueprintNativeEvent | bool                                                  | [CanPerform](#canperform)() <abbr title="">Virtual</abbr>                                                     |
| protected<br>BlueprintNativeEvent | [EActOutcome](#eactoutcome)                           | [Enter](#enter)() <abbr title="">Virtual</abbr>                                                               |
| protected<br>BlueprintNativeEvent | [EActOutcome](#eactoutcome)                           | [Tick](#tick)() <abbr title="">Virtual</abbr>                                                                 |
| protected<br>BlueprintNativeEvent | void                                                  | [Exit](#exit)() <abbr title="">Virtual</abbr>                                                                 |
| protected<br>BlueprintNativeEvent | void                                                  | [Cleanup](#cleanup)() <abbr title="">Virtual</abbr>                                                           |
| protected                         | void                                                  | [Finish](#finish)([EActOutcome](#eactoutcome) NewOutcome = EActOutcome::Success)                              |
| protected<br>BlueprintNativeEvent | void                                                  | [BlockSelf](#blockself)(UAct* ByAct, [EActBlockType](#eactblocktype) BlockType) <abbr title="">Virtual</abbr> |
| protected<br>BlueprintNativeEvent | void                                                  | [UnblockSelf](#unblockself)(UAct* ByAct) <abbr title="">Virtual</abbr>                                        |
| protected<br>BlueprintNativeEvent | void                                                  | [BlockOthers](#blockothers)() <abbr title="">Virtual</abbr>                                                   |
| protected<br>BlueprintNativeEvent | void                                                  | [UnblockOthers](#unblockothers)() <abbr title="">Virtual</abbr>                                               |
| protected<br>BlueprintNativeEvent | void                                                  | [WriteLog](#writelog)(const FString& Message) <abbr title="">Virtual</abbr>                                   |


<br/>


## ⚙️ UTheater Class

| Signature                                 | Events                                     |
| ----------------------------------------- | ------------------------------------------ |
| \<UTheater* Theater, bool bNewIsEnabled\> | [OnEnableChanged](#onenablechangedtheater) |
| \<UTheater* Theater, UAct* Act\>          | [OnActStatusChange](#onactstatuschange)    |


| Access       | Type                 | Methods                                            |
| ------------ | -------------------- | -------------------------------------------------- |
| public       | void                 | [PerformAll](#performall)()                        |
| public       | void                 | [RetryAll](#retryall)()                            |
| public       | void                 | [AbortAll](#abortall)()                            |
| public       | void                 | [SetEnabled](#setenabledtheater)(bool bNewEnabled) |
| public const | bool                 | [HasAct](#hasact)(UAct* Act)                       |
| public const | bool                 | [IsEnabled](#isenabledtheater)()                   |
| public const | bool                 | [AreAnyPerforming](#areanyperforming)()            |
| public const | const TSet\<UAct*\>& | [GetAllPerformingActs](#getallperformingacts)()    |
| public const | const TSet\<UAct*\>& | [GetAllActs](#getallacts)()                        |


<br/>


## 📖 UAct Descriptions

### <a id="eacttickflags"></a> enum class EActTickFlags
- `None`: Indicates no ticking should occur.
- `Tick`: Indicates [`TickComponent()`][UE-TickComponent] should be invoked for the act.


---


### <a id="eactstatus"></a> enum class EActStatus
- `None`: Indicates the act is not ongoing.
- `Initializing`: Indicates the act is initializing i.e. [`Setup()`](#setup) is invoked.
- `Prologuing`: Indicates the act is waiting on pending prologues to complete.
- `Entering`: Indicates the act is carrying out its core behaviour.
- `Ticking`: Indicates the act is ticking within [`Tick()`](#tick).
- `Exiting`: Indicates the act's core behaviour has ended. Can only be reached if `Entering` happened first.
- `Concluding`: (For internal use) Indicates the act is wrapping up after performing regardless of whether `Entering` happened first or not.
- `Deinitializing`: Indicates the act is deinitializing i.e. [`Cleanup()`](#cleanup) is invoked.


---


### <a id="eactoutcome"></a> enum class EActOutcome
- `None`: Indicates the act has not performed yet.
- `Interrupted`: Indicates the act was interrupted externally while performing.
- `Failure`: Indicates the act failed to complete its core behaviour.
- `Pending`: Indicates the act is still pending for its core behaviour to complete.
- `Success`: Indicates the act successfully completed its core behaviour.
- `Retry`: Indicates the act is retrying its core behaviour.


---


### <a id="eactblocktype"></a> enum class EActBlockType
- `Interrupt`: Merely interrupts the act (if ongoing) just when the blocker act starts performing.
- `Persistent`: Keeps the act blocked for the entire duration of the blocker act performing.


---


### <a id="onpresetup"></a> public \<UAct* Act\> OnPreSetup
Invoked just before [`Setup()`](#setup) method is called.

> **Note:** Use `OnPreSetupBP` in Blueprints


---


### <a id="onpostsetup"></a> public \<UAct* Act\> OnPostSetup
Invoked just after [`Setup()`](#setup) method has been called.

> **Note:** Use `OnPostSetupBP` in Blueprints


---


### <a id="onpreperformreq"></a> public \<UAct* Act\> OnPrePerformReq
Invoked whenever a perform is requested, before checking if the act can perform.

> **Note:** Use `OnPrePerformReqBP` in Blueprints


---


### <a id="onpostperformreq"></a> public \<UAct* Act, bool bWillPerform\> OnPostPerformReq
Invoked whenever a perform is requested, after checking if the act can perform.  
`bWillPerform` is `true` if the perform condition is met.

> **Note:** Use `OnPostPerformReqBP` in Blueprints


---


### <a id="onperformstartact"></a> public \<UAct* Act\> OnPerformStart
Invoked just as [`Perform()`](#perform) has started, before prologuing.

> **Note:** Use `OnPerformStartBP` in Blueprints


---


### <a id="onpreprologue"></a> public \<UAct* Act\> OnPrePrologue
Invoked just before prologue acts start performing.  
Will not be invoked if act has no prologues.

> **Note:** Use `OnPrePrologueBP` in Blueprints


---


### <a id="onprologuecomplete"></a> public \<UAct* Act, UAct* PrologueAct, [EActOutcome](#eactoutcome) Outcome\> OnPrologueComplete
Invoked whenever a single prologue act has completed.

> **Note:** Use `OnPrologueCompleteBP` in Blueprints


---


### <a id="onpostprologue"></a> public \<UAct* Act\> OnPostPrologue
Invoked just after all prologue acts have performed.  
Will not be invoked if act has no prologues or if any of the prologues failed.

> **Note:** Use `OnPostPrologueBP` in Blueprints


---


### <a id="onpreenter"></a> public \<UAct* Act\> OnPreEnter
Invoked just before [`Enter()`](#enter) method is called.

> **Note:** Use `OnPreEnterBP` in Blueprints


---


### <a id="onpostenter"></a> public \<UAct* Act\> OnPostEnter
Invoked just after [`Enter()`](#enter) method has been called.

> **Note:** Use `OnPostEnterBP` in Blueprints


---


### <a id="onpretick"></a> public \<UAct* Act\> OnPreTick
Invoked just before [`Tick()`](#tick) method is called.

> **Note:** Use `OnPreTickBP` in Blueprints


---


### <a id="onposttick"></a> public \<UAct* Act\> OnPostTick
Invoked just after [`Tick()`](#tick) method has been called.

> **Note:** Use `OnPostTickBP` in Blueprints


---


### <a id="onpreexit"></a> public \<UAct* Act\> OnPreExit
Invoked just before [`Exit()`](#exit) method is called.

> **Note:** Use `OnPreExitBP` in Blueprints


---


### <a id="onpostexit"></a> public \<UAct* Act\> OnPostExit
Invoked just after [`Exit()`](#exit) method has been called.

> **Note:** Use `OnPostExitBP` in Blueprints


---


### <a id="onperformendact"></a> public \<UAct* Act\> OnPerformEnd
Invoked just as [`Perform()`](#perform) has completely ended.

> **Note:** Use `OnPerformEndBP` in Blueprints


---


### <a id="onprecleanup"></a> public \<UAct* Act\> OnPreCleanup
Invoked just before [`Cleanup()`](#cleanup) method is called.

> **Note:** Use `OnPreCleanupBP` in Blueprints


---


### <a id="onpostcleanup"></a> public \<UAct* Act\> OnPostCleanup
Invoked just after [`Cleanup()`](#cleanup) method has been called.

> **Note:** Use `OnPostCleanupBP` in Blueprints


---


### <a id="onenablechanged"></a> public \<UAct* Act, bool bNewIsEnabled\> OnEnableChanged
Invoked whenever the act has been enabled/disabled.

> **Note:** Use `OnEnableChangedBP` in Blueprints


---


### <a id="onblockchanged"></a> public \<UAct* Act, UAct* BlockingAct, [EActBlockType](#eactblocktype) BlockType, bool bDidBlock\> OnBlockChanged
Invoked whenever the act has been blocked/unblocked.

> **Note:** Use `OnBlockChangedBP` in Blueprints


---


### <a id="condition"></a> public TFunction\<bool(UAct*)\> Condition
`Default: nullptr`

Used when overriding [`CanPerform()`](#canperform) isn't sufficient and an additional external condition is required.
```cpp
void AMyPawn::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    JumpAct->Perform();
}
void AMyPawn::BeginPlay()
{
    Super::BeginPlay();

    Theater = FindComponentByClass<UTheater>();
    JumpAct->Condition = [this](UAct* Act) {
        return WasInputActionTriggered(TEXT("Jump"));  // Only jump when jump input triggered
    };
    JumpAct->Init(TEXT("Jump Act"), Theater);
}
```

> **Note:** Use `ConditionBP` in Blueprints


---


### <a id="prologue"></a> public TFunction\<TArray\<TArray\<UAct*\>\>(UAct*)\> Prologue
`Default: nullptr`

If assigned, Then all acts returned by this function will be performed before this main act.  
The return value of the function is a nested array.  
The outer array are all the act groups to be performed in sequence.  
The inner array are acts which will all be performed in parallel.  
If `nullptr` is anywhere in the return value then the main act will fail.  
If `Prologue` itself is `nullptr` then prologuing is skipped.  
If any of the prologue acts fail or are interrupted, then the main act itself will also fail or be interrupted.

Example 1:
```cpp
MyMainAct->Prologue = [this](UAct* Act) -> TArray<TArray<UAct*>> {
    return {
        { MyActA1, MyActA2 },
        { MyActB1, MyActB2, MyActB3 },
        { MyActC1 },
    };
};
```

First `A1` & `A2` will enter in parallel,  
After both are completed only then `B1`, `B2` & `B3` will enter,  
After all 3 are completed only then `C1` will enter,  
Then finally `main` will enter.  

Example 2:
```cpp
MyMainAct->Prologue = [](UAct* Act) -> TArray<TArray<UAct*>> {
    return { { nullptr } };
    // or return { { MyActA1, nullptr } };
};
```
In this case `main` will fail.  

Example 3:
```cpp
MyMainAct->Prologue = [](UAct* Act) {
    return TArray<TArray<UAct*>>();
};
//
// or
//
// MyMainAct->Prologue = nullptr;
```
In this case `main` will directly continue to enter.

> **Note:** Use `PrologueBP` in Blueprints.  
> If `PrologueBP` is bound then `Prologue` will be ignored.


---


### <a id="block"></a> public TFunction\<TMap\<UAct*, [EActBlockType](#eactblocktype)\>(UAct*)\> Block
`Default: nullptr`

If assigned, Then all acts returned by this function will be blocked by this act when it starts performing.
```cpp
void AMyPawn::BeginPlay()
{
    Super::BeginPlay();

    Theater = FindComponentByClass<UTheater>();
    DamagedAct->Block = [this](UAct* Act) {
        return TMap<UAct*, EActBlockType>{ { WalkAct, EActBlockType::Persistent } };  // Walking is blocked while player is taking damage
    };
    DamagedAct->Init(TEXT("Damaged Act"), Theater);
}
```

> **Note:** Use `BlockBP` in Blueprints.  
> If `BlockBP` is bound then `Block` will be ignored.


---


### <a id="bisverbose"></a> public bool bIsVerbose
`Default: false`

Controls whether or not to print warnings. Set to `false` to silence them.


---


### <a id="name"></a> protected FString Name
`Default: ""`

Name of the act, Mainly useful for debugging purposes.


---


### <a id="bcanreperform"></a> protected bool bCanReperform
`Default: false`

> **Note:** Should only be assigned inside the [`Setup()`](#setup) method.

If `true` then calling `Perform()` on an ongoing act will abort the act interruptively and then perform.  
If `false` then current ongoing perform must be completed/aborted manually before calling `Perform()` again.


---


### <a id="tickflags"></a> protected [EActTickFlags](#eacttickflags) TickFlags
`Default: EActTickFlags::None`

> **Note:** Should only be assigned inside the [`Setup()`](#setup) method.

Determines whether [`Tick()`](#tick) should be called. Look into [`Enter()`](#enter) & [`EActTickFlags`](#eacttickflags) to learn more.


---


### <a id="init"></a> public void Init(FString NewName = "", UTheater* NewTheater = nullptr)
This method is used to initialize the act. Generally this will be called in [`BeginPlay()`][UE-BeginPlay] though it can be used elsewhere if required.
```cpp
void AMyPawn::BeginPlay()
{
    Super::BeginPlay();

    Theater = FindComponentByClass<UTheater>();
    MyAct->OnPreEnter.AddLambda([](UAct* Act) {
        UE_LOG(LogTemp, Log, TEXT("Before Entering"));
    });
    MyAct->Prologue = [this](UAct* Act) {
        return TArray<TArray<UAct*>>{ { SomeAct } };
    };
    MyAct->MyVar = 10;
    MyAct->Init(TEXT("My Act"), Theater);
}
```
i.e. You should ideally set all Events, Prologues, Blocks, Conditions, Onetime Properties, etc before you call `Init()`.  
Calling `Init()` will internally call your overridden `Setup()` method.


---


### <a id="deinit"></a> public void Deinit()
This method is used to deinitialize the act & it must be called before the act is destroyed.  
Generally this will be called in [`EndPlay()`][UE-EndPlay].
```cpp
void AMyPawn::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    MyAct->Deinit();
    Super::EndPlay(EndPlayReason);
}
```
Calling `Deinit()` will abort the act if it was performing, then internally call your overridden `Cleanup()` method.  
It also resets [`Condition`](#condition), [`Prologue`](#prologue) & [`Block`](#block) to `nullptr` (and unbinds their `BP` counterparts) however events remain unaffected.


---


### <a id="perform"></a> public bool Perform()
Call this method when you want your defined act behaviour to run. This will start the perform lifecycle of the act. Returns `false` if act could not perform.
```cpp
void AMyPawn::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    MoveAct->Direction = GetDirection();
    MoveAct->Perform();
}
```


---


### <a id="retry"></a> public void Retry()
If the act is performing then this function will finish the act with [EActOutcome::Retry](#eactoutcome) which will cause the act to reperform.  
If the act is not performing this will simply call [`Perform()`](#perform).


---


### <a id="abort"></a> public void Abort()
This will finish the act if its performing with [EActOutcome::Interrupted](#eactoutcome).  
Won't do anything if the act was not performing.


---


### <a id="performdeferred"></a> public void PerformDeferred([EActTickFlags](#eacttickflags) TickFlag = EActTickFlags::Tick)
> **Note:** Requires a `Theater` to be assigned & enabled.

This will delay off the [`Perform()`](#perform) until the next tick. Useful to avoid infinite recursion when trying to reperform an act.


---


### <a id="retrydeferred"></a> public void RetryDeferred([EActTickFlags](#eacttickflags) TickFlag = EActTickFlags::Tick)
> **Note:** Requires a `Theater` to be assigned & enabled.

This will delay off the [`Retry()`](#retry) until the next tick.


---


### <a id="abortdeferred"></a> public void AbortDeferred([EActTickFlags](#eacttickflags) TickFlag = EActTickFlags::Tick)
> **Note:** Requires a `Theater` to be assigned & enabled.

This will delay off the [`Abort()`](#abort) until the next tick.


---


### <a id="cancelperformdeferred"></a> public void CancelPerformDeferred()
> **Note:** Requires a `Theater` to be assigned.

This will cancel the requested [`PerformDeferred()`](#performdeferred) if not already performed yet.


---


### <a id="cancelretrydeferred"></a> public void CancelRetryDeferred()
> **Note:** Requires a `Theater` to be assigned.

This will cancel the requested [`RetryDeferred()`](#retrydeferred) if not already retried yet.


---


### <a id="cancelabortdeferred"></a> public void CancelAbortDeferred()
> **Note:** Requires a `Theater` to be assigned.

This will cancel the requested [`AbortDeferred()`](#abortdeferred) if not already aborted yet.


---


### <a id="setenabled"></a> public void SetEnabled(bool bNewIsEnabled)
Disables/Enables the act i.e. If an act is disabled then it can no longer [`Perform()`](#perform) and any act that was ongoing will be interrupted.
```cpp
MyAct->SetEnabled(false);  // Disable act
MyAct->SetEnabled(true);  // Enable act
```


---


### <a id="isperforming"></a> public bool IsPerforming() const
Returns `true` if the act is currently performing.


---


### <a id="isongoing"></a> public bool IsOngoing() const
Returns `true` if the act is currently performing but is past prologuing i.e. is carrying out the core behaviour.


---


### <a id="isretrying"></a> public bool IsRetrying() const
Returns `true` if the act is currently performing due to a retry.


---


### <a id="isenabled"></a> public bool IsEnabled() const
Returns `true` if the act is currently enabled.


---


### <a id="isblocked"></a> public bool IsBlocked() const
Returns `true` if the act is currently blocked by 1 or more other acts.


---


### <a id="isblockedby"></a> public bool IsBlockedBy(UAct* ByAct) const
Checks if the act is currently blocked by given act.


---


### <a id="hasinitialized"></a> public bool HasInitialized() const
Returns `true` if the act has been [initialized](#init). Resets to `false` once [deinitialized](#deinit)


---


### <a id="cantick"></a> public bool CanTick([EActTickFlags](#eacttickflags) Type = EActTickFlags::Tick) const
Returns `true` if the act can tick on the given flag type(s).


---


### <a id="getname"></a> public FString GetName() const
Returns the name of the act as passed to [`Init()`](#init).  
Mainly useful for debugging purposes.


---


### <a id="getstatus"></a> public [EActStatus](#eactstatus) GetStatus() const
Returns the current [EActStatus](#eactstatus) of the act.


---


### <a id="getprevstatus"></a> public [EActStatus](#eactstatus) GetPrevStatus() const
Returns the previous [EActStatus](#eactstatus) the act was in before the current one.


---


### <a id="getoutcome"></a> public [EActOutcome](#eactoutcome) GetOutcome() const
Returns the outcome of the last perform of the act.


---


### <a id="gettickflags"></a> public [EActTickFlags](#eacttickflags) GetTickFlags() const
Returns the assigned [`TickFlags`](#tickflags)


---


### <a id="getblockedbyacts"></a> public const TSet\<UAct*\>& GetBlockedByActs() const
Returns all the acts currently blocking this act.

> **Note:** Use `GetBlockedByActsBP()` in Blueprints, However be aware that it returns a copy.


---


### <a id="getactstoblock"></a> public const TMap\<UAct*, [EActBlockType](#eactblocktype)\>& GetActsToBlock() const
Returns all the acts this act is currently blocking along with their [EActBlockType](#eactblocktype).

> **Note:** Use `GetActsToBlockBP()` in Blueprints, However be aware that it returns a copy.


---


### <a id="getperformcount"></a> public int32 GetPerformCount() const
Returns how many times the act has performed since [initialized](#init). Resets once [deinitialized](#deinit).


---


### <a id="gettickcount"></a> public int32 GetTickCount() const
Returns how many times [`Tick()`](#tick) has been invoked since [initialized](#init). Resets once [deinitialized](#deinit).


---


### <a id="getlifetimeperformcount"></a> public int32 GetLifetimePerformCount() const
Returns how many times the act has performed since its existence. Never resets.


---


### <a id="getlifetimetickcount"></a> public int32 GetLifetimeTickCount() const
Returns how many times [`Tick()`](#tick) has been invoked since the act existed. Never resets.


---


### <a id="gettheater"></a> public UTheater* GetTheater() const
Returns the `UTheater` the act belongs to. Returns `nullptr` if theater not assigned.


---


### <a id="setup"></a> protected void Setup()
> **Note:** This method is only meant to be overridden never invoked, Except when using `Super::Setup_Implementation()`.

This method is meant to be overridden and should contain your initialization logic inside it.
```cpp
void UMyAct::Setup_Implementation()
{
    bCanReperform = true;
    TickFlags = EActTickFlags::Tick;
    RigidBody = Cast<UPrimitiveComponent>(GetTheater()->GetOwner()->GetRootComponent());
    // etc etc
}
```


---


### <a id="canperform"></a> protected bool CanPerform()
> **Note:** This method is only meant to be overridden never invoked, Except when using `Super::CanPerform_Implementation()`.

This method is meant to be overridden and should contain conditions on whether or not `Perform()` can be called.
```cpp
bool URunAct::CanPerform_Implementation()
{
    return IsOnGround();  // Cannot run if not on ground
}
```


---


### <a id="enter"></a> protected [EActOutcome](#eactoutcome) Enter()

> **Note:** This method is only meant to be overridden never invoked, Except when using `Super::Enter_Implementation()`.

This method is meant to be overridden and should contain the core behaviour of the act.  
The return value dictates the outcome of the act. Possible return values are:
- `EActOutcome::Failure`
- `EActOutcome::Pending`
- `EActOutcome::Success`
- `EActOutcome::Retry`  

Do not return `EActOutcome::Interrupted` that is reserved for external cancellation.

```cpp
EActOutcome URunAct::Enter_Implementation()
{
    bool bDidMove;

    // Run logic here...

    return bDidMove ? EActOutcome::Success : EActOutcome::Failure;
}
```

If you want to use [`Tick()`](#tick) you must:
1. Assign [TickFlags](#tickflags) with something other than [EActTickFlags::None](#eacttickflags).
1. Return [EActOutcome::Pending](#eactoutcome) in `Enter()`, returning anything else will lead to [`Exit()`](#exit).

```cpp
void UGotoAct::Setup_Implementation()
{
    TickFlags = EActTickFlags::Tick;
}
EActOutcome UGotoAct::Enter_Implementation()
{
    if (AtDestination()) {  // Return as success if already at destination
        return EActOutcome::Success;
    }

    return EActOutcome::Pending;
}
EActOutcome UGotoAct::Tick_Implementation()
{
    // Move logic here...

    // Returning Pending continues ticking, returning anything else makes the act proceed into Exit()
    return ReachedDestination() ? EActOutcome::Success : EActOutcome::Pending;
}
```

If `EActOutcome::Pending` is returned without the intent of ticking, [`Finish()`](#finish) must be called so the act can proceed to [`Exit()`](#exit).
```cpp
EActOutcome UEmoteAct::Enter_Implementation()
{
    PlayAnimation();

    OnAnimationEnded.AddLambda([this](bool bDidPlay) {
        Finish(bDidPlay ? EActOutcome::Success : EActOutcome::Failure);
    });

    return EActOutcome::Pending;
}
```
Return `EActOutcome::Retry` if you want the act to perform again without continuing with epilogue acts first.


---


### <a id="tick"></a> protected [EActOutcome](#eactoutcome) Tick()
> **Note:** This method is only meant to be overridden never invoked, Except when using `Super::Tick_Implementation()`.  
> Also requires a `Theater` to be assigned.

This method is meant to be overridden and should contain the ticking logic of the act.  
Look into [`Enter()`](#enter) to understand how the return value works.


---


### <a id="exit"></a> protected void Exit()
> **Note:** This method is only meant to be overridden never invoked, Except when using `Super::Exit_Implementation()`.

This method is meant to be overridden and should contain the finalization logic after [Entering](#enter).
```cpp
void UMoveAct::Exit_Implementation()
{
    Direction = FVector2D::ZeroVector;
}
```


---


### <a id="cleanup"></a> protected void Cleanup()
> **Note:** This method is only meant to be overridden never invoked, Except when using `Super::Cleanup_Implementation()`.

This method is meant to be overridden and should contain your deinitialization logic inside it.
```cpp
void UMyAct::Cleanup_Implementation()
{
    RigidBody = nullptr;
    // etc etc
}
```


---


### <a id="finish"></a> protected void Finish([EActOutcome](#eactoutcome) NewOutcome = EActOutcome::Success)
This method is only meant to be invoked in [`Enter()`](#enter) or [`Tick()`](#tick). It should not be overridden.


---


### <a id="blockself"></a> protected void BlockSelf(UAct* ByAct, [EActBlockType](#eactblocktype) BlockType)
This method is used internally, Only kept incase some special functionality needs to be hooked when act is being blocked.
```cpp
void UMyAct::BlockSelf_Implementation(UAct* ByAct, EActBlockType BlockType)
{
    Super::BlockSelf_Implementation(ByAct, BlockType);

    // Custom functionality
}
```


---


### <a id="unblockself"></a> protected void UnblockSelf(UAct* ByAct)
This method is used internally, Only kept incase some special functionality needs to be hooked when act is being unblocked.
```cpp
void UMyAct::UnblockSelf_Implementation(UAct* ByAct)
{
    Super::UnblockSelf_Implementation(ByAct);

    // Custom functionality
}
```


---


### <a id="blockothers"></a> protected void BlockOthers()
This method is used internally, Only kept incase some special functionality needs to be hooked when act is blocking others.
```cpp
void UMyAct::BlockOthers_Implementation()
{
    Super::BlockOthers_Implementation();

    // Custom functionality
}
```


---


### <a id="unblockothers"></a> protected void UnblockOthers()
This method is used internally, Only kept incase some special functionality needs to be hooked when act is unblocking others.
```cpp
void UMyAct::UnblockOthers_Implementation()
{
    Super::UnblockOthers_Implementation();

    // Custom functionality
}
```


---


### <a id="writelog"></a> protected void WriteLog(const FString& Message)
Used internally to log warning messages when [bIsVerbose](#bisverbose) is `true`. Only kept incase some special functionality needs to be hooked when a warning is logged.


<br/>


## 📖 UTheater Descriptions

### <a id="onenablechangedtheater"></a> public \<UTheater* Theater, bool bNewIsEnabled\> OnEnableChanged
Invoked whenever theater has been enabled/disabled.  
Also invoked when the `Theater` component is activated/deactivated.

> **Note:** Use `OnEnableChangedBP` in Blueprints


---


### <a id="onactstatuschange"></a> public \<UTheater* Theater, UAct* Act\> OnActStatusChange
Invoked whenever any act associated with the theater has its status changed.

> **Note:** Use `OnActStatusChangeBP` in Blueprints


---


### <a id="performall"></a> public void PerformAll()
Performs all acts associated with the theater.


---


### <a id="retryall"></a> public void RetryAll()
Retries all acts associated with the theater.


---


### <a id="abortall"></a> public void AbortAll()
Aborts all acts associated with the theater.


---


### <a id="setenabledtheater"></a> public void SetEnabled(bool bNewEnabled)
Disables/Enables theater i.e. If a theater is disabled then all acts assigned to it can no longer [`Perform()`](#perform), any act that was ongoing will be interrupted and any pending deferred calls will be cancelled.
```cpp
Theater->SetEnabled(false);  // Disable theater
Theater->SetEnabled(true);  // Enable theater
```


---


### <a id="hasact"></a> public bool HasAct(UAct* Act) const
Checks if the given act is associated with the theater.


---


### <a id="isenabledtheater"></a> public bool IsEnabled() const
Returns `true` if theater is currently enabled.  


---


### <a id="areanyperforming"></a> public bool AreAnyPerforming() const
Checks if any acts associated with the theater are currently performing.


---


### <a id="getallperformingacts"></a> public const TSet\<UAct*\>& GetAllPerformingActs() const
Returns all acts associated with the theater that are currently performing.

> **Note:** Use `GetAllPerformingActsBP()` in Blueprints, but be aware that it returns a copy.  


---


### <a id="getallacts"></a> public const TSet\<UAct*\>& GetAllActs() const
Returns all the acts assigned to the theater.

> **Note:** Use `GetAllActsBP()` in Blueprints, but be aware that it returns a copy.  



[UE-TickComponent]: https://docs.unrealengine.com/5.3/en-US/API/Runtime/Engine/Components/UActorComponent/TickComponent/
[UE-BeginPlay]: https://docs.unrealengine.com/5.3/en-US/API/Runtime/Engine/GameFramework/AActor/BeginPlay/
[UE-EndPlay]: https://docs.unrealengine.com/5.3/en-US/API/Runtime/Engine/GameFramework/AActor/EndPlay/
