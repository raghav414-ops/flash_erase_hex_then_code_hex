/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
#include "fatfs.h"
#include "usb_host.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#define SECTOR5_START_ADDR  0x08020000
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
extern ApplicationTypeDef Appli_state;
FATFS USBH_FatFs;
FIL MyFile;
uint8_t FileBuffer[8192];
UINT BytesRead;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
void MX_USB_HOST_Process(void);

/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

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
  MX_USART2_UART_Init();
  MX_FATFS_Init();
  MX_USB_HOST_Init();
  /* USER CODE BEGIN 2 */
  HAL_Delay(50);

  if (HAL_GPIO_ReadPin(B1_GPIO_Port, B1_Pin) == GPIO_PIN_RESET) {

        Force_Erase_Sector5();

        // Flash an indicator pattern or hold here.
        // Halting prevents jumping into an intentionally blank, erased memory canvas.
        while(1);
    }

  uint32_t timeout = HAL_GetTick() + 3000; // 3-second window
    uint8_t usb_detected = 0;
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */
    MX_USB_HOST_Process();

    /* USER CODE BEGIN 3 */
    if (Appli_state == APPLICATION_READY) {
            usb_detected = 1;
            break;
        }

	// Timeout expired without seeing a USB drive
	if (HAL_GetTick() > timeout) {
		usb_detected = 0;
		break;
	}
  }
  if (usb_detected) {
        Process_USB_And_Flash_Directly();
  }

  SysTick->CTRL = 0;

    // De-initialize core system registers to clean peripheral states before shifting execution
    HAL_RCC_DeInit();
    HAL_DeInit();

    // Common Jump Point execution route
    if (*(__IO uint32_t*)SECTOR5_START_ADDR != 0xFFFFFFFF) {
        Jump_To_Sector5();
    }
    while (1);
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
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 25;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 7;
  RCC_OscInitStruct.PLL.PLLR = 2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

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
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : LD2_Pin */
  GPIO_InitStruct.Pin = LD2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LD2_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void Force_Erase_Sector5(void) {
    FLASH_EraseInitTypeDef EraseInitStruct;
    uint32_t SectorError = 0;

    HAL_FLASH_Unlock();

    EraseInitStruct.TypeErase    = FLASH_TYPEERASE_SECTORS;
    EraseInitStruct.VoltageRange = FLASH_VOLTAGE_RANGE_3;
    EraseInitStruct.Sector       = FLASH_SECTOR_5;
    EraseInitStruct.NbSectors    = 1;

    __disable_irq(); // Lock system peripheral execution contexts
    HAL_FLASHEx_Erase(&EraseInitStruct, &SectorError);
    __enable_irq();  // Re-enable global handler vectoring

    HAL_FLASH_Lock();
}

/**
  * @brief  Mounts USB drive and directly parses/flashes the HEX file without erasing.
  */
void Process_USB_And_Flash_Directly(void) {
    if (f_mount(&USBH_FatFs, USBHPath, 1) == FR_OK) {
        if (f_open(&MyFile, "FIRMWARE.HEX", FA_READ) == FR_OK) {
            UINT total_size = f_size(&MyFile);

            if (total_size <= sizeof(FileBuffer)) {
                if (f_read(&MyFile, FileBuffer, total_size, &BytesRead) == FR_OK) {

                    HAL_FLASH_Unlock();

                    // Disable interrupts to insulate internal programming step delays
                    __disable_irq();

                    // Parse ASCII records and program directly into Sector 5 memory space
                    Parse_And_Program_Hex(FileBuffer, BytesRead);

                    __enable_irq();
                    HAL_FLASH_Lock();
                }
            }
            f_close(&MyFile);
        }
    }
    f_mount(NULL, USBHPath, 0);
}

uint8_t Hex_Char_To_Nibble(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return 0;
}

uint8_t Parse_Hex_Byte(uint8_t **ptr) {
    uint8_t high = Hex_Char_To_Nibble((*ptr)[0]);
    uint8_t low  = Hex_Char_To_Nibble((*ptr)[1]);
    *ptr += 2;
    return (high << 4) | low;
}

void Parse_And_Program_Hex(uint8_t *hex_buffer, uint32_t size) {
    uint8_t *ptr = hex_buffer;
    uint8_t *end = hex_buffer + size;
    uint32_t extended_linear_address = 0x00000000;

    while (ptr < end) {
        if (*ptr == ':') {
            ptr++;

            uint8_t byte_count  = Parse_Hex_Byte(&ptr);
            uint16_t offset     = ((uint16_t)Parse_Hex_Byte(&ptr) << 8) | Parse_Hex_Byte(&ptr);
            uint8_t record_type = Parse_Hex_Byte(&ptr);

            if (record_type == 0x04) {
                extended_linear_address = ((uint32_t)Parse_Hex_Byte(&ptr) << 24) |
                                          ((uint32_t)Parse_Hex_Byte(&ptr) << 16);
                ptr += 2;
            }
            else if (record_type == 0x00) {
                uint32_t absolute_address = extended_linear_address + offset;

                if (absolute_address >= SECTOR5_START_ADDR) {
                    for (uint8_t i = 0; i < byte_count; i += 4) {
                        uint32_t word_to_program = 0;

                        word_to_program |= (uint32_t)Parse_Hex_Byte(&ptr) << 0;
                        word_to_program |= (uint32_t)Parse_Hex_Byte(&ptr) << 8;
                        word_to_program |= (uint32_t)Parse_Hex_Byte(&ptr) << 16;
                        word_to_program |= (uint32_t)Parse_Hex_Byte(&ptr) << 24;

                        HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, absolute_address + i, word_to_program);
                    }
                    ptr += 2;
                } else {
                    ptr += (byte_count * 2) + 2;
                }
            }
            else if (record_type == 0x01) {
                break;
            } else {
                ptr += (byte_count * 2) + 2;
            }
        } else {
            ptr++;
        }
    }
}

/* USER CODE BEGIN 4 */
void Jump_To_Sector5(void) {
    // 1. Define the function pointer type cleanly named 'pFunction'
    typedef void (*pFunction)(void);

    // 2. Fetch the target application's Reset Handler address (located at Base + 4 bytes)
    uint32_t jump_address = *(__IO uint32_t*)(SECTOR5_START_ADDR + 4);

    // 3. Cast that raw 32-bit address variable into our function pointer type
    pFunction app_entry = (pFunction)jump_address;

    // 4. Relocate the system vector table offset register to point to Sector 5 base
    SCB->VTOR = SECTOR5_START_ADDR;

    // 5. Reset the application's Main Stack Pointer (MSP) using the value at Base offset 0
    __set_MSP(*(__IO uint32_t*)SECTOR5_START_ADDR);

    // 6. Branch execution to the target application's entry point
    app_entry();
}
/* USER CODE END 4 */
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
