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
// #include "LCD1602.h"
#include "../../ECUAL/I2C_LCD/I2C_LCD.h"
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define MyI2C_LCD I2C_LCD_1
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;

UART_HandleTypeDef hlpuart1;

/* USER CODE BEGIN PV */
uint8_t HeartChar[] = {0x00, 0x00, 0x0a, 0x15, 0x11, 0x0a, 0x04, 0x00};
uint8_t SmileyFaceChar[] = {0x00, 0x00, 0x0a, 0x00, 0x1f, 0x11, 0x0e, 0x00};
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_LPUART1_UART_Init(void);
static void MX_I2C1_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
uint8_t msg[32];
uint8_t msg2[32];

bool textMode = false;
uint8_t numClicks = 0;
//char currKey;
char lastKey;
uint8_t text[160];	// 160 is sms character limit

char phoneNum[12];
uint8_t pNum_pos = 0;

char keymap[4][3] = {
		{'1','2','3'},
		{'4','5','6'},
		{'7','8','9'},
		{'*','0','#'}
};

GPIO_TypeDef* rowPorts[4] = {G1_GPIO_Port, H1_GPIO_Port, J1_GPIO_Port, K1_GPIO_Port};
uint16_t rowPins[4] = {G1_Pin, H1_Pin, J1_Pin, K1_Pin};

GPIO_TypeDef* colPorts[3] = {D1_GPIO_Port, E1_GPIO_Port, F1_GPIO_Port};
uint16_t colPins[3] = {D1_Pin, E1_Pin, F1_Pin};

char scan_keypad(void) {
    for (int r = 0; r < 4; r++) {
        // set all rows HIGH
        for (int i = 0; i < 4; i++) {
            HAL_GPIO_WritePin(rowPorts[i], rowPins[i], GPIO_PIN_SET); // go low
        }
        // one row goes low so we can analyze
        HAL_GPIO_WritePin(rowPorts[r], rowPins[r], GPIO_PIN_RESET);	// go high

        // read each column of that row
        for (int c = 0; c < 3; c++) {
            if (HAL_GPIO_ReadPin(colPorts[c], colPins[c]) == GPIO_PIN_RESET) {
                if (HAL_GPIO_ReadPin(colPorts[c], colPins[c]) == GPIO_PIN_RESET) {	// if high
                	sprintf((char*)msg, "Pressed row=%d col=%d\r\n", r, c), HAL_UART_Transmit(&hlpuart1, msg, strlen((char*)msg), HAL_MAX_DELAY), HAL_Delay(200);
                	return keymap[r][c];
                }
            }
        }
    }
    return 0; // no key pressed
}

// Source - https://stackoverflow.com/q
// Posted by Nachos
// Retrieved 2025-12-09, License - CC BY-SA 4.0

void ATsend (char out[]){
    HAL_UART_Transmit(&hlpuart1, (uint8_t *)out, strlen(out), 1000);
}

/*
char return_letter(char in_key, uint8_t numClicks) {

}*/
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
  MX_LPUART1_UART_Init();
  MX_I2C1_Init();
  /* USER CODE BEGIN 2 */
  I2C_LCD_Init(MyI2C_LCD);
  I2C_LCD_CreateCustomChar(MyI2C_LCD, 0, HeartChar);
  I2C_LCD_CreateCustomChar(MyI2C_LCD, 1, SmileyFaceChar);
  I2C_LCD_SetCursor(MyI2C_LCD, 0, 0);
  I2C_LCD_WriteString(MyI2C_LCD, "Cellphone Number");
  I2C_LCD_SetCursor(MyI2C_LCD, 0, 1);
  I2C_LCD_Blink(MyI2C_LCD);
//  I2C_LCD_WriteString(MyI2C_LCD, "I2C LCD ");
//  I2C_LCD_PrintCustomChar(MyI2C_LCD, 1);
//  I2C_LCD_PrintCustomChar(MyI2C_LCD, 0);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */


	  char key = scan_keypad();
	  if(!textMode){
	  	if (key && (key != '#')) {
	  		sprintf((char*)msg, "%c", key);
	  		HAL_UART_Transmit(&hlpuart1, msg, strlen((char*)msg), HAL_MAX_DELAY);
	  		phoneNum[pNum_pos] = key;	// keyboard driver
	  		pNum_pos++;					// keyboard driver

	  		I2C_LCD_WriteString(MyI2C_LCD, (char*)msg);
	  		HAL_Delay(200); // small delay to avoid repeats
	  	}
	  	else if (key && (key == '#')){
	  		//phoneNum[pNum_pos] = '\0';
	  		sprintf((char*)msg2, "To %s:", phoneNum);
//	  		printf("%d", strlen(phoneNum));
	  		HAL_UART_Transmit(&hlpuart1, (const uint8_t*)phoneNum, strlen((char*)phoneNum), HAL_MAX_DELAY);

	  		I2C_LCD_Clear(MyI2C_LCD);
	  		I2C_LCD_SetCursor(MyI2C_LCD, 0, 0);
	  		I2C_LCD_WriteString(MyI2C_LCD, (char*)msg2);
	  		I2C_LCD_SetCursor(MyI2C_LCD, 0, 1);
	  		textMode = true;
	  		HAL_Delay(200);
	  	}
	  }

	  	if(textMode){
	  		if (key && (key != '*')) {
	  			I2C_LCD_WriteChar(MyI2C_LCD, key);
	  			HAL_Delay(200);
	  		}
	  		if (key && (key == '*')){
	  			I2C_LCD_Clear(MyI2C_LCD);
	  			I2C_LCD_SetCursor(MyI2C_LCD, 0, 0);
	  			I2C_LCD_WriteString(MyI2C_LCD, "Sent");
	  			textMode = false;
	  			HAL_Delay(1000);
	  			I2C_LCD_Clear(MyI2C_LCD);
//	  			phoneNum[] = 0;
	  			for (uint8_t i = 0; i<pNum_pos; i++){
	  				phoneNum[i] = 0;
	  			}
	  			pNum_pos = 0;
	  			I2C_LCD_WriteString(MyI2C_LCD, "Cellphone Number");
	  			I2C_LCD_SetCursor(MyI2C_LCD, 0, 1);
	  		}
	  	}
	  	/*while(textMode) {
	  		if (key) {
	  			if (key != lastKey) {	// different key pressed
	  				numClicks = 0;		// reset clicks
	  				numClicks++;

	  				char letter =
	  				I2C_LCD_WriteChar(MyI2C_LCD, letter);
	  			}
	  			else {					// same key pressed

	  				lastKey = key;
	  			}

	  		}
	  	}*/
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
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLLMUL_4;
  RCC_OscInitStruct.PLL.PLLDIV = RCC_PLLDIV_2;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_LPUART1|RCC_PERIPHCLK_I2C1;
  PeriphClkInit.Lpuart1ClockSelection = RCC_LPUART1CLKSOURCE_PCLK1;
  PeriphClkInit.I2c1ClockSelection = RCC_I2C1CLKSOURCE_PCLK1;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.Timing = 0x00B07CB4;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Analogue filter
  */
  if (HAL_I2CEx_ConfigAnalogFilter(&hi2c1, I2C_ANALOGFILTER_ENABLE) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Digital filter
  */
  if (HAL_I2CEx_ConfigDigitalFilter(&hi2c1, 0) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief LPUART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_LPUART1_UART_Init(void)
{

  /* USER CODE BEGIN LPUART1_Init 0 */

  /* USER CODE END LPUART1_Init 0 */

  /* USER CODE BEGIN LPUART1_Init 1 */

  /* USER CODE END LPUART1_Init 1 */
  hlpuart1.Instance = LPUART1;
  hlpuart1.Init.BaudRate = 19200;
  hlpuart1.Init.WordLength = UART_WORDLENGTH_8B;
  hlpuart1.Init.StopBits = UART_STOPBITS_1;
  hlpuart1.Init.Parity = UART_PARITY_NONE;
  hlpuart1.Init.Mode = UART_MODE_TX_RX;
  hlpuart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  hlpuart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  hlpuart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&hlpuart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN LPUART1_Init 2 */

  /* USER CODE END LPUART1_Init 2 */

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
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, K1_Pin|J1_Pin|H1_Pin|G1_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : K1_Pin J1_Pin H1_Pin G1_Pin */
  GPIO_InitStruct.Pin = K1_Pin|J1_Pin|H1_Pin|G1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : F1_Pin E1_Pin D1_Pin */
  GPIO_InitStruct.Pin = F1_Pin|E1_Pin|D1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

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
