#ifndef BIRD_H
#define BIRD_H

struct Bird {
    float pos_x = 0.0f;
    float pos_y = 0.0f;
    float pos_z = 0.0f;
    float vel_y = 0.0f;
    float rotation_pitch = 0.0f;
    float forward_speed_z = 0.0f;
    bool is_alive = true;
};

extern Bird bird_state;
extern float wing_animation_time;
extern float flap_effect_timer;
extern int total_flaps;

void resetBird();
void updateBird(float dt);
void drawBirdModel();
void flap();

#endif // BIRD_H
