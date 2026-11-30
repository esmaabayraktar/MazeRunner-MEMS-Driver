#ifndef INC_MEMS_H_
#define INC_MEMS_H_

#include "app_main.h"

#define LSM6DSO_I2C_ADDR_1    (0x6B << 1)
#define LSM6DSO_I2C_ADDR_2    (0x6A << 1)
#define LSM6DSO_WHO_AM_I_REG  0x0F
#define LSM6DSO_WHO_AM_I_VAL  0x6C
#define LSM6DSO_CTRL1_XL      0x10
#define LSM6DSO_OUTX_L_A      0x28

uint8_t MEMS_Init(I2C_HandleTypeDef *hi2c);
void MEMS_Calibrate(void);
void MEMS_Update(GameContext_t *ctx);

#endif /* INC_MEMS_H_ */
