using UnrealBuildTool;
using System.Collections.Generic;

public class FootballSimEditorTarget : TargetRules
{
    public FootballSimEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        BuildEnvironment = TargetBuildEnvironment.Unique;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
        ExtraModuleNames.Add("FootballSimCore");
    }
}
