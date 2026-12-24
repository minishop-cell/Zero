using UnrealBuildTool;

public class Zero : ModuleRules
{
    public Zero(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(
            new[] { "Core", "CoreUObject", "Engine", "InputCore", "AIModule" }
        );
    }
}
