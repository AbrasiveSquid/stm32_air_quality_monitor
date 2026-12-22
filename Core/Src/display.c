#include "epd.h"
#include "display.h"

HAL_StatusTypeDef display_draw_layout(const float pm25, const float pm10)
{
    HAL_StatusTypeDef return_code;
    
    // title draw to display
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
    row += curr_font.Height; // advance row

    // PM2.5 draw to display
    curr_font = Font16;
    char *pm25_str_title = "PM2.5";
    return_code = display_draw_centred_string(pm25_str_title, row, &curr_font);
    if (return_code != HAL_OK) // if not a success return error code
    {
        return return_code;
    }
    row += curr_font.Height; // advance row
    
    // draw PM25 measurement
    int str_size = 5;
    char pm25_str[str_size];
    return_code = format_float_for_display(pm25, pm25_str, str_size);
    if (return_code != HAL_OK) // if not a success return error code
    {
        return return_code;
    }
    // draw measurement to display
    return_code = display_draw_centred_string(pm25_str, row, &curr_font);
    if (return_code != HAL_OK) // if not a success return error code
    {
        return return_code;
    }
    row += curr_font.Height; // advance row

    // draw units to display
    curr_font = Font12;
    char *units = "ug/m3";
    return_code = display_draw_centred_string(units, row, &curr_font);
    if (return_code != HAL_OK) // if not a success return error code
    {
        return return_code;
    }
    row += curr_font.Height; // advance row

    // draw dividing line
    return_code = display_draw_divider_line(row);
    row += curr_font.Height; // advance row

    // Display PM10 value
    curr_font = Font16;
    char *pm10_str_title = "PM10";
    return_code = display_draw_left_string(pm10_str_title, row, &curr_font);
    if (return_code != HAL_OK) // if not a success return error code
    {
        return return_code;
    }
    char pm10_str[str_size];
    return_code = format_float_for_display(pm10, pm10_str, str_size);
    if (return_code != HAL_OK) // if not a success return error code
    {
        return return_code;
    }
    return_code = display_draw_right_string(pm10_str, row, &curr_font);
    row += curr_font.Height*2; // advance row twice

    // draw dividing line
    return_code = display_draw_divider_line(row);
    row += curr_font.Height; // advance row


    return HAL_OK;
}

HAL_StatusTypeDef display_draw_centred_string(const char *str, int row, sFONT *font)
{
    int length = strlen(str);
    if (length < 1)
    {
        return HAL_ERROR; // string must contain at least one character
    }

    // Get the column to start drawing the string so it is centered
    int col = ((EPD_WIDTH - (strlen(str) * font->Width)))/2;

    return epd_draw_string(col, row, font, str);
}

HAL_StatusTypeDef display_draw_left_string(const char *str, int row, sFONT *font)
{
    int length = strlen(str);
    if (length < 1)
    {
        return HAL_ERROR; // string must contain at least one char
    }

    int col = 2;
    return epd_draw_string(col, row, font, str);
}

HAL_StatusTypeDef display_draw_right_string(const char *str, int row, sFONT *font)
{
    int length = strlen(str);
    if (length < 1)
    {
        return HAL_ERROR; // string must contain at least one char
    }

    int col = EPD_WIDTH - (length*font->Width);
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

HAL_StatusTypeDef format_float_for_display(float num, char str[], int size)
{
    if (size < 5)
    {
        return HAL_ERROR;
    }

    if (num > 999) // str is equal to max value that can be displayed
    {
        sprintf(str, "%s", "999+");
        return HAL_OK;
    }

    // otherwise, convert to 3 sig digits
    sprintf(str, "%.3g", num);
    return HAL_OK;
}
