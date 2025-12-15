#ifndef GAME_H
#define GAME_H

enum class GameState { START, PLAYING, PAUSED, GAME_OVER };

// Game state getters/setters
GameState getCurrentState();
void setCurrentState(GameState state);
int getCurrentScore();
void incrementScore();
int getHighScore();
bool isDarkMode();
void toggleDarkMode();
bool isDebugMode();
void toggleDebugMode();
bool isSoundMuted();
void toggleMute();

// Difficulty management
float getCurrentPipeSpeed();
float getCurrentGapSize();
void updateDifficulty();

// Game management
void resetGame();
void updateGame(float dt);
void loadHighScore();
void saveHighScore();

// Timing
extern float delta_time;
extern float game_time_seconds;
extern float ground_offset_z;

// Start grace period (bird auto-fly at start)
extern float start_grace_timer;

#endif // GAME_H
