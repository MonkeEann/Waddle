#line 1 "/Users/monke_eann/Documents/Arduino/VibeCodingChallenge/display.cpp"
#include "display.h"
#include "config.h"
#include "pedometer.h"

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

unsigned long lastDisplayTime = 0;
static Adafruit_SSD1306 display(
    SCREEN_WIDTH,
    SCREEN_HEIGHT,
    &Wire,
    OLED_RESET,
    400000UL,
    400000UL
);

bool initDisplay(){
    return display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);
}
void updateDisplay() {
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(20, 2);
    display.println("STEP TRACKER");
    display.drawLine(0, 15, 127, 15, SSD1306_WHITE);
    display.setTextSize(3);
    display.setCursor(15, 23);
    display.print(stepCount);
    display.setTextSize(1);
    display.setCursor(85, 39);
    display.print("steps");
    display.setCursor(4, 56);
    display.print("Move: ");
    display.print(getMovement(), 1);
    display.display();
}

void showError(const char *msg) {
    Serial.println(msg);
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 20);
    display.println(msg);
    display.display();
}