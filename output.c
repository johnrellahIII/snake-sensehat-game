#include "project.h"
#include <stddef.h>
#include <unistd.h>
#include <sense.h>

static pi_framebuffer_t *fb = NULL;
static sense_fb_bitmap_t *bm = NULL;

int wrap8(int v) {
	v = v % 8;
	return (v < 0) ? v + 8: v;
}

void open_display(void) {
	if (!fb) {
		fb = getFrameBuffer();
		bm = fb->bitmap;
	}
}

void clear_display(void) {
	if (!bm) return;
	for (int r = 0; r < 8; r++) {
		for (int c = 0; c < 8; c++) {
			bm->pixel[r][c] = BLACK;
		}
	}
}

void close_display(void) {
	if (fb) {
		freeFrameBuffer(fb);
		fb = NULL;
		bm = NULL;
	}
}

void draw_pixel(int x, int y, uint16_t color) {
	if (!bm) return;
	if (x >= 0 && x < 8 && y >= 0 && y < 8) {
		bm->pixel[y][x] = color;
	}
}

void draw_game(GameState *game) {
	if (!bm) return;
	clear_display();
	draw_pixel(game->food.x, game->food.y, RED);
	for (int i = 0; i < game->snake.length; i++) {
		uint16_t color;
		if (i == 0) {
			color = GREEN;
		} else if (i == 1) {
			color = LIGHT_GREEN;
		} else {
			color = DARK_GREEN;
		}
		draw_pixel(game->snake.body[i].x, game->snake.body[i].y, color);
	}
}

void show_start_animation(void) {
	if (!bm) return;
	uint16_t colors[] = {RED, 0xFBE0, GREEN};
	for (int i = 0; i < 3; i++) {
		clear_display();
		int start = i;
		int end = 8 - i;
		for (int y = start; y < end; y++) {
			for (int x = start; x < end; x++) {
				bm->pixel[y][x] = colors[i];
			}
		}
	usleep(400000);
	}
	clear_display();
}

void show_game_over(int score) {
	if (!bm) return;
	for (int flash = 0; flash < 3; flash++) {
		for (int r = 0; r < 8; r++) {
			for (int c = 0; c < 8; c++) {
				bm->pixel[r][c] = RED;
			}
		}
		usleep(250000);
		clear_display();
		usleep(250000);
	}
	uint16_t score_color = 0x07FF;
	int rows_to_light = (score / 8);
	int extra_pixels = score % 8;
	for (int row = 7 ; row >= 0 && row > 7 - rows_to_light; row--) {
		for (int col = 0; col < 8; col++) {
			bm->pixel[row][col] = score_color;
		}
	}
	if (rows_to_light < 8) {
		int partial_row = 7 - rows_to_light;
		for (int col = 0; col < extra_pixels; col++) {
			bm->pixel[partial_row][col] = score_color;
		}
	}
	usleep(3000000);
	clear_display();
}
