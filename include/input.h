#ifndef INPUT_H
#define INPUT_H

#include "config.h"

void handleKeyboard(unsigned char key, int x, int y);
void handleSpecialKeyboard(int key, int x, int y);
void handleMouse(int button, int state, int x, int y);

extern float light_dir_x, light_dir_y, light_dir_z;
extern GLfloat light_position[];

#endif // INPUT_H
