#include "ProjectGameplayTags.h"
#include "E:\Portfolio\Demos\Project_Zenshin\Intermediate\Build\Win64\x64\Project_ZenshinEditor\Development\UnrealEd\SharedPCH.UnrealEd.Project.ValApi.ValExpApi.Cpp20.h"


namespace ProjectGameplayTags
{
	// Elements

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(
		Element_Pyro,
		"Element.Pyro",
		"Represents the Pyro element."
	);

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(
		Element_Hydro,
		"Element.Hydro",
		"Represents the Hydro element."
	);

	// Combat States

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(
		State_Combat_Attacking,
		"State.Combat.Attacking",
		"Character is performing an attack."
	);

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(
		State_Combat_Swapping,
		"State.Combat.Swapping",
		"Character is performing a swap transition."
	);
}