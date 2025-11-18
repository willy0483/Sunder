#include "Entity.h"

enum class PlayerState
{
	idle,
	moving,
};

class Player : public Entity
{
private:
	glm::vec2 m_velocity;
	glm::vec2 m_acceleration;

	float m_angle;
	float m_direction;

	PlayerState m_state;

public:
	Player(const glm::vec2& position, float width, float height, SDL_Texture* texture);
	~Player() override = default;

	void Update(float deltaTime, const bool* keys) override;
	void Render(SDL_Renderer* renderer) override;

	// Getters
	PlayerState GetState() const { return m_state; }

	// Setters
	void SetState(PlayerState newState) { m_state = newState; }
};
