#include "epd.h"
#include "fonts.h"
#include <string.h>
#include <stdio.h>
#include "stm32f4xx_hal_def.h"

/*
    Draws the display with inputted PM2.5 and PM10 measurements as well as the graph

    Parameters:
        pm25: float
            The value of PM2.5 in ug/m3 to draw to the display
        
        pm10: float
            The value of PM10 in ug/m3 to draw to the display

    Returns:
        HAL_OK: For success
        HAL_ERROR: For all other errors

    Postcondition:
        Draws and refreshes the e-ink display with inputted pm25 for PM2.5 and pm10 for PM10
*/
HAL_StatusTypeDef display_draw_layout(const float pm25, const float pm10);


/*
    Draws a centered string to the dispaly at the inputed row
    
    Parameters:
        str: char *
            The string to be drawn to the display
            
        row: int
            The row to begin drawing the string
            
        font: sFont
            The size of font to use for drawing

    Returns:
        HAL_OK: For success
        HAL_ERROR: For all errors

    Postcondition:
        Updates the frame_buffer in epd.c with the string centered in row
*/
HAL_StatusTypeDef display_draw_centred_string(const char *str, int row, sFONT *font);

/*
    Draws a left justified string to the dispaly at the inputed row
    
    Parameters:
        str: char *
            The string to be drawn to the display
            
        row: int
            The row to begin drawing the string
            
        font: sFont
            The size of font to use for drawing

    Returns:
        HAL_OK: For success
        HAL_ERROR: For all errors

    Postcondition:
        Updates the frame_buffer in epd.c with the string left justified in row
*/
HAL_StatusTypeDef display_draw_left_string(const char *str, int row, sFONT *font);

/*
    Draws a right justified string to the dispaly at the inputed row
    
    Parameters:
        str: char *
            The string to be drawn to the display
            
        row: int
            The row to begin drawing the string
            
        font: sFont
            The size of font to use for drawing

    Returns:
        HAL_OK: For success
        HAL_ERROR: For all errors

    Postcondition:
        Updates the frame_buffer in epd.c with the string right justified in row
*/
HAL_StatusTypeDef display_draw_right_string(const char *str, int row, sFONT *font);

/*
    Draw a dividing line to the display to separate sections on the display
    
    Parameters:
        row: int
            the row to draw the line
            
    Returns:
        HAL_OK: For success
        HAL_ERROR: For all errors
        
    Postcondition:
        Draws a single pixel line horizontally across row
*/
HAL_StatusTypeDef display_draw_divider_line(int row);


/*
    Takes a float and converts it to a null-terminated string inside str array.
    If number is greater than 999 then str is equal to 999+, otherwise it will be a max of 3
    significant digits.
    
    Parameters:
        num: float
            The float to be converted into a string
            
        str: char[]
            An array of characters must be of length 5 or greater
            
        size: int
            The size of the str[], must be 5 or greater.
            
    Returns:
        HAL_OK: For success
        HAL_ERROR: For all errors
        
    Postcondition:
        The float in num is converted to a string, and placed in str with a null terminator after
        the final character.
        The string is always 3 significant digits, if it is greater than 999, then 999+ is placed
        in str[]
*/
HAL_StatusTypeDef format_float_for_display(float num, char str[], int size);
