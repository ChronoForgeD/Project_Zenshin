// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Project_Zenshin : ModuleRules
{
	public Project_Zenshin(ReadOnlyTargetRules Target) : base(Target)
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
			"Project_Zenshin",
			"Project_Zenshin/Variant_Platforming",
			"Project_Zenshin/Variant_Platforming/Animation",
			"Project_Zenshin/Variant_Combat",
			"Project_Zenshin/Variant_Combat/AI",
			"Project_Zenshin/Variant_Combat/Animation",
			"Project_Zenshin/Variant_Combat/Gameplay",
			"Project_Zenshin/Variant_Combat/Interfaces",
			"Project_Zenshin/Variant_Combat/UI",
			"Project_Zenshin/Variant_SideScrolling",
			"Project_Zenshin/Variant_SideScrolling/AI",
			"Project_Zenshin/Variant_SideScrolling/Gameplay",
			"Project_Zenshin/Variant_SideScrolling/Interfaces",
			"Project_Zenshin/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
