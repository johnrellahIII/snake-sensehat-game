#include "project.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <linux/input.h>

static GameState game;
static Direction pending_direction;
static bool button_pressed = false;
static Direction last_tilt = DIR_RIGHT;


bool is_opposite_direction(Direction current, Direction new_dir) {
	return (current == DIR_UP && new_dir == DIR_DOWN) || (current == DIR_DOWN && new_dir == DIR_UP) || (current == DIR_LEFT && new_dir == DIR_RIGHT) || (current == DIR_RIGHT && new_dir == DIR_LEFT);
}

void spawn_food(void) {
	bool valid_position;
	do {
		valid_position = true;
		game.food.x = rand() % GRID_SIZE;
		game.food.y = rand() % GRID_SIZE;

		for (int i = 0; i < game.snake.length; i++) {
			if (game.snake.body[i].x == game.food.x && game.snake.body[i].y == game.food.y) {
				valid_position = false;
				break;
			}
		}
	} while (!valid_position);
}

void init_game(void) {
	game.snake.length = INITIAL_SNAKE_LENGTH;
	game.snake.direction = DIR_RIGHT;
	pending_direction = DIR_RIGHT;
	last_tilt = DIR_RIGHT;
	game.game_over = false;
	game.score = 0;
	button_pressed = false;

	int start_x = GRID_SIZE / 2;
	int start_y = GRID_SIZE / 2;

	for (int i = 0; i < INITIAL_SNAKE_LENGTH; i++) {
		game.snake.body[i].x = start_x - i;
		game.snake.body[i].y = start_y;
	}
	spawn_food();
}

bool check_self_collision(void) {
	Point head = game.snake.body[0];

	for (int i = 1; i < game.snake.length; i++) {
		if (game.snake.body[i].x == head.x && game.snake.body[i].y == head.y) {
			return true;
		}
	}
	return false;
}

void update_game(void) {
	if (!is_opposite_direction(game.snake.direction, pending_direction)) {
		game.snake.direction = pending_direction;
	}

	Point new_head = game.snake.body[0];

	switch (game.snake.direction) {
		case DIR_UP:
			new_head.y--;
			break;
		case DIR_DOWN:
			new_head.y++;
			break;
		case DIR_LEFT:
			new_head.x--;
			break;
		case DIR_RIGHT:
			new_head.x++;
			break;
	}
	new_head.x = wrap8(new_head.x);
	new_head.y = wrap8(new_head.y);

	bool ate_food = (new_head.x == game.food.x && new_head.y == game.food.y);

	if (!ate_food) {
		for (int i = game.snake.length - 1; i > 0; i--) {
			game.snake.body[i] = game.snake.body[i - 1];
		}
	} else {
		if (game.snake.length < MAX_SNAKE_LENGTH) {
			for (int i = game.snake.length; i > 0; i--) {
				game.snake.body[i] = game.snake.body[i - 1];
			}
			game.snake.length++;
			
		}
		spawn_food();
		game.score++;
	}
	game.snake.body[0] = new_head;

	if (check_self_collision()) {
		game.game_over = true;
		return;
	}
}

void input_handler(unsigned int code) {
	if (code == KEY_UP) {
		pending_direction = DIR_UP;
	} else if (code == KEY_DOWN) {
		pending_direction = DIR_DOWN;
	} else if (code == KEY_LEFT) {
		pending_direction = DIR_LEFT;
	} else if (code == KEY_RIGHT) {
		pending_direction = DIR_RIGHT;
	}
}

int main(void) {
	srand(time(NULL));

	open_display();
	open_input();

	show_start_animation();
	init_game();

	int base_delay = 200;


	while (1) {
		if (game.game_over) {
			show_game_over(game.score);
			button_pressed = false;
			while (!button_pressed) {
				check_input(input_handler, 100);
				usleep(100000);
			}
			show_start_animation();
			init_game();
			usleep(300000);
			continue;
		}
		check_input(input_handler, 1);

		Direction tilt_dir = get_tilt_direction();
		if (tilt_dir != last_tilt) {
			pending_direction = tilt_dir;
			last_tilt = tilt_dir;
		}
		update_game();
		draw_game(&game);
		usleep(base_delay * 1000);
	}
	clear_display();
	close_input();
	close_display();
	return 0;
}
