#line 1 "/Users/monke_eann/Documents/Arduino/VibeCodingChallenge/display.h"
#pragma once

#include <Arduino.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDR 0x3C

extern unsigned long lastDisplayTime;

// Display function declarations go here
void updateDisplay();
void showError(const char *msg);
bool initDisplay();