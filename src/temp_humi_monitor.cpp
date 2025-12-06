#include "temp_humi_monitor.h"
DHT20 dht20;
LiquidCrystal_I2C lcd(33,16,2);


void temp_humi_monitor(void *pvParameters){

    Wire.begin(11, 12);
    dht20.begin();
    lcd.init();
    lcd.backlight();
    lcd.clear();

    while (1){
        /* code */
        
        dht20.read();
        // Reading temperature in Celsius
        float temperature = dht20.getTemperature();
        // Reading humidity
        float humidity = dht20.getHumidity();

        

        // Check if any reads failed and exit early
        if (isnan(temperature) || isnan(humidity)) {
            Serial.println("Failed to read from DHT sensor!");
            temperature = humidity =  -1;
            //return;
        }

        // --------- Update temperature level + notify via semaphore ---------
        TempLevel newT;
        if (temperature < 25.0f){
            newT = TEMP_LOW;
        } else if (temperature < 30.0f){
            newT = TEMP_NORMAL;
        } else {
            newT = TEMP_HIGH;
        }

        if (newT != g_tempLevel){
            g_tempLevel = newT;
            if (xTempSem != nullptr)
                xSemaphoreGive(xTempSem);
        }

        // --------- Update humidity level + notify via semaphore ---------
        HumidLevel newH;
        if (humidity < 40.0f)
            newH = HUMID_LOW;
        else if (humidity < 60.0f)
            newH = HUMID_NORMAL;
        else
            newH = HUMID_HIGH;

        if (newH != g_humidLevel) {
            g_humidLevel = newH;
            if (xHumidSem != nullptr)
                xSemaphoreGive(xHumidSem);
        }

        //Update global variables for temperature and humidity
        glob_temperature = temperature;
        glob_humidity = humidity;

        // Xác định trạng thái môi trường
        const char *stateText;

        if (temperature == -1 || humidity == -1) {
            stateText = "SENSOR ERROR";
        }
        else if (temperature < 28.0f && humidity >= 40.0f && humidity <= 70.0f) {
            stateText = "STATE: NORMAL ";
        }
        else if (temperature < 32.0f && humidity <= 80.0f) {
            stateText = "STATE: WARNING";
        }
        else {
            stateText = "STATE: CRITICAL";
        }

        // In lên LCD
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("T:");
        lcd.print(temperature, 1);
        lcd.print((char)223); 
        lcd.print("C H:");
        lcd.print(humidity, 0);
        lcd.print("%");

        lcd.setCursor(0, 1);
        lcd.print(stateText);

        // Print the results
        
        Serial.print("Humidity: ");
        Serial.print(humidity);
        Serial.print("%  Temperature: ");
        Serial.print(temperature);
        Serial.println("°C");
        
        vTaskDelay(5000);
    }
    
}