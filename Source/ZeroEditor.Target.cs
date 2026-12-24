using UnrealBuildTool;
using System.Collections.Generic;

public class ZeroEditorTarget : TargetRules
{
    public ZeroEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_1;
        ExtraModuleNames.Add("Zero");
    }
}
