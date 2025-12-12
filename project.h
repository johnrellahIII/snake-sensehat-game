#ifndef PROJECT_H
#define PROJECT_H

#include <sense.h>
#include <stdbool.h>

#define GRID_SIZE 8
#define MAX_SNAKE_LENGTH 64
#define INITIAL_SNAKE_LENGTH 3

#define GREEN 0x07E0
#define LIGHT_GREEN 0x05E0
#define DARK_GREEN 0x0320
#define RED 0xF800
#define BLACK 0x0000
#define BLUE 0x001F

typedef enum {
	DIR_UP,
	DIR_DOWN,
	DIR_LEFT,
	DIR_RIGHT,
} Direction;

typedef struct {
	int x;
	int y;
} Point;

typedef struct {
	Point body[MAX_SNAKE_LENGTH];
	int length;
	Direction direction;
} Snake;

typedef struct {
	Snake snake;
	Point food;
	bool game_over;
	int score;
} GameState;

void open_display(void);
void close_display(void);
void clear_display(void);
void draw_game(GameState *game);
void show_game_over(int score);
void show_start_animation(void);

void open_input(void);
void close_input(void);
void check_input(void(*callback)(unsigned int), int delay);
Direction get_tilt_direction(void);

int wrap8(int v);

#endif
