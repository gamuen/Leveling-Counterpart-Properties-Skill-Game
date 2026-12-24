// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Beautiful_Mountain : ModuleRules
{
	public Beautiful_Mountain(ReadOnlyTargetRules Target) : base(Target)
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
			"Slate",
			"Niagara",
            "NavigationSystem",
			"SlateCore"
        });

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"Beautiful_Mountain",
			"Beautiful_Mountain/Variant_Platforming",
			"Beautiful_Mountain/Variant_Platforming/Animation",
			"Beautiful_Mountain/Variant_Combat",
			"Beautiful_Mountain/Variant_Combat/AI",
			"Beautiful_Mountain/Variant_Combat/Animation",
			"Beautiful_Mountain/Variant_Combat/Gameplay",
			"Beautiful_Mountain/Variant_Combat/Interfaces",
			"Beautiful_Mountain/Variant_Combat/UI",
			"Beautiful_Mountain/Variant_SideScrolling",
			"Beautiful_Mountain/Variant_SideScrolling/AI",
			"Beautiful_Mountain/Variant_SideScrolling/Gameplay",
			"Beautiful_Mountain/Variant_SideScrolling/Interfaces",
			"Beautiful_Mountain/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
