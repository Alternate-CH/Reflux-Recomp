using UnrealBuildTool;

public class RefluxRecomp : ModuleRules
{
    public RefluxRecomp(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "UMG",
            "Json",
            "JsonUtilities",
            "PakFile"
        });
    }
}
