#include "../include/rendering.h"
#include "../include/config.h"
#include "../include/game.h"
#include "../include/bird.h"
#include "../include/pipes.h"
#include "../include/clouds.h"
#include "../include/camera.h"
#include "../include/hud.h"
#include <cmath>
#include <iostream>

extern float ground_offset_z;
extern float light_dir_x, light_dir_y, light_dir_z;
extern GLfloat light_position[];

void initializeRendering() {
    glClearColor(0.5f, 0.7f, 1.0f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glShadeModel(GL_SMOOTH);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glEnable(GL_LIGHTING);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    // Ensure normals stay correct after non-uniform scaling (for tall pipes, etc.)
    glEnable(GL_NORMALIZE);

    GLfloat material_specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    GLfloat material_shininess[] = { 120.0f }; // increased for stronger highlights
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, material_specular);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, material_shininess);

    glEnable(GL_LIGHT0);
    GLfloat light_ambient[] = { 0.1f, 0.1f, 0.1f, 1.0f };
    GLfloat light_diffuse[] = { 0.9f, 0.9f, 0.9f, 1.0f };
    GLfloat light_specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light_specular);

    glEnable(GL_FOG);
    GLfloat fogColor[] = { 0.5f, 0.7f, 1.0f, 1.0f };
    glFogfv(GL_FOG_COLOR, fogColor);
    glFogi(GL_FOG_MODE, GL_EXP);
    glFogf(GL_FOG_DENSITY, FOG_DENSITY);
    glFogf(GL_FOG_START, 20.0f);
    glFogf(GL_FOG_END, 80.0f);
}

void setupPerspectiveView() {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (double)glutGet(GLUT_WINDOW_WIDTH) / (double)glutGet(GLUT_WINDOW_HEIGHT), 0.1, 1000.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    float look_at_x, look_at_y, look_at_z;

    if (current_camera_mode == CameraMode::FIRST_PERSON) {
        // First person: look far ahead from bird's perspective
        look_at_x = bird_state.pos_x;
        look_at_y = bird_state.pos_y;
        look_at_z = bird_state.pos_z + 100.0f; // Look far ahead
    }
    else if (current_camera_mode == CameraMode::CINEMATIC) {
        look_at_x = bird_state.pos_x;
        look_at_y = bird_state.pos_y;
        look_at_z = bird_state.pos_z;
    }
    else {
        look_at_x = bird_state.pos_x;
        look_at_y = bird_state.pos_y;
        look_at_z = bird_state.pos_z + 10.0f;
    }

    gluLookAt(current_cam_x, current_cam_y, current_cam_z,
        look_at_x, look_at_y, look_at_z,
        0.0, 1.0, 0.0);
}

void setupOrthographicView() {
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, glutGet(GLUT_WINDOW_WIDTH), 0, glutGet(GLUT_WINDOW_HEIGHT));

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
}

void restorePerspectiveView() {
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
}

void drawSkybox() {
    glDisable(GL_LIGHTING);
    glDepthMask(GL_FALSE);
    
    glPushMatrix();
    glTranslatef(current_cam_x, current_cam_y, current_cam_z);
    
    const int slices = 24;
    const int stacks = 12;
    const float radius = SKYBOX_SIZE * 0.8f;
    
    for (int i = 0; i < stacks; ++i) {
        float lat0 = M_PI * (-0.5f + (float)i / stacks);
        float lat1 = M_PI * (-0.5f + (float)(i + 1) / stacks);
        float z0 = std::sin(lat0);
        float z1 = std::sin(lat1);
        float r0 = std::cos(lat0);
        float r1 = std::cos(lat1);
        
        float t0 = (float)i / stacks;
        float t1 = (float)(i + 1) / stacks;
        
        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= slices; ++j) {
            float lng = 2 * M_PI * (float)j / slices;
            float x = std::cos(lng);
            float y = std::sin(lng);
            
            if (isDarkMode()) {
                glColor3f(0.05f + t1 * 0.1f, 0.07f + t1 * 0.08f, 0.18f + t1 * 0.15f);
                glVertex3f(x * r1 * radius, y * r1 * radius, z1 * radius);
                
                glColor3f(0.05f + t0 * 0.1f, 0.07f + t0 * 0.08f, 0.18f + t0 * 0.15f);
                glVertex3f(x * r0 * radius, y * r0 * radius, z0 * radius);
            } else {
                glColor3f(0.4f + t1 * 0.3f, 0.6f + t1 * 0.2f, 0.9f + t1 * 0.1f);
                glVertex3f(x * r1 * radius, y * r1 * radius, z1 * radius);
                
                glColor3f(0.4f + t0 * 0.3f, 0.6f + t0 * 0.2f, 0.9f + t0 * 0.1f);
                glVertex3f(x * r0 * radius, y * r0 * radius, z0 * radius);
            }
        }
        glEnd();
    }
    
    glPopMatrix();
    
    glDepthMask(GL_TRUE);
    glEnable(GL_LIGHTING);
}

void drawGroundAndCeiling() {
    // Semi-transparent ceiling only
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.3f, 0.3f, 0.3f, 0.15f);
    
    glPushMatrix();
    glTranslatef(0.0f, CEILING_Y, bird_state.pos_z);
    glScalef(500.0f, 0.02f, 500.0f);
    glutSolidCube(1.0f);
    glPopMatrix();
    
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
    
    // Reset color
    glColor3f(1.0f, 1.0f, 1.0f);
}

// Draw a thin filled floor strip under the path only (centered on X=0)
static void drawPathFloor()
{
    const float thickness = 0.2f;        // thin slab
    const float width = 12.0f;           // path width (covers gameplay lane)
    const float lengthBehind = 60.0f;    // draw a bit behind the bird
    const float lengthAhead = 220.0f;    // draw far ahead into fog

    const float totalLen = lengthAhead + lengthBehind;
    const float centerZ = bird_state.pos_z + (lengthAhead - lengthBehind) * 0.5f;

    // Always render filled and brown regardless of debug wireframe
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_POLYGON_BIT);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glDisable(GL_LIGHTING);
    glDisable(GL_BLEND);
    glColor3f(0.45f, 0.29f, 0.12f); // brown

    glPushMatrix();
    glTranslatef(0.0f, GROUND_Y - thickness * 0.5f, centerZ);
    glScalef(width, thickness, totalLen);
    glutSolidCube(1.0f);
    glPopMatrix();

    glPopAttrib();
}

void renderScene() {
    if (isDarkMode()) {
        glClearColor(DARK_MODE_BG_R, DARK_MODE_BG_G, DARK_MODE_BG_B, 1.0f);
    } else {
        glClearColor(LIGHT_MODE_BG_R, LIGHT_MODE_BG_G, LIGHT_MODE_BG_B, 1.0f);
    }
    
    setupPerspectiveView();
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    if (isDarkMode()) {
        GLfloat ambient[] = { 0.05f, 0.05f, 0.05f, 1.0f };
        GLfloat diffuse[] = { 0.3f, 0.3f, 0.3f, 1.0f };
        GLfloat specular[] = { 0.8f, 0.8f, 0.8f, 1.0f }; // slightly stronger specular in dark
        glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
        glLightfv(GL_LIGHT0, GL_SPECULAR, specular);
    } else {
        GLfloat ambient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
        GLfloat diffuse[] = { 0.8f, 0.8f, 0.8f, 1.0f };
        GLfloat specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
        glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
        glLightfv(GL_LIGHT0, GL_SPECULAR, specular);
    }

    if (isDarkMode()) {
        glEnable(GL_LIGHT1);
        
        GLfloat bird_light_pos[] = { bird_state.pos_x, bird_state.pos_y, bird_state.pos_z, 1.0f };
        glLightfv(GL_LIGHT1, GL_POSITION, bird_light_pos);
        
        GLfloat bird_ambient[] = { 0.12f, 0.12f, 0.12f, 1.0f };
        GLfloat bird_diffuse[] = { 0.9f, 0.85f, 0.2f, 1.0f }; // warm glow color
        GLfloat bird_specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
        glLightfv(GL_LIGHT1, GL_AMBIENT, bird_ambient);
        glLightfv(GL_LIGHT1, GL_DIFFUSE, bird_diffuse);
        glLightfv(GL_LIGHT1, GL_SPECULAR, bird_specular);
        
        glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION, 1.0f);
        glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, 0.08f);     // reduced for wider glow
        glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0.02f);  // reduced for wider glow
    } else {
        glDisable(GL_LIGHT1);
    }

    if (isDebugMode()) {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    }
    else {
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }

    drawSkybox();
    drawGroundAndCeiling();
    
    // Draw a filled, brown floor strip that fits the play path
    drawPathFloor();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_LIGHTING);
    
    for (const auto& cloud : clouds) {
        glPushMatrix();
        glTranslatef(cloud.pos_x, cloud.pos_y, cloud.pos_z);
        drawCloud(cloud.size);
        glPopMatrix();
    }
    
    glEnable(GL_LIGHTING);
    glDisable(GL_BLEND);

    for (const auto& pipe : pipes) {
        glPushMatrix();
        glTranslatef(0.0f, 0.0f, pipe.pos_z);

        float current_gap = getCurrentGapSize();
        
        glPushMatrix();
        float bottom_height = pipe.center_y - current_gap / 2.0f - GROUND_Y;
        glTranslatef(0.0f, GROUND_Y + bottom_height / 2.0f, 0.0f);
        drawPipeSegment(bottom_height);
        glPopMatrix();

        glPushMatrix();
        float top_height = CEILING_Y - (pipe.center_y + current_gap / 2.0f);
        glTranslatef(0.0f, CEILING_Y - top_height / 2.0f, 0.0f);
        drawPipeSegment(top_height);
        glPopMatrix();

        glPopMatrix();
    }

    // Only draw bird if NOT in first-person view (you shouldn't see yourself)
    if (current_camera_mode != CameraMode::FIRST_PERSON) {
        glPushMatrix();
        glTranslatef(bird_state.pos_x, bird_state.pos_y, bird_state.pos_z);
        glRotatef(bird_state.rotation_pitch, 0.0f, 0.0f, 1.0f);
        glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);
        drawBirdModel();
        glPopMatrix();
    }

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    renderHUD();

    glutSwapBuffers();
}

void handleReshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    setupPerspectiveView();
}
