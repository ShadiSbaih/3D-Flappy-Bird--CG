#ifndef CLOUDS_H
#define CLOUDS_H

#include <vector>

struct Cloud {
    float pos_x;
    float pos_y;
    float pos_z;
    float size;
    float speed_multiplier;
};

extern std::vector<Cloud> clouds;

void initClouds();
void spawnCloud(float z_pos);
void updateClouds(float dt);
void drawCloud(float size);

#endif // CLOUDS_H
