#ifndef HUD_H
#define HUD_H

#include <string>

void renderHUD();
void renderMetadataBox();
void renderBitmapString(int x, int y, const std::string& str, void* font);
void renderStrokeString(int x, int y, const std::string& str, float scale);

extern float title_pulse_time;
extern float score_popup_timer;

#endif // HUD_H
