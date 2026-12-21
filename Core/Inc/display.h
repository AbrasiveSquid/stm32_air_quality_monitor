#include "epd.h"
#include "font.h"
#include <string.h>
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
    Draws a centered string to the dispaly at the inputted row
    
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
HAL_StatusTypeDef display_draw_centred_string(const char *str, int row, sFont font);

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
