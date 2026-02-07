

#ifndef CLCD_4_BIT_MODE_INTERFACE_H_
#define CLCD_4_BIT_MODE_INTERFACE_H_

void CLCD_voidSendCommand(uint8 Copy_u8Cmd);
void CLCD_voidSendData(uint8 Copy_u8Data);
void CLCD_voidInit(void);
void CLCD_voidSendString(const char *Copy_u8String);
void CLCD_voidClearLCD(void);
void CLCD_voidSendNum(uint32 Copy_u32num);
void CLCD_voidGotoXY(uint8 Copy_u8Xpos,uint8 Copy_u8Ypos);
void CLCD_voidWriteSPChar(uint8 *Copy_u8Arr,uint8 Copy_u8BlockNo,uint8 Copy_u8Xpos,uint8 Copy_u8Ypos);


#endif /* CLCD_4_BIT_MODE_INTERFACE_H_ */
