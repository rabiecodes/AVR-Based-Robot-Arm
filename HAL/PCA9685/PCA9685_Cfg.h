

#ifndef HAL_PCA9685_PCA9685_CFG_H_
#define HAL_PCA9685_PCA9685_CFG_H_


#include "../../CONFIG/CONFIG_DIO_Config.h"

/* I2C Pins (TWI) */
#define PCA9685_SDA_PORT   PCA9685_SDA_PORT_CFG
#define PCA9685_SDA_PIN    PCA9685_SDA_PIN_CFG

#define PCA9685_SCL_PORT   PCA9685_SCL_PORT_CFG
#define PCA9685_SCL_PIN    PCA9685_SCL_PIN_CFG

#define PCA9685_ADDRESS   0x40   // Default I2C address (can change if A0..A5 are wired)

#define SERVO_MIN_PULSE   900    // �s
#define SERVO_MAX_PULSE   2100   // �s
#define SERVO_NEUTRAL     1500   // �s
#define SERVO_MAX_ANGLE   90

#define OSC_CLOCK         25000000UL   // 25 MHz internal oscillator

#endif /* HAL_PCA9685_PCA9685_CFG_H_ */
