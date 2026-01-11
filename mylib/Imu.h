#ifndef IMU_H
#define IMU_H
#include "main.h"
typedef struct {
    int16_t Raw_Roll;
    int16_t Raw_Pitch;
    int16_t Raw_Yaw;
    float Roll;
    float Pitch;
    float Yaw;
} IMU;
 
void Set_zero(UART_HandleTypeDef *huart);
void Process_Imu(uint8_t data[]);
void Start_Transmit(void);
#endif
