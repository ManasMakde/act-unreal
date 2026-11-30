#pragma once

#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"


class UWorld;


BEGIN_DEFINE_SPEC(FActRetryDeferredSpec, "ActDemo.Act.RetryDeferred", EAutomationTestFlags::ProductFilter | EAutomationTestFlags::EditorContext)
    UWorld* World = nullptr;
END_DEFINE_SPEC(FActRetryDeferredSpec)
