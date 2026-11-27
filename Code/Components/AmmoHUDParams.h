#pragma once

#include <CrySchematyc/Reflection/TypeDesc.h>
#include <CrySerialization/IArchive.h>
#include <CrySerialization/Color.h>
#include <CryMath/Cry_Color.h>

// Ammo counter ("clip | reserve") drawn by the player component, exposed as a property of the Player
// so it can be tuned in the player's Schematyc.
struct SAmmoHUDParams
{
	bool enabled = true;
	// Position of the right edge / top of the text, as a fraction of the viewport (0..1, from the top left corner)
	float positionX = 0.985f;
	float positionY = 0.945f;
	// Text size (scales with the viewport)
	float fontSize = 2.2f;
	// Text color, and color when the clip is empty
	ColorF color = ColorF(1.0f, 0.63f, 0.0f, 0.85f);
	ColorF emptyColor = ColorF(1.0f, 0.1f, 0.1f, 0.85f);

	bool operator==(const SAmmoHUDParams& other) const
	{
		return enabled == other.enabled
			&& positionX == other.positionX
			&& positionY == other.positionY
			&& fontSize == other.fontSize
			&& color == other.color
			&& emptyColor == other.emptyColor;
	}

	void Serialize(Serialization::IArchive& archive)
	{
		archive(enabled, "enabled", "Enabled");
		archive(positionX, "positionX", "Position X (0..1, right edge)");
		archive(positionY, "positionY", "Position Y (0..1, top)");
		archive(fontSize, "fontSize", "Font Size");
		archive(color, "color", "Color");
		archive(emptyColor, "emptyColor", "Empty Clip Color");
	}

	static void ReflectType(Schematyc::CTypeDesc<SAmmoHUDParams>& desc)
	{
		desc.SetGUID("{8B1F4D27-3E6A-4C59-A0D2-7F5E9C1B3A48}"_cry_guid);
		desc.SetLabel("Ammo HUD Parameters");
		desc.SetDescription("Position, size and colors of the ammo counter");
	}
};
