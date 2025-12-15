#include "../include/camera.h"
#include "../include/config.h"
#include "../include/bird.h"
#include <iostream>

CameraMode current_camera_mode = CameraMode::THIRD_PERSON;
float target_cam_x = 0.0f, target_cam_y = 0.0f, target_cam_z = 0.0f;
float current_cam_x = 0.0f, current_cam_y = 0.0f, current_cam_z = 0.0f;

void initCamera() {
    // Initialize camera to proper starting position (behind and above the bird)
    current_cam_x = 0.0f;
    current_cam_y = 3.0f;
    current_cam_z = -12.0f;
    
    target_cam_x = current_cam_x;
    target_cam_y = current_cam_y;
    target_cam_z = current_cam_z;
}

void updateCamera(float dt) {
    float bird_center_z = bird_state.pos_z;
    float camera_z_offset;

    switch (current_camera_mode) {
    case CameraMode::THIRD_PERSON:
        camera_z_offset = -12.0f;
        target_cam_x = bird_state.pos_x;
        target_cam_y = bird_state.pos_y + 3.0f;
        target_cam_z = bird_center_z + camera_z_offset;
        break;
        
    case CameraMode::SIDE_SCROLLER:
        camera_z_offset = 0.0f;
        target_cam_x = -25.0f;
        target_cam_y = 0.0f;
        target_cam_z = bird_center_z + camera_z_offset;
        break;
        
    case CameraMode::CINEMATIC:
        camera_z_offset = -8.0f;
        target_cam_x = -10.0f;
        target_cam_y = 3.0f;
        target_cam_z = bird_center_z + camera_z_offset;
        break;
        
    case CameraMode::FIRST_PERSON:
        // Camera positioned at the bird's head looking forward
        camera_z_offset = 0.0f;
        target_cam_x = bird_state.pos_x;
        target_cam_y = bird_state.pos_y + 0.3f; // Slightly above bird center (at "head" level)
        target_cam_z = bird_center_z + camera_z_offset;
        break;
    }

    // Exponential smoothing
    current_cam_x += (target_cam_x - current_cam_x) * CAMERA_SMOOTHNESS * 60.0f * dt;
    current_cam_y += (target_cam_y - current_cam_y) * CAMERA_SMOOTHNESS * 60.0f * dt;
    current_cam_z += (target_cam_z - current_cam_z) * CAMERA_SMOOTHNESS * 60.0f * dt;
}

void cycleCameraMode() {
    current_camera_mode = static_cast<CameraMode>((static_cast<int>(current_camera_mode) + 1) % 4);
    
    std::string mode_name;
    switch (current_camera_mode) {
        case CameraMode::THIRD_PERSON:
            mode_name = "Third Person";
            break;
        case CameraMode::SIDE_SCROLLER:
            mode_name = "Side View";
            break;
        case CameraMode::CINEMATIC:
            mode_name = "Cinematic";
            break;
        case CameraMode::FIRST_PERSON:
            mode_name = "First Person";
            break;
    }
    std::cout << "Camera Mode: " << mode_name << std::endl;
}

void setCameraMode(CameraMode mode) {
    current_camera_mode = mode;
    
    std::string mode_name;
    switch (current_camera_mode) {
        case CameraMode::THIRD_PERSON:
            mode_name = "Third Person";
            break;
        case CameraMode::SIDE_SCROLLER:
            mode_name = "Side View";
            break;
        case CameraMode::CINEMATIC:
            mode_name = "Cinematic";
            break;
        case CameraMode::FIRST_PERSON:
            mode_name = "First Person";
            break;
    }
    std::cout << "Camera Mode: " << mode_name << std::endl;
}
