#ifndef PIPES_H
#define PIPES_H

#include <vector>

struct Pipe {
    float center_y;
    float pos_z;
    bool passed;
};

extern std::vector<Pipe> pipes;
extern float current_pipe_speed;

void initPipes();
void spawnPipe(float z_pos);
void updatePipes(float dt);
void drawPipeSegment(float height);
bool checkCollision(const Pipe& pipe);

#endif // PIPES_H
