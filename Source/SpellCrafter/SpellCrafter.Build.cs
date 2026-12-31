// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class SpellCrafter : ModuleRules
{
	public SpellCrafter(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput", "GameplayAbilities", "GameplayTags", "GameplayTasks", "Niagara", "Slate", "SlateCore", "MoviePlayer", "UMG" });

		PrivateDependencyModuleNames.AddRange(new string[] { "GameplayMessageRuntime" });

		if (Target.bBuildEditor)
		{
			PrivateDependencyModuleNames.AddRange(
				new string[] { "UnrealEd", "DataTableEditor" } // For DT Editing API
			);
		}
		
		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });
		
		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
