

#ifndef MCAL_TWI_TWI_REG_H_
#define MCAL_TWI_TWI_REG_H_

#define TWBR    *((volatile uint8*)0x20)


#define TWCR    *((volatile uint8*)0x56)

#define TWINT 7u
#define TWEA  6u
#define TWSTA 5u
#define TWSTO 4u
#define TWWC  3u
#define TWEN  2u
#define TWIE  0u


#define TWSR    *((volatile uint8*)0x21)

#define TWPS1 1u
#define TWPS0 0u


#define TWDR    *((volatile uint8*)0x23)


#define TWAR    *((volatile uint8*)0x22)


#endif /* MCAL_TWI_TWI_REG_H_ */
