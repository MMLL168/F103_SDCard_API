/**
  ******************************************************************************
  * File Name          : main.c
  * Description        : Main program body
  ******************************************************************************
  * This notice applies to any and all portions of this file
  * that are not between comment pairs USER CODE BEGIN and
  * USER CODE END. Other portions of this file, whether
  * inserted by the user or by software development tools
  * are owned by their respective copyright owners.
  *
  * Copyright (c) 2025 STMicroelectronics International N.V.
  * All rights reserved.
  *
  * Redistribution and use in source and binary forms, with or without
  * modification, are permitted, provided that the following conditions are met:
  *
  * 1. Redistribution of source code must retain the above copyright notice,
  *    this list of conditions and the following disclaimer.
  * 2. Redistributions in binary form must reproduce the above copyright notice,
  *    this list of conditions and the following disclaimer in the documentation
  *    and/or other materials provided with the distribution.
  * 3. Neither the name of STMicroelectronics nor the names of other
  *    contributors to this software may be used to endorse or promote products
  *    derived from this software without specific written permission.
  * 4. This software, including modifications and/or derivative works of this
  *    software, must execute solely and exclusively on microcontroller or
  *    microprocessor devices manufactured by or for STMicroelectronics.
  * 5. Redistribution and use of this software other than as permitted under
  *    this license is void and will automatically terminate your rights under
  *    this license.
  *
  * THIS SOFTWARE IS PROVIDED BY STMICROELECTRONICS AND CONTRIBUTORS "AS IS"
  * AND ANY EXPRESS, IMPLIED OR STATUTORY WARRANTIES, INCLUDING, BUT NOT
  * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS FOR A
  * PARTICULAR PURPOSE AND NON-INFRINGEMENT OF THIRD PARTY INTELLECTUAL PROPERTY
  * RIGHTS ARE DISCLAIMED TO THE FULLEST EXTENT PERMITTED BY LAW. IN NO EVENT
  * SHALL STMICROELECTRONICS OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
  * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
  * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA,
  * OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
  * LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
  * NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
  * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "stm32f1xx_hal.h"
#include "fatfs.h"
#include "spi.h"
#include "usart.h"
#include "gpio.h"
#include "ff.h" // FatFs main header for FF_MAX_SS, FM_FAT32, f_mkfs

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
/* Private variables ---------------------------------------------------------*/

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);

/* USER CODE BEGIN PFP */
/* Private function prototypes -----------------------------------------------*/

/* USER CODE END PFP */

/* USER CODE BEGIN 0 */
FATFS fs;
FIL fil;
FATFS *pfs;
DWORD fre_clust;
uint32_t totalSpace, freeSpace;
char buffer[100];
extern UART_HandleTypeDef huart2;

uint32_t total, free;


int __io_putchar(int ch) {
    HAL_UART_Transmit(&huart2, (uint8_t *)&ch, 1, 0xFFFF);
    return ch;
}
/* USER CODE END 0 */

int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration----------------------------------------------------------*/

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
  MX_SPI1_Init();
  MX_USART2_UART_Init();

  /* USER CODE BEGIN 2 */
  HAL_Delay(500);
  printf("UART DEBUG 啟動\r\n");
  HAL_Delay(500);

  int retry = 3;
  FRESULT res;

  printf("開始掛載 SD 卡\r\n");
  while(retry--) {
    res = f_mount(&fs, "0:", 0);
    printf("f_mount: %d\r\n", res);
    if(res == FR_OK) break;
    HAL_Delay(200);
  }
  if(res != FR_OK) {
    printf("SD卡掛載失敗，錯誤碼: %d\r\n", res);
  }

  printf("開始查詢剩餘空間(掛載後)\r\n");
  retry = 3;
  while(retry--) {
    res = f_getfree("0:", &fre_clust, &pfs);
    printf("f_getfree(掛載後): %d\r\n", res);
    if(res == FR_OK) break;
    HAL_Delay(200);
  }
  if(res == FR_OK) {
    total = (uint32_t)((pfs->n_fatent - 2) * pfs->csize * 0.5);
    free = (uint32_t)(fre_clust * pfs->csize * 0.5);
    printf("SD卡總容量: %lu KB, 剩餘: %lu KB\r\n", total, free);
    if(free < 1) {
      printf("SD卡空間不足\r\n");
    }
  } else {
    printf("查詢剩餘空間失敗(掛載後)，錯誤碼: %d\r\n", res);
  }

  printf("開始格式化 SD 卡\r\n");
  retry = 3;
  while(retry--) {
    res = f_mkfs("0:", FM_FAT32, 0);
    printf("f_mkfs: %d\r\n", res);
    if(res == FR_OK) break;
    HAL_Delay(200);
  }
  if(res != FR_OK) {
    printf("SD卡格式化失敗，錯誤碼: %d\r\n", res);
  }

  printf("開始開啟檔案\r\n");
  retry = 3;
  while(retry--) {
    res = f_open(&fil, "0:/first.txt", FA_OPEN_ALWAYS | FA_READ | FA_WRITE);
    printf("f_open: %d\r\n", res);
    if(res == FR_OK) break;
    HAL_Delay(200);
  }
  if(res != FR_OK) {
    printf("檔案開啟失敗，錯誤碼: %d\r\n", res);
  }

  printf("開始查詢剩餘空間\r\n");
  retry = 3;
  while(retry--) {
    res = f_getfree("0:", &fre_clust, &pfs);
    printf("f_getfree: %d\r\n", res);
    if(res == FR_OK) break;
    HAL_Delay(200);
  }
  if(res != FR_OK) {
    printf("查詢剩餘空間失敗，錯誤碼: %d\r\n", res);
  }

  if(res == FR_OK) {
    total = (uint32_t)((pfs->n_fatent - 2) * pfs->csize * 0.5);
    free = (uint32_t)(fre_clust * pfs->csize * 0.5);
    printf("SD卡總容量: %lu KB, 剩餘: %lu KB\r\n", total, free);
    if(free < 1) {
      printf("SD卡空間不足\r\n");
    }
  }

  printf("開始寫入檔案\r\n");
  if(res == FR_OK) {
    int w1 = f_puts("STM32 SD Card I/O Example via SPI\n", &fil);
    printf("f_puts: %d\r\n", w1 < 0 ? -1 : 0);
    int w2 = f_puts("Save the world!!!", &fil);
    printf("f_puts: %d\r\n", w2 < 0 ? -1 : 0);
  }

  printf("關閉檔案\r\n");
  retry = 3;
  while(retry--) {
    res = f_close(&fil);
    printf("f_close: %d\r\n", res);
    if(res == FR_OK) break;
    HAL_Delay(200);
  }
  if(res != FR_OK) {
    printf("檔案關閉失敗，錯誤碼: %d\r\n", res);
  }

  printf("開始讀取檔案\r\n");
  retry = 3;
  while(retry--) {
    res = f_open(&fil, "0:/first.txt", FA_READ);
    printf("f_open(read): %d\r\n", res);
    if(res == FR_OK) break;
    HAL_Delay(200);
  }
  if(res != FR_OK) {
    printf("檔案讀取失敗，錯誤碼: %d\r\n", res);
  }

  if(res == FR_OK) {
    while(f_gets(buffer, sizeof(buffer), &fil)) {
      printf("讀到: %s", buffer);
    }
  }

  printf("關閉讀取檔案\r\n");
  retry = 3;
  while(retry--) {
    res = f_close(&fil);
    printf("f_close(read): %d\r\n", res);
    if(res == FR_OK) break;
    HAL_Delay(200);
  }
  if(res != FR_OK) {
    printf("檔案關閉失敗，錯誤碼: %d\r\n", res);
  }

  printf("開始卸載 SD 卡\r\n");
  retry = 3;
  while(retry--) {
    res = f_mount(NULL, "0:", 1);
    printf("f_umount: %d\r\n", res);
    if(res == FR_OK) break;
    HAL_Delay(200);
  }
  if(res != FR_OK) {
    printf("SD卡卸載失敗，錯誤碼: %d\r\n", res);
  }

  printf("主迴圈啟動\r\n");
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    HAL_Delay(1000);
    printf("主迴圈執行中\r\n");
  /* USER CODE END WHILE */

  /* USER CODE BEGIN 3 */

  }
  /* USER CODE END 3 */

}

/** System Clock Configuration
*/
void SystemClock_Config(void)
{

  RCC_OscInitTypeDef RCC_OscInitStruct;
  RCC_ClkInitTypeDef RCC_ClkInitStruct;

    /**Initializes the CPU, AHB and APB busses clocks
    */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    _Error_Handler(__FILE__, __LINE__);
  }

    /**Initializes the CPU, AHB and APB busses clocks
    */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    _Error_Handler(__FILE__, __LINE__);
  }

    /**Configure the Systick interrupt time
    */
  HAL_SYSTICK_Config(HAL_RCC_GetHCLKFreq()/1000);

    /**Configure the Systick
    */
  HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);

  /* SysTick_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(SysTick_IRQn, 0, 0);
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @param  None
  * @retval None
  */
void _Error_Handler(char * file, int line)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  while(1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef USE_FULL_ASSERT

/**
   * @brief Reports the name of the source file and the source line number
   * where the assert_param error has occurred.
   * @param file: pointer to the source file name
   * @param line: assert_param error line source number
   * @retval None
   */
void assert_failed(uint8_t* file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
    ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */

}

#endif

/**
  * @}
  */

/**
  * @}
*/

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/