#pragma once

#include <SDL3/SDL.h>

#include "../Core/GameState.h"
#include "../Core/Renderer.h"
#include "../Core/Window.h"
#include "../Entities/Player.h"
#include "../Utils/Resources.h"

namespace sunder
{

	class Game
	{
	private:
		bool m_isRunning;
		Window m_window;
		Renderer m_renderer;
		Resources m_res;
		GameState m_state;

		const bool* m_keys;

	public:
		Game();
		~Game() = default;

		bool Initialize();
		void Run();
		void HandleEvents();
		void ProcessInput(float deltaTime);
		void Update(float deltaTime);
		void Render(Player& playter);
		void Clean();

		// Getters
		bool GetIsRunning() const { return m_isRunning; }

		// Setters
		void SetIsRunning(bool isRunning) { m_isRunning = isRunning; }
	};

} // namespace sunder
