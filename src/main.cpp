#include "../include/config.h"
#include "../include/game.h"
#include "../include/bird.h"
#include "../include/pipes.h"
#include "../include/clouds.h"
#include "../include/camera.h"
#include "../include/rendering.h"
#include "../include/input.h"
#include <iostream>
#include <chrono>

static long long last_time_ms = 0;

void display() {
    long long current_time_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();

    if (last_time_ms == 0) last_time_ms = current_time_ms;
    delta_time = (current_time_ms - last_time_ms) / 1000.0f;
    last_time_ms = current_time_ms;

    updateGame(delta_time);
    renderScene();
}

void idle() {
    glutPostRedisplay();
}

void timer(int value) {
    glutPostRedisplay();
    glutTimerFunc(1000 / TARGET_FPS, timer, 0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("3D Flappy Bird - OpenGL/FreeGLUT");

    std::cout << "--- 3D Flappy Bird Controls ---" << std::endl;
    std::cout << "[Space]/[W]/[LMB]: Flap" << std::endl;
    std::cout << "[P]: Pause/Resume" << std::endl;
    std::cout << "[R]: Restart" << std::endl;
    std::cout << "[1]: Third Person View" << std::endl;
    std::cout << "[2]: Side Scroller View" << std::endl;
    std::cout << "[3]: Cinematic View" << std::endl;
    std::cout << "[4]: First Person View" << std::endl;
    std::cout << "[T]: Toggle Dark/Light Theme" << std::endl;
    std::cout << "[Arrow Keys]: Adjust Light Direction" << std::endl;
    std::cout << "[Esc]: Exit" << std::endl;

    initializeRendering();
    loadHighScore();
    resetBird();
    initPipes();
    initClouds();
    initCamera();  // Initialize camera position before first render

    glutDisplayFunc(display);
    glutIdleFunc(idle);
    glutKeyboardFunc(handleKeyboard);
    glutSpecialFunc(handleSpecialKeyboard);
    glutMouseFunc(handleMouse);
    glutReshapeFunc(handleReshape);
    glutTimerFunc(0, timer, 0);

    glutMainLoop();

    return 0;
}
