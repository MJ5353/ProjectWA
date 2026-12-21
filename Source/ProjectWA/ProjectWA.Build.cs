// Copyright Epic Games, Inc. All Rights Reserved.
// Use of this file is governed by the Unreal Engine End User License Agreement in LICENSE.txt (https://www.unrealengine.com/eula), unless a custom license from Epic governs your use.

using UnrealBuildTool;

public class ProjectWA : ModuleRules
{
	public ProjectWA(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"ProjectWA",
			"ProjectWA/Variant_Platforming",
			"ProjectWA/Variant_Platforming/Animation",
			"ProjectWA/Variant_Combat",
			"ProjectWA/Variant_Combat/AI",
			"ProjectWA/Variant_Combat/Animation",
			"ProjectWA/Variant_Combat/Gameplay",
			"ProjectWA/Variant_Combat/Interfaces",
			"ProjectWA/Variant_Combat/UI",
			"ProjectWA/Variant_SideScrolling",
			"ProjectWA/Variant_SideScrolling/AI",
			"ProjectWA/Variant_SideScrolling/Gameplay",
			"ProjectWA/Variant_SideScrolling/Interfaces",
			"ProjectWA/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
