#include "../include/pipes.h"
#include "../include/config.h"
#include "../include/bird.h"
#include "../include/game.h"
#include <random>
#include <algorithm>

std::vector<Pipe> pipes;
float current_pipe_speed = PIPE_INITIAL_SPEED;

// Random number generators
static std::default_random_engine generator;
static std::uniform_real_distribution<float> y_dist(-3.0f, 3.0f);
static std::uniform_real_distribution<float> z_dist(PIPE_SPACING_MIN, PIPE_SPACING_MAX);

void spawnPipe(float z_pos) {
    Pipe new_pipe;
    new_pipe.center_y = y_dist(generator);
    new_pipe.pos_z = z_pos;
    new_pipe.passed = false;
    pipes.push_back(new_pipe);
}

void initPipes() {
    pipes.clear();
    float z_pos = 30.0f;
    for (int i = 0; i < MAX_PIPE_COUNT; ++i) {
        spawnPipe(z_pos);
        z_pos += z_dist(generator);
    }
}

void updatePipes(float dt) {
    for (auto& pipe : pipes) {
        pipe.pos_z -= current_pipe_speed * dt;

        if (!pipe.passed && pipe.pos_z < bird_state.pos_z) {
            pipe.passed = true;
            incrementScore();
        }

        if (pipe.pos_z < bird_state.pos_z - 30.0f) {
            float max_z = bird_state.pos_z;
            for (const auto& p : pipes) {
                max_z = std::max(max_z, p.pos_z);
            }
            pipe.center_y = y_dist(generator);
            pipe.pos_z = max_z + z_dist(generator);
            pipe.passed = false;
        }
    }
}

void drawPipeSegment(float height) {
    glPushMatrix();

    // Base column
    if (isDarkMode()) {
        glColor3f(0.04f, 0.35f, 0.12f);  // darker green
    } else {
        glColor3f(0.0f, 0.6f, 0.2f);     // bright green
    }

    if (isDarkMode()) {
        GLfloat emission[] = { 0.0f, 0.25f, 0.05f, 1.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emission);
    }
    
    glScalef(PIPE_WIDTH, height, PIPE_DEPTH);
    glutSolidCube(1.0f);

    glPopMatrix();

    // Top cap slightly above to avoid z-fighting with cube face
    const float cap_height = 0.15f;
    const float epsilon = 0.01f; // lift slightly
    const float cap_radius = PIPE_WIDTH * 0.6f;

    glColor3f(0.2f, 0.7f, 0.25f);
    glPushMatrix();
    glTranslatef(0.0f, height * 0.5f + cap_height * 0.5f + epsilon, 0.0f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    glutSolidCylinder(cap_radius, cap_height, 24, 1);
    glPopMatrix();
    
    if (isDarkMode()) {
        GLfloat no_emission[] = { 0.0f, 0.0f, 0.0f, 1.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, no_emission);
    }
}

bool checkCollision(const Pipe& pipe) {
    // Ground/Ceiling collision
    if (bird_state.pos_y - BIRD_RADIUS <= GROUND_Y + 0.1f ||
        bird_state.pos_y + BIRD_RADIUS >= CEILING_Y - 0.1f) {
        return true;
    }

    // Pipe collision - use dynamic gap size
    const float pipe_z_start = pipe.pos_z - PIPE_DEPTH / 2.0f;
    const float pipe_z_end = pipe.pos_z + PIPE_DEPTH / 2.0f;
    const float pipe_x_start = -PIPE_WIDTH / 2.0f;
    const float pipe_x_end = PIPE_WIDTH / 2.0f;

    if (bird_state.pos_z >= pipe_z_start && bird_state.pos_z <= pipe_z_end) {
        if (bird_state.pos_x >= pipe_x_start - BIRD_RADIUS && 
            bird_state.pos_x <= pipe_x_end + BIRD_RADIUS) {
            // Use current dynamic gap size instead of constant
            float current_gap = getCurrentGapSize();
            const float gap_bottom = pipe.center_y - current_gap / 2.0f;
            const float gap_top = pipe.center_y + current_gap / 2.0f;
            
            if (bird_state.pos_y - BIRD_RADIUS < gap_bottom || 
                bird_state.pos_y + BIRD_RADIUS > gap_top) {
                return true;
            }
        }
    }

    return false;
}
