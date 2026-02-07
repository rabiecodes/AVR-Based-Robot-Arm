

#ifndef MCAL_TWI_HEADER_TWI_INTERFACE_H_
#define MCAL_TWI_HEADER_TWI_INTERFACE_H_

/* Error Codes */
#define OK                 0
#define ERR_START          1
#define ERR_RESTART        2
#define ERR_SLA_W          3
#define ERR_SLA_R          4
#define ERR_MSTR_W         5
#define ERR_MSTR_R         6
#define ERR_SLV_W          7
#define ERR_SLV_R          8

void TWI_voidMasterInit(void);
void TWI_voidSlaveInit(uint8 Copy_u8SlaveAddress);

uint8 TWI_u8StartCondition(void);
uint8 TWI_u8ReStartCondition(void);
void TWI_voidStopCondition(void);


uint8 TWI_SendSLAWrite(uint8 Copy_u8SlaveAddress);
uint8 TWI_SendSLARead(uint8 Copy_u8SlaveAddress);

uint8 TWI_u8MasterSendData(uint8 Copy_u8Data);
uint8 TWI_u8MasterRecieveData(uint8 *Copy_pu8Data,uint8 ACK_Flag);

uint8 TWI_u8SlaveSendData(uint8 Copy_u8Data);
uint8 TWI_u8SlaveRecieveData(uint8 *Copy_pu8Data);


#endif /* MCAL_TWI_HEADER_TWI_INTERFACE_H_ */
