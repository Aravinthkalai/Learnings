/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stm32h5xx_nucleo.h"
#include <stdarg.h>
#include "stm32h5xx_hal.h"
#include "etx_ota_update.h"
#include<stdbool.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
extern UART_HandleTypeDef hcom_uart[];  // from BSP
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* SRAM region for STM32H533RE: 272 KB */
#define SRAM_START       0x20000000U
#define SRAM_SIZE        (272U * 1024U)
#define SRAM_END         (SRAM_START + SRAM_SIZE)  // inclusive upper bound


/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

COM_InitTypeDef BspCOMInit;

UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART1_UART_Init(void);
/* USER CODE BEGIN PFP */
void UART_Printf(const char *fmt, ...);
void UART1_Printf(const char *fmt, ...);
static bool JumpToApplication(uint32_t app_address);
typedef void (*pFunction)(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
//extern UART_HandleTypeDef hcom_uart[];
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */
	char string[]={"Welcome from uart1\r\n"};
  GPIO_PinState OTA_Pin_state;
  uint32_t vtor = APP_START_ADDR;
  uint32_t initial_sp = *((uint32_t*)vtor);
  uint32_t reset_handler = *((uint32_t*)(APP_START_ADDR + 4));
  bool ok = true;

  /*
  * On all Cortex-M chips (Thumb-only), the LSB = 1 indicates the CPU must execute in Thumb mode.
  * Actual Reset_Handler address = 0x08010A10.
  * Stored value = 0x08010A11 (address + Thumb bit).
  * If you jump to 0x08010A10 without setting LSB = 1 → HardFault.
  * If you jump to 0x08010A11 → CPU executes correctly in Thumb state.
  * When verifying the Reset_Handler is inside the app flash range, we only care about the actual address, 
    not the Thumb bit.
  * That’s why we do as below like removing the thumb bit and checking it
  */
  uint32_t rh_addr = reset_handler & ~1U; // removing thumb bit and assigning the actual reset handle address
  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Initialize leds */
  BSP_LED_Init(LED_GREEN);

  /* Initialize COM1 port (115200, 8 bits (7-bit data + 1 stop bit), no parity */
  BspCOMInit.BaudRate   = 115200;
  BspCOMInit.WordLength = COM_WORDLENGTH_8B;
  BspCOMInit.StopBits   = COM_STOPBITS_1;
  BspCOMInit.Parity     = COM_PARITY_NONE;
  BspCOMInit.HwFlowCtl  = COM_HWCONTROL_NONE;
  if (BSP_COM_Init(COM1, &BspCOMInit) != BSP_ERROR_NONE)
  {
    Error_Handler();
  }

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  for(int i= 0; i<2;i++)
  {
	  BSP_LED_Toggle(LED_GREEN);
	  UART_Printf("In Bootloader... %d \r\n", i);
	  HAL_UART_Transmit(&huart1, (uint8_t *)string, sizeof(string), 100);
	  HAL_Delay(2000);
  }
    /*Reading the status of boot button if pressed start the OTA update*/
      OTA_Pin_state = HAL_GPIO_ReadPin( GPIOC, GPIO_PIN_13 );
      if(OTA_Pin_state == GPIO_PIN_SET )
      {
        UART_Printf("Button pressed starting firmware update process\r\n");
        if( etx_ota_download_and_flash() != ETX_OTA_EX_OK )
        {
          /* Error. Don't process. */
          UART_Printf("OTA Update : ERROR!!! HALT!!!\r\n");
          while( 1 );
        }
        else
        {
          /* Reset to load the new application */
          UART_Printf("Firmware update is done!!! Rebooting...\r\n");
          /*
          Instruction to trigger a full system reset — the same as pressing the 
          reset button on your Nucleo board.
          */
          HAL_NVIC_SystemReset();
        }
      }
    /*
      * App’s initial stack pointer lies outside valid RAM. If it does → mark image invalid.
      * If it’s between 0x20000000 and 0x20044000 → image is valid.
      * In Arm Cortex-M the stack grows downward → from high addresses toward low addresses.
    */
      if (initial_sp < SRAM_START || initial_sp > SRAM_END) {
          ok = false;
      }

      /* Reset_Handler must be inside app flash area otherwise if condition will execute*/
      if (rh_addr < APP_START_ADDR || rh_addr > APP_END_ADDR) {
          ok = false;
      }

      if (!ok) {
          UART_Printf("Invalid app image: SP=0x%08lX RH=0x%08lX\r\n",
                      initial_sp, reset_handler);
      }
      else
      {
         UART_Printf("Application image validation success\r\n");
      }

      JumpToApplication(APP_START_ADDR);
  while (1)
  {

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSIDiv = RCC_HSI_DIV2;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_PCLK3;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure the programming delay
  */
  __HAL_FLASH_SET_PROGRAM_DELAY(FLASH_PROGRAMMING_DELAY_0);
}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  huart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart1.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  huart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&huart1, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&huart1, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_DisableFifoMode(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin : PC13 */
  GPIO_InitStruct.Pin = GPIO_PIN_13;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pin : PC4 */
  GPIO_InitStruct.Pin = GPIO_PIN_4;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void UART_Printf(const char *fmt, ...)
{
    char buffer[128];   // adjust size as needed
    va_list args;
    va_start(args, fmt);
    int len = vsnprintf(buffer, sizeof(buffer), fmt, args);
    va_end(args);

    if (len > 0)
    {
        HAL_UART_Transmit(&hcom_uart[COM1], (uint8_t *)buffer, len, 100);
    }
}
void UART1_Printf(const char *fmt, ...)
{
    char buffer[128];   // adjust size as needed
    va_list args;
    va_start(args, fmt);
    int len = vsnprintf(buffer, sizeof(buffer), fmt, args);
    va_end(args);

    if (len > 0)
    {
        HAL_UART_Transmit(&huart1, (uint8_t *)buffer, len, 100);
    }
}

bool JumpToApplication(uint32_t app_address)
{
    uint32_t initial_sp;
    uint32_t reset_handler;
    uint32_t reset_handler_addr;
    pFunction app_entry;

    /* Basic sanity: check vector table words are not erased 0xFFFFFFFF */
    initial_sp      = *((uint32_t*)(app_address + 0));   // MSP (stack pointer)
    reset_handler   = *((uint32_t*)(app_address + 4));   // Reset handler (Thumb address, LSB=1)

    if ((initial_sp == 0xFFFFFFFFU) || (reset_handler == 0xFFFFFFFFU)) {
        /* No valid image */
        return false;
    }

    /* Mask out Thumb bit for range checks but keep original for jumping */
    reset_handler_addr = (reset_handler & ~1U);

    /* Validate MSP lies inside SRAM and reset handler inside flash app region */
    if ((initial_sp < SRAM_START) || (initial_sp > SRAM_END)) {
        /* invalid stack pointer */
        return false;
    }
    if ((reset_handler_addr < app_address) || (reset_handler_addr > APP_END_ADDR)) {
        /* reset handler not inside app flash range */
        return false;
    }

    /* De-init HAL and peripherals to return system to reset-like state */
    /* Stop SysTick, disable IRQs, and de-init HAL */
    __disable_irq();

    /* Stop SysTick to avoid interrupts during/after jump */
    SysTick->CTRL = 0;
    SysTick->LOAD = 0;
    SysTick->VAL  = 0;

    /* Optional: de-init HAL (clocks, peripherals). Safe to call even if not all drivers used */
    HAL_RCC_DeInit();   // reset clock config to HSI / default
    HAL_DeInit();

    /* If data/instruction caches are enabled in your project, invalidate/disable them.
       CMSIS provides helper macros in some toolchains; use what your BSP supports.
       Example (uncomment if you use caches and have CMSIS functions available):
       SCB_DisableDCache();
       SCB_DisableICache();
       SCB_InvalidateDCache();
       SCB_InvalidateICache();
    */

    /* Set vector table to application start */
    SCB->VTOR = app_address;
    __DSB();
    __ISB();

    /* Set main stack pointer to application's initial stack pointer */
    __set_MSP(initial_sp);

    /* Create function pointer to application's Reset Handler.
       Use the raw reset_handler (with LSB = 1) so CPU stays in Thumb mode. */
    app_entry = (pFunction)reset_handler;

    /* Final data/instruction synchronization before branch */
    __DSB();
    __ISB();

    __enable_irq();
    /* Jump to application (this should not return) */
    app_entry();

    /* If app_entry returns, something went wrong — return false */
    return false;
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
