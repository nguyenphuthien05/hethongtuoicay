#include <stdio.h>
#include "spws_controller.h"
#include "hal_interface.h" // Gọi xuống lớp phần cứng

// --- Biến nội bộ (Private variables) ---
// Chỉ file này mới nhìn thấy và sửa đổi được các biến này
static SystemSettings_t settings;
static SystemState_t state;
static SensorData_t sensorData;

// --- Hàm nội bộ (Private helper functions) ---
static void TurnPumpOff(void) {
    if (state.pumpState == PUMP_ON) {
        state.pumpState = PUMP_OFF;
        state.wateringTimeCounter = 0;
        HAL_PumpControl(PUMP_OFF);
        
        // Trả lại LED trạng thái bình thường nếu không lỗi
        if (state.ledState == LED_WATERING) {
            state.ledState = LED_NORMAL;
        }
    }
}

static void TurnPumpOn(void) {
    if (state.pumpState == PUMP_OFF) {
        state.pumpState = PUMP_ON;
        state.wateringTimeCounter = 0;
        HAL_PumpControl(PUMP_ON);
        state.ledState = LED_WATERING;
    }
}

// --- Hàm Public (Đã khai báo trong .h) ---

void SPWS_Init(void) {
    printf("--- [SPWS] Khoi tao Controller ---\n");
    
    // Cài đặt thông số mặc định
    settings.minMoistureThreshold = 30.0;
    settings.maxMoistureThreshold = 80.0;
    settings.maxWateringDuration_s = 10;
    settings.sensorReadInterval_s = 2;
    settings.manualWateringDuration_s = 5;

    // Trạng thái ban đầu
    state.currentMode = MODE_AUTO;
    state.pumpState = PUMP_OFF;
    state.ledState = LED_NORMAL;
    state.wateringTimeCounter = 0;
    state.sensorCheckCounter = 0;

    // Đồng bộ phần cứng
    HAL_PumpControl(PUMP_OFF);
    HAL_LedControl(LED_NORMAL);
}

void SPWS_Process(void) {
    // 1. XỬ LÝ NÚT NHẤN (Priority cao nhất)
    if (HAL_Button1_IsPressed()) { 
        if (state.currentMode == MODE_AUTO) {
            state.currentMode = MODE_MANUAL;
            printf(">> [MODE] Switch to MANUAL\n");
            TurnPumpOff(); 
        } else {
            state.currentMode = MODE_AUTO;
            printf(">> [MODE] Switch to AUTO\n");
        }
    }

    if (state.currentMode == MODE_MANUAL && HAL_Button2_IsPressed()) {
        printf(">> [MANUAL] Trigger Watering!\n");
        TurnPumpOn();
    }

    // 2. ĐỌC CẢM BIẾN (Theo chu kỳ)
    if (state.sensorCheckCounter >= settings.sensorReadInterval_s) {
        HAL_ReadSensors(&sensorData);
        state.sensorCheckCounter = 0;
    } else {
        state.sensorCheckCounter++;
    }

    // 3. LOGIC ĐIỀU KHIỂN
    if (state.currentMode == MODE_AUTO) {
        // --- Logic AUTO ---
        if (sensorData.soilMoisturePercent < settings.minMoistureThreshold && state.pumpState == PUMP_OFF) {
            printf("[AUTO] Do am thap. Bat bom.\n");
            TurnPumpOn();
        }

        if (state.pumpState == PUMP_ON) {
            state.wateringTimeCounter++;
            printf("[AUTO] Dang tuoi... %ds\n", state.wateringTimeCounter);

            if (sensorData.soilMoisturePercent > settings.maxMoistureThreshold) {
                printf("[AUTO] Du am. Tat bom.\n");
                TurnPumpOff();
            } else if (state.wateringTimeCounter >= settings.maxWateringDuration_s) {
                printf("[ALARM] Qua thoi gian tuoi! Safety Stop.\n");
                TurnPumpOff();
                state.ledState = LED_ERROR;
            }
        } else {
             // Cập nhật cảnh báo nếu đất khô mà bơm chưa bật (do điều kiện nào đó)
             state.ledState = (sensorData.soilMoisturePercent < settings.minMoistureThreshold) ? LED_LOW_MOISTURE_ALERT : LED_NORMAL;
        }
    } else {
        // --- Logic MANUAL ---
        if (state.pumpState == PUMP_ON) {
            state.wateringTimeCounter++;
            printf("[MANUAL] Tuoi tay... %ds\n", state.wateringTimeCounter);
            if (state.wateringTimeCounter >= settings.manualWateringDuration_s) {
                TurnPumpOff();
            }
        }
    }

    // 4. CẬP NHẬT LED
    HAL_LedControl(state.ledState);
}