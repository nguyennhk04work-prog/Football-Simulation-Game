using UnrealBuildTool;
using System.Collections.Generic;

public class FootballSimTarget : TargetRules
{
    public FootballSimTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
        ExtraModuleNames.Add("FootballSimCore");
    }
}
