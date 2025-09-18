#include "screen.h"
namespace snake {

	screen::screen() : m_window(nullptr), m_renderer(nullptr), m_texture(nullptr) {}

	bool screen::init() {
		m_window = SDL_CreateWindow("Snake",
			SDL_WINDOWPOS_CENTERED,
			SDL_WINDOWPOS_CENTERED,
			SCREEN_WIDTH,
			SCREEN_HEIGHT, SDL_WINDOW_SHOWN);

		SDL_Log("Window Initialized"); 

		if (m_window == nullptr) {
			SDL_Log("Couldn't create window: %s", SDL_GetError());
			SDL_Quit();
			return false;
		}

		m_renderer = SDL_CreateRenderer(m_window, -1, SDL_RENDERER_PRESENTVSYNC);

		if (m_renderer == nullptr) {
			SDL_Log("Couldn't create renderer: %s", SDL_GetError());
			SDL_DestroyWindow(m_window);
			SDL_Quit();
			return false; 
		}

		m_texture = SDL_CreateTexture(m_renderer,
			SDL_PIXELFORMAT_RGBA8888,
			SDL_TEXTUREACCESS_STATIC,
			SCREEN_WIDTH,
			SCREEN_HEIGHT);

		if (m_texture == nullptr) {
			SDL_Log("Couldn't create renderer: %s", SDL_GetError());
			SDL_DestroyWindow(m_window);
			SDL_Quit();
			return false;
		}

		return true; 

	}

	void screen::close() {
		SDL_DestroyRenderer(m_renderer);
		SDL_DestroyTexture(m_texture);
		SDL_DestroyWindow(m_window);
		SDL_Quit();
	}

}