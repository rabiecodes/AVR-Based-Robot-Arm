

//LIB
#include <util/delay.h>
#include "../LIB/ErrType.h"
#include "../LIB/STD_TYPES.h"
#include "../LIB/BIT_MATH.h"

//CONFIG
#include "../CONFIG/CONFIG_DIO_Config.h"

//MCAL
#include "../MCAL/DIO/DIO_interface.h"
#include "../MCAL/TWI/TWI_Interface.h"

//HAL
#include "../HAL/PCA9685/PCA9685_Interface.h"
#include "../HAL/4_BIT_MODE_LCD/CLCD_4_Bit_Mode_Interface.h"
#include "../HAL/KPD/KEYPAD_interface.h"


//Servo Channels on PCA9685
#define SERVO_WAIST        0
#define SERVO_SHOULDER     1
#define SERVO_ELBOW        2
#define SERVO_WRIST_ROLL   3
#define SERVO_WRIST_PITCH  4
#define SERVO_GRIPPER      5

//Function to display joint action
void LCD_DisplayAction(const char *joint, const char *action, uint8 angle)
{
	CLCD_voidClearLCD();
	CLCD_voidGotoXY(0, 0);
	CLCD_voidSendString(joint);
	CLCD_voidGotoXY(1, 0);
	CLCD_voidSendString(action);
	CLCD_voidSendString(" ");
	CLCD_voidSendNum(angle);
	CLCD_voidSendString(" deg");
}

//Function to display keypad map
void LCD_DisplayKeyMap(void)
{
	CLCD_voidClearLCD();
	CLCD_voidGotoXY(0,0);
	CLCD_voidSendString("4:L 6:R Waist");
	CLCD_voidGotoXY(1,0);
	CLCD_voidSendString("2:Up 8:Dwn Shld");
	_delay_ms(1500);

	CLCD_voidClearLCD();
	CLCD_voidGotoXY(0,0);
	CLCD_voidSendString("1:Up 7:Dwn Elbow");
	CLCD_voidGotoXY(1,0);
	CLCD_voidSendString("3:R 9:L WristR");
	_delay_ms(1500);

	CLCD_voidClearLCD();
	CLCD_voidGotoXY(0,0);
	CLCD_voidSendString("+:Up -:Dwn W.Pitch");
	CLCD_voidGotoXY(1,0);
	CLCD_voidSendString("0:Grip C:Reset");
	_delay_ms(1500);

	CLCD_voidClearLCD();
	CLCD_voidSendString("Robot Arm Ready");
}

int main(void)
{
	uint8 key;

	//PIN DIRECTIONS

	// LCD
	DIO_u8SetPinDirection(LCD_PORT, LCD_RS_PIN, DIO_u8PIN_OUTPUT);
	DIO_u8SetPinDirection(LCD_PORT, LCD_RW_PIN, DIO_u8PIN_OUTPUT);
	DIO_u8SetPinDirection(LCD_PORT, LCD_E_PIN,  DIO_u8PIN_OUTPUT);
	DIO_u8SetPinDirection(LCD_PORT, LCD_D4_PIN, DIO_u8PIN_OUTPUT);
	DIO_u8SetPinDirection(LCD_PORT, LCD_D5_PIN, DIO_u8PIN_OUTPUT);
	DIO_u8SetPinDirection(LCD_PORT, LCD_D6_PIN, DIO_u8PIN_OUTPUT);
	DIO_u8SetPinDirection(LCD_PORT, LCD_D7_PIN, DIO_u8PIN_OUTPUT);

	// Keypad Rows
	DIO_u8SetPinDirection(KEYPAD_PORT, KEYPAD_ROW0_PIN, DIO_u8PIN_OUTPUT);
	DIO_u8SetPinDirection(KEYPAD_PORT, KEYPAD_ROW1_PIN, DIO_u8PIN_OUTPUT);
	DIO_u8SetPinDirection(KEYPAD_PORT, KEYPAD_ROW2_PIN, DIO_u8PIN_OUTPUT);
	DIO_u8SetPinDirection(KEYPAD_PORT, KEYPAD_ROW3_PIN, DIO_u8PIN_OUTPUT);

	// Keypad Cols
	DIO_u8SetPinDirection(KEYPAD_PORT, KEYPAD_COL0_PIN, DIO_u8PIN_INPUT);
	DIO_u8SetPinDirection(KEYPAD_PORT, KEYPAD_COL1_PIN, DIO_u8PIN_INPUT);
	DIO_u8SetPinDirection(KEYPAD_PORT, KEYPAD_COL2_PIN, DIO_u8PIN_INPUT);
	DIO_u8SetPinDirection(KEYPAD_PORT, KEYPAD_COL3_PIN, DIO_u8PIN_INPUT);

	DIO_u8SetPinValue(KEYPAD_PORT, KEYPAD_COL0_PIN, DIO_u8PIN_HIGH);
	DIO_u8SetPinValue(KEYPAD_PORT, KEYPAD_COL1_PIN, DIO_u8PIN_HIGH);
	DIO_u8SetPinValue(KEYPAD_PORT, KEYPAD_COL2_PIN, DIO_u8PIN_HIGH);
	DIO_u8SetPinValue(KEYPAD_PORT, KEYPAD_COL3_PIN, DIO_u8PIN_HIGH);

	//DRIVER INITIALIZATION
	TWI_voidMasterInit();
	CLCD_voidInit();
	KEYPAD_voidInit();
	PCA9685_Init(50);

	//Initial Angles for 6 Servos
	uint8 JointAngles[6] = {90, 90, 90, 90, 90, 90};

	//Apply Initial Angles
	for(uint8 i=0; i<6; i++)
	{
		PCA9685_SetServoAngle(i, JointAngles[i]);
	}

	//Show Keypad Map
	LCD_DisplayKeyMap();

	while(1)
	{
		key = KPD_u8GetPressedKey();
		if(key != KPD_u8NO_PRESSEDKEY)
		{
			switch(key)
			{
			//Waist
			case '4': if(JointAngles[0] > 0) JointAngles[0] -= 10;
			PCA9685_SetServoAngle(SERVO_WAIST, JointAngles[0]);
			LCD_DisplayAction("Waist", "Left", JointAngles[0]); break;
			case '6': if(JointAngles[0] < 180) JointAngles[0] += 10;
			PCA9685_SetServoAngle(SERVO_WAIST, JointAngles[0]);
			LCD_DisplayAction("Waist", "Right", JointAngles[0]); break;

			//Shoulder
			case '2': if(JointAngles[1] < 180) JointAngles[1] += 5;
			PCA9685_SetServoAngle(SERVO_SHOULDER, JointAngles[1]);
			LCD_DisplayAction("Shoulder", "Up", JointAngles[1]); break;
			case '8': if(JointAngles[1] > 0) JointAngles[1] -= 5;
			PCA9685_SetServoAngle(SERVO_SHOULDER, JointAngles[1]);
			LCD_DisplayAction("Shoulder", "Down", JointAngles[1]); break;

			//Elbow
			case '1': if(JointAngles[2] < 180) JointAngles[2] += 10;
			PCA9685_SetServoAngle(SERVO_ELBOW, JointAngles[2]);
			LCD_DisplayAction("Elbow", "Up", JointAngles[2]); break;
			case '7': if(JointAngles[2] > 0) JointAngles[2] -= 10;
			PCA9685_SetServoAngle(SERVO_ELBOW, JointAngles[2]);
			LCD_DisplayAction("Elbow", "Down", JointAngles[2]); break;

			//Wrist Roll
			case '3': if(JointAngles[3] < 180) JointAngles[3] += 10;
			PCA9685_SetServoAngle(SERVO_WRIST_ROLL, JointAngles[3]);
			LCD_DisplayAction("WristRoll", "Right", JointAngles[3]); break;
			case '9': if(JointAngles[3] > 0) JointAngles[3] -= 10;
			PCA9685_SetServoAngle(SERVO_WRIST_ROLL, JointAngles[3]);
			LCD_DisplayAction("WristRoll", "Left", JointAngles[3]); break;

			//Wrist Pitch
			case '+': if(JointAngles[4] < 180) JointAngles[4] += 10;
			PCA9685_SetServoAngle(SERVO_WRIST_PITCH, JointAngles[4]);
			LCD_DisplayAction("WristPitch", "Up", JointAngles[4]); break;
			case '-': if(JointAngles[4] > 0) JointAngles[4] -= 10;
			PCA9685_SetServoAngle(SERVO_WRIST_PITCH, JointAngles[4]);
			LCD_DisplayAction("WristPitch", "Down", JointAngles[4]); break;

			//Gripper
			case '0': if(JointAngles[5] == 90) JointAngles[5] = 10;
			else JointAngles[5] = 90;
			PCA9685_SetServoAngle(SERVO_GRIPPER, JointAngles[5]);
			if(JointAngles[5] == 10)
				LCD_DisplayAction("Gripper", "Close", JointAngles[5]);
			else
				LCD_DisplayAction("Gripper", "Open", JointAngles[5]);
			break;

			//Reset
			case 'C': for(uint8 i=0; i<6; i++) JointAngles[i] = 90;
			for(uint8 i=0; i<6; i++) PCA9685_SetServoAngle(i, JointAngles[i]);
			LCD_DisplayAction("System", "Reset", 90); break;
			}
		}
		_delay_ms(120);
	}
}
