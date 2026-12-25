#include <FastLED.h>

#define NUM_LEDS   100     // Must match the LED count in Prismatik
#define DATA_PIN   4       // GPIO connected to the LED strip data line (DIN)
#define SERIAL_BAUD 115200 // Must match the baud rate in Prismatik

CRGB leds[NUM_LEDS];
const uint8_t prefix[] = {'A', 'd', 'a'};

uint8_t readByte() {
  while (!Serial.available()) yield();
  return Serial.read();
}

void setup() {
  FastLED.addLeds<NEOPIXEL, DATA_PIN>(leds, NUM_LEDS);
  FastLED.setDither(0);
  FastLED.setMaxPowerInVoltsAndMilliamps(5, 3000);

  const CRGB test[] = {CRGB::Red, CRGB::Green, CRGB::Blue, CRGB::Black};
  for (const CRGB &c : test) {
    FastLED.showColor(c);
    delay(500);
  }

#if defined(ESP32)
  Serial.setRxBufferSize(1024);
#endif
  Serial.begin(SERIAL_BAUD);
  Serial.setTimeout(100);
  Serial.print("Ada\n");
}

void loop() {
  for (uint8_t i = 0; i < sizeof(prefix); ) {
    uint8_t c = readByte();
    if (c == prefix[i]) i++;
    else i = (c == prefix[0]) ? 1 : 0;
  }

  uint8_t hi = readByte();
  uint8_t lo = readByte();
  uint8_t chk = readByte();
  if (chk != (hi ^ lo ^ 0x55)) return;

  uint32_t count = ((uint32_t)hi << 8 | lo) + 1;
  uint16_t n = min(count, (uint32_t)NUM_LEDS);

  if (Serial.readBytes((char *)leds, n * 3) != n * 3) return;

  if (n < NUM_LEDS) fill_solid(leds + n, NUM_LEDS - n, CRGB::Black);

  FastLED.show();
}
