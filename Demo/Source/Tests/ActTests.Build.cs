using UnrealBuildTool;

public class ActTests : ModuleRules
{
    public ActTests(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "ActDemo" });
    }
}
