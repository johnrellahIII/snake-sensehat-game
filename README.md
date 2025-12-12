John Rellah, Student ID:702769594
This project was completed individually 

- Implemented the full game logic, including movement, food spawning, collision detection, and score handling
- Developed all rendering functions for the Sense Hat
- Integrated game-over and start up animations, source displays, and reset behavior
- Wrote the makefile

This project is an implementation of the classic snake game designed to run on the Sense Hat
The player controls the snake using:
- Joystick on Pi OR
- Physical tilting of the Raspberry pi

The objective is to eat as many food items as possible, causing the snake to grow and the score to increase.
The game ends when the snake collides with itself. Upon game over, a visual score display appears,showing the final score as rows of illuminated LEDs

To build, run make clean, then make, then ./snake
