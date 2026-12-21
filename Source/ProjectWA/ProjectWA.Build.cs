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
			"ProjectWA/Variant_Combat",
			"ProjectWA/Variant_Combat/AI",
			"ProjectWA/Variant_Combat/Animation",
			"ProjectWA/Variant_Combat/Gameplay",
			"ProjectWA/Variant_Combat/Interfaces",
			"ProjectWA/Variant_Combat/UI"
		});

		// Slate UI를 사용할 때 아래 의존성을 활성화한다.
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// 온라인 기능을 사용할 때 아래 의존성을 활성화한다.
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// Steam 연동 시 .uproject의 플러그인 목록에서 OnlineSubsystemSteam을 활성화한다.
	}
}
