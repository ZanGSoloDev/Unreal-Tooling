// Copyright Tristan Letourneau. All Rights Reserved.

using UnrealBuildTool;

public class AGLSTarget : TargetRules
{
	public AGLSTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("AGLS");
	}
}
