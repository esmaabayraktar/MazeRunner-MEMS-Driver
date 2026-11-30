#include "mems.h"
#include <math.h>

static I2C_HandleTypeDef *mems_i2c;
static uint16_t active_addr = 0;
static float offset_x = 0.0f;
static float offset_y = 0.0f;
static float prev_x = 0.0f;
static float prev_y = 0.0f;

uint8_t MEMS_Init(I2C_HandleTypeDef *hi2c) {
    mems_i2c = hi2c;
    uint8_t who_am_i = 0;

    if (HAL_I2C_Mem_Read(mems_i2c, LSM6DSO_I2C_ADDR_1, LSM6DSO_WHO_AM_I_REG, 1, &who_am_i, 1, 100) == HAL_OK && who_am_i == LSM6DSO_WHO_AM_I_VAL) {
        active_addr = LSM6DSO_I2C_ADDR_1;
    } else if (HAL_I2C_Mem_Read(mems_i2c, LSM6DSO_I2C_ADDR_2, LSM6DSO_WHO_AM_I_REG, 1, &who_am_i, 1, 100) == HAL_OK && who_am_i == LSM6DSO_WHO_AM_I_VAL) {
        active_addr = LSM6DSO_I2C_ADDR_2;
    } else {
        return 0;
    }

    uint8_t ctrl1_val = 0x40;
    if (HAL_I2C_Mem_Write(mems_i2c, active_addr, LSM6DSO_CTRL1_XL, 1, &ctrl1_val, 1, 100) != HAL_OK) {
        return 0;
    }

    HAL_Delay(20);
    return 1;
}

void MEMS_Calibrate(void) {
    if (active_addr == 0) return;
    uint8_t raw_data[6];
    float sum_x = 0.0f, sum_y = 0.0f;
    const int samples = 30;

    for (int i = 0; i < samples; i++) {
        if (HAL_I2C_Mem_Read(mems_i2c, active_addr, LSM6DSO_OUTX_L_A, 1, raw_data, 6, 100) == HAL_OK) {
            int16_t ax = (int16_t)((raw_data[1] << 8) | raw_data[0]);
            int16_t ay = (int16_t)((raw_data[3] << 8) | raw_data[2]);
            int16_t az = (int16_t)((raw_data[5] << 8) | raw_data[4]);

            sum_x += atan2f((float)ax, (float)az) * 57.29578f;
            sum_y += atan2f((float)ay, (float)az) * 57.29578f;
        }
        HAL_Delay(5);
    }

    offset_x = sum_x / (float)samples;
    offset_y = sum_y / (float)samples;
}

void MEMS_Update(GameContext_t *ctx) {
    if (active_addr == 0 || ctx == NULL) return;
    uint8_t raw_data[6];

    if (HAL_I2C_Mem_Read(mems_i2c, active_addr, LSM6DSO_OUTX_L_A, 1, raw_data, 6, 50) == HAL_OK) {
        int16_t ax = (int16_t)((raw_data[1] << 8) | raw_data[0]);
        int16_t ay = (int16_t)((raw_data[3] << 8) | raw_data[2]);
        int16_t az = (int16_t)((raw_data[5] << 8) | raw_data[4]);

        float angle_x = (atan2f((float)ax, (float)az) * 57.29578f) - offset_x;
        float angle_y = (atan2f((float)ay, (float)az) * 57.29578f) - offset_y;

        float filtered_x = 0.25f * angle_x + 0.75f * prev_x;
        float filtered_y = 0.25f * angle_y + 0.75f * prev_y;
        prev_x = filtered_x;
        prev_y = filtered_y;

        if (fabsf(filtered_x) < 2.0f) filtered_x = 0.0f;
        if (fabsf(filtered_y) < 2.0f) filtered_y = 0.0f;

        if (filtered_x > 45.0f) filtered_x = 45.0f;
        if (filtered_x < -45.0f) filtered_x = -45.0f;
        if (filtered_y > 45.0f) filtered_y = 45.0f;
        if (filtered_y < -45.0f) filtered_y = -45.0f;

        ctx->tilt_x = filtered_x;
        ctx->tilt_y = filtered_y;
    }
}
