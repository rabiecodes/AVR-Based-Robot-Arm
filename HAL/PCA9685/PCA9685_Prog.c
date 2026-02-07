
//LIB
#include <util/delay.h>
#include "../../LIB/STD_TYPES.h"
#include "../../LIB/BIT_MATH.h"
#include "../../LIB/ErrType.h"

//MCAL
#include "../../MCAL/TWI/TWI_Interface.h"

//HAL
#include "../PCA9685/PCA9685_Cfg.h"
#include "../PCA9685/PCA9685_Interface.h"
#include "../PCA9685/PCA9685_Prv.h"
#include "../PCA9685/PCA9685_Reg.h"

static void PCA9685_WriteReg(uint8 reg, uint8 data)
{
    TWI_u8StartCondition();
    TWI_SendSLAWrite(PCA9685_ADDRESS);
    TWI_u8MasterSendData(reg);
    TWI_u8MasterSendData(data);
    TWI_voidStopCondition();
}

static void PCA9685_SetPWM(uint8 channel, uint16 on, uint16 off)
{
	uint8 reg = PCA9685_LED0_ON_L + 4 * channel;

    TWI_u8StartCondition();
    TWI_SendSLAWrite(PCA9685_ADDRESS);
    TWI_u8MasterSendData(reg);
    TWI_u8MasterSendData(on & 0xFF);
    TWI_u8MasterSendData(on >> 8);
    TWI_u8MasterSendData(off & 0xFF);
    TWI_u8MasterSendData(off >> 8);
    TWI_voidStopCondition();
}

void PCA9685_Init(uint16 freq)
{
	uint8 prescale = (uint8)((OSC_CLOCK / (4096.0 * freq)) - 1);

    // Sleep
    PCA9685_WriteReg(PCA9685_MODE1_REG, PCA9685_SLEEP);

    // Set prescale
    PCA9685_WriteReg(PCA9685_PRESCALE_REG, prescale);

    // Wake up and auto-increment
    PCA9685_WriteReg(PCA9685_MODE1_REG, PCA9685_AI);

    // Output driver = totem pole
    PCA9685_WriteReg(PCA9685_MODE2_REG, PCA9685_OUTDRV);
}

void PCA9685_SetServoAngle(uint8 channel, float angle)
{
    float pulse = SERVO_NEUTRAL + (angle * (SERVO_MAX_PULSE - SERVO_MIN_PULSE) / (2 * SERVO_MAX_ANGLE));

    uint16 tick = (uint16)((pulse * 4096) / (1000000.0 / 50));  // 50Hz = 20ms period

    PCA9685_SetPWM(channel, 0, tick);
}
