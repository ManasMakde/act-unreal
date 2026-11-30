#pragma once

#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"


class UWorld;


BEGIN_DEFINE_SPEC(FActPrologue2Spec, "ActDemo.Act.Prologue2", EAutomationTestFlags::ProductFilter | EAutomationTestFlags::EditorContext)
    UWorld* World = nullptr;
END_DEFINE_SPEC(FActPrologue2Spec)
