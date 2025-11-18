#include "Player.h"
#include "../Utils/Render.h"
#include "../Config/Config.h"

using namespace sunder;

Player::Player(const glm::vec2& position, float width, float height, SDL_Texture* texture)
	: Entity(position, width, height, texture)
	, m_velocity(0)
	, m_acceleration(0)
	, m_angle(0)
	, m_direction(0)
	, m_state(PlayerState::idle)
{ }

void Player::Update(float deltaTime, const bool* keys)
{
	m_direction = 0;
	if(keys[SDL_SCANCODE_A])
	{
		m_angle -= config::PLAYER_SPEED * deltaTime;
	}
	if(keys[SDL_SCANCODE_D])
	{
		m_angle += config::PLAYER_SPEED * deltaTime;
	}
	if(keys[SDL_SCANCODE_W])
	{
		m_direction = -1.0f;
	}
	if(keys[SDL_SCANCODE_S])
	{
		m_direction = 1.0f;
	}

	// convert degrees to radians
	float angle_radians = glm::radians(m_angle + 90.0f);
	m_position.x += glm::cos(angle_radians) * config::PLAYER_SPEED * m_direction * deltaTime;
	m_position.y += glm::sin(angle_radians) * config::PLAYER_SPEED * m_direction * deltaTime;
}

void Player::Render(SDL_Renderer* renderer)
{
	SDL_FRect src = render::src(GetWidth(), GetHeight());

	SDL_FRect dst = render::dst(GetPosition(), GetWidth(), GetHeight());

	SDL_FPoint center = render::center(GetWidth(), GetHeight());

	SDL_RenderTextureRotated(renderer, GetTexture(), &src, &dst, m_angle, &center, SDL_FLIP_NONE);
}
