

#ifndef MCAL_TWI_TWI_PRV_H_
#define MCAL_TWI_TWI_PRV_H_

#define TWI_PRESCALER_1   0x00
#define TWI_PRESCALER_4   0x01
#define TWI_PRESCALER_16  0x02
#define TWI_PRESCALER_64  0x03


/* ACK Codes */
#define START_CON_ACK  		  0x08
#define RESTART_CON_ACK 	  0x10
#define SLA_WRITE_ACK     	  0x18
#define SLA_READ_ACK     	  0x40
#define MASTER_SEND_ACK 	  0x28
#define MASTER_SEND_NACK 	  0x30
#define MASTER_RECIEVE_ACK	  0x50
#define MASTER_RECIEVE_NACK   0x58
#define SLAVE_WRITE_REQ       0x60  /* Master wants to write */
#define SLAVE_READ_REQ        0xA8  /* Master wants to read */
#define SLAVE_RECIEVE_ACK     0x80
#define SLAVE_SEND_ACK        0xB8
#define SLAVE_RECIEVE_NACK 	0x88

#define STATUS_CON         0xF8





#endif /* MCAL_TWI_TWI_PRV_H_ */
