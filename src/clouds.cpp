#include "../include/clouds.h"
#include "../include/config.h"
#include "../include/bird.h"
#include <random>

std::vector<Cloud> clouds;

// Random distributions for clouds
static std::default_random_engine generator;
static std::uniform_real_distribution<float> cloud_x_dist(CLOUD_MIN_X, CLOUD_MAX_X);
static std::uniform_real_distribution<float> cloud_y_dist(CLOUD_MIN_Y, CLOUD_MAX_Y);
static std::uniform_real_distribution<float> cloud_z_dist(0.0f, CLOUD_SPAWN_DISTANCE);
static std::uniform_real_distribution<float> cloud_size_dist(CLOUD_SIZE_MIN, CLOUD_SIZE_MAX);
static std::uniform_real_distribution<float> cloud_speed_dist(0.3f, 1.0f);

void spawnCloud(float z_pos) {
    Cloud new_cloud;
    new_cloud.pos_x = cloud_x_dist(generator);
    new_cloud.pos_y = cloud_y_dist(generator);
    new_cloud.pos_z = z_pos;
    new_cloud.size = cloud_size_dist(generator);
    new_cloud.speed_multiplier = cloud_speed_dist(generator);
    clouds.push_back(new_cloud);
}

void initClouds() {
    clouds.clear();
    for (int i = 0; i < MAX_CLOUDS; ++i) {
        float z_pos = cloud_z_dist(generator);
        spawnCloud(z_pos);
    }
}

void updateClouds(float dt) {
    for (auto& cloud : clouds) {
        cloud.pos_z -= CLOUD_BASE_SPEED * cloud.speed_multiplier * dt;
        
        if (cloud.pos_z < bird_state.pos_z + CLOUD_DESPAWN_DISTANCE) {
            cloud.pos_x = cloud_x_dist(generator);
            cloud.pos_y = cloud_y_dist(generator);
            cloud.pos_z = bird_state.pos_z + CLOUD_SPAWN_DISTANCE;
            cloud.size = cloud_size_dist(generator);
            cloud.speed_multiplier = cloud_speed_dist(generator);
        }
    }
}

void drawCloud(float size) {
    glColor4f(1.0f, 1.0f, 1.0f, 0.9f);
    
    // Main cloud body
    glPushMatrix();
    glutSolidSphere(size * 0.6f, 10, 10);
    glPopMatrix();
    
    glPushMatrix();
    glTranslatef(size * 0.5f, size * 0.1f, 0.0f);
    glutSolidSphere(size * 0.5f, 10, 10);
    glPopMatrix();
    
    glPushMatrix();
    glTranslatef(-size * 0.4f, size * 0.15f, 0.0f);
    glutSolidSphere(size * 0.45f, 10, 10);
    glPopMatrix();
    
    // Smaller puffs
    glPushMatrix();
    glTranslatef(size * 0.2f, size * 0.4f, 0.0f);
    glutSolidSphere(size * 0.35f, 8, 8);
    glPopMatrix();
    
    glPushMatrix();
    glTranslatef(-size * 0.1f, size * 0.35f, 0.0f);
    glutSolidSphere(size * 0.3f, 8, 8);
    glPopMatrix();
}
