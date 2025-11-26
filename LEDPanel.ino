#include <FastLED.h>

#define NUM_ROWS 8
#define NUM_COLS 32
#define NUM_LEDS (NUM_ROWS * NUM_COLS)

#define DATA_PIN 3

CRGB leds[NUM_LEDS];

// ----- SWITCH INPUTS -----
#define SW1 8
#define SW2 9
#define SW3 10
#define SW4 11

// ----- TEXT MESSAGES -----
const char* messages[4] = {
  "NOT READY....   ",
  "5454   ",
  "READY!   ",
  "WAITING...   "
};

// ----- COLORS -----
CRGB colors[4] = {
  CRGB::Red,                  // NOT READY
  CRGB(128, 0, 255),          // Purple (custom)
  CRGB::Green,                // READY
  CRGB(255, 128, 0)           // Orange
};

// 5×7 ASCII font (full table)
const uint8_t FONT[96][5] PROGMEM = {
  {0,0,0,0,0},  // space
  {0,0,95,0,0}, // !
  {0,7,0,7,0},  // "
  {20,127,20,127,20},
  {36,42,127,42,18},
  {35,19,8,100,98},
  {54,73,85,34,5},
  {0,5,3,0,0},
  {0,28,34,65,0},
  {0,65,34,28,0},
  {20,8,62,8,20},
  {8,8,62,8,8},
  {0,80,48,0,0},
  {8,8,8,8,8},
  {0,96,96,0,0},
  {32,16,8,4,2},
  {62,81,73,69,62},
  {0,66,127,64,0},
  {98,81,73,73,70},
  {34,65,73,73,54},
  {24,20,18,127,16},
  {39,69,69,69,57},
  {60,74,73,73,48},
  {1,113,9,5,3},
  {54,73,73,73,54},
  {6,73,73,41,30},
  {0,54,54,0,0},
  {0,86,54,0,0},
  {8,20,34,65,0},
  {20,20,20,20,20},
  {0,65,34,20,8},
  {2,1,81,9,6},
  {62,65,93,89,78},
  {124,18,17,18,124},
  {127,73,73,73,54},
  {62,65,65,65,34},
  {127,65,65,34,28},
  {127,73,73,73,65},
  {127,9,9,9,1},
  {62,65,73,73,122},
  {127,8,8,8,127},
  {0,65,127,65,0},
  {32,64,65,63,1},
  {127,8,20,34,65},
  {127,64,64,64,64},
  {127,2,12,2,127},
  {127,4,8,16,127},
  {62,65,65,65,62},
  {127,9,9,9,6},
  {62,65,81,33,94},
  {127,9,25,41,70},
  {38,73,73,73,50},
  {1,1,127,1,1},
  {63,64,64,64,63},
  {31,32,64,32,31},
  {63,64,56,64,63},
  {99,20,8,20,99},
  {7,8,112,8,7},
  {97,81,73,69,67},
};

// --- Panel mapping (column major, vertical snake) ---
uint16_t xyToIndex(uint8_t r, uint8_t c) {
  if (c % 2 == 0) return c * NUM_ROWS + r;
  else            return c * NUM_ROWS + (NUM_ROWS - 1 - r);
}

void drawCharColumn(int16_t x, char c, CRGB color) {
  if (c < 32 || c > 127) return;
  uint8_t idx = c - 32;

  for (uint8_t col = 0; col < 5; col++) {
    if (x + col < 0 || x + col >= NUM_COLS) continue;

    uint8_t bits = pgm_read_byte(&(FONT[idx][col]));

    for (uint8_t row = 0; row < 7; row++) {
      bool on = bits & (1 << row);
      leds[xyToIndex(row, x + col)] = on ? color : CRGB::Black;
    }
  }
}

void drawText(const char* txt, int16_t offset, CRGB color) {
  int16_t x = offset;
  for (uint16_t i = 0; txt[i] != '\0'; i++) {
    drawCharColumn(x, txt[i], color);
    x += 6;
  }
}

int16_t scrollX = NUM_COLS;

void setup() {
  pinMode(SW1, INPUT);  
  pinMode(SW2, INPUT);
  pinMode(SW3, INPUT);
  pinMode(SW4, INPUT);

  FastLED.addLeds<WS2812B, DATA_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(60);
  FastLED.clear(true);
}

void loop() {

  uint8_t state = 0;

  if (digitalRead(SW1)) state = 0;   // pin 8 -> NOT READY
  if (digitalRead(SW2)) state = 1;   // pin 9 -> 5454
  if (digitalRead(SW3)) state = 2;   // pin 10 -> READY
  if (digitalRead(SW4)) state = 3;   // pin 11 -> WAITING

  FastLED.clear();

  drawText(messages[state], scrollX, colors[state]);

  scrollX--;
  if (scrollX < -(int16_t)(strlen(messages[state]) * 6)) {
    scrollX = NUM_COLS;
  }

  FastLED.show();
  delay(55);
}
