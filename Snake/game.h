#pragma once
#include <SDL.h>
#include <random>
#include "point.h"
#include"snake.h"
namespace snake {

struct grid {
	int size;
	int cell_count;
	point p;
};

struct food {
	point grid_pos;
	SDL_Rect rec; 
	food(point p, SDL_Rect r) : grid_pos(p), rec(r) {};
};

class game {
public:
	std::mt19937 m_rng;
	std::uniform_int_distribution<int> m_dist;
	grid m_grid;
	snake m_snake;
	food m_food;
	int m_cell_size;


public:
	game(grid g) :
		m_grid(g),
		m_cell_size(g.size / g.cell_count),
		m_snake(snake{ grid_to_screen_coordinates({0,0}),g.size / g.cell_count }),
		m_rng(std::random_device{}()),
		m_dist(0, g.cell_count - 1),
		m_food({0,0}, SDL_Rect{0,0,g.size / g.cell_count,g.size / g.cell_count })
	{};

	void render_grid(SDL_Renderer* renderer);
	point grid_to_screen_coordinates(point p);
	point screen_to_grid_coordinates(point p); 
	void draw_snake(SDL_Renderer *renderer);
	void spawn_food();
	void draw_food(SDL_Renderer* renderer); 
	void handle_key_press(SDL_Event *e);
	bool hit_wall(); 
	bool hit_body(); 
	bool hit_food();
};


}