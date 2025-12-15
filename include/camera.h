#ifndef CAMERA_H
#define CAMERA_H

enum class CameraMode { THIRD_PERSON, SIDE_SCROLLER, CINEMATIC, FIRST_PERSON };

extern CameraMode current_camera_mode;
extern float target_cam_x, target_cam_y, target_cam_z;
extern float current_cam_x, current_cam_y, current_cam_z;

void initCamera();
void updateCamera(float dt);
void cycleCameraMode();
void setCameraMode(CameraMode mode);

#endif // CAMERA_H
