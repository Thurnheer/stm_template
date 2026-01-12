#pragma once
#include "stm32f0xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

#define LCD_W  240u
#define LCD_H  320u

// UM2750 Table 3: X-NUCLEO-GFX01M2, NUCLEO-F030R8 pin mapping
// CS is active HIGH on this board (per UM2750)
#define LCD_CS_GPIO   GPIOA
#define LCD_CS_PIN    GPIO_PIN_9

#define LCD_DC_GPIO   GPIOB
#define LCD_DC_PIN    GPIO_PIN_10

// RESET is active LOW
#define LCD_RST_GPIO  GPIOA
#define LCD_RST_PIN   GPIO_PIN_1

void ili9341_init(SPI_HandleTypeDef *spi);
void ili9341_fill_rgb565(uint16_t rgb565);

#ifdef __cplusplus
}
#endif

