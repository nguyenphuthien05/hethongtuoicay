// Thông thường file này sẽ tách ra hal_sensors.c, hal_actuators.c, nhưng tôi gộp lại để bạn dễ theo dõi code demo.
#include <stdio.h>
#include <stdlib.h>
#include "config.h"

// --- HAL: Sensors (Cảm biến) ---
void HAL_ReadSensors(SensorData_t *data) {
    // Giả lập đọc cảm biến: Random độ ẩm từ 0-100% để test logic
    // Trong thực tế: return giá trị ADC
    data->soilMoisturePercent = (float)(rand() % 100); 
    data->airTemperatureCelsius = 25.0 + (float)(rand() % 10);
    printf("[SENSOR] Do am: %.1f%% | Nhiet do: %.1f C\n", data->soilMoisturePercent, data->airTemperatureCelsius);
}

// --- HAL: Actuators (Bơm & LED) ---
void HAL_PumpControl(PumpState_t state) {
    if (state == PUMP_ON) {
        printf("[ACTUATOR] >>> BOM BAT (Dang tuoi nuoc...)\n");
    } else {
        printf("[ACTUATOR] >>> BOM TAT\n");
    }
}

void HAL_LedControl(LedState_t state) {
    switch (state) {
        case LED_NORMAL: printf("[LED] Mau XANH (Binh thuong)\n"); break;
        case LED_WATERING: printf("[LED] Mau VANG (Dang tuoi)\n"); break;
        case LED_LOW_MOISTURE_ALERT: printf("[LED] Mau DO NHAP NHAY (Canh bao do am)\n"); break;
        case LED_ERROR: printf("[LED] Mau DO (Loi)\n"); break;
    }
}

// --- HAL: Buttons (Nút nhấn) ---
// Hàm giả lập đọc nút nhấn. Trả về 1 nếu nhấn, 0 nếu không.
// Để test, ta có thể hardcode hoặc dùng hàm random.
int HAL_Button1_IsPressed() {
    // Giả sử nút chuyển Mode được nhấn ngẫu nhiên (hoặc logic logic nhập từ bàn phím)
    return 0; 
}

int HAL_Button2_IsPressed() {
    // Nút tưới thủ công
    return 0; 
}