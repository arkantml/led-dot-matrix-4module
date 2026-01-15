#include <MD_MAX72xx.h>
#include <SPI.h>

#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 4
#define CLK_PIN 13
#define DATA_PIN 11
#define CS_PIN 10

MD_MAX72XX mx = MD_MAX72XX(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);

void setup() {
  mx.begin();
  mx.control(MD_MAX72XX::INTENSITY, 5);
  mx.clear();
}

void loop() {
  for (int i = 0; i < 2; i++) {
    animationArrowsConverge(50);
    delay(500);
    mx.clear();
    delay(200);
  }

  for (int i = 0; i < 3; i++) {
    animationScanner(25);
  }
  mx.clear();

  animationPulse(40);

  animationBlinkEnd(4);

  delay(1000);
}

void animationArrowsConverge(int speed) {
  int maxCol = (MAX_DEVICES * 8) - 1;
  int center = maxCol / 2;

  for (int i = 0; i <= center; i++) {
    int leftCol = maxCol - i;
    drawArrowLeft(leftCol);

    int rightCol = 0 + i;
    drawArrowRight(rightCol);

    delay(speed);
  }
}

void animationScanner(int speed) {
  int maxCol = (MAX_DEVICES * 8) - 1;

  for (int col = 0; col <= maxCol; col++) {
    mx.setColumn(col, 0xFF);
    delay(speed);
    mx.setColumn(col, 0x00);
  }

  for (int col = maxCol; col >= 0; col--) {
    mx.setColumn(col, 0xFF);
    delay(speed);
    mx.setColumn(col, 0x00);
  }
}

void animationPulse(int speed) {
  int maxCol = (MAX_DEVICES * 8) - 1;
  int center = maxCol / 2;

  for (int i = 0; i <= center; i++) {
    int leftCol = center + 1 + i;
    if (leftCol <= maxCol) drawArrowLeft(leftCol);

    int rightCol = center - i;
    if (rightCol >= 0) drawArrowRight(rightCol);

    delay(speed);
  }
  mx.clear();
}

void animationBlinkEnd(int times) {
  int maxCol = (MAX_DEVICES * 8) - 1;
  int center = maxCol / 2;

  for (int t = 0; t < times; t++) {
    for (int c = center + 1; c <= maxCol; c++) {
      drawArrowRight(c);
    }
    for (int c = 0; c <= center; c++) {
      drawArrowLeft(c);
    }

    delay(300);
    mx.clear();
    delay(300);
  }
}

void drawArrowRight(int col) {
  byte pattern = 0;
  int step = col % 4;

  if (step == 0) pattern = 0x81;
  if (step == 1) pattern = 0x42;
  if (step == 2) pattern = 0x24;
  if (step == 3) pattern = 0x18;

  mx.setColumn(col, pattern);
}

void drawArrowLeft(int col) {
  byte pattern = 0;
  int step = col % 4;

  if (step == 0) pattern = 0x18;
  if (step == 1) pattern = 0x24;
  if (step == 2) pattern = 0x42;
  if (step == 3) pattern = 0x81;

  mx.setColumn(col, pattern);
}
