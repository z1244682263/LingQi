using UnrealBuildTool;

public class ProjectLingQiTarget : TargetRules
{
    public ProjectLingQiTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("ProjectLingQi");
    }
}
