

#ifndef HAL_PCA9685_PCA9685_INTERFACE_H_
#define HAL_PCA9685_PCA9685_INTERFACE_H_

#include "../../LIB/STD_TYPES.h"

void PCA9685_Init(uint16 freq);
void PCA9685_SetServoAngle(uint8 channel, float angle);


#endif /* HAL_PCA9685_PCA9685_INTERFACE_H_ */
