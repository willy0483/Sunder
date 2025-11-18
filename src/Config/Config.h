#pragma once

namespace sunder::config
{
	// Window Settings
	static constexpr int WINDOW_WIDTH = 800;
	static constexpr int WINDOW_HEIGHT = 600;
	static constexpr int LOGICAL_WIDTH = 640;
	static constexpr int LOGICAL_HEIGHT = 320;
	static const char* WINDOW_TITLE = "Sunder";

	// Assets
	static const char* SHIP_1_PATH = "assets/ship_1.png";
	static const char* SHIP_2_PATH = "assets/ship_2.png";
	static const char* SHIP_3_PATH = "assets/ship_3.png";

	static constexpr float SPRITE_WIDTH = 32;
	static constexpr float SPRITE_HEIGHT = 32;

	// Game settings
	static constexpr float PLAYER_SPEED = 150.0f; // remove later
} // namespace sunder::config
