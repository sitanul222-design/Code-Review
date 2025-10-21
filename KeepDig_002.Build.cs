// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class KeepDig_002 : ModuleRules
{
	public KeepDig_002(ReadOnlyTargetRules Target) : base(Target)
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
			"KeepDig_002",
			"KeepDig_002/Variant_Platforming",
			"KeepDig_002/Variant_Platforming/Animation",
			"KeepDig_002/Variant_Combat",
			"KeepDig_002/Variant_Combat/AI",
			"KeepDig_002/Variant_Combat/Animation",
			"KeepDig_002/Variant_Combat/Gameplay",
			"KeepDig_002/Variant_Combat/Interfaces",
			"KeepDig_002/Variant_Combat/UI",
			"KeepDig_002/Variant_SideScrolling",
			"KeepDig_002/Variant_SideScrolling/AI",
			"KeepDig_002/Variant_SideScrolling/Gameplay",
			"KeepDig_002/Variant_SideScrolling/Interfaces",
			"KeepDig_002/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
