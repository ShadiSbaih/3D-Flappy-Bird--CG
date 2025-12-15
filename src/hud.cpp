#include "../include/hud.h"
#include "../include/config.h"
#include "../include/game.h"
#include "../include/camera.h"
#include "../include/rendering.h"
#include <cmath>

float title_pulse_time = 0.0f;
float score_popup_timer = 0.0f;

void renderBitmapString(int x, int y, const std::string& str, void* font) {
    glRasterPos2i(x, y);
    for (char c : str) {
        glutBitmapCharacter(font, c);
    }
}

void renderStrokeString(int x, int y, const std::string& str, float scale) {
    glPushMatrix();
    glTranslatef((float)x, (float)y, 0.0f);
    glScalef(scale / 1000.0f, scale / 1000.0f, scale / 1000.0f);

    for (char c : str) {
        glutStrokeCharacter(GLUT_STROKE_ROMAN, c);
    }
    glPopMatrix();
}

void renderMetadataBox() {
    int w = glutGet(GLUT_WINDOW_WIDTH);
    int h = glutGet(GLUT_WINDOW_HEIGHT);
    
    // Box dimensions and position - increased height for difficulty info
    int box_width = 180;
    int box_height = 115;  // Increased from 85 to fit difficulty info
    int box_x = w - box_width - 15;  // 15px from right edge
    int box_y = h - box_height - 15; // 15px from top edge
    
    // Draw semi-transparent background
    glColor4f(0.0f, 0.0f, 0.0f, 0.7f);
    glBegin(GL_QUADS);
    glVertex2f(box_x, box_y);
    glVertex2f(box_x + box_width, box_y);
    glVertex2f(box_x + box_width, box_y + box_height);
    glVertex2f(box_x, box_y + box_height);
    glEnd();
    
    // Draw border
    glColor4f(0.3f, 0.6f, 0.9f, 0.8f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(box_x, box_y);
    glVertex2f(box_x + box_width, box_y);
    glVertex2f(box_x + box_width, box_y + box_height);
    glVertex2f(box_x, box_y + box_height);
    glEnd();
    
    // Get game state string
    std::string state_str;
    switch (getCurrentState()) {
        case GameState::START:
            state_str = "START";
            glColor3f(0.2f, 1.0f, 0.3f);
            break;
        case GameState::PLAYING:
            state_str = "PLAYING";
            glColor3f(0.2f, 1.0f, 0.3f);
            break;
        case GameState::PAUSED:
            state_str = "PAUSED";
            glColor3f(1.0f, 1.0f, 0.0f);
            break;
        case GameState::GAME_OVER:
            state_str = "GAME OVER";
            glColor3f(1.0f, 0.3f, 0.3f);
            break;
    }
    
    // Get camera mode string
    std::string camera_str;
    switch (current_camera_mode) {
        case CameraMode::THIRD_PERSON:
            camera_str = "3RD PERSON";
            break;
        case CameraMode::SIDE_SCROLLER:
            camera_str = "SIDE VIEW";
            break;
        case CameraMode::CINEMATIC:
            camera_str = "CINEMATIC";
            break;
        case CameraMode::FIRST_PERSON:
            camera_str = "1ST PERSON";
            break;
    }
    
    // Get difficulty info
    char speed_str[32];
    snprintf(speed_str, sizeof(speed_str), "%.1fx", getCurrentPipeSpeed() / PIPE_INITIAL_SPEED);
    
    // Render labels
    glColor3f(0.7f, 0.7f, 0.7f);
    renderBitmapString(box_x + 10, box_y + box_height - 20, "STATE:", GLUT_BITMAP_HELVETICA_12);
    renderBitmapString(box_x + 10, box_y + box_height - 50, "POV:", GLUT_BITMAP_HELVETICA_12);
    renderBitmapString(box_x + 10, box_y + box_height - 80, "SPEED:", GLUT_BITMAP_HELVETICA_12);
    
    // Render values with color coding
    // State value
    switch (getCurrentState()) {
        case GameState::START:
        case GameState::PLAYING:
            glColor3f(0.2f, 1.0f, 0.3f);
            break;
        case GameState::PAUSED:
            glColor3f(1.0f, 1.0f, 0.0f);
            break;
        case GameState::GAME_OVER:
            glColor3f(1.0f, 0.3f, 0.3f);
            break;
    }
    renderBitmapString(box_x + 10, box_y + box_height - 35, state_str, GLUT_BITMAP_HELVETICA_12);
    
    // Camera/POV value
    glColor3f(0.3f, 0.8f, 1.0f);
    renderBitmapString(box_x + 10, box_y + box_height - 65, camera_str, GLUT_BITMAP_HELVETICA_12);
    
    // Difficulty/Speed value with color coding based on difficulty
    float speed_mult = getCurrentPipeSpeed() / PIPE_INITIAL_SPEED;
    if (speed_mult >= 2.5f) {
        glColor3f(1.0f, 0.0f, 0.0f); // Red - extreme
    } else if (speed_mult >= 2.0f) {
        glColor3f(1.0f, 0.5f, 0.0f); // Orange - very hard
    } else if (speed_mult >= 1.5f) {
        glColor3f(1.0f, 1.0f, 0.0f); // Yellow - hard
    } else {
        glColor3f(0.2f, 1.0f, 0.3f); // Green - normal
    }
    renderBitmapString(box_x + 10, box_y + box_height - 95, speed_str, GLUT_BITMAP_HELVETICA_12);
}

void renderHUD() {
    setupOrthographicView();
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    int w = glutGet(GLUT_WINDOW_WIDTH);
    int h = glutGet(GLUT_WINDOW_HEIGHT);

    // Sound Mute Indicator in top right corner
    int mute_box_size = 40;
    int mute_box_x = w - mute_box_size - 15;
    int mute_box_y = h - mute_box_size - 15;
    
    // Draw background box
    if (isSoundMuted()) {
        glColor4f(0.8f, 0.2f, 0.2f, 0.7f); // Red when muted
    } else {
        glColor4f(0.2f, 0.8f, 0.3f, 0.7f); // Green when sound is on
    }
    
    glBegin(GL_QUADS);
    glVertex2f(mute_box_x, mute_box_y);
    glVertex2f(mute_box_x + mute_box_size, mute_box_y);
    glVertex2f(mute_box_x + mute_box_size, mute_box_y + mute_box_size);
    glVertex2f(mute_box_x, mute_box_y + mute_box_size);
    glEnd();
    
    // Draw border
    glColor4f(1.0f, 1.0f, 1.0f, 0.9f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(mute_box_x, mute_box_y);
    glVertex2f(mute_box_x + mute_box_size, mute_box_y);
    glVertex2f(mute_box_x + mute_box_size, mute_box_y + mute_box_size);
    glVertex2f(mute_box_x, mute_box_y + mute_box_size);
    glEnd();
    
    // Draw icon/text
    glColor3f(1.0f, 1.0f, 1.0f);
    if (isSoundMuted()) {
        // Draw muted speaker icon (simple X)
        glLineWidth(3.0f);
        glBegin(GL_LINES);
        glVertex2f(mute_box_x + 10, mute_box_y + 10);
        glVertex2f(mute_box_x + mute_box_size - 10, mute_box_y + mute_box_size - 10);
        glVertex2f(mute_box_x + mute_box_size - 10, mute_box_y + 10);
        glVertex2f(mute_box_x + 10, mute_box_y + mute_box_size - 10);
        glEnd();
    } else {
        // Draw speaker icon (simple triangles for sound waves)
        glBegin(GL_TRIANGLES);
        glVertex2f(mute_box_x + 12, mute_box_y + 15);
        glVertex2f(mute_box_x + 12, mute_box_y + 25);
        glVertex2f(mute_box_x + 18, mute_box_y + 20);
        glEnd();
        
        // Sound waves
        glLineWidth(2.0f);
        glBegin(GL_LINES);
        glVertex2f(mute_box_x + 22, mute_box_y + 14);
        glVertex2f(mute_box_x + 26, mute_box_y + 12);
        glVertex2f(mute_box_x + 22, mute_box_y + 20);
        glVertex2f(mute_box_x + 28, mute_box_y + 20);
        glVertex2f(mute_box_x + 22, mute_box_y + 26);
        glVertex2f(mute_box_x + 26, mute_box_y + 28);
        glEnd();
    }

    // Always render the metadata box (in all states)
    renderMetadataBox();

    if (getCurrentState() == GameState::START) {
        float pulse = 1.0f + std::sin(title_pulse_time * 3.0f) * 0.15f;
        
        glColor3f(1.0f, 0.95f, 0.2f);
        renderStrokeString(w / 2 - 280, h / 2 + 150, "3D FLAPPY BIRD", pulse);
        
        glColor4f(1.0f, 0.3f, 0.3f, 0.8f);
        renderStrokeString(w / 2 - 150, h / 2 + 90, "HARD MODE", 0.35f);
        
        glColor4f(1.0f, 1.0f, 1.0f, 0.8f + std::sin(title_pulse_time * 2.0f) * 0.2f);
        renderStrokeString(w / 2 - 250, h / 2 + 30, "Press SPACE to Start", 0.4f);
        
        glColor3f(0.8f, 0.8f, 0.8f);
        renderStrokeString(w / 2 - 200, h / 2 - 50, "Controls:", 0.3f);
        renderStrokeString(w / 2 - 180, h / 2 - 90, "[SPACE] / [W] - Flap", 0.25f);
        renderStrokeString(w / 2 - 180, h / 2 - 120, "[1-4] Camera Views", 0.25f);
        renderStrokeString(w / 2 - 180, h / 2 - 150, "[P] - Pause", 0.25f);
        
        glColor3f(1.0f, 0.84f, 0.0f);
        std::string hs = "High Score: " + std::to_string(getHighScore());
        renderStrokeString(w / 2 - 180, h / 2 - 220, hs, 0.35f);
    }
    else if (getCurrentState() == GameState::PLAYING) {
        glColor4f(0.0f, 0.0f, 0.0f, 0.5f);
        std::string score_str = std::to_string(getCurrentScore());
        renderStrokeString(w / 2 - 48, h - 98, score_str, 1.2f);
        
        glColor3f(1.0f, 1.0f, 1.0f);
        renderStrokeString(w / 2 - 50, h - 100, score_str, 1.2f);
        
        if (score_popup_timer > 0.0f) {
            float popup_alpha = score_popup_timer / 0.5f;
            float popup_offset = (0.5f - score_popup_timer) * 100.0f;
            glColor4f(0.2f, 1.0f, 0.3f, popup_alpha);
            renderStrokeString(w / 2 - 30, h / 2 + popup_offset, "+1", 0.8f);
        }
        
        glColor4f(1.0f, 0.84f, 0.0f, 0.7f);
        std::string hs = "Best: " + std::to_string(getHighScore());
        renderStrokeString(w - 200, h - 50, hs, 0.25f);
    }
    else if (getCurrentState() == GameState::PAUSED) {
        glColor4f(0.0f, 0.0f, 0.0f, 0.5f);
        glBegin(GL_QUADS);
        glVertex2f(0, 0);
        glVertex2f(w, 0);
        glVertex2f(w, h);
        glVertex2f(0, h);
        glEnd();
        
        float pulse = 1.0f + std::sin(title_pulse_time * 4.0f) * 0.1f;
        glColor3f(1.0f, 1.0f, 0.0f);
        renderStrokeString(w / 2 - 150, h / 2, "PAUSED", pulse);
        glColor3f(0.8f, 0.8f, 0.8f);
        renderStrokeString(w / 2 - 200, h / 2 - 80, "Press [P] to Resume", 0.4f);
    }
    else if (getCurrentState() == GameState::GAME_OVER) {
        glColor4f(0.0f, 0.0f, 0.0f, 0.7f);
        glBegin(GL_QUADS);
        glVertex2f(0, 0);
        glVertex2f(w, 0);
        glVertex2f(w, h);
        glVertex2f(0, h);
        glEnd();
        
        glColor3f(1.0f, 0.3f, 0.3f);
        std::string title = "GAME OVER";
        renderBitmapString(w / 2 - 80, h - 80, title, GLUT_BITMAP_TIMES_ROMAN_24);
        
        int box_width = 400;
        int box_height = 250;
        int box_x = w / 2 - box_width / 2;
        int box_y = h / 2 - box_height / 2;
        
        glColor4f(0.15f, 0.15f, 0.15f, 0.9f);
        glBegin(GL_QUADS);
        glVertex2f(box_x, box_y);
        glVertex2f(box_x + box_width, box_y);
        glVertex2f(box_x + box_width, box_y + box_height);
        glVertex2f(box_x, box_y + box_height);
        glEnd();
        
        glColor3f(1.0f, 0.84f, 0.0f);
        glLineWidth(4.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(box_x, box_y);
        glVertex2f(box_x + box_width, box_y);
        glVertex2f(box_x + box_width, box_y + box_height);
        glVertex2f(box_x, box_y + box_height);
        glEnd();
        
        glColor3f(1.0f, 1.0f, 1.0f);
        renderBitmapString(w / 2 - 60, box_y + box_height - 40, "YOUR SCORE", GLUT_BITMAP_HELVETICA_18);
        
        std::string score_str = std::to_string(getCurrentScore());
        glColor3f(1.0f, 0.84f, 0.0f);
        renderBitmapString(w / 2 - 20, box_y + box_height - 100, score_str, GLUT_BITMAP_TIMES_ROMAN_24);
        
        if (getCurrentScore() >= getHighScore() && getCurrentScore() > 0) {
            glColor3f(1.0f, 0.84f, 0.0f);
            renderBitmapString(w / 2 - 70, box_y + box_height - 140, "NEW BEST!", GLUT_BITMAP_HELVETICA_18);
        } else {
            glColor3f(0.7f, 0.7f, 0.7f);
            std::string hs = "Best: " + std::to_string(getHighScore());
            renderBitmapString(w / 2 - 50, box_y + box_height - 140, hs, GLUT_BITMAP_HELVETICA_18);
        }
        
        float pulse = 1.0f + std::sin(title_pulse_time * 5.0f) * 0.1f;
        int btn_width = 300;
        int btn_height = 50;
        int btn_x = w / 2 - btn_width / 2;
        int btn_y = box_y + 40;
        
        glColor4f(0.2f, 0.8f, 0.3f, 0.8f * pulse);
        glBegin(GL_QUADS);
        glVertex2f(btn_x, btn_y);
        glVertex2f(btn_x + btn_width, btn_y);
        glVertex2f(btn_x + btn_width, btn_y + btn_height);
        glVertex2f(btn_x, btn_y + btn_height);
        glEnd();
        
        glColor3f(1.0f, 1.0f, 1.0f);
        glLineWidth(3.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(btn_x, btn_y);
        glVertex2f(btn_x + btn_width, btn_y);
        glVertex2f(btn_x + btn_width, btn_y + btn_height);
        glVertex2f(btn_x, btn_y + btn_height);
        glEnd();
        
        glColor3f(1.0f, 1.0f, 1.0f);
        renderBitmapString(btn_x + 40, btn_y + 20, "PRESS [R] TO RESTART", GLUT_BITMAP_HELVETICA_18);
    }

    glDisable(GL_BLEND);
    restorePerspectiveView();
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}
