#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>
#include <stdbool.h>

// --- 1. Các Trạng Thái Hoạt Động (Enums) ---

// Chế độ hoạt động của hệ thống
typedef enum {
    MODE_AUTO,
    MODE_MANUAL
} SystemMode_t;

// Trạng thái của bơm nước
typedef enum {
    PUMP_OFF,
    PUMP_ON
} PumpState_t;

// Trạng thái của đèn LED
typedef enum {
    LED_NORMAL,             // Xanh: Bình thường, chờ
    LED_WATERING,           // Vàng: Đang tưới
    LED_LOW_MOISTURE_ALERT, // Đỏ nhấp nháy: Cảnh báo độ ẩm thấp
    LED_ERROR               // Đỏ sáng liên tục: Lỗi
} LedState_t;

// --- 2. Cấu Trúc Dữ Liệu Chính (Structs) ---

// Cấu trúc lưu trữ dữ liệu đọc từ cảm biến
typedef struct {
    float soilMoisturePercent;
    float airTemperatureCelsius;
} SensorData_t;

// Cấu trúc lưu trữ các thông số cài đặt của hệ thống
typedef struct {
    float minMoistureThreshold;    // Ngưỡng độ ẩm tối thiểu để bắt đầu tưới
    float maxMoistureThreshold;    // Ngưỡng độ ẩm tối đa để dừng tưới
    unsigned int maxWateringDuration_s; // Thời gian tưới tối đa (giây) - an toàn
    unsigned int sensorReadInterval_s;  // Chu kỳ đọc cảm biến (giây)
    unsigned int manualWateringDuration_s; // Thời gian tưới thủ công (giây)
} SystemSettings_t;

// Cấu trúc quản lý trạng thái động của toàn bộ hệ thống
typedef struct {
    SystemMode_t currentMode;
    PumpState_t pumpState;
    LedState_t ledState;
    unsigned int wateringTimeCounter; // Biến đếm thời gian đang tưới
    unsigned int sensorCheckCounter;  // Biến đếm cho chu kỳ đọc cảm biến
} SystemState_t;

#endif