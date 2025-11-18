#pragma once
#include <SDL3/SDL.h>
/**
 * @brief Renderer class for an SDL_Renderer.
 *
 * Creates an SDL_Renderer with a SDL_Window,
 * and automatically destroys SDL_Renderer with destructor
 */

class Renderer
{
private:
	SDL_Renderer* m_renderer;

public:
	Renderer(SDL_Window* window)
		: m_renderer(nullptr)
	{
		m_renderer = SDL_CreateRenderer(window, nullptr);
		if(!m_renderer)
		{
			SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Couldn't create SDL_Renderer: %s\n", SDL_GetError());
		}
	}

	~Renderer() = default;

	void Destroy()
	{
		if(m_renderer)
		{
			SDL_Log("Renderer destroyed");
			SDL_DestroyRenderer(m_renderer);
		}
	}

	// Getters
	SDL_Renderer* GetRenderer() const { return m_renderer; }
};
