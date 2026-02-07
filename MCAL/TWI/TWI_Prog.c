
//LIB
#include "../../LIB/BIT_MATH.h"
#include "../../LIB/ErrType.h"
#include "../../LIB/STD_TYPES.h"


//MCAL
#include "TWI_Reg.h"
#include "TWI_Prv.h"
#include "TWI_Cfg.h"
#include "TWI_Interface.h"

uint8 TWI_Prescaler_Value = PRESCALER_SELECTION;
void TWI_voidMasterInit(void)
{
	/* Set Prescaler */
	TWI_Prescaler_Value &= 0x03;
	TWSR &= 0b11111100;
	TWSR |= TWI_Prescaler_Value;

	/* Calculate TWBR value */
	uint8 TWPS_Value = 1;
	if (PRESCALER_SELECTION == TWI_PRESCALER_4)  { TWPS_Value = 4; }
	else if (PRESCALER_SELECTION == TWI_PRESCALER_16){ TWPS_Value = 16; }
	else if (PRESCALER_SELECTION == TWI_PRESCALER_64){ TWPS_Value = 64; }

	TWBR = (uint8)(((SYS_FREQ/SCL_FREQ)-16UL)/(2UL*TWPS_Value));

	/* Enable ACK */
	SET_BIT(TWCR,TWEA);

}

void TWI_voidSlaveInit(uint8 Copy_u8SlaveAddress)
{
	TWAR = (Copy_u8SlaveAddress<<1);
	/* Enable ACK */
	SET_BIT(TWCR,TWEA);
	/* Enable TWI */
	SET_BIT(TWCR,TWEN);
}

/*=============== Master Operations ===============*/

uint8 TWI_u8StartCondition(void)
{
	uint8 Local_u8ERR=OK;
	TWCR = (1<<TWINT)|(1<<TWSTA)|(1<<TWEN);
	while(GET_BIT(TWCR,TWINT)==0);
	if((TWSR & STATUS_CON) != START_CON_ACK){ Local_u8ERR=ERR_START; }
	return Local_u8ERR;
}

uint8 TWI_u8ReStartCondition(void)
{
	uint8 Local_u8ERR=OK;
	TWCR = (1<<TWINT)|(1<<TWSTA)|(1<<TWEN);
	while(GET_BIT(TWCR,TWINT)==0);
	if((TWSR & STATUS_CON) != RESTART_CON_ACK){ Local_u8ERR=ERR_RESTART; }
	return Local_u8ERR;
}

void TWI_voidStopCondition(void)
{
	TWCR = (1<<TWINT)|(1<<TWEN)|(1<<TWSTO);
}

uint8 TWI_SendSLAWrite(uint8 Copy_u8SlaveAddress)
{
	uint8 Local_u8ERR=OK;
	/* Write request */
	TWDR =(Copy_u8SlaveAddress<<1);
	TWCR = (1<<TWINT)|(1<<TWEN);
	while(GET_BIT(TWCR,TWINT)==0);
	if((TWSR & STATUS_CON) != SLA_WRITE_ACK){ Local_u8ERR=ERR_SLA_W; }
	return Local_u8ERR;
}

uint8 TWI_SendSLARead(uint8 Copy_u8SlaveAddress)
{
	uint8 Local_u8ERR=OK;
	/* Read request */
	TWDR =(Copy_u8SlaveAddress<<1)|1;
	TWCR = (1<<TWINT)|(1<<TWEN);
	while(GET_BIT(TWCR,TWINT)==0);
	if((TWSR & STATUS_CON) != SLA_READ_ACK){ Local_u8ERR=ERR_SLA_R; }
	return Local_u8ERR;
}

uint8 TWI_u8MasterSendData(uint8 Copy_u8Data)
{
    TWDR = Copy_u8Data;
    SET_BIT(TWCR, TWINT);

    while(GET_BIT(TWCR, TWINT) == 0);



    // Accept ACK (0x28) and NACK (0x30)
    if((TWSR & STATUS_CON) == MASTER_SEND_ACK || (TWSR & STATUS_CON) == MASTER_SEND_NACK)
    {
        return OK;
    }
    else
    {
        return NOK;
    }
}


uint8 TWI_u8MasterRecieveData(uint8 *Copy_u8Data, uint8 ACK_Flag)
{
	uint8 Local_u8ERR=OK;

	if(ACK_Flag)
	{
		TWCR = (1<<TWINT)|(1<<TWEN)|(1<<TWEA);
	}
	else /* Master send NACK */
	{
		TWCR = (1<<TWINT)|(1<<TWEN);
	}

	while(GET_BIT(TWCR,TWINT)==0);

	if(ACK_Flag)
	{
		if((TWSR & STATUS_CON) == MASTER_RECIEVE_ACK)
		{
			*Copy_u8Data = TWDR;
		}
		else { Local_u8ERR=ERR_MSTR_R; }
	}
	else
	{
		if((TWSR & STATUS_CON) == MASTER_RECIEVE_NACK)
		{
			*Copy_u8Data = TWDR;
		}
		else { Local_u8ERR=ERR_MSTR_R; }
	}

	return Local_u8ERR;
}

/*=============== Slave Operations ===============*/

uint8 TWI_u8SlaveSendData(uint8 Copy_u8Data)
{
	uint8 Local_u8ERR=OK;
	TWDR = Copy_u8Data;
	TWCR = (1<<TWINT)|(1<<TWEN)|(1<<TWEA);
	while(GET_BIT(TWCR,TWINT)==0);
	if((TWSR & STATUS_CON) != SLAVE_SEND_ACK){ Local_u8ERR=ERR_SLV_W; }
	return Local_u8ERR;
}

uint8 TWI_u8SlaveRecieveData(uint8 *Copy_u8Data)
{
    uint8 Local_u8ERR = OK;
    /* Wait for address match */
    while(GET_BIT(TWCR,TWINT)==0);
    if((TWSR & STATUS_CON) != SLAVE_WRITE_REQ)
    {
        Local_u8ERR = ERR_SLV_R;
    }

    /* Clear flag + enable ACK */
    TWCR = (1<<TWINT)|(1<<TWEN)|(1<<TWEA);

    /* Wait for data */
    while(GET_BIT(TWCR,TWINT)==0);

    uint8 status = TWSR & STATUS_CON;
    if(status == SLAVE_RECIEVE_ACK || status == SLAVE_RECIEVE_NACK) // 0x80 or 0x88
    {
        *Copy_u8Data = TWDR;

        // Prepare for next transaction
        TWCR = (1<<TWINT)|(1<<TWEN)|(1<<TWEA);
    }
    else
    {
        Local_u8ERR = ERR_SLV_R;
    }

    return Local_u8ERR;
}
