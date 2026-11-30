#pragma once

#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"


class UWorld;


BEGIN_DEFINE_SPEC(FActAbortDeferredSpec, "ActDemo.Act.AbortDeferred", EAutomationTestFlags::ProductFilter | EAutomationTestFlags::EditorContext)
    UWorld* World = nullptr;
END_DEFINE_SPEC(FActAbortDeferredSpec)
