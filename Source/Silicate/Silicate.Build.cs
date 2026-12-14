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

		// Ajouter ici les modules au fur et à mesure des besoins
		// (ex. "ChaosVehicles" quand le van sera implémenté, "UMG" pour l'interface).
		PrivateDependencyModuleNames.AddRange(new string[] { });
	}
}
