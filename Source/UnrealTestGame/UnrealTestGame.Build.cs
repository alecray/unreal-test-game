// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class UnrealTestGame : ModuleRules
{
	public UnrealTestGame(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		// Classic input system (InputCore) is all we need for the cube prototype.
		// Enhanced Input is intentionally NOT enabled so simple text-based key
		// mappings in Config/DefaultInput.ini drive movement with no extra assets.
		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });
	}
}
