using UnrealBuildTool;
using System.Collections.Generic;

public class BCFrontlineUE5Target : TargetRules
{
    public BCFrontlineUE5Target(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
        ExtraModuleNames.Add("BCFrontlineUE5");
    }
}
