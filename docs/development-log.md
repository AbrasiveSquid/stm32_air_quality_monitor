# Development Log — STM32 Air Quality Monitor

A record of the project's design decisions, firmware work, hardware bring-up, debugging, and remaining questions.

## September 11–12 — Board bring-up

- Built, flashed, and debugged firmware using ST-LINK.
- Controlled the PA5 LED and read the PC13 button. Learned the button is active-low.

## September 20 — SPS30 UART code

- Configured USART2 and began implementing SHDLC framing and measurement parsing.
- Investigated a `memcpy()` pointer-type error. No live PM readings confirmed.

## October 9 — SPS30 communication

- Learned that the Nucleo's UART TX/RX connections depend on solder-bridge configuration; pins aren't necessarily connected to the expected peripheral by default.
- Switched ports to D9/D2 and PA9/PA10 pin.
- Had a wire issue and took a while to debug a bad wire. After switching wires, received 0x7E, but still need to validate a complete response frame.
- Got the sensor fan running and received `0x7E` (SHDLC frame delimiter). A complete valid response is still unconfirmed.

## October 14 - SPS30 driver working

- Able to receive PM measurements
- Refactored user code into separate driver files (sps30.c and sps30.h)
- Currently have functions for start, stop measurements, poll measurements, receive frames, unstuff bytes verify checksum, flip endianness, and an orchestrator function that calls all the functions to convert to pm data.
- Debugged a number of issues of off by one errors, and array indexing.
- Tested sensor next to a lit candle before and after blowing it out. Observed substantial increase in PM concentration <10 µg/m3 to >1000 µg/m3 after blowing it out.

## October 23 — SPS30 error handling and sampling

- Improved SPS30 driver error handling, including UART timeout retries, buffer bounds checking, response validation, and error propagation.
- Tested three consecutive measurement cycles successfully with no reported errors.
- Created `air_quality.c` and `air_quality.h` to separate application-level sampling from the SPS30 driver.
- Implemented initial 30-second stabilization and 30-sample averaging logic.
- Identified startup state issue: SPS30 may remain in Measurement-Mode after STM32 debugger resets, causing error `0x43`.
- Confirmed that sending a stop command restores the sensor to Idle-Mode.

## November 9 - Refactoring SPS30 driver and device reset

- Added reset command to ensure SPS30 can receive other commands.
- Refactored repeated logic out of function that commands as frames
- tested consecutive 30-second averaging cycles for pm measurements
- Improved error handling
- added 5-minute sampling intervals using HAL_GetTick()

## November 10 - E-paper driver

- Added SPI comm functions for the waveshare 2.13 epaper v4 display
- Added a software and hardware reset, init, RAM and cursor configs (intepreted from waveshare demo files)
- Display was not working and troubleshooting each connection revealed I had DIN connected on MISO (D12) not MOSI (D11)
- Display properly refreshes

## November 10, evening - Drawing to e-paper display

- moved frame buffer to a static global variable within epd.c so multiple functions can write to it
- Separated frame ;buffer from spi transmission and display refresh. To allow multiple drawings to display before it is updated.
- Implemented an epd_draw_pixel() function that takes x/y coordinate and colour and updates the frame buffer, use byte indexing, and bit shifting and bit masks
- Used draw_pixel function to draw a rectangle to the display
- Noted display oriented vertically, so the width is the smaller than length (like a portrait)

## December 19, 2026

- Implemented ASCII character rendering using bitmap fonts.
- Added support for five font sizes.
- Implemented string writing.
- Created the initial air quality display layout.

#### Character and string rendering

<img src="images/first_char_render.jpg" width="250">
<img src="images/first_string.jpg" width="250">

#### Initial display layout

<img src="images/initial_display.jpg" width="300">

The current layout uses hardcoded measurements to test
alignment and accommodate different numerical lengths.

Next steps include integrating live SPS30 measurements
and implementing a historical PM2.5 graph.

## Display 20 and 22, 2026 - Display Module abstracted and Live sensor integration

Refactored the display logic out of main.c into a separate display module (display.c and display.h).
Now I just give the PM2.5 and PM10 measurements and the display is formatted and updated.

Adding the SPS30 sampling routine into the display module so now I get live particulate matter
readings on the display.

### Debugging

At first when I tried to integrate the sampling routine I was getting readings of 0 PM for all
sizes. I could tell there was an issue with startup as I couldn't hear the fan running. After stepping through it with the debugger, the fan did start and I got proper measurements. Investigating the code, I added
a 1 second delay after device reset and it now works. Likely the device was still being reset when
I then called start_measurement() inside sample_pm_data().

### Next steps

Save 24 hours of measurements and graph them at each 5 minute interval.
