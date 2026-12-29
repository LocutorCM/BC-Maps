using UnrealBuildTool;
using System.Collections.Generic;

public class BCFrontlineUE5Target : TargetRules
{
    public BCFrontlineUE5Target(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V4;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_2;
        ExtraModuleNames.Add("BCFrontlineUE5");
    }
}
