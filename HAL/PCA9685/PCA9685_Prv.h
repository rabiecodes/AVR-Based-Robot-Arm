

#ifndef HAL_PCA9685_PCA9685_PRV_H_
#define HAL_PCA9685_PCA9685_PRV_H_


static void PCA9685_WriteReg(uint8 reg, uint8 data);
static void PCA9685_SetPWM(uint8 channel, uint16 on, uint16 off);

#endif /* HAL_PCA9685_PCA9685_PRV_H_ */
