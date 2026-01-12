#include "ili9341.h"

static SPI_HandleTypeDef *s_spi = NULL;

static inline void CS_DEASSERT(void)   { HAL_GPIO_WritePin(LCD_CS_GPIO,  LCD_CS_PIN,  GPIO_PIN_SET);   } // active LOW
static inline void CS_ASSERT(void) { HAL_GPIO_WritePin(LCD_CS_GPIO,  LCD_CS_PIN,  GPIO_PIN_RESET); }

static inline void DC_CMD(void)      { HAL_GPIO_WritePin(LCD_DC_GPIO,  LCD_DC_PIN,  GPIO_PIN_RESET); }
static inline void DC_DATA(void)     { HAL_GPIO_WritePin(LCD_DC_GPIO,  LCD_DC_PIN,  GPIO_PIN_SET);   }

static inline void RST_LOW(void)     { HAL_GPIO_WritePin(LCD_RST_GPIO, LCD_RST_PIN, GPIO_PIN_RESET); }
static inline void RST_HIGH(void)    { HAL_GPIO_WritePin(LCD_RST_GPIO, LCD_RST_PIN, GPIO_PIN_SET);   }

static void wr_cmd(uint8_t c)
{
  DC_CMD();
  CS_ASSERT();
  (void)HAL_SPI_Transmit(s_spi, &c, 1, HAL_MAX_DELAY);
  CS_DEASSERT();
}

static void wr_data(const uint8_t *d, uint16_t n)
{
  DC_DATA();
  CS_ASSERT();
  (void)HAL_SPI_Transmit(s_spi, (uint8_t*)d, n, HAL_MAX_DELAY);
  CS_DEASSERT();
}

static void set_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
  uint8_t buf[4];

  wr_cmd(0x2A); // CASET
  buf[0] = (uint8_t)(x0 >> 8); buf[1] = (uint8_t)(x0 & 0xFF);
  buf[2] = (uint8_t)(x1 >> 8); buf[3] = (uint8_t)(x1 & 0xFF);
  wr_data(buf, 4);

  wr_cmd(0x2B); // PASET
  buf[0] = (uint8_t)(y0 >> 8); buf[1] = (uint8_t)(y0 & 0xFF);
  buf[2] = (uint8_t)(y1 >> 8); buf[3] = (uint8_t)(y1 & 0xFF);
  wr_data(buf, 4);

  wr_cmd(0x2C); // RAMWR
}

void ili9341_init(SPI_HandleTypeDef *spi)
{
  s_spi = spi;

  // HW reset
  RST_LOW();
  HAL_Delay(20);
  RST_HIGH();
  HAL_Delay(120);

  wr_cmd(0x01); // SWRESET
  HAL_Delay(120);

  // Power / driver init (common, proven baseline)
  wr_cmd(0xCF); { uint8_t d[] = {0x00,0xC1,0x30}; wr_data(d,3); }
  wr_cmd(0xED); { uint8_t d[] = {0x64,0x03,0x12,0x81}; wr_data(d,4); }
  wr_cmd(0xE8); { uint8_t d[] = {0x85,0x00,0x78}; wr_data(d,3); }
  wr_cmd(0xCB); { uint8_t d[] = {0x39,0x2C,0x00,0x34,0x02}; wr_data(d,5); }
  wr_cmd(0xF7); { uint8_t d[] = {0x20}; wr_data(d,1); }
  wr_cmd(0xEA); { uint8_t d[] = {0x00,0x00}; wr_data(d,2); }

  wr_cmd(0xC0); { uint8_t d[] = {0x23}; wr_data(d,1); } // Power control 1
  wr_cmd(0xC1); { uint8_t d[] = {0x10}; wr_data(d,1); } // Power control 2
  wr_cmd(0xC5); { uint8_t d[] = {0x3e,0x28}; wr_data(d,2); } // VCM control 1
  wr_cmd(0xC7); { uint8_t d[] = {0x86}; wr_data(d,1); } // VCM control 2

  // MADCTL: orientation (try this first; if rotated, tweak)
  wr_cmd(0x36); { uint8_t d[] = {0x48}; wr_data(d,1); }

  // Pixel format = 16-bit
  wr_cmd(0x3A); { uint8_t d[] = {0x55}; wr_data(d,1); }

  wr_cmd(0xB1); { uint8_t d[] = {0x00,0x18}; wr_data(d,2); } // Frame rate
  wr_cmd(0xB6); { uint8_t d[] = {0x08,0x82,0x27}; wr_data(d,3); } // Display function
  wr_cmd(0xF2); { uint8_t d[] = {0x00}; wr_data(d,1); } // 3Gamma disable
  wr_cmd(0x26); { uint8_t d[] = {0x01}; wr_data(d,1); } // Gamma curve

  // Gamma set
  wr_cmd(0xE0); { uint8_t d[] = {0x0F,0x31,0x2B,0x0C,0x0E,0x08,0x4E,0xF1,0x37,0x07,0x10,0x03,0x0E,0x09,0x00}; wr_data(d,15); }
  wr_cmd(0xE1); { uint8_t d[] = {0x00,0x0E,0x14,0x03,0x11,0x07,0x31,0xC1,0x48,0x08,0x0F,0x0C,0x31,0x36,0x0F}; wr_data(d,15); }

  wr_cmd(0x11); // SLPOUT
  HAL_Delay(120);

  wr_cmd(0x29); // DISPON
  HAL_Delay(20);
}

void ili9341_fill_rgb565(uint16_t rgb565)
{
  // Full screen
  set_window(0, 0, LCD_W - 1, LCD_H - 1);

  // Stream pixels
  uint8_t hi = (uint8_t)(rgb565 >> 8);
  uint8_t lo = (uint8_t)(rgb565 & 0xFF);

  // Chunked buffer
  enum { CHUNK_BYTES = 1024 };
  uint8_t buf[CHUNK_BYTES];
  for (int i = 0; i < CHUNK_BYTES; i += 2) { buf[i] = hi; buf[i+1] = lo; }

  uint32_t total = (uint32_t)LCD_W * (uint32_t)LCD_H * 2u;

  DC_DATA();
  CS_ASSERT();
  while (total) {
    uint16_t n = (total > CHUNK_BYTES) ? CHUNK_BYTES : (uint16_t)total;
    (void)HAL_SPI_Transmit(s_spi, buf, n, HAL_MAX_DELAY);
    total -= n;
  }
  CS_DEASSERT();
}

