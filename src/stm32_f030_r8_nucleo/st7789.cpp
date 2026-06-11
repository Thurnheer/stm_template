#include "st7789.h"

// Control pins per X-NUCLEO-GFX LCD table for NUCLEO-F030R8
#define LCD_CS_PORT   GPIOB
#define LCD_CS_PIN    GPIO_PIN_5  // ACTIVE HIGH
#define LCD_DCX_PORT  GPIOB
#define LCD_DCX_PIN   GPIO_PIN_3
#define LCD_RST_PORT  GPIOA
#define LCD_RST_PIN   GPIO_PIN_1  // ACTIVE LOW

#define LCD_CS_ASSERT()    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_9, GPIO_PIN_SET)
#define LCD_CS_DEASSERT()  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_9, GPIO_PIN_RESET)

#define LCD_DC_CMD()       HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, GPIO_PIN_RESET)
#define LCD_DC_DATA()      HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, GPIO_PIN_SET)

#define LCD_RST_LOW()      HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_RESET)
#define LCD_RST_HIGH()     HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_SET)

static SPI_HandleTypeDef* spi1;

static void lcd_cmd(uint8_t c)
{
  LCD_DC_CMD();
  LCD_CS_ASSERT();
  HAL_SPI_Transmit(spi1, &c, 1, HAL_MAX_DELAY);
  LCD_CS_DEASSERT();
}

static void lcd_data(const uint8_t* d, uint16_t n)
{
  LCD_DC_DATA();
  LCD_CS_ASSERT();
  HAL_SPI_Transmit(spi1, (uint8_t*)d, n, HAL_MAX_DELAY);
  LCD_CS_DEASSERT();
}

static void lcd_set_window(uint16_t x0,uint16_t y0,uint16_t x1,uint16_t y1)
{
  uint8_t b[4];

  lcd_cmd(0x2A); // CASET
  b[0]=(uint8_t)(x0>>8); b[1]=(uint8_t)x0; b[2]=(uint8_t)(x1>>8); b[3]=(uint8_t)x1;
  lcd_data(b,4);

  lcd_cmd(0x2B); // RASET
  b[0]=y0>>8; b[1]=y0; b[2]=y1>>8; b[3]=y1;
  lcd_data(b,4);

  lcd_cmd(0x2C); // RAMWR
}

void st7789_init(SPI_HandleTypeDef* spi)
{
    spi1 = spi;
  LCD_RST_LOW();  HAL_Delay(50);
  LCD_RST_HIGH(); HAL_Delay(120);

  lcd_cmd(0x11);           // Sleep Out
  HAL_Delay(120);

  lcd_cmd(0x3A);           // COLMOD
  uint8_t col = 0x55;      // RGB565
  lcd_data(&col, 1);

  lcd_cmd(0x36);           // MADCTL (orientation)
  uint8_t mad = 0x00;
  lcd_data(&mad, 1);

  lcd_cmd(0x29);           // Display ON
  HAL_Delay(20);
}

void st7789_fill(uint16_t rgb565, uint16_t w, uint16_t h)
{
  lcd_set_window(0, 0, w-1, h-1);

  uint8_t px[2] = { (uint8_t)(rgb565 >> 8), (uint8_t)rgb565 };

  LCD_DC_DATA();
  LCD_CS_ASSERT();
  for (uint32_t i = 0; i < (uint32_t)w * h; i++)
    HAL_SPI_Transmit(spi1, px, 2, HAL_MAX_DELAY);
  LCD_CS_DEASSERT();
}
static SPI_HandleTypeDef* s_spi;

static inline void CS_ASSERT(void)   { HAL_GPIO_WritePin(LCD_CS_PORT,  LCD_CS_PIN,  GPIO_PIN_SET);   } // active high
static inline void CS_DEASSERT(void) { HAL_GPIO_WritePin(LCD_CS_PORT,  LCD_CS_PIN,  GPIO_PIN_RESET); }
static inline void DC_CMD(void)      { HAL_GPIO_WritePin(LCD_DCX_PORT, LCD_DCX_PIN, GPIO_PIN_RESET); }
static inline void DC_DATA(void)     { HAL_GPIO_WritePin(LCD_DCX_PORT, LCD_DCX_PIN, GPIO_PIN_SET);   }
static inline void RST_LOW(void)     { HAL_GPIO_WritePin(LCD_RST_PORT, LCD_RST_PIN, GPIO_PIN_RESET); }
static inline void RST_HIGH(void)    { HAL_GPIO_WritePin(LCD_RST_PORT, LCD_RST_PIN, GPIO_PIN_SET);   }

static void wr_cmd(uint8_t c)
{
  DC_CMD();
  CS_ASSERT();
  HAL_SPI_Transmit(s_spi, &c, 1, HAL_MAX_DELAY);
  CS_DEASSERT();
}

static void wr_data(const uint8_t* d, uint16_t n)
{
  DC_DATA();
  CS_ASSERT();
  HAL_SPI_Transmit(s_spi, (uint8_t*)d, n, HAL_MAX_DELAY);
  CS_DEASSERT();
}

static void set_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
  uint8_t b[4];

  wr_cmd(0x2A); // CASET
  b[0]=x0>>8; b[1]=x0;
  b[2]=x1>>8; b[3]=x1;
  wr_data(b,4);

  wr_cmd(0x2B); // RASET
  b[0]=y0>>8; b[1]=y0;
  b[2]=y1>>8; b[3]=y1;
  wr_data(b,4);

  wr_cmd(0x2C); // RAMWR
}

void ST7789_Init(SPI_HandleTypeDef* spi)
{
  s_spi = spi;

  // Hard reset
  RST_LOW();  HAL_Delay(50);
  RST_HIGH(); HAL_Delay(120);

  wr_cmd(0x11);            // Sleep Out
  HAL_Delay(120);

  wr_cmd(0x3A);            // COLMOD
  uint8_t col = 0x55;      // 16-bit (RGB565)
  wr_data(&col, 1);

  wr_cmd(0x36);            // MADCTL (try 0x00 or 0x60 if rotated)
  uint8_t mad = 0x00;
  wr_data(&mad, 1);

  wr_cmd(0x13);            // Normal Display Mode On
  wr_cmd(0x29);            // Display ON
  HAL_Delay(20);
}

void ST7789_Fill(uint16_t rgb565)
{
  set_window(0, 0, TFT_W-1, TFT_H-1);

  uint8_t px[2] = { (uint8_t)(rgb565 >> 8), (uint8_t)(rgb565 & 0xFF) };

  DC_DATA();
  CS_ASSERT();
  for (uint32_t i = 0; i < (uint32_t)TFT_W * TFT_H; i++)
  {
    HAL_SPI_Transmit(s_spi, px, 2, HAL_MAX_DELAY);
  }
  CS_DEASSERT();
}
