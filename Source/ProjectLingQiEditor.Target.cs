using UnrealBuildTool;

public class ProjectLingQiEditorTarget : TargetRules
{
    public ProjectLingQiEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("ProjectLingQi");
    }
}
