#include "tinyml.h"
#include "global.h"

// Globals, for the convenience of one-shot setup.
namespace
{
    tflite::ErrorReporter *error_reporter = nullptr;
    const tflite::Model *model = nullptr;
    tflite::MicroInterpreter *interpreter = nullptr;
    TfLiteTensor *input = nullptr;
    TfLiteTensor *output = nullptr;

    constexpr int kTensorArenaSize = 8 * 1024;
    uint8_t tensor_arena[kTensorArenaSize];

    constexpr int WINDOW_SIZE = 5;
    float tempWindow[WINDOW_SIZE];
    float humWindow[WINDOW_SIZE];
    int windowIndex = 0;
} // namespace

void setupTinyML()
{
    Serial.println("TensorFlow Lite Init....");

    static tflite::MicroErrorReporter micro_error_reporter;
    error_reporter = &micro_error_reporter;

    model = tflite::GetModel(dht_anomaly_model_tflite);
    if (model->version() != TFLITE_SCHEMA_VERSION)
    {
        error_reporter->Report(
            "Model schema version %d not equal to supported version %d.",
            model->version(), TFLITE_SCHEMA_VERSION);
        return;
    }

    static tflite::AllOpsResolver resolver;

    static tflite::MicroInterpreter static_interpreter(
        model, resolver, tensor_arena, kTensorArenaSize, error_reporter);

    interpreter = &static_interpreter;

    if (interpreter->AllocateTensors() != kTfLiteOk)
    {
        error_reporter->Report("AllocateTensors() failed");
        return;
    }

    input = interpreter->input(0);
    output = interpreter->output(0);

    // Khởi tạo window bằng 0
    for (int i = 0; i < WINDOW_SIZE; i++)
    {
        tempWindow[i] = 0;
        humWindow[i] = 0;
    }

    Serial.println("TensorFlow Lite Micro initialized on ESP32.");
}

void tiny_ml_task(void *pvParameters)
{
    setupTinyML();

    while (1)
    {
        // ======================================================
        // 1. Đưa giá trị mới vào sliding window
        // ======================================================
        tempWindow[windowIndex] = glob_temperature;
        humWindow[windowIndex]  = glob_humidity;
        windowIndex = (windowIndex + 1) % WINDOW_SIZE;

        // ======================================================
        // 2. Đổ dữ liệu vào input tensor theo format:
        //    [temp1, hum1, temp2, hum2, ..., temp5, hum5]
        // ======================================================
        int idx = 0;
        for (int i = 0; i < WINDOW_SIZE; i++)
        {
            input->data.f[idx++] = tempWindow[i];
            input->data.f[idx++] = humWindow[i];
        }

        // ======================================================
        // 3. Chạy inference
        // ======================================================
        TfLiteStatus invoke_status = interpreter->Invoke();
        if (invoke_status != kTfLiteOk)
        {
            error_reporter->Report("Invoke failed");
            vTaskDelay(3000);
            continue;
        }

        // ======================================================
        // 4. Đọc kết quả đầu ra:
        //      output[0] = normal probability
        //      output[1] = anomaly probability
        // ======================================================
        float normalProb = output->data.f[0];
        float anomalyProb = output->data.f[1];

        Serial.print("[TinyML] Normal=");
        Serial.print(normalProb, 4);
        Serial.print("  Anomaly=");
        Serial.println(anomalyProb, 4);

        // ======================================================
        // 5. Kiểm tra ngưỡng
        // ======================================================
        if (anomalyProb > 0.85f)
        {
            Serial.println("ANOMALY DETECTED (FIRE RISK)");

            neoPixelStateText = "ANOMALY";

            setNeoPixelWarning();

            if (xAnomalySem != nullptr)
                xSemaphoreGive(xAnomalySem);
        }
        else
        {
            neoPixelStateText = "NORMAL";
        }

        vTaskDelay(2000); 
    }
}