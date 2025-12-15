#include "../include/input.h"
#include "../include/config.h"
#include "../include/game.h"
#include "../include/bird.h"
#include "../include/camera.h"
#include <iostream>
#include <cmath>

float light_dir_x = 1.0f, light_dir_y = 1.0f, light_dir_z = 1.0f;
GLfloat light_position[] = { 1.0f, 1.0f, 1.0f, 0.0f };

void handleKeyboard(unsigned char key, int x, int y) {
    switch (key) {
    case 27: // ESC key
        saveHighScore();
        exit(0);
        break;
    case ' ': // Spacebar
    case 'w':
    case 'W':
        flap();
        break;
    case 'p':
    case 'P':
        if (getCurrentState() == GameState::PLAYING) {
            setCurrentState(GameState::PAUSED);
            std::cout << "Game Paused." << std::endl;
        }
        else if (getCurrentState() == GameState::PAUSED) {
            setCurrentState(GameState::PLAYING);
            std::cout << "Game Resumed." << std::endl;
        }
        break;
    case 'r':
    case 'R':
        if (getCurrentState() == GameState::GAME_OVER || getCurrentState() == GameState::START) {
            resetGame();
        }
        break;
    case '1':
        // Third Person View
        setCameraMode(CameraMode::THIRD_PERSON);
        break;
    case '2':
        // Side Scroller View
        setCameraMode(CameraMode::SIDE_SCROLLER);
        break;
    case '3':
        // Cinematic View
        setCameraMode(CameraMode::CINEMATIC);
        break;
    case '4':
        // First Person View
        setCameraMode(CameraMode::FIRST_PERSON);
        break;
    case 't':
    case 'T':
        toggleDarkMode();
        std::cout << "Theme: " << (isDarkMode() ? "Dark Mode" : "Light Mode") << std::endl;
        break;
    case 'd':
    case 'D':
        toggleDebugMode();
        std::cout << "Debug Mode: " << (isDebugMode() ? "ON" : "OFF") << std::endl;
        break;
    case 'm':
    case 'M':
        toggleMute();
        std::cout << "Sound: " << (isSoundMuted() ? "MUTED" : "ON") << std::endl;
        break;
    }
    glutPostRedisplay();
}

void handleSpecialKeyboard(int key, int x, int y) {
    float angle_step = 0.1f;

    switch (key) {
    case GLUT_KEY_UP:
        light_dir_y += angle_step;
        break;
    case GLUT_KEY_DOWN:
        light_dir_y -= angle_step;
        break;
    case GLUT_KEY_LEFT:
        light_dir_x -= angle_step;
        break;
    case GLUT_KEY_RIGHT:
        light_dir_x += angle_step;
        break;
    }

    float len = std::sqrt(light_dir_x * light_dir_x + light_dir_y * light_dir_y + light_dir_z * light_dir_z);
    light_dir_x /= len;
    light_dir_y /= len;
    light_dir_z /= len;

    glutPostRedisplay();
}

void handleMouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        flap();
    }
    glutPostRedisplay();
}
