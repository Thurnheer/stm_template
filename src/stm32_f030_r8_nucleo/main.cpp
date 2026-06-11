#include <stm32f0xx.h>
#include "stm32f0xx_hal.h"
//#include "stm32f0xx_nucleo.h"
#include "ili9341.h"

extern "C" void _init(void) {;}

//static GPIO_InitTypeDef  GPIO_InitStruct;

/* Private function prototypes -----------------------------------------------*/
static void SystemClock_Config(void);
static void Error_Handler(void);

SPI_HandleTypeDef hspi1;

void HAL_SPI_MspInit(SPI_HandleTypeDef* spi)
{
  if (spi->Instance == SPI1) {
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_SPI1_CLK_ENABLE();

    GPIO_InitTypeDef g = {};
    //g.Pin       = GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7;   // SCK, MISO, MOSI
    g.Mode      = GPIO_MODE_AF_PP;
    g.Pull      = GPIO_PULLDOWN;
    g.Speed     = GPIO_SPEED_FREQ_HIGH;
    g.Alternate = GPIO_AF0_SPI1;
    g.Pin       = GPIO_PIN_5;   // SCK, MISO, MOSI
    HAL_GPIO_Init(GPIOA, &g);
    g.Pin       = GPIO_PIN_6;   // SCK, MISO, MOSI
    HAL_GPIO_Init(GPIOA, &g);
    g.Pin       = GPIO_PIN_7;   // SCK, MISO, MOSI
    HAL_GPIO_Init(GPIOA, &g);
  }
}

static void MX_GPIO_Init(void)
{
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  GPIO_InitTypeDef g = {};

  // CS (PA9), RST (PA1)
  g.Mode  = GPIO_MODE_OUTPUT_PP;
  g.Pull  = GPIO_NOPULL;
  g.Speed = GPIO_SPEED_FREQ_HIGH;

  g.Pin = LCD_CS_PIN | LCD_RST_PIN;
  HAL_GPIO_Init(GPIOA, &g);

  // DC (PB10)
  g.Pin = LCD_DC_PIN;
  HAL_GPIO_Init(GPIOB, &g);

  // default levels
  HAL_GPIO_WritePin(GPIOA, LCD_CS_PIN, GPIO_PIN_RESET); // deassert (CS active HIGH)
  HAL_GPIO_WritePin(GPIOB, LCD_DC_PIN, GPIO_PIN_SET);   // data
  HAL_GPIO_WritePin(GPIOA, LCD_RST_PIN, GPIO_PIN_SET);  // not in reset
}

static void MX_SPI1_Init(void)
{
  hspi1.Instance               = SPI1;
  hspi1.Init.Mode              = SPI_MODE_MASTER;
  hspi1.Init.Direction         = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize          = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity       = SPI_POLARITY_HIGH;
  hspi1.Init.CLKPhase          = SPI_PHASE_2EDGE;
  hspi1.Init.NSS               = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2; // start slow for bring-up
  hspi1.Init.FirstBit          = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode            = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation    = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.NSSPMode          = SPI_NSS_PULSE_DISABLE;
  hspi1.Init.CRCPolynomial     = 7;

  if (HAL_SPI_Init(&hspi1) != HAL_OK) {
    Error_Handler();
  }
}

int main(void)
{
    HAL_Init();
    
    /* Configure the system clock to 48 MHz */
    SystemClock_Config();
volatile uint32_t sys = HAL_RCC_GetSysClockFreq();
    if(sys < 48000000)
    {
    }
    MX_GPIO_Init();
    MX_SPI1_Init();

    ili9341_init(&hspi1);
                       
    while (true) {
        ili9341_fill_rgb565(0x001F); // blue
        HAL_Delay(800);
        //ili9341_fill_rgb565(0xF800); // red
        //HAL_Delay(800);
        ili9341_fill_rgb565(0x07E0); // green
        HAL_Delay(800);
        ili9341_fill_rgb565(0xfab4); // pink
        HAL_Delay(800);
        ili9341_fill_rgb565(0xefe0); // yellow
        HAL_Delay(800);
    }     
}

static void SystemClock_Config(void)
{
  RCC_ClkInitTypeDef RCC_ClkInitStruct;
  RCC_OscInitTypeDef RCC_OscInitStruct;
  
  // No HSE Oscillator on Nucleo, Activate PLL with HSI/2 as source
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_NONE;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PREDIV = RCC_PREDIV_DIV1;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL12;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct)!= HAL_OK)
  {
    Error_Handler();
  }

  // Select PLL as system clock source and configure the HCLK, PCLK1 clocks dividers
  RCC_ClkInitStruct.ClockType = (RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1);
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1)!= HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @param  None
  * @retval None
  */
static void Error_Handler(void)
{
  /* User may add here some code to deal with this error */
  while(1)
  {
  }
}

