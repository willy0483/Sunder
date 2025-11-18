#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include <string>
#include <vector>

#include "../Config/Config.h"

struct Resources
{
	SDL_Texture* ship_1;
	SDL_Texture* ship_2;
	SDL_Texture* ship_3;

	std::vector<SDL_Texture*> textures;

	Resources()
		: ship_1{nullptr}
		, ship_2{nullptr}
		, ship_3{nullptr}
	{ }

	SDL_Texture* loadTexture(SDL_Renderer* renderer, const std::string& filepath)
	{
		// load texture from gpu
		SDL_Texture* texture = IMG_LoadTexture(renderer, filepath.c_str());
		// select scale mode for texture
		SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);
		// add *texture to textures;
		textures.push_back(texture);
		if(!texture)
		{
			SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to load texture: %s", SDL_GetError());
			return nullptr;
		}
		return texture;
	}

	void Load(SDL_Renderer* renderer)
	{
		ship_1 = loadTexture(renderer, sunder::config::SHIP_1_PATH);
		ship_2 = loadTexture(renderer, sunder::config::SHIP_2_PATH);
		ship_3 = loadTexture(renderer, sunder::config::SHIP_3_PATH);

        SDL_Log("Loaded Resources");
	}

	void Unload()
	{
		for(SDL_Texture* texture : textures)
		{
			SDL_DestroyTexture(texture);
		}
        SDL_Log("Unload Resources");
	}
};
