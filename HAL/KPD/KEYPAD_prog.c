

//library
#include <util/delay.h>
#include "../../LIB/STD_TYPES.h"
#include "../../LIB/BIT_MATH.h"
#include "../../LIB/ErrType.h"

//MCAL
#include "../../MCAL/DIO/DIO_interface.h"

//HAL
#include "KEYPAD_prv.h"
#include "KEYPAD_cfg.h"
#include "KEYPAD_interface.h"


/* -------- Keypad Initialization -------- */
void KEYPAD_voidInit(void)
{
	// Set Rows as input (with pull-up)
	DIO_u8SetPinDirection(KPD_u8PORT, KPD_u8ROW0_PIN, DIO_u8PIN_INPUT);
	DIO_u8SetPinDirection(KPD_u8PORT, KPD_u8ROW1_PIN, DIO_u8PIN_INPUT);
	DIO_u8SetPinDirection(KPD_u8PORT, KPD_u8ROW2_PIN, DIO_u8PIN_INPUT);
	DIO_u8SetPinDirection(KPD_u8PORT, KPD_u8ROW3_PIN, DIO_u8PIN_INPUT);

	DIO_u8SetPinValue(KPD_u8PORT, KPD_u8ROW0_PIN, DIO_u8PIN_HIGH);
	DIO_u8SetPinValue(KPD_u8PORT, KPD_u8ROW1_PIN, DIO_u8PIN_HIGH);
	DIO_u8SetPinValue(KPD_u8PORT, KPD_u8ROW2_PIN, DIO_u8PIN_HIGH);
	DIO_u8SetPinValue(KPD_u8PORT, KPD_u8ROW3_PIN, DIO_u8PIN_HIGH);

	// Set Cols as output & high
	DIO_u8SetPinDirection(KPD_u8PORT, KPD_u8COL0_PIN, DIO_u8PIN_OUTPUT);
	DIO_u8SetPinDirection(KPD_u8PORT, KPD_u8COL1_PIN, DIO_u8PIN_OUTPUT);
	DIO_u8SetPinDirection(KPD_u8PORT, KPD_u8COL2_PIN, DIO_u8PIN_OUTPUT);
	DIO_u8SetPinDirection(KPD_u8PORT, KPD_u8COL3_PIN, DIO_u8PIN_OUTPUT);

	DIO_u8SetPinValue(KPD_u8PORT, KPD_u8COL0_PIN, DIO_u8PIN_HIGH);
	DIO_u8SetPinValue(KPD_u8PORT, KPD_u8COL1_PIN, DIO_u8PIN_HIGH);
	DIO_u8SetPinValue(KPD_u8PORT, KPD_u8COL2_PIN, DIO_u8PIN_HIGH);
	DIO_u8SetPinValue(KPD_u8PORT, KPD_u8COL3_PIN, DIO_u8PIN_HIGH);
}


/* -------- Get Pressed Key -------- */
uint8 KPD_u8GetPressedKey(void)
{
	uint8 Local_u8PressedKey = KPD_u8NO_PRESSEDKEY;

	uint8 Local_u8ColArr[COL_SIZE] = {
			KPD_u8COL0_PIN,
			KPD_u8COL1_PIN,
			KPD_u8COL2_PIN,
			KPD_u8COL3_PIN
	};

	uint8 Local_u8RowArr[ROWS_SIZE] = {
			KPD_u8ROW0_PIN,
			KPD_u8ROW1_PIN,
			KPD_u8ROW2_PIN,
			KPD_u8ROW3_PIN
	};

	uint8 Local_u8KpdArr[ROWS_SIZE][COL_SIZE] = KPD_u8ARR;

	uint8 Local_u8PinState;
	uint8 Local_u8ColCounter;
	uint8 Local_u8RowCounter;

	for (Local_u8ColCounter = 0; Local_u8ColCounter < COL_SIZE; Local_u8ColCounter++)
	{
		// Activate current column
		DIO_u8SetPinValue(KPD_u8PORT, Local_u8ColArr[Local_u8ColCounter], DIO_u8PIN_LOW);

		for (Local_u8RowCounter = 0; Local_u8RowCounter < ROWS_SIZE; Local_u8RowCounter++)
		{
			// Read current row
			DIO_u8ReadPinValue(KPD_u8PORT, Local_u8RowArr[Local_u8RowCounter], &Local_u8PinState);

			if (Local_u8PinState == DIO_u8PIN_LOW)
			{
				Local_u8PressedKey = Local_u8KpdArr[Local_u8RowCounter][Local_u8ColCounter];

				// Wait until release
				while (Local_u8PinState == DIO_u8PIN_LOW)
				{
					DIO_u8ReadPinValue(KPD_u8PORT, Local_u8RowArr[Local_u8RowCounter], &Local_u8PinState);
				}

				// Deactivate current column
				DIO_u8SetPinValue(KPD_u8PORT, Local_u8ColArr[Local_u8ColCounter], DIO_u8PIN_HIGH);
				return Local_u8PressedKey;
			}
		}

		// Deactivate current column
		DIO_u8SetPinValue(KPD_u8PORT, Local_u8ColArr[Local_u8ColCounter], DIO_u8PIN_HIGH);
	}
	return Local_u8PressedKey;
}












