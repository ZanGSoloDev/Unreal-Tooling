// Copyright Tristan Letourneau. All Rights Reserved.

using UnrealBuildTool;

public class AGLSEditorTarget : TargetRules
{
	public AGLSEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("AGLS");
		RegisterModulesCreatedByRider();
	}

	private void RegisterModulesCreatedByRider()
	{
		ExtraModuleNames.AddRange(new string[] { "AGLSEditor" });
	}
}
