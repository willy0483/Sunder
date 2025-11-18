#include "Game.h"
#include "../Config/Config.h"
#include "../Utils/Render.h"

using namespace sunder;

Game::Game()
	: m_isRunning(true)
	, m_window(config::WINDOW_TITLE, config::WINDOW_WIDTH, config::WINDOW_HEIGHT, config::LOGICAL_WIDTH, config::LOGICAL_HEIGHT, SDL_WINDOW_RESIZABLE)
	, m_renderer(m_window.GetWindow())
    , m_keys(SDL_GetKeyboardState(nullptr))
{ }

bool Game::Initialize()
{

	if(!SDL_Init(SDL_INIT_VIDEO))
	{
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Couldn't initialize SDL: %s", SDL_GetError());
		return false;
	}

	if(!m_window.GetWindow())
	{
		SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Couldn't create window: %s", SDL_GetError());
		return false;
	}

	if(!m_renderer.GetRenderer())
	{
		SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Couldn't create renderer: %s", SDL_GetError());
		return false;
	}

	SDL_SetRenderLogicalPresentation(m_renderer.GetRenderer(), m_window.GetLogicalWidth(), m_window.GetLogicalHeight(), SDL_LOGICAL_PRESENTATION_LETTERBOX);

	SDL_Log("Game initialized successfully");
	return true;
}

void Game::Run()
{
	if(!Initialize())
	{
		SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Failed to initialize game: %s", SDL_GetError());
		return;
	}

	m_res.Load(m_renderer.GetRenderer());

	// Player
	Player player(glm::vec2{0}, config::SPRITE_WIDTH, config::SPRITE_HEIGHT, m_res.ship_1);
	m_state.AddEntity(LAYER_INDEX_CHARACTERS, std::make_unique<Player>(player));

	uint64_t prevTime = SDL_GetTicks();
	while(GetIsRunning())
	{
		uint64_t nowTime = SDL_GetTicks();
		float deltaTime = (nowTime - prevTime) / 1000.0f;

		HandleEvents();

		ProcessInput(deltaTime);

		Update(deltaTime);

		Render(player);

		prevTime = nowTime;
	}

	m_res.Unload();
	Clean();
}

void Game::HandleEvents()
{
	SDL_Event event{0};
	while(SDL_PollEvent(&event))
	{
		switch(event.type)
		{
			case SDL_EVENT_QUIT: {
				SetIsRunning(false);
				break;
			}
			case SDL_EVENT_WINDOW_RESIZED: {
				m_window.SetWidth(event.window.data1);
				m_window.SetHeight(event.window.data2);
				break;
			}
		}
	}
}

void Game::ProcessInput(float deltaTime)
{ }

void Game::Update(float deltaTime)
{
	using namespace std;
	for(auto& layer : m_state.layers)
	{
		for(unique_ptr<Entity>& entity : layer)
		{
			entity->Update(deltaTime, m_keys);
		}
	}
}

void Game::Render(Player& player)
{
	using namespace std;
	render::DrawColor(m_renderer.GetRenderer(), SDL_Color{30, 50, 30, 255});
	render::Clear(m_renderer.GetRenderer());

	for(auto& layer : m_state.layers)
	{
		for(unique_ptr<Entity>& entity : layer)
		{
			entity->Render(m_renderer.GetRenderer());
		}
	}

	render::Present(m_renderer.GetRenderer());
}

void Game::Clean()
{
	m_renderer.Destroy();
	m_window.Destroy();
	SDL_Quit();
	SDL_Log("Cleanup game");
}
