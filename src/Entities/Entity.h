#pragma once

#include <SDL3/SDL.h>
#include <glm/glm.hpp>

class Entity
{
protected:
	glm::vec2 m_position;
	float m_width;
	float m_height;

	SDL_Texture* m_texture;

public:
	Entity(glm::vec2 position, float width, float height, SDL_Texture* texture)
		: m_position(position)
		, m_width(width)
		, m_height(height)
		, m_texture(texture)
	{ }

	virtual ~Entity() = default;

	virtual void Update(float deltaTime, const bool* keys) = 0;
	virtual void Render(SDL_Renderer* renderer) = 0;

	// Getters
	glm::vec2 GetPosition() const { return m_position; }
	float GetX() const { return m_position.x; }
	float GetY() const { return m_position.y; }
	float GetWidth() const { return m_width; }
	float GetHeight() const { return m_height; }
	SDL_Texture* GetTexture() const { return m_texture; }

	// Setters
	void SetPosition(const glm::vec2& position) { m_position = position; }
	void SetPosition(float x, float y)
	{
		m_position.x = x;
		m_position.y = y;
	}
	void SetX(float x) { m_position.x = x; }
	void SetY(float y) { m_position.y = y; }
	void SetWidth(float width) { m_width = width; }
	void SetHeight(float height) { m_height = height; }
	void SetTexture(SDL_Texture* texture) { m_texture = texture; }
};
