#ifndef CONFIG_H
#define CONFIG_H

#include <string>

// Cross-platform includes for FreeGLUT and OpenGL
#ifdef _WIN32
// Define NOMINMAX to prevent Windows from defining min/max macros
#define NOMINMAX
#include <windows.h>
#endif
#include <GL/freeglut.h>

// Define M_PI if not already defined
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// --- Configuration Constants ---

// Game Physics & Difficulty
constexpr float GAME_GRAVITY = 20.0f;
constexpr float FLAP_IMPULSE = 8.0f;
constexpr float MAX_VERTICAL_SPEED = 12.0f;
constexpr float PIPE_INITIAL_SPEED = 5.0f;
constexpr float SPEED_SCALE_FACTOR = 0.5f;
constexpr float MAX_GAME_SPEED = 15.0f;

// Difficulty Progression
constexpr float SPEED_INCREASE_PER_SCORE = 0.15f;  // Speed increase per point scored
constexpr float GAP_DECREASE_PER_SCORE = 0.05f;    // Gap shrinks per point (0 = disabled)
constexpr float MIN_GAP_SIZE = 3.0f;                // Minimum gap size (don't go smaller)
constexpr int DIFFICULTY_RAMP_START = 5;            // Score at which difficulty starts ramping

// Theme Configuration
constexpr float LIGHT_MODE_BG_R = 0.5f;
constexpr float LIGHT_MODE_BG_G = 0.7f;
constexpr float LIGHT_MODE_BG_B = 1.0f;
constexpr float DARK_MODE_BG_R = 0.05f;
constexpr float DARK_MODE_BG_G = 0.07f;
constexpr float DARK_MODE_BG_B = 0.18f;

// Bird Geometry & Collision
constexpr float BIRD_RADIUS = 0.5f;
constexpr float BIRD_HEIGHT = 1.0f;
constexpr int BIRD_SLICES = 20;
constexpr int BIRD_STACKS = 20;

// Pipe Geometry & Spawning
constexpr float PIPE_WIDTH = 2.0f;
constexpr float PIPE_DEPTH = 2.0f;
constexpr float PIPE_HEIGHT_MAX = 50.0f;
constexpr float PIPE_GAP_SIZE = 4.5f;
constexpr float PIPE_SPACING_MIN = 12.0f;
constexpr float PIPE_SPACING_MAX = 16.0f;
constexpr int MAX_PIPE_COUNT = 10;

// World & Rendering
constexpr float GROUND_Y = -5.0f;
constexpr float CEILING_Y = 5.0f;
constexpr float CAMERA_SMOOTHNESS = 0.05f;
constexpr float FOG_DENSITY = 0.03f;
constexpr float SKYBOX_SIZE = 200.0f;

// Background & Clouds
constexpr int MAX_CLOUDS = 20;
constexpr float CLOUD_SPAWN_DISTANCE = 150.0f;
constexpr float CLOUD_DESPAWN_DISTANCE = -50.0f;
constexpr float CLOUD_MIN_Y = 3.0f;
constexpr float CLOUD_MAX_Y = 15.0f;
constexpr float CLOUD_MIN_X = -30.0f;
constexpr float CLOUD_MAX_X = 30.0f;
constexpr float CLOUD_BASE_SPEED = 2.0f;
constexpr float CLOUD_SIZE_MIN = 2.0f;
constexpr float CLOUD_SIZE_MAX = 5.0f;

// Ground Pattern
constexpr float GROUND_TILE_SIZE = 10.0f;
constexpr int GROUND_TILE_COUNT = 30;

// Window & Timing
constexpr int TARGET_FPS = 60;
constexpr float TARGET_DELTA_TIME = 1.0f / TARGET_FPS;

// High Score File
const std::string HIGHSCORE_FILE = "highscore.txt";

#endif // CONFIG_H
