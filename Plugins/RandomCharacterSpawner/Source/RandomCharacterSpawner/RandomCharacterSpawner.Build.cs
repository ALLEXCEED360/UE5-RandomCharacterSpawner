using UnrealBuildTool;
using System.Collections.Generic;

public class RandomCharacterSpawner : ModuleRules
{
    public RandomCharacterSpawner(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(
            new string[] {
                "Core",
                "CoreUObject",
                "Engine",
                "InputCore"
            }
        );

        PrivateDependencyModuleNames.AddRange(new string[] { });
    }
}
