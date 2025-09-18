#include<SDL.h>
namespace snake {


class screen {
public: 
	static const int SCREEN_WIDTH	{ 800 };
	static const int SCREEN_HEIGHT	{ 600 };

public:
	SDL_Window* m_window;
	SDL_Renderer* m_renderer; 
	SDL_Texture* m_texture;

public:
	screen();
	bool init(); 
	void update();
	bool process_events();
	void clear();
	void close();
};


}