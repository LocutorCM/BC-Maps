using UnrealBuildTool;
using System.Collections.Generic;

public class BCFrontlineUE5EditorTarget : TargetRules
{
    public BCFrontlineUE5EditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
        ExtraModuleNames.Add("BCFrontlineUE5");
    }
}
