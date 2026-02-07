

#ifndef KEYPAD_CFG_H_
#define KEYPAD_CFG_H_
#define ROWS_SIZE   4
#define COL_SIZE    4

#include "../../CONFIG/CONFIG_DIO_Config.h"

#define KPD_u8PORT  KEYPAD_PORT

#define KPD_u8COL0_PIN    KEYPAD_COL0_PIN
#define KPD_u8COL1_PIN    KEYPAD_COL1_PIN
#define KPD_u8COL2_PIN    KEYPAD_COL2_PIN
#define KPD_u8COL3_PIN    KEYPAD_COL3_PIN

#define KPD_u8ROW0_PIN    KEYPAD_ROW0_PIN
#define KPD_u8ROW1_PIN    KEYPAD_ROW1_PIN
#define KPD_u8ROW2_PIN    KEYPAD_ROW2_PIN
#define KPD_u8ROW3_PIN    KEYPAD_ROW3_PIN

//#define KPD_u8ARR    {{7,8,9,'*'},{4,5,6,'-'},{1,2,3,'+'},{'c',0,'=','/'}}


#define KPD_u8ARR   {{'7','8','9','/'},{'4','5','6','*'},{'1','2','3','-'},{'C','0','=','+'} }

#endif /* KEYPAD_CFG_H_ */
