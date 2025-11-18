#pragma once
#include <SDL3/SDL.h>
#include <string>

/**
 * @brief Window class for an SDL_Window.
 *
 * Creates an SDL_Window with the given title, size, and flags,
 * and automatically destroys SDL_Window with destroy with destroy funtion
 */
class Window
{
private:
	SDL_Window* m_window;

	std::string m_title;

	int m_width;
	int m_height;

	int m_logical_width;
	int m_logical_height;

	SDL_WindowFlags m_flag;

public:
	Window(std::string title, int width, int height, int logical_width, int logical_height, SDL_WindowFlags flag)
		: m_window(nullptr)
		, m_title(title)
		, m_width(width)
		, m_height(height)
		, m_logical_width(logical_width)
		, m_logical_height(logical_height)
		, m_flag(flag)
	{
		m_window = SDL_CreateWindow(m_title.c_str(), m_width, m_height, m_flag);
		if(!m_window)
		{
			SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Couldn't craete SDL_Window: %s", SDL_GetError());
		}
	}

	~Window() = default;

	void Destroy()
	{
		if(m_window)
		{
			SDL_Log("Window destroyed");
			SDL_DestroyWindow(m_window);
		}
	}

	// Getters
	SDL_Window* GetWindow() const { return m_window; }
	std::string GetTitle() const { return m_title; }
	int GetWidth() const { return m_width; }
	int GetHeight() const { return m_height; }
	int GetLogicalWidth() const { return m_logical_width; }
	int GetLogicalHeight() const { return m_logical_height; }
	SDL_WindowFlags GetFlag() const { return m_flag; }

	// Setters
	void SetWidth(int width) { m_width = width; }
	void SetHeight(int height) { m_height = height; }
};
