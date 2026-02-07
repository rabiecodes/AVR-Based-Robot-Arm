

#ifndef CONFIG_CONFIG_DIO_CONFIG_H_
#define CONFIG_CONFIG_DIO_CONFIG_H_

/* =========================
   PCA9685 I2C CONNECTIONS
   ========================= */
#define PCA9685_SDA_PORT_CFG   DIO_u8PORTC
#define PCA9685_SDA_PIN_CFG    DIO_u8PIN1

#define PCA9685_SCL_PORT_CFG   DIO_u8PORTC
#define PCA9685_SCL_PIN_CFG    DIO_u8PIN0

/* =========================
   LCD (4-Bit Mode) CONNECTIONS
   ========================= */
#define LCD_PORT            DIO_u8PORTD
#define LCD_RS_PIN          DIO_u8PIN0
#define LCD_RW_PIN          DIO_u8PIN1
#define LCD_E_PIN           DIO_u8PIN2
#define LCD_D4_PIN          DIO_u8PIN4
#define LCD_D5_PIN          DIO_u8PIN5
#define LCD_D6_PIN          DIO_u8PIN6
#define LCD_D7_PIN          DIO_u8PIN7

/* =========================
   KEYPAD (4x4) CONNECTIONS
   ========================= */
#define KEYPAD_PORT         DIO_u8PORTA

#define KEYPAD_COL0_PIN     DIO_u8PIN0
#define KEYPAD_COL1_PIN     DIO_u8PIN1
#define KEYPAD_COL2_PIN     DIO_u8PIN2
#define KEYPAD_COL3_PIN     DIO_u8PIN3

#define KEYPAD_ROW0_PIN     DIO_u8PIN4
#define KEYPAD_ROW1_PIN     DIO_u8PIN5
#define KEYPAD_ROW2_PIN     DIO_u8PIN6
#define KEYPAD_ROW3_PIN     DIO_u8PIN7



#endif /* CONFIG_CONFIG_DIO_CONFIG_H_ */
