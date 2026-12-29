#include "display.h"
#include "bluetooth.h"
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
// Animate on the normal display tick so sensor sampling keeps running.
static void drawBuddy(int x, int y, bool walking, unsigned long frame) {
    const int stride = walking ? ((frame & 1) ? 2 : -2) : 0;
    const int top = y - (walking && stride > 0 ? 2 : 0);
    display.fillCircle(x, top, 8, SSD1306_WHITE);
    display.fillTriangle(x, top-7, x-6, top-12, x-1, top-11, SSD1306_WHITE);
    display.fillTriangle(x, top-7, x+6, top-12, x+1, top-11, SSD1306_WHITE);
    for (int side = -1; side <= 1; side += 2) {
        display.fillRect(x+side*3-1, top-2, 2, frame%16 ? 3 : 1, SSD1306_BLACK);
        display.fillRect(x+side*4-2, y+8+side*stride, 5, 2, SSD1306_WHITE);
    }
    display.drawLine(x-1, top+3, x+1, top+3, SSD1306_BLACK);
}

void updateDisplay() {
    const unsigned long now = millis();
    const unsigned long frame = now / DISPLAY_INTERVAL;
    const uint32_t steps = stepCount.load();
    static const unsigned long start = now;
    static bool intro = true;
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    if (intro && now-start < 1500) {
        drawBuddy(12 + (now-start) / 50, 31, true, frame);
        display.setTextSize(2);
        display.setCursor(54, 24);
        display.print("Waddle");
        display.display();
        return;
    }
    intro = false;
    display.setCursor(2, 2);
    display.print("WADDLE");
    display.setCursor(86, 2);
    display.print(deviceConnected ? "LINKED" : "READY");
    display.drawLine(0, 13, 127, 13, SSD1306_WHITE);
    drawBuddy(112, 33, steps && now-lastStepTime < 1250, frame);
    display.setTextSize(steps < 100000 ? 3 : steps < 100000000 ? 2 : 1);
    display.setCursor(2, 21);
    display.print(steps);
    display.setTextSize(1);
    display.setCursor(2, 46);
    display.print("steps");
    display.setCursor(2, 56);
    display.print("Move ");
    display.print(getMovement(), 1);
    display.drawRect(68, 56, 59, 8, SSD1306_WHITE);
    display.fillRect(70, 58, constrain(int(getMovement()*11), 0, 55), 4, SSD1306_WHITE);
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