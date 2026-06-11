#include "st7789.h"

static SPI_HandleTypeDef *s_spi = NULL;

static inline void CS_ON(void)  { HAL_GPIO_WritePin(LCD_CS_GPIO, LCD_CS_PIN, GPIO_PIN_SET); }
static inline void CS_OFF(void) { HAL_GPIO_WritePin(LCD_CS_GPIO, LCD_CS_PIN, GPIO_PIN_RESET); }

static inline void DC_CMD(void)  { HAL_GPIO_WritePin(LCD_DC_GPIO, LCD_DC_PIN, GPIO_PIN_RESET); }
static inline void DC_DATA(void) { HAL_GPIO_WritePin(LCD_DC_GPIO, LCD_DC_PIN, GPIO_PIN_SET); }

static inline void RST_LOW(void)  { HAL_GPIO_WritePin(LCD_RST_GPIO, LCD_RST_PIN, GPIO_PIN_RESET); }
static inline void RST_HIGH(void) { HAL_GPIO_WritePin(LCD_RST_GPIO, LCD_RST_PIN, GPIO_PIN_SET); }

static void wr_cmd(uint8_t c)
{
  DC_CMD();
  CS_ON();
  HAL_SPI_Transmit(s_spi, &c, 1, HAL_MAX_DELAY);
  CS_OFF();
}

static void wr_data(const uint8_t *d, uint16_t n)
{
  DC_DATA();
  CS_ON();
  HAL_SPI_Transmit(s_spi, (uint8_t*)d, n, HAL_MAX_DELAY);
  CS_OFF();
}

static void set_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
  uint8_t buf[4];

  wr_cmd(0x2A); // CASET
  buf[0] = (uint8_t)(x0 >> 8);
  buf[1] = (uint8_t)(x0 & 0xFF);
  buf[2] = (uint8_t)(x1 >> 8);
  buf[3] = (uint8_t)(x1 & 0xFF);
  wr_data(buf, 4);

  wr_cmd(0x2B); // RASET
  buf[0] = (uint8_t)(y0 >> 8);
  buf[1] = (uint8_t)(y0 & 0xFF);
  buf[2] = (uint8_t)(y1 >> 8);
  buf[3] = (uint8_t)(y1 & 0xFF);
  wr_data(buf, 4);

  wr_cmd(0x2C); // RAMWR
}

void st7789_init(SPI_HandleTypeDef *spi)
{
  s_spi = spi;

  // Reset
  RST_LOW();
  HAL_Delay(20);
  RST_HIGH();
  HAL_Delay(120);

  // Full initialization sequence
  wr_cmd(0x01); // SWRESET
  HAL_Delay(150);

  wr_cmd(0x11); // SLPOUT
  HAL_Delay(120);

  wr_cmd(0x3A); // COLMOD
  {
    const uint8_t col = 0x55; // 16bit
    wr_data(&col,1);
  }

  wr_cmd(0x36); // MADCTL
  {
    const uint8_t mad = 0x00; // rotation
    wr_data(&mad,1);
  }

  wr_cmd(0x21); // INVON
  HAL_Delay(10);

  wr_cmd(0x29); // DISPON
  HAL_Delay(20);
}

void st7789_fill_rgb565(uint16_t rgb565)
{
  set_window(0, 0, ST7789_W-1, ST7789_H-1);

  const uint8_t hi = (uint8_t)(rgb565 >> 8);
  const uint8_t lo = (uint8_t)(rgb565 & 0xFF);

  enum { CHUNK = 256 };
  uint8_t buf[CHUNK];

  for (int i = 0; i < CHUNK; i += 2) {
    buf[i+0] = hi;
    buf[i+1] = lo;
  }

  DC_DATA();
  CS_ON();

  uint32_t total = (uint32_t)ST7789_W * ST7789_H * 2u;
  while (total) {
    uint16_t len = (total > CHUNK) ? CHUNK : (uint16_t)total;
    HAL_SPI_Transmit(s_spi, buf, len, HAL_MAX_DELAY);
    total -= len;
  }

  CS_OFF();
}

