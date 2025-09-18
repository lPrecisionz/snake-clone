#include"screen.h"
#include"game.h"


#define CELL_COUNT 32
#define GRID_SIZE 512
#define SNAKE_START_POS_X 0
#define SNAKE_START_POS_Y 0
#define TARGET_FRAME_TIME 1000 / 144
#define TARGET_SPEED 75

int SDL_main(int argc, char* args[]) {

	snake::screen my_screen = snake::screen();
	if (!my_screen.init()) return -1;

	int GRID_X{ (my_screen.SCREEN_WIDTH - GRID_SIZE) / 2 };
	int GRID_Y{ (my_screen.SCREEN_HEIGHT - GRID_SIZE)/ 2 };

	snake::game my_game = snake::game(
		snake::grid({ GRID_SIZE, CELL_COUNT, {GRID_X,GRID_Y} })
	);

	SDL_Event event;

	bool quit{ false };


	Uint32 previous_frame_time = SDL_GetTicks();
	Uint32 speed_timer = 0;
	const int target_frame_time = 1000/144;

	my_game.spawn_food();
	while (!quit) {

		Uint32 current_frame_time = SDL_GetTicks();
		Uint32 delta_time = current_frame_time - previous_frame_time;
		speed_timer += delta_time;

		SDL_SetRenderDrawColor(my_screen.m_renderer, 0, 0, 0, 255);
		SDL_RenderClear(my_screen.m_renderer);
		my_game.render_grid(my_screen.m_renderer);

		if (!my_game.hit_food()) {
			my_game.draw_food(my_screen.m_renderer);
		}
		else {
			my_game.m_snake.grow();
			my_game.spawn_food();
		}
		my_game.draw_snake(my_screen.m_renderer);
		


		if (speed_timer >= TARGET_SPEED) {
			my_game.m_snake.m_direction = my_game.m_snake.m_next_direction;
			if (!my_game.hit_wall() && !my_game.hit_body()) {
				my_game.m_snake.move();
			}
			else {
				SDL_Log("Game Over!    Score: %d", my_game.m_snake.m_body.size());
				return 0;
			}
			speed_timer = 0;
		}

		SDL_RenderPresent(my_screen.m_renderer);

		Uint32 frame_time = SDL_GetTicks() - current_frame_time;
		if (frame_time < target_frame_time) {
			SDL_Delay(target_frame_time - frame_time);
		}

		while (SDL_PollEvent(&event)) {
			switch (event.type) {
			case SDL_QUIT:
				quit = true;
				break;
			case SDL_KEYDOWN:
				my_game.handle_key_press(&event);
				break;
			}
		}
		previous_frame_time = current_frame_time;
	}

	my_screen.close(); 
	return 0;

}