

#include "epd.h"
HAL_StatusTypeDef display_draw_layout(const float pm25, const float pm10)
{
    HAL_StatusTypeDef return_code;
    // The title
    int row = 0;
    char *title = "AIR QUALITY";
    sFONT curr_font = Font12;
    return_code = display_draw_centred_string(title, row, &curr_font);
    if (return_code != HAL_OK) // if not a success return error code
    {
        return return_code;
    }

    // advance row
    row += curr_font.Height*2;

    // draw dividing line
    return_code = display_draw_divider_line(row);
    row += curr_font.Height; // advance row;

    // next is to draw PM2.5
 
}



HAL_StatusTypeDef display_draw_centred_string(const char *str, int row, sFont *font)
{
    int length = strlen(str);
    if (length < 1)
    {
        return HAL_ERROR; // string must contain at least one character
    }

    // Get the column to start drawing the string so it is centered
    int col = ((EPD_WIDTH - (strlen(str) * font.Width)))/2;

    return epd_draw_string(col, row, font, str);
}

HAL_StatusTypeDef display_draw_divider_line(int row)
{
    HAL_StatusTypeDef return_code;

    //
    for (int i = 0; i < EPD_WIDTH; i++)
    {
        return_code = epd_draw_pixel(i, row, 0); // draw one pixel at a time
        if (return_code != HAL_OK) // if not a success return error code
        {
            return return_code;
        }
    }
    return return_code;
}
