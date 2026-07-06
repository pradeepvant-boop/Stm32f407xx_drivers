/*
 * lcd.h
 *
 *  Created on: Jun 24, 2026
 *      Author: dell
 */

#ifndef LCD_H_
#define LCD_H_

#include "stm32f407xx.h"

/*bsp exposed api*/
void lcd_init(void);
void lcd_send_command(uint8_t cmd);
void lcd_print_char(uint8_t data);
void lcd_display_clear(void);
void lcd_display_return_home(void);
void lcd_print_string(char *message);


/*   Application config   */
#define  LCD_GPIO_PORT    GPIOD
#define  LCD_GPIO_RS     GPIO_PIN_NO_0
#define  LCD_GPIO_RW     GPIO_PIN_NO_1
#define  LCD_GPIO_EN     GPIO_PIN_NO_2
#define  LCD_GPIO_D4     GPIO_PIN_NO_3
#define  LCD_GPIO_D5     GPIO_PIN_NO_4
#define  LCD_GPIO_D6     GPIO_PIN_NO_5
#define  LCD_GPIO_D7     GPIO_PIN_NO_6

/* LCD Commands  */
#define LCD_CMD_4DL_2N_5x8        0x28
#define LCD_CMD_DON_CURON         0x0E
#define LCD_CMD_INCADD            0x06
#define LCD_CMD_DIS_CLEAR         0x01
#define LCD_CMD_DIS_RETURN_HOME   0x02




#endif /* LCD_H_ */
