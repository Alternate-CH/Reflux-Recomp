using UnrealBuildTool;

public class RefluxRecompTarget : TargetRules
{
    public RefluxRecompTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;
        ExtraModuleNames.Add("RefluxRecomp");
    }
}
