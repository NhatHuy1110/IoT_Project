#ifndef __GLOBAL_H__
#define __GLOBAL_H__

#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"

extern float glob_temperature;
extern float glob_humidity;

extern String WIFI_SSID;
extern String WIFI_PASS;
extern String CORE_IOT_TOKEN;
extern String CORE_IOT_SERVER;
extern String CORE_IOT_PORT;

extern boolean isWifiConnected;
extern SemaphoreHandle_t xBinarySemaphoreInternet;

enum TempLevel{
    TEMP_LOW = 0,
    TEMP_NORMAL,
    TEMP_HIGH
};

extern TempLevel g_tempLevel;
extern SemaphoreHandle_t xTempSem;

enum HumidLevel {
  HUMID_LOW = 0,
  HUMID_NORMAL,
  HUMID_HIGH
};

extern HumidLevel g_humidLevel;
extern SemaphoreHandle_t xHumidSem;

struct SensorData {
  float temperature;
  float humidity;
};

extern QueueHandle_t xSensorDataQueue;

#endif