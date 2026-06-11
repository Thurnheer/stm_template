#pragma once
#include "stm32f0xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ST7789_W 240u
#define ST7789_H 320u

// UM2750 – SPIA pin map for NUCLEO-F030R8
#define LCD_CS_GPIO  GPIOA
#define LCD_CS_PIN   GPIO_PIN_9  // active HIGH

#define LCD_DC_GPIO  GPIOB
#define LCD_DC_PIN   GPIO_PIN_10

#define LCD_RST_GPIO GPIOA
#define LCD_RST_PIN  GPIO_PIN_1  // active LOW

void st7789_init(SPI_HandleTypeDef *spi);
void st7789_fill_rgb565(uint16_t rgb565);

#ifdef __cplusplus
}
#endif

