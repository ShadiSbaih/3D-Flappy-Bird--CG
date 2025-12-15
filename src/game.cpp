#include "../include/game.h"
#include "../include/config.h"
#include "../include/bird.h"
#include "../include/pipes.h"
#include "../include/clouds.h"
#include "../include/camera.h"
#include "../include/hud.h"
#include "../include/input.h"
#include <fstream>
#include <iostream>
#include <algorithm>

// Game State Variables
static GameState current_state = GameState::START;
static int current_score = 0;
static int high_score = 0;
static bool dark_mode = false;
static bool debug_mode = false;
static bool sound_muted = false;

// Timing
float delta_time = 0.0f;
float game_time_seconds = 0.0f;

// Start grace period (seconds)
float start_grace_timer = 0.0f;

// UI State
static float game_over_fade = 0.0f;
static int last_scored_pipe = -1;

// Statistics
static int pipes_hit = 0;
static int perfect_passes = 0;
static float total_distance = 0.0f;
static float game_duration = 0.0f;
static float current_streak = 0.0f;
static float best_streak = 0.0f;

// Ground State
float ground_offset_z = 0.0f;

// Difficulty State
static float current_gap_size = PIPE_GAP_SIZE;

// Getters/Setters
GameState getCurrentState() { return current_state; }
void setCurrentState(GameState state) { current_state = state; }
int getCurrentScore() { return current_score; }
void incrementScore() { 
    current_score++; 
    updateDifficulty(); // Update difficulty when score changes
}
int getHighScore() { return high_score; }
bool isDarkMode() { return dark_mode; }
void toggleDarkMode() { dark_mode = !dark_mode; }
bool isDebugMode() { return debug_mode; }
void toggleDebugMode() { debug_mode = !debug_mode; }
bool isSoundMuted() { return sound_muted; }
void toggleMute() { sound_muted = !sound_muted; }

float getCurrentPipeSpeed() {
    return current_pipe_speed;
}

float getCurrentGapSize() {
    return current_gap_size;
}

void loadHighScore() {
    std::ifstream file(HIGHSCORE_FILE);
    if (file.is_open()) {
        file >> high_score;
        file.close();
        if (high_score < 0) high_score = 0;
    }
    else {
        high_score = 0;
    }
}

void saveHighScore() {
    if (current_score > high_score) {
        high_score = current_score;
    }
    std::ofstream file(HIGHSCORE_FILE);
    if (file.is_open()) {
        file << high_score;
        file.close();
    }
}

void resetGame() {
    loadHighScore();
    current_score = 0;
    current_pipe_speed = PIPE_INITIAL_SPEED;
    current_gap_size = PIPE_GAP_SIZE; // Reset gap size
    resetBird();
    initPipes();
    initClouds();
    ground_offset_z = 0.0f;
    current_state = GameState::PLAYING;
    game_time_seconds = 0.0f;

    // 1 second of gentle auto-fly so the bird doesn't drop immediately
    start_grace_timer = 1.0f;
    bird_state.vel_y = FLAP_IMPULSE * 0.6f; // small initial lift
    
    game_over_fade = 0.0f;
    score_popup_timer = 0.0f;
    last_scored_pipe = -1;
    flap_effect_timer = 0.0f;
    
    total_flaps = 0;
    total_distance = 0.0f;
    game_duration = 0.0f;
    pipes_hit = 0;
    perfect_passes = 0;
    current_streak = 0.0f;
    
    std::cout << "Game Started/Restarted. Speed: " << current_pipe_speed 
              << " | Gap: " << current_gap_size << std::endl;
}

void updateGame(float dt) {
    title_pulse_time += dt;
    wing_animation_time += dt;
    
    if (flap_effect_timer > 0.0f) {
        flap_effect_timer -= dt;
    }
    
    if (score_popup_timer > 0.0f) {
        score_popup_timer -= dt;
    }
    
    if (current_state == GameState::GAME_OVER) {
        game_over_fade += dt * 1.5f;
        game_over_fade = std::min(game_over_fade, 1.0f);
    }
    
    if (current_state == GameState::PLAYING) {
        // During grace, reduce gravity effect and keep some lift
        if (start_grace_timer > 0.0f) {
            start_grace_timer -= dt;
            // Apply a gentle upward bias
            bird_state.vel_y += (FLAP_IMPULSE * 0.5f - GAME_GRAVITY) * dt;
        }

        updateBird(dt);
        updatePipes(dt);
        updateClouds(dt);
        updateCamera(dt);
        game_time_seconds += dt;
        
        game_duration += dt;
        total_distance += current_pipe_speed * dt;
        
        ground_offset_z -= current_pipe_speed * dt;
        if (ground_offset_z <= -GROUND_TILE_SIZE) {
            ground_offset_z += GROUND_TILE_SIZE;
        }

        for (const auto& pipe : pipes) {
            if (checkCollision(pipe)) {
                bird_state.is_alive = false;
                current_state = GameState::GAME_OVER;
                game_over_fade = 0.0f;
                pipes_hit++;
                saveHighScore();
                std::cout << "GAME OVER! Final Score: " << current_score << std::endl;
                std::cout << "Stats - Time: " << (int)game_duration << "s, Flaps: " << total_flaps 
                         << ", Distance: " << (int)total_distance << std::endl;
            }
        }
        
        for (size_t i = 0; i < pipes.size(); ++i) {
            if (!pipes[i].passed && pipes[i].pos_z < bird_state.pos_z) {
                if (last_scored_pipe != (int)i) {
                    score_popup_timer = 0.5f;
                    current_streak++;
                    best_streak = std::max(best_streak, current_streak);
                    last_scored_pipe = (int)i;
                }
            }
        }
    }

    // Update Light Position
    light_position[0] = light_dir_x;
    light_position[1] = light_dir_y;
    light_position[2] = light_dir_z;
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);
}

void updateDifficulty() {
    // Only ramp difficulty after a certain score
    if (current_score < DIFFICULTY_RAMP_START) {
        return;
    }
    
    int difficulty_score = current_score - DIFFICULTY_RAMP_START;
    
    // Increase speed progressively
    float new_speed = PIPE_INITIAL_SPEED + (difficulty_score * SPEED_INCREASE_PER_SCORE);
    current_pipe_speed = std::min(new_speed, MAX_GAME_SPEED);
    
    // Optionally decrease gap size (if GAP_DECREASE_PER_SCORE > 0)
    if (GAP_DECREASE_PER_SCORE > 0.0f) {
        float new_gap = PIPE_GAP_SIZE - (difficulty_score * GAP_DECREASE_PER_SCORE);
        current_gap_size = std::max(new_gap, MIN_GAP_SIZE);
    } else {
        current_gap_size = PIPE_GAP_SIZE;
    }
    
    // Update bird's forward speed to match pipe speed
    bird_state.forward_speed_z = current_pipe_speed;
    
    std::cout << "Difficulty Update - Score: " << current_score 
              << " | Speed: " << current_pipe_speed 
              << " | Gap: " << current_gap_size << std::endl;
}
