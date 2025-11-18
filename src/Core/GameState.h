#pragma once

#include <array>
#include <memory>
#include <vector>

#include "../Entities/Entity.h"

namespace sunder
{
	using namespace std;
	constexpr size_t LAYER_INDEX_BACKGROUND = 0;
	constexpr size_t LAYER_INDEX_LEVEL = 1;
	constexpr size_t LAYER_INDEX_CHARACTERS = 2;

	struct GameState
	{
		array<vector<unique_ptr<Entity>>, 3> layers;

		void AddEntity(const size_t layer_index, unique_ptr<Entity> entity) { layers[layer_index].push_back(std::move(entity)); }
	};

} // namespace sunder
