#include <stdio.h>
#include <unistd.h> // cho hàm sleep()
#include "spws_controller.h"

// Lưu ý: config.h và hal_interface.h không cần include ở đây nữa 
// vì main không trực tiếp thao tác dữ liệu hay phần cứng.

int main() {
    // 1. Khởi tạo hệ thống
    SPWS_Init();

    // 2. Vòng lặp chính (Super Loop)
    while (1) {
        // Gọi hàm xử lý logic từ controller
        SPWS_Process();

        // Delay giả lập chu kỳ hệ thống (1 giây)
        // Trong thực tế sẽ dùng Timer để định thời gian chính xác hơn
        sleep(1); 
        printf("--------------------------------\n");
    }

    return 0;
}