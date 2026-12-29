using UnrealBuildTool;

public class Beet64 : ModuleRules
{
    public Beet64(ReadOnlyTargetRules target) : base(target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] {
            "Core", "CoreUObject", "Engine", "InputCore", "ProceduralMeshComponent",
            "RenderCore", "RHI", "ImageWrapper", "Slate", "SlateCore", "ApplicationCore"
        });
    }
}
