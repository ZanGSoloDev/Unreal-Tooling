// Copyright Tristan Letourneau. All Rights Reserved.

using UnrealBuildTool;

public class AGLSEditor : ModuleRules
{
    public AGLSEditor(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(
            new string[]
            {
                "Core"
            }
        );

        PrivateDependencyModuleNames.AddRange(
            new string[]
            {
                "CoreUObject",
                "UnrealEd",
                "DataValidation",
                "Engine",
                "Slate",
                "SlateCore"
            }
        );
    }
}