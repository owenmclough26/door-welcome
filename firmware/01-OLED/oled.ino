#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 display(128, 64, &Wire, -1);

const int BTN_PIN = 25;
const char* statuses[] = {"Come in", "Studying", "In class", "Busy", "Asleep"};
const int NUM_STATUSES = 5;
int current = 0;

bool lastState = HIGH;          // HIGH = not pressed (pull-up)
unsigned long lastChange = 0;

void drawStatus() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Owen's room:");
  display.setTextSize(2);
  display.setCursor(0, 24);
  display.println(statuses[current]);
  display.display();
}

void setup() {
  pinMode(BTN_PIN, INPUT_PULLUP);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.setTextColor(SSD1306_WHITE);
  drawStatus();
}

void loop() {
  bool state = digitalRead(BTN_PIN);
  if (state != lastState && millis() - lastChange > 50) {
    lastChange = millis();
    lastState = state;
    if (state == LOW) {                       // just pressed
      current = (current + 1) % NUM_STATUSES; // wrap back to 0
      drawStatus();
    }
  }
}
