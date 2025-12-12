#include "project.h"
#include <sense.h>
#include <stddef.h>
#include <math.h>
#include <gyro.h>
#include <coord.h>

static pi_joystick_t *js = NULL;
static pi_i2c_t *i2c = NULL;

void open_input(void) {
	js = getJoystickDevice();
	i2c = geti2cDevice();
}

void close_input(void) {
	if (js != NULL) {
		freeJoystick(js);
		js = NULL;
	}
	if (i2c != NULL) {
		freei2cDevice(i2c);
		i2c = NULL;
	}
}

void check_input(void(*callback)(unsigned int), int delay) {
	if (js == NULL) return;
	pollJoystick(js, callback, delay);
}

Direction get_tilt_direction(void) {
	if (i2c == NULL) return DIR_RIGHT;

	coordinate_t accel;

	if(getAccelData(i2c, &accel) != 0) {
		return DIR_RIGHT;
	}

	double x = accel.x / 16384.0;
	double y = accel.y / 16384.0;

	double threshold = 0.25;

	double abs_x = fabs(x);
	double abs_y = fabs(y);

	if (abs_x > abs_y && abs_x > threshold) {
		if (x > 0) {
			return DIR_RIGHT;
		} else {
			return DIR_LEFT;
		}
	} else if (abs_y > abs_x && abs_y > threshold) {
		if (y > 0) {
			return DIR_DOWN;
		} else {
			return DIR_UP;
		}
	}
	return DIR_RIGHT;
} 
