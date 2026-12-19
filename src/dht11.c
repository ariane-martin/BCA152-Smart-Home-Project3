
#include "dht11.h"
#include "node_config.h"   /* DHT_TYPE */
#include "esp_timer.h"
#include "esp_log.h"
#include "rom/ets_sys.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "DHT11";

static gpio_num_t s_pin;
static portMUX_TYPE s_mux = portMUX_INITIALIZER_UNLOCKED;

void dht11_init(gpio_num_t pin)
{
    s_pin = pin;

    gpio_config_t cfg = {
        .pin_bit_mask = 1ULL << pin,
        .mode = GPIO_MODE_INPUT_OUTPUT_OD,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };

    gpio_config(&cfg);
    gpio_set_level(pin, 1);
}

/* How long (us) the line stays at `level`. -1 = timeout */
static int IRAM_ATTR level_duration(int level, int timeout_us)
{
    int64_t start = esp_timer_get_time();

    while (gpio_get_level(s_pin) == level) {
        if (esp_timer_get_time() - start > timeout_us) {
            return -1;
        }
    }

    return (int)(esp_timer_get_time() - start);
}

esp_err_t dht11_read(float *temperature_c, float *humidity_pct)
{
    uint8_t data[5] = {0};
    esp_err_t err = ESP_OK;

    int failure_stage = 0;
    int response_high = -1;
    int response_low = -1;
    int response_end = -1;

    /* The data line must idle HIGH. LOW = wiring fault */
    if (gpio_get_level(s_pin) == 0) {
        return ESP_ERR_INVALID_STATE;
    }

    /* Start signal: DHT11 needs >= 18 ms low, DHT22 needs ~1 ms */
    gpio_set_level(s_pin, 0);

#if DHT_TYPE == 11
    vTaskDelay(pdMS_TO_TICKS(20));
#else
    ets_delay_us(1200);
#endif

    portENTER_CRITICAL(&s_mux);

    gpio_set_level(s_pin, 1);
    ets_delay_us(30);

    /* Check the three response pulses */
    response_high = level_duration(1, 60);

    if (response_high < 0) {
        failure_stage = 1;
    } else {
        response_low = level_duration(0, 100);

        if (response_low < 0) {
            failure_stage = 2;
        } else {
            response_end = level_duration(1, 100);

            if (response_end < 0) {
                failure_stage = 3;
            }
        }
    }

    /* Read 40 data bits only if the handshake succeeded */
    if (failure_stage == 0) {
        for (int i = 0; i < 40; i++) {
            if (level_duration(0, 75) < 0) {
                err = ESP_ERR_TIMEOUT;
                break;
            }

            int high = level_duration(1, 100);

            if (high < 0) {
                err = ESP_ERR_TIMEOUT;
                break;
            }

            data[i / 8] <<= 1;

            if (high > 40) {
                data[i / 8] |= 1;
            }
        }
    } else {
        err = ESP_ERR_NOT_FOUND;
    }

    portEXIT_CRITICAL(&s_mux);

    /* Log only after leaving the critical section */
    if (failure_stage == 1) {
        ESP_LOGW(TAG, "No response: line stayed HIGH");
    } else if (failure_stage == 2) {
        ESP_LOGW(TAG, "No response: line stayed LOW");
    } else if (failure_stage == 3) {
        ESP_LOGW(TAG, "No response: LOW pulse did not end");
    } else {
        ESP_LOGI(TAG,
                 "Handshake OK: HIGH=%dus LOW=%dus HIGH=%dus",
                 response_high, response_low, response_end);
    }

    if (err != ESP_OK) {
        return err;
    }

    /* Verify checksum */
    uint8_t sum = (uint8_t)(
        data[0] + data[1] + data[2] + data[3]
    );

    if (sum != data[4]) {
        return ESP_ERR_INVALID_CRC;
    }

#if DHT_TYPE == 11
    /* DHT11 data format */
    float h = data[0] + data[1] * 0.1f;
    float t = data[2] + (data[3] & 0x7F) * 0.1f;

    if (data[3] & 0x80) {
        t = -t;
    }

    const float T_MIN = -20.0f;
    const float T_MAX = 60.0f;

#else
    /* DHT22 data format */
    float h = ((data[0] << 8) | data[1]) / 10.0f;
    float t = (((data[2] & 0x7F) << 8) | data[3]) / 10.0f;

    if (data[2] & 0x80) {
        t = -t;
    }

    const float T_MIN = -40.0f;
    const float T_MAX = 80.0f;
#endif

    /* Validate sensor values */
    if (h < 0.0f || h > 100.0f ||
        t < T_MIN || t > T_MAX ||
        (h == 0.0f && t == 0.0f)) {
        return ESP_ERR_INVALID_RESPONSE;
    }

    *temperature_c = t;
    *humidity_pct = h;

    return ESP_OK;
}
