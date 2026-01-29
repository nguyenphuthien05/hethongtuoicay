#ifndef SPWS_CONTROLLER_H
#define SPWS_CONTROLLER_H

#include "config.h"

// Hàm khởi tạo toàn bộ controller (biến, trạng thái)
void SPWS_Init(void);

// Hàm xử lý logic chính (được gọi liên tục trong vòng lặp)
void SPWS_Process(void);

#endif