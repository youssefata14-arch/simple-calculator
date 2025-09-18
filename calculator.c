/*
=============================================================================
 * Project Name: Simple calculator
 * Created on  : Sep 18, 2025
 * Author Name : Youssef ATA
=============================================================================
*/
#include "lcd.h"
#include "keypad.h"
#include "gpio.h"
#include <util/delay.h> /* For the delay functions */

int main(void){
	uint8 key; /* Variable to store the pressed key*/
	float num2 = 0, num1 = 0, result = 0;
	char operation = 0;/*  (+, -, *, /)*/
	int sign = 1;/*1 = positive, -1 = negative*/

	LCD_init();/* Initialize LCD*/
	LCD_displayStringRowColumn(0,5,"HELLO");
	LCD_displayStringRowColumn(1,5,"YOUSSEF");
	_delay_ms(1000);
	LCD_clearScreen();
	LCD_moveCursor(0,0);/* Move cursor to first row, first column*/

	while (1){
		key = KEYPAD_getPressedKey();/*Read pressed key*/

		if((key >= 0) && (key <= 9))
		{
			LCD_intgerToString(key); /*Display number on LCD*/
			num2 = (num2 * 10) + key;/*Build multi-digit number*/
		}
		/* If minus is pressed at the beginning to indicate negative number*/
		else if(key == '-' && num2 == 0)
		{
			sign = -1;
			LCD_displayCharacter('-');
		}
		else if (key == '+' || key == '-' || key == '*' || key == '/')
		{
			num2 = num2 * sign;/*Apply sign to the current number*/
			operation = key;
			LCD_displayCharacter(operation);
			num1 = num2;/* Move current number to num1*/
			num2 = 0;/*Reset num2 for next input*/
			sign = 1;/* Reset sign for next number*/
		}
		/* If equal key is pressed, calculate the result*/
		else if (key == '=')
		{
			num2 = num2 * sign;/* Apply sign to second number*/
			switch (operation)
			{
			case '+':
				LCD_moveCursor(1,0);
				result = num1 + num2;
				LCD_floatToString(result);
				break;
			case '-':
				LCD_moveCursor(1,0);
				result = num1 - num2;
				LCD_floatToString(result);
				break;
			case '*':
				LCD_moveCursor(1,0);
				result = num1 * num2;
				LCD_floatToString(result);
				break;
			case '/':
				if (num2 != 0)
				{
					LCD_moveCursor(1,0);
					result = num1 / num2;
					LCD_floatToString(result);
				}
				else
				{
					LCD_displayStringRowColumn(0,0,"Error/div by 0");
					continue;
				}
				break;
			default:
				LCD_moveCursor(1,0);
				LCD_displayString("NO Operation");
				break;
			}

		}
		else if(key == 'C')
		{
			LCD_clearScreen();
			LCD_moveCursor(0,0);
			num1 = 0;/* Reset all variables TO recive next process*/
			num2 = 0;
			result = 0;
			operation = 0;
			sign = 1;
		}

		_delay_ms(500);/* Delay for debouncing*/
	}
}
