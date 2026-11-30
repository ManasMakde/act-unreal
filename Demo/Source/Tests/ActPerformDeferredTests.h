#pragma once

#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"


class UWorld;


BEGIN_DEFINE_SPEC(FActPerformDeferredSpec, "ActDemo.Act.PerformDeferred", EAutomationTestFlags::ProductFilter | EAutomationTestFlags::EditorContext)
    UWorld* World = nullptr;
END_DEFINE_SPEC(FActPerformDeferredSpec)
