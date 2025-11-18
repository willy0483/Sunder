#include "Render.h"

using namespace sunder;

void render::DrawColor(SDL_Renderer* renderer, const SDL_Color& color)
{
	SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
}

void render::Clear(SDL_Renderer* renderer)
{
	SDL_RenderClear(renderer);
}

void render::Present(SDL_Renderer* renderer)
{
	SDL_RenderPresent(renderer);
}

SDL_FRect render::src(float width, float height)
{
	return {SDL_FRect{
		.x = 0,
		.y = 0,
		.w = width,
		.h = height,
	}};
}
SDL_FRect render::dst(const glm::vec2& position, float width, float height)
{
	return {SDL_FRect{
		.x = position.x,
		.y = position.y,
		.w = width,
		.h = height,
	}};
}

SDL_FPoint render::center(float width, float height)
{
	return {SDL_FPoint{
		.x = width / 2.0f,
		.y = height / 2.0f,
	}};
}
