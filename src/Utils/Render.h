#pragma once

#include <SDL3/SDL.h>
#include <glm/glm.hpp>

namespace sunder::render
{
	void DrawColor(SDL_Renderer* renderer, const SDL_Color& color);
	void Clear(SDL_Renderer* renderer);
	void Present(SDL_Renderer* renderer);
	SDL_FRect dst(const glm::vec2& position, float width, float height);
	SDL_FRect src(float width, float height);
	SDL_FPoint center(float width, float height);
} // namespace sunder::render
