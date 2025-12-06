#include "led_blinky.h"
#include "global.h"

void led_blinky(void *pvParameters) {
  pinMode(LED_GPIO, OUTPUT);

  TempLevel lastLevel = g_tempLevel;

  while (1) {
    if (xTempSem != nullptr &&
        xSemaphoreTake(xTempSem, pdMS_TO_TICKS(10)) == pdTRUE) {
      lastLevel = g_tempLevel;
    }

    switch (lastLevel) {
      case TEMP_LOW:
        digitalWrite(LED_GPIO, LOW);
        vTaskDelay(pdMS_TO_TICKS(500));
        break;

      case TEMP_NORMAL:
        digitalWrite(LED_GPIO, HIGH);
        vTaskDelay(pdMS_TO_TICKS(1000));
        digitalWrite(LED_GPIO, LOW);
        vTaskDelay(pdMS_TO_TICKS(1000));
        break;

      case TEMP_HIGH:
        digitalWrite(LED_GPIO, HIGH);
        vTaskDelay(pdMS_TO_TICKS(200));
        digitalWrite(LED_GPIO, LOW);
        vTaskDelay(pdMS_TO_TICKS(200));
        break;
    }
  }
}
