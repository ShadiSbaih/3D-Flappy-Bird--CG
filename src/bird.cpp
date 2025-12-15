#include "../include/bird.h"
#include "../include/config.h"
#include "../include/game.h"
#include <algorithm>
#include <cmath>

#ifdef _WIN32
#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")
#endif

Bird bird_state;
float wing_animation_time = 0.0f;
float flap_effect_timer = 0.0f;
int total_flaps = 0;

namespace {
void drawWing(float wing_angle, bool is_left) {
    const float side = is_left ? 1.0f : -1.0f;

    glPushMatrix();
    glTranslatef(-0.05f, 0.02f, side * BIRD_RADIUS * 0.75f);
    glRotatef(side * 10.0f, 0.0f, 1.0f, 0.0f);
    glRotatef(is_left ? wing_angle : -wing_angle, 1.0f, 0.0f, 0.0f);
    glScalef(0.9f, 0.12f, 0.45f);
    glutSolidSphere(BIRD_RADIUS * 0.9f, 16, 8);
    glPopMatrix();
}

void drawEye(float side) {
    glPushMatrix();
    glTranslatef(BIRD_RADIUS * 0.65f, BIRD_RADIUS * 0.35f, side * BIRD_RADIUS * 0.35f);

    glColor3f(1.0f, 1.0f, 1.0f);
    glutSolidSphere(BIRD_RADIUS * 0.2f, 12, 12);

    glTranslatef(BIRD_RADIUS * 0.08f, 0.0f, 0.0f);
    glColor3f(0.35f, 0.25f, 0.12f);
    glutSolidSphere(BIRD_RADIUS * 0.12f, 10, 10);

    glTranslatef(BIRD_RADIUS * 0.04f, 0.0f, 0.0f);
    glColor3f(0.0f, 0.0f, 0.0f);
    glutSolidSphere(BIRD_RADIUS * 0.08f, 8, 8);

    glPushMatrix();
    glTranslatef(-BIRD_RADIUS * 0.02f, BIRD_RADIUS * 0.03f, -side * BIRD_RADIUS * 0.01f);
    glColor3f(1.0f, 1.0f, 1.0f);
    glutSolidSphere(BIRD_RADIUS * 0.04f, 6, 6);
    glPopMatrix();

    glPopMatrix();
}
}

void resetBird() {
    bird_state.pos_x = 0.0f;
    bird_state.pos_y = 0.0f;
    bird_state.pos_z = 0.0f;
    bird_state.vel_y = 0.0f;
    bird_state.rotation_pitch = 0.0f;
    bird_state.forward_speed_z = PIPE_INITIAL_SPEED;
    bird_state.is_alive = true;
}

void playFlapSound() {
#ifdef _WIN32
    // Only play sound if not muted
    if (!isSoundMuted()) {
        // Play custom wing flap WAV file asynchronously
        PlaySound(TEXT("src\\wing-flap.wav"), NULL, SND_FILENAME | SND_ASYNC);
    }
#endif
}

void updateBird(float dt) {
    if (!bird_state.is_alive) return;

    // Apply gravity
    bird_state.vel_y -= GAME_GRAVITY * dt;

    // Clamp vertical velocity
    bird_state.vel_y = std::max(-MAX_VERTICAL_SPEED, std::min(bird_state.vel_y, MAX_VERTICAL_SPEED));

    // Update position
    bird_state.pos_y += bird_state.vel_y * dt;

    // Update Z position
    bird_state.pos_z += bird_state.forward_speed_z * dt;

    // Visual: rotation based on velocity
    bird_state.rotation_pitch = std::max(-45.0f, std::min(45.0f, bird_state.vel_y * 5.0f));
}

void drawBirdModel() {
    // Per-bird material tweak for crisper highlights
    if (isDarkMode()) {
        GLfloat spec[] = {1.0f, 1.0f, 1.0f, 1.0f};
        GLfloat shiny[] = {180.0f};
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, shiny);
    }

    // Body (Sphere)
    glColor3f(1.0f, 0.8f, 0.0f);
    glPushMatrix();
    glutSolidSphere(BIRD_RADIUS, BIRD_SLICES, BIRD_STACKS);
    glPopMatrix();

    // Beak (Cone)
    glColor3f(1.0f, 0.5f, 0.0f);
    glPushMatrix();
    glTranslatef(BIRD_RADIUS * 0.8f, 0.0f, 0.0f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    glutSolidCone(BIRD_RADIUS * 0.3f, BIRD_RADIUS * 0.8f, 10, 2);
    glPopMatrix();

    // Animated Wings
    float wing_angle = std::sin(wing_animation_time * 10.0f) * 28.0f;
    if (flap_effect_timer > 0.0f) {
        wing_angle += 20.0f;
    }

    glColor3f(0.95f, 0.75f, 0.15f);
    drawWing(wing_angle, true);
    drawWing(wing_angle, false);

    // Eyes
    drawEye(1.0f);
    drawEye(-1.0f);

    // Glow halo in dark mode (additive blending, no lighting)
    if (isDarkMode()) {
        glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT);
        glDisable(GL_LIGHTING);
        glEnable(GL_BLEND);
        glBlendFunc(GL_ONE, GL_ONE);
        float pulse = 0.5f + 0.5f * std::sin(glutGet(GLUT_ELAPSED_TIME) * 0.002f);
        float alpha = 0.05f + 0.05f * pulse;
        glColor4f(1.0f, 0.85f, 0.2f, alpha);

        glPushMatrix();
        glScalef(1.45f, 1.45f, 1.45f);
        glutSolidSphere(BIRD_RADIUS, BIRD_SLICES, BIRD_STACKS);
        glPopMatrix();

        glPopAttrib();
    }
}

void flap() {
    if (getCurrentState() == GameState::START) {
        playFlapSound();
        resetGame();
    }
    else if (getCurrentState() == GameState::PLAYING) {
        bird_state.vel_y = FLAP_IMPULSE;
        flap_effect_timer = 0.2f;
        total_flaps++;
        playFlapSound();
    }
}
