

//library
#include "../../LIB/STD_TYPES.h"
#include "../../LIB/BIT_MATH.h"
#include "../../LIB/ErrType.h"
#include <util/delay.h>
//MCAL
#include "../../MCAL/DIO/DIO_interface.h"

//HAL
#include "CLCD_4_Bit_Mode_Cfg.h"
#include "CLCD_4_Bit_Mode_Prv.h"
#include "CLCD_4_Bit_Mode_Interface.h"



void CLCD_voidSendCommand(uint8 Copy_u8Cmd)
{
	//RS command 0
	DIO_u8SetPinValue(CLCD_u8CTRL_PORT,CLCD_u8RS_PIN,DIO_u8PIN_LOW);
	//RW
	DIO_u8SetPinValue(CLCD_u8CTRL_PORT,CLCD_u8RW_PIN,DIO_u8PIN_LOW);

    DIO_u8SetPinValue(CLCD_u8DATA_PORT,CLCD_u8D4_PIN, (Copy_u8Cmd >> 4) & 1);
    DIO_u8SetPinValue(CLCD_u8DATA_PORT,CLCD_u8D5_PIN, (Copy_u8Cmd >> 5) & 1);
    DIO_u8SetPinValue(CLCD_u8DATA_PORT,CLCD_u8D6_PIN, (Copy_u8Cmd >> 6) & 1);
    DIO_u8SetPinValue(CLCD_u8DATA_PORT,CLCD_u8D7_PIN, (Copy_u8Cmd >> 7) & 1);


	DIO_u8SetPinValue(CLCD_u8CTRL_PORT,CLCD_u8E_PIN,DIO_u8PIN_HIGH);
	_delay_ms(1);
	DIO_u8SetPinValue(CLCD_u8CTRL_PORT,CLCD_u8E_PIN,DIO_u8PIN_LOW);

	DIO_u8SetPinValue(CLCD_u8DATA_PORT, CLCD_u8D4_PIN, (Copy_u8Cmd >> 0) & 1);
	DIO_u8SetPinValue(CLCD_u8DATA_PORT, CLCD_u8D5_PIN, (Copy_u8Cmd >> 1) & 1);
	DIO_u8SetPinValue(CLCD_u8DATA_PORT, CLCD_u8D6_PIN, (Copy_u8Cmd >> 2) & 1);
	DIO_u8SetPinValue(CLCD_u8DATA_PORT, CLCD_u8D7_PIN, (Copy_u8Cmd >> 3) & 1);

	DIO_u8SetPinValue(CLCD_u8CTRL_PORT,CLCD_u8E_PIN,DIO_u8PIN_HIGH);
	_delay_ms(1);
	DIO_u8SetPinValue(CLCD_u8CTRL_PORT,CLCD_u8E_PIN,DIO_u8PIN_LOW);


    _delay_ms(2);

}
void CLCD_voidSendData(uint8 Copy_u8Data)
{
	//RS command 0
	DIO_u8SetPinValue(CLCD_u8CTRL_PORT,CLCD_u8RS_PIN,DIO_u8PIN_HIGH);
	//RW
	DIO_u8SetPinValue(CLCD_u8CTRL_PORT,CLCD_u8RW_PIN,DIO_u8PIN_LOW);

    DIO_u8SetPinValue(CLCD_u8DATA_PORT,CLCD_u8D4_PIN, (Copy_u8Data >> 4) & 1);
    DIO_u8SetPinValue(CLCD_u8DATA_PORT,CLCD_u8D5_PIN, (Copy_u8Data >> 5) & 1);
    DIO_u8SetPinValue(CLCD_u8DATA_PORT,CLCD_u8D6_PIN, (Copy_u8Data >> 6) & 1);
    DIO_u8SetPinValue(CLCD_u8DATA_PORT,CLCD_u8D7_PIN, (Copy_u8Data >> 7) & 1);


	DIO_u8SetPinValue(CLCD_u8CTRL_PORT,CLCD_u8E_PIN,DIO_u8PIN_HIGH);
	_delay_ms(1);
	DIO_u8SetPinValue(CLCD_u8CTRL_PORT,CLCD_u8E_PIN,DIO_u8PIN_LOW);

	DIO_u8SetPinValue(CLCD_u8DATA_PORT, CLCD_u8D4_PIN, (Copy_u8Data >> 0) & 1);
	DIO_u8SetPinValue(CLCD_u8DATA_PORT, CLCD_u8D5_PIN, (Copy_u8Data >> 1) & 1);
	DIO_u8SetPinValue(CLCD_u8DATA_PORT, CLCD_u8D6_PIN, (Copy_u8Data >> 2) & 1);
	DIO_u8SetPinValue(CLCD_u8DATA_PORT, CLCD_u8D7_PIN, (Copy_u8Data >> 3) & 1);

	DIO_u8SetPinValue(CLCD_u8CTRL_PORT,CLCD_u8E_PIN,DIO_u8PIN_HIGH);
	_delay_ms(1);
	DIO_u8SetPinValue(CLCD_u8CTRL_PORT,CLCD_u8E_PIN,DIO_u8PIN_LOW);


    _delay_ms(2);

}
void CLCD_voidInit(void)
{
	_delay_us(40);
	CLCD_voidSendCommand(0b00110010);
	_delay_us(40);

	CLCD_voidSendCommand(0b00101000);
	_delay_us(40);

	CLCD_voidSendCommand(0b00001100);
	_delay_us(40);

	CLCD_voidSendCommand(0b00000110);
	_delay_us(40);

	CLCD_voidSendCommand(0b00000001);
}

void CLCD_voidSendString(const char *Copy_u8String)
{
	uint8 Local_u8Counter=0;
	while(Copy_u8String[Local_u8Counter] != '\0')
	{
		CLCD_voidSendData(Copy_u8String[Local_u8Counter]);
		Local_u8Counter++;
	}
}

void CLCD_voidClearLCD(void)
{
	CLCD_voidSendCommand(0x01);
	_delay_ms(2);
}

void CLCD_voidGotoXY(uint8 Copy_u8Xpos,uint8 Copy_u8Ypos)
{
	uint8 Local_Address;
	if(Copy_u8Xpos == 0)
	{
		Local_Address =0x00+Copy_u8Ypos;
	}
	else if (Copy_u8Xpos == 1) {

		Local_Address=0x40+Copy_u8Ypos;

	}
	CLCD_voidSendCommand(Local_Address+0x80);
}

void CLCD_voidWriteSPChar(uint8 *Copy_u8Arr,uint8 Copy_u8BlockNo,uint8 Copy_u8Xpos,uint8 Copy_u8Ypos)
{
	uint8 Local_CGramAddress=0;
	Local_CGramAddress=Copy_u8BlockNo*8;
	CLCD_voidSendCommand(Local_CGramAddress=0x40);
	//write data
	uint8 Local_u8Counter;
	for(Local_u8Counter=0;Local_u8Counter<8;Local_u8Counter++)
	{
		CLCD_voidSendData(Copy_u8Arr[Local_u8Counter]);
	}
	//display on LCD
	CLCD_voidGotoXY(Copy_u8Xpos,Copy_u8Ypos);
	CLCD_voidSendData(Copy_u8BlockNo);
}

void CLCD_voidSendNum(uint32 Copy_u32num)
{
	  sint8 i = 0;
	    uint8 Local_u8arr[40];

	    do
	    {
	        Local_u8arr[i] = (Copy_u32num % 10);
	        Copy_u32num /= 10;
	        i++;
	    } while(Copy_u32num != 0);

	    i--;

	    for ( ; i >= 0 ; i--)
	    {
	    	CLCD_voidSendData(Local_u8arr[i] + '0');
	    }
}



