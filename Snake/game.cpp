#include"game.h"

namespace snake {

	void game::render_grid(SDL_Renderer* renderer) {
		SDL_Rect rec;
		rec.w = m_grid.size;
		rec.h = rec.w;
		rec.x = m_grid.p.x;
		rec.y = m_grid.p.y;

		SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
		SDL_RenderFillRect(renderer, &rec);

		SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);
		for (int i = rec.y; i <= rec.y + rec.h; i += m_cell_size) {
			SDL_RenderDrawLine(renderer,
				rec.x,
				i,
				rec.x + rec.w,
				i);
		}

		for (int i = rec.x; i <= rec.x + rec.w; i += m_cell_size) {
			SDL_RenderDrawLine(renderer,
				i,
				rec.y,
				i,
				rec.y + rec.h);
		}

	}


	point game::grid_to_screen_coordinates(point p) {
		return { m_grid.p.x + (p.x * m_cell_size), m_grid.p.y + (p.y * m_cell_size) };
	}

	point game::screen_to_grid_coordinates(point p) {
		return { (p.x - m_grid.p.x) / m_cell_size, (p.y - m_grid.p.y) / m_cell_size };
	}

	void game::draw_snake(SDL_Renderer* renderer) {
		SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);

		for (auto i : m_snake.m_body) {
			SDL_RenderFillRect(renderer, &i);
		}

	}

	void game::spawn_food() {
		m_food.grid_pos.x = m_dist(m_rng);
		m_food.grid_pos.y = m_dist(m_rng);
	}

void game::draw_food(SDL_Renderer* renderer) {
	SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); 
	point screen_coordinates = grid_to_screen_coordinates(m_food.grid_pos);

	m_food.rec.x = screen_coordinates.x;
	m_food.rec.y = screen_coordinates.y;

	SDL_RenderFillRect(renderer, &m_food.rec);
}


void game::handle_key_press(SDL_Event* e) {
switch (e->key.keysym.sym) {
	case SDLK_UP:    if (m_snake.m_direction != direction::DOWN)  m_snake.m_next_direction = direction::UP; break;
	case SDLK_DOWN:  if (m_snake.m_direction != direction::UP)    m_snake.m_next_direction = direction::DOWN; break;
	case SDLK_LEFT:  if (m_snake.m_direction != direction::RIGHT) m_snake.m_next_direction = direction::LEFT; break;
	case SDLK_RIGHT: if (m_snake.m_direction != direction::LEFT)  m_snake.m_next_direction = direction::RIGHT; break;
	case SDLK_SPACE: m_snake.grow();  SDL_Log("pressed space bar"); break;
}
}

bool game::hit_wall() {
	point snake_grid_pos = screen_to_grid_coordinates(m_snake.m_p);

	switch (m_snake.m_direction) {
	case direction::UP:    return snake_grid_pos.y == 0;
	case direction::DOWN:  return snake_grid_pos.y == m_grid.cell_count - 1;
	case direction::LEFT:  return snake_grid_pos.x == 0;
	case direction::RIGHT: return snake_grid_pos.x == m_grid.cell_count - 1;
	}
	return false;
}

bool game::hit_body() {
	point head_grid_pos = screen_to_grid_coordinates(m_snake.m_p);

	// start from index 1 to skip head
	for (size_t i = 2; i < m_snake.m_body.size(); ++i) {
		point segment_grid_pos = screen_to_grid_coordinates({m_snake.m_body[i].x, m_snake.m_body[i].y});
		if (head_grid_pos == segment_grid_pos) {
			return true;
		}
	}
	return false;
}

bool game::hit_food() {
	point head_grid_pos = screen_to_grid_coordinates(m_snake.m_p);

	return head_grid_pos == m_food.grid_pos;
}



}//namespace