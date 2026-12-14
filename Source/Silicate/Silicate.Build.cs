using UnrealBuildTool;

public class Silicate : ModuleRules
{
	public Silicate(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"GameplayTags"
		});

		// Add modules here as they become needed
		// (e.g. "ChaosVehicles" when the van is implemented, "UMG" for the UI).
		PrivateDependencyModuleNames.AddRange(new string[] { });
	}
}
