using UnrealBuildTool;

public class RefluxRecompEditorTarget : TargetRules
{
    public RefluxRecompEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;
        ExtraModuleNames.Add("RefluxRecomp");
    }
}
