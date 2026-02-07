

#ifndef HAL_PCA9685_PCA9685_REG_H_
#define HAL_PCA9685_PCA9685_REG_H_

#define PCA9685_MODE1_REG      0x00
#define PCA9685_MODE2_REG      0x01
#define PCA9685_PRESCALE_REG   0xFE
#define PCA9685_LED0_ON_L      0x06

// MODE1 bits
#define PCA9685_SLEEP          0x10
#define PCA9685_AI             0x20

// MODE2 bits
#define PCA9685_OUTDRV         0x04

#endif /* HAL_PCA9685_PCA9685_REG_H_ */
