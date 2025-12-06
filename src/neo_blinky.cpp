#include "neo_blinky.h"
#include "global.h"

Adafruit_NeoPixel strip(LED_COUNT, NEO_PIN, NEO_GRB + NEO_KHZ800);

static void setColor(uint8_t r, uint8_t g, uint8_t b) {
  for (int i = 0; i < strip.numPixels(); ++i) {
    strip.setPixelColor(i, strip.Color(r, g, b));
  }
  strip.show();
}

void neo_blinky(void *pvParameters){

    strip.begin();
    // Set all pixels to off to start
    strip.clear();
    strip.show();

    HumidLevel lastH = g_humidLevel;

    while (1) {
    if (xHumidSem != nullptr &&
        xSemaphoreTake(xHumidSem, pdMS_TO_TICKS(10)) == pdTRUE) {
      lastH = g_humidLevel;
    }

    switch (lastH) {
      case HUMID_LOW:
        setColor(0, 0, 255);
        break;
      case HUMID_NORMAL:
        setColor(0, 255, 0);
        break;
      case HUMID_HIGH:
        setColor(255, 0, 0);
        break;
    }

    vTaskDelay(pdMS_TO_TICKS(200)); 
  }
}