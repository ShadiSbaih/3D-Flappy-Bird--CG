#ifndef RENDERING_H
#define RENDERING_H

void initializeRendering();
void renderScene();
void setupPerspectiveView();
void setupOrthographicView();
void restorePerspectiveView();
void drawSkybox();
void drawGroundAndCeiling();
void handleReshape(int w, int h);

#endif // RENDERING_H
