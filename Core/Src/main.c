/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : ArcMod Main program body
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
#include "ili9341.h"
#include "waveforms.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc1;
DMA_HandleTypeDef hdma_adc1;

SPI_HandleTypeDef hspi1;
SPI_HandleTypeDef hspi2;

UART_HandleTypeDef huart1;
DMA_HandleTypeDef hdma_usart1_rx;
DMA_HandleTypeDef hdma_usart1_tx;

/* USER CODE BEGIN PV */
volatile uint8_t encStates[4];
uint8_t validEncStates[4][4] = { { 0b10, 0b11, 0b01, 0b00 }, { 0b01, 0b11, 0b10,
		0b00 }, { 0b10, 0b11, 0b11, 0b01 }, { 0b01, 0b11, 0b11, 0b10 } };

volatile uint8_t paramChanged = 1;
struct param tftParams[NUM_PARAMS];
uint8_t currentParam = WAVEFORM_PARAM;

struct waveform waveforms[NUM_WAVEFORMS];

volatile uint16_t adcVals[2];
volatile uint8_t rxBuf[RX_BUF_SIZE];
volatile uint8_t txBuf[TX_BUF_SIZE];
volatile uint16_t rxByteIndex = 2;
volatile uint8_t rxVal;
volatile uint8_t prevRxVal;
volatile uint8_t rxFrameFull = 0;
volatile uint32_t lastValidRxTime;

volatile uint8_t srlcCtrlByte = 0;
volatile uint8_t amCtrlByte = 0;

volatile uint16_t iMeas = 0;

volatile float vBat;
volatile uint16_t adcVref;

volatile uint8_t timeout = 0;
volatile uint8_t connected = 0;
volatile uint8_t batState = BAT_FULL;

volatile float maxDuty = 1;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_SPI1_Init(void);
static void MX_SPI2_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_ADC1_Init(void);
/* USER CODE BEGIN PFP */
void Display_Splash();
void Param_Init();
void Set_Waveforms();
void Display_TFT();
void Draw_Waveform();
void Int_To_String(char *str, int size, int val);
void Add_Enc_Buffer(uint8_t state);
uint8_t Get_Enc();
void Enc_Handler(uint16_t *val, int max, int min, int mul);

void Assemble_TX_Packet();
void Process_RX_Packet();
uint16_t CRC16_CCITT(uint8_t *data, uint16_t len);

float Check_Duty();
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
  MX_DMA_Init();
  MX_SPI1_Init();
  MX_SPI2_Init();
  MX_USART1_UART_Init();
  MX_ADC1_Init();
  /* USER CODE BEGIN 2 */
	Param_Init();
	Set_Waveforms();
	ILI9341_Unselect();
	ILI9341_Init();
	Display_Splash();
	ILI9341_FillScreen(ILI9341_BLACK);
//	ILI9341_WriteString(0, 0, "ArcMod V1.0", Font_16x26, ILI9341_WHITE,
//			ILI9341_BLACK);

	ILI9341_WriteString(280, 0, "V", Font_11x18, ILI9341_WHITE,
			ILI9341_BLACK);

	ILI9341_WriteString(0, 32, "Waveform: ", Font_11x18, ILI9341_WHITE,
			ILI9341_BLACK);

	ILI9341_WriteString(0, 48, "Pulse Duration: ", Font_11x18, ILI9341_WHITE,
			ILI9341_BLACK);
	ILI9341_WriteString(280, 48, "us", Font_11x18, ILI9341_WHITE,
			ILI9341_BLACK);

	ILI9341_WriteString(0, 64, "Pulse Period: ", Font_11x18, ILI9341_WHITE,
			ILI9341_BLACK);
	ILI9341_WriteString(280, 64, "ms", Font_11x18, ILI9341_WHITE,
			ILI9341_BLACK);

	ILI9341_WriteString(0, 80, "Overcurrent Trip: ", Font_11x18, ILI9341_WHITE,
			ILI9341_BLACK);
	ILI9341_WriteString(280, 80, "A", Font_11x18, ILI9341_WHITE, ILI9341_BLACK);

	ILI9341_WriteString(0, 96, "Power: ", Font_11x18, ILI9341_WHITE,
			ILI9341_BLACK);
	ILI9341_WriteString(280, 96, "%", Font_11x18, ILI9341_WHITE, ILI9341_BLACK);

	ILI9341_WriteString(0, 112, "State: ", Font_11x18, ILI9341_WHITE,
			ILI9341_BLACK);
	ILI9341_WriteString(230, 112, "OFF", Font_11x18, ILI9341_RED,
			ILI9341_WHITE);

	ILI9341_WriteString(0, 128, "I Peak: ", Font_11x18, ILI9341_RED,
			ILI9341_WHITE);
	ILI9341_WriteString(280, 128, "A", Font_11x18, ILI9341_WHITE,
			ILI9341_BLACK);

	for (int x = GRAPH_X_MIN - 10; x < GRAPH_X_MAX; x++)
		ILI9341_DrawPixel(x, GRAPH_Y_MAX, ILI9341_WHITE);
	for (int y = GRAPH_Y_MIN; y < GRAPH_Y_MAX + 10; y++)
		ILI9341_DrawPixel(GRAPH_X_MIN, y, ILI9341_WHITE);

	HAL_UART_Receive_DMA(&huart1, &rxVal, 1);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
	while (1) {
		if (rxFrameFull) {
			Process_RX_Packet();
		}
		if (((HAL_GetTick() - lastValidRxTime) > CONNECTION_TIMEOUT_MS) && timeout == 0) {
			amCtrlByte &= ~AM_CONNECTION_STATE;
			amCtrlByte &= ~AM_SRLC_ENABLE;
			tftParams[STATE_PARAM].val = 0;
			Display_TFT();
			connected = 0;
			timeout = 1;
		}
		else {
			timeout = 0;
			connected = 1;
		}
		if (paramChanged) {
			// Enable/disable SRLC request
			if (tftParams[STATE_PARAM].val)
				amCtrlByte |= AM_SRLC_ENABLE;
			else
				amCtrlByte &= ~AM_SRLC_ENABLE;

			// Prepare to send new waveform data
			if (currentParam == WAVEFORM_PARAM)
				amCtrlByte |= AM_NEW_WAVEFORM;
//			else
//				amCtrlByte &= ~AM_NEW_WAVEFORM;

			Display_TFT();
			paramChanged = 0;
		}
		Assemble_TX_Packet();
		HAL_UART_Transmit_DMA(&huart1, txBuf, TX_BUF_SIZE);
		HAL_Delay(100);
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
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSIDiv = RCC_HSI_DIV1;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV1;
  RCC_OscInitStruct.PLL.PLLN = 8;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion)
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV2;
  hadc1.Init.Resolution = ADC_RESOLUTION_12B;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.ScanConvMode = ADC_SCAN_ENABLE;
  hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  hadc1.Init.LowPowerAutoWait = DISABLE;
  hadc1.Init.LowPowerAutoPowerOff = DISABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.NbrOfConversion = 2;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc1.Init.DMAContinuousRequests = DISABLE;
  hadc1.Init.Overrun = ADC_OVR_DATA_PRESERVED;
  hadc1.Init.SamplingTimeCommon1 = ADC_SAMPLETIME_160CYCLES_5;
  hadc1.Init.SamplingTimeCommon2 = ADC_SAMPLETIME_160CYCLES_5;
  hadc1.Init.OversamplingMode = DISABLE;
  hadc1.Init.TriggerFrequencyMode = ADC_TRIGGER_FREQ_HIGH;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_8;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLINGTIME_COMMON_1;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_VREFINT;
  sConfig.Rank = ADC_REGULAR_RANK_2;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */
  HAL_ADCEx_Calibration_Start(&hadc1);
//  HAL_ADC_Start(&hadc1);
//  adcVref = __HAL_ADC_CHANNEL_TO_DECIMAL_NB(ADC_CHANNEL_VREFINT);
//  HAL_ADC_Stop(&hadc1);
//  HAL_ADC_Start_IT(&hadc1);
  HAL_ADC_Start_DMA(&hadc1, (uint32_t*) adcVals, 2);
  /* USER CODE END ADC1_Init 2 */

}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_4;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 7;
  hspi1.Init.CRCLength = SPI_CRC_LENGTH_DATASIZE;
  hspi1.Init.NSSPMode = SPI_NSS_PULSE_DISABLE;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief SPI2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI2_Init(void)
{

  /* USER CODE BEGIN SPI2_Init 0 */

  /* USER CODE END SPI2_Init 0 */

  /* USER CODE BEGIN SPI2_Init 1 */

  /* USER CODE END SPI2_Init 1 */
  /* SPI2 parameter configuration*/
  hspi2.Instance = SPI2;
  hspi2.Init.Mode = SPI_MODE_MASTER;
  hspi2.Init.Direction = SPI_DIRECTION_2LINES;
  hspi2.Init.DataSize = SPI_DATASIZE_4BIT;
  hspi2.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi2.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi2.Init.NSS = SPI_NSS_HARD_OUTPUT;
  hspi2.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2;
  hspi2.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi2.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi2.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi2.Init.CRCPolynomial = 7;
  hspi2.Init.CRCLength = SPI_CRC_LENGTH_DATASIZE;
  hspi2.Init.NSSPMode = SPI_NSS_PULSE_ENABLE;
  if (HAL_SPI_Init(&hspi2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI2_Init 2 */

  /* USER CODE END SPI2_Init 2 */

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
  huart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_RXINVERT_INIT;
  huart1.AdvancedInit.RxPinLevelInvert = UART_ADVFEATURE_RXINV_ENABLE;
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
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Channel1_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Channel1_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Channel1_IRQn);
  /* DMA1_Channel2_3_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Channel2_3_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Channel2_3_IRQn);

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
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, TFT_RST_Pin|TFT_CS_Pin|TFT_DC_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : TFT_RST_Pin TFT_CS_Pin TFT_DC_Pin */
  GPIO_InitStruct.Pin = TFT_RST_Pin|TFT_CS_Pin|TFT_DC_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : CHARGE_STAT_Pin */
  GPIO_InitStruct.Pin = CHARGE_STAT_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(CHARGE_STAT_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : ENC_A_Pin ENC_B_Pin */
  GPIO_InitStruct.Pin = ENC_A_Pin|ENC_B_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : ENC_BUT_Pin */
  GPIO_InitStruct.Pin = ENC_BUT_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(ENC_BUT_GPIO_Port, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI2_3_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI2_3_IRQn);

  HAL_NVIC_SetPriority(EXTI4_15_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI4_15_IRQn);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void Display_Splash() {
	ILI9341_FillScreen(ILI9341_WHITE);
	ILI9341_WriteString(80, 100, "ArcMod 1.0", Font_16x26, ILI9341_BLUE,
			ILI9341_WHITE);
	HAL_Delay(1000);
	ILI9341_WriteString(80, 130, "By Phoenix Kang 9/19/2026", Font_7x10, ILI9341_BLUE,
			ILI9341_WHITE);
	HAL_Delay(2000);
}

void Param_Init() {
	tftParams[WAVEFORM_PARAM].name = "Waveform";
	tftParams[WAVEFORM_PARAM].val = 0;
	tftParams[WAVEFORM_PARAM].mul = 1;
	tftParams[WAVEFORM_PARAM].max = NUM_WAVEFORMS - 1;
	tftParams[WAVEFORM_PARAM].min = 0;

	tftParams[PD_PARAM].name = "Pulse Duration";
	tftParams[PD_PARAM].val = 10;
	tftParams[PD_PARAM].mul = 10;
	tftParams[PD_PARAM].max = 1000;
	tftParams[PD_PARAM].min = 10;

	tftParams[PP_PARAM].name = "Pulse Period";
	tftParams[PP_PARAM].val = 150;
	tftParams[PP_PARAM].mul = 5;
	tftParams[PP_PARAM].max = 150;
	tftParams[PP_PARAM].min = 5;

	tftParams[OCT_PARAM].name = "Overcurrent Trip";
	tftParams[OCT_PARAM].val = 0;
	tftParams[OCT_PARAM].mul = 50;
	tftParams[OCT_PARAM].max = 1000;
	tftParams[OCT_PARAM].min = 0;

	tftParams[PWR_PARAM].name = "Power Setting";
	tftParams[PWR_PARAM].val = 0;
	tftParams[PWR_PARAM].mul = 5;
	tftParams[PWR_PARAM].max = 100;
	tftParams[PWR_PARAM].min = 0;

	tftParams[STATE_PARAM].name = "State";
	tftParams[STATE_PARAM].val = 0;
	tftParams[STATE_PARAM].mul = 1;
	tftParams[STATE_PARAM].max = 1;
	tftParams[STATE_PARAM].min = 0;
}

void Set_Waveforms() {
	waveforms[0].name = "Pulse  \0";
	for (int i = 0; i < 256; i++)
		waveforms[0].vals[i] = pulseVals[i];

	waveforms[1].name = "Saw    \0";
	for (int i = 0; i < 256; i++)
		waveforms[1].vals[i] = sawVals[i];

	waveforms[2].name = "Rev Saw\0";
	for (int i = 0; i < 256; i++)
		waveforms[2].vals[i] = revSawVals[i];
}

void Display_TFT() {
	if (srlcCtrlByte & SRLC_ERROR_STATE) {
		tftParams[STATE_PARAM].val = SRLC_DISABLE;
	}

	if(connected) {
		ILI9341_WriteString(0, 0, "CON", Font_16x26, ILI9341_WHITE,
				ILI9341_GREEN);
	}
	else {
		ILI9341_WriteString(0, 0, "CON", Font_16x26, ILI9341_WHITE,
				ILI9341_RED);
	}

	char buf[5];
	uint16_t tmp = vBat * 1000;
	buf[0] = (tmp / 1000) + 48;
	buf[1] = '.';
	tmp = tmp % 1000;
	buf[2] = (tmp / 100) + 48;
	tmp = tmp % 100;
	buf[3] = (tmp / 10) + 48;
	buf[4] ='\0';

	tmp = vBat * 10;
	HAL_ADC_Start_DMA(&hadc1, (uint32_t*) adcVals, 2);

	if (tmp < V_LOW_T) {
		ILI9341_WriteString(230, 0, buf, Font_11x18, ILI9341_BLACK,
				ILI9341_RED);
		batState = BAT_LOW;
	}
	else if (tmp < V_MID_T) {
		ILI9341_WriteString(230, 0, buf, Font_11x18, ILI9341_BLACK,
				ILI9341_YELLOW);
		batState = BAT_MID;
	}
	else {
		ILI9341_WriteString(230, 0, buf, Font_11x18, ILI9341_BLACK,
				ILI9341_GREEN);
		batState = BAT_FULL;
	}

	if (currentParam == WAVEFORM_PARAM) {
		ILI9341_WriteString(230, 32,
				waveforms[tftParams[currentParam].val].name, Font_11x18,
				ILI9341_BLACK, ILI9341_WHITE);
		Draw_Waveform();
	} else {
		ILI9341_WriteString(230, 32,
				waveforms[tftParams[WAVEFORM_PARAM].val].name, Font_11x18,
				ILI9341_WHITE, ILI9341_BLACK);
	}

	Int_To_String(buf, 4, tftParams[PD_PARAM].val);
	if (currentParam == PD_PARAM) {
		ILI9341_WriteString(230, 48, buf, Font_11x18, ILI9341_BLACK,
				ILI9341_WHITE);
	} else {
		ILI9341_WriteString(230, 48, buf, Font_11x18, ILI9341_WHITE,
				ILI9341_BLACK);
	}

	Int_To_String(buf, 4, tftParams[PP_PARAM].val);
	if (currentParam == PP_PARAM) {
		ILI9341_WriteString(230, 64, buf, Font_11x18, ILI9341_BLACK,
				ILI9341_WHITE);
	} else {
		ILI9341_WriteString(230, 64, buf, Font_11x18, ILI9341_WHITE,
				ILI9341_BLACK);
	}

	Int_To_String(buf, 4, tftParams[OCT_PARAM].val);
	if (currentParam == OCT_PARAM) {
		ILI9341_WriteString(230, 80, buf, Font_11x18, ILI9341_BLACK,
				ILI9341_WHITE);
	} else {
		ILI9341_WriteString(230, 80, buf, Font_11x18, ILI9341_WHITE,
				ILI9341_BLACK);
	}

	Int_To_String(buf, 4, tftParams[PWR_PARAM].val);
	if (currentParam == PWR_PARAM) {
		ILI9341_WriteString(230, 96, buf, Font_11x18, ILI9341_BLACK,
				ILI9341_WHITE);
	} else {
		ILI9341_WriteString(230, 96, buf, Font_11x18, ILI9341_WHITE,
				ILI9341_BLACK);
	}

	if (currentParam == STATE_PARAM) {
		if (tftParams[STATE_PARAM].val == 1)
			ILI9341_WriteString(230, 112, "ON \0", Font_11x18, ILI9341_GREEN,
					ILI9341_WHITE);
		else
			ILI9341_WriteString(230, 112, "OFF\0", Font_11x18, ILI9341_RED,
					ILI9341_WHITE);
	} else {
		if (tftParams[STATE_PARAM].val == 1)
			ILI9341_WriteString(230, 112, "ON \0", Font_11x18, ILI9341_GREEN,
					ILI9341_BLACK);
		else
			ILI9341_WriteString(230, 112, "OFF\0", Font_11x18, ILI9341_RED,
					ILI9341_BLACK);
	}

	uint16_t iMeasA = iMeas * (1000 / (0x3FF / 2.0));
	Int_To_String(buf, 4, iMeasA);
	ILI9341_WriteString(230, 128, buf, Font_11x18, ILI9341_BLACK,
			ILI9341_YELLOW);
}

void Draw_Waveform() {
	float yDiv = (GRAPH_Y_MAX - GRAPH_Y_MIN) / (float) GRAPH_WIDTH;
	int xGridDiv = GRAPH_WIDTH / 4;
	int yGridDiv = GRAPH_HEIGHT / 4;

	ILI9341_FillRectangle(GRAPH_X_MIN + 1, GRAPH_Y_MIN, GRAPH_WIDTH,
			GRAPH_HEIGHT, ILI9341_BLACK);

	for (int i = GRAPH_X_MIN + xGridDiv; i < GRAPH_X_MAX; i += xGridDiv) {
		for (int j = GRAPH_Y_MIN; j < GRAPH_Y_MAX; j++)
			ILI9341_DrawPixel(i, j, ILI9341_GREY);
	}

	for (int i = GRAPH_Y_MIN + yGridDiv; i < GRAPH_Y_MAX; i += yGridDiv) {
		for (int j = GRAPH_X_MIN; j < GRAPH_X_MAX; j++)
			ILI9341_DrawPixel(j, i, ILI9341_GREY);
	}

	for (int i = GRAPH_X_MIN; i < GRAPH_X_MAX; i++) {
		ILI9341_DrawPixel(i,
				GRAPH_Y_MAX
						- (waveforms[tftParams[WAVEFORM_PARAM].val].vals[i
								- GRAPH_X_MIN] * yDiv), ILI9341_CYAN);
	}
}

void Int_To_String(char *str, int size, int val) {
	int div = 1;
	for (uint8_t i = 1; i < size; i++)
		div *= 10;
	for (uint8_t i = 0; i < size; i++) {
		int sel = val / div;
		str[i] = sel + 48;
		val -= sel * div;
		div /= 10;
	}
	str[size] = '\0';
}

void Add_Enc_Buffer(uint8_t state) {
	for (uint8_t i = 0; i < 3; i++) {
		encStates[i] = encStates[i + 1];
	}
	encStates[3] = state;
}

uint8_t Get_Enc() {
	return (HAL_GPIO_ReadPin(ENC_A_GPIO_Port, ENC_A_Pin) << 1)
			| HAL_GPIO_ReadPin(ENC_B_GPIO_Port, ENC_B_Pin);
}

void Enc_Handler(uint16_t *val, int max, int min, int mul) {
	Add_Enc_Buffer(Get_Enc());
	if (encStates[0] == validEncStates[0][0]) {
		if (encStates[1] != validEncStates[0][1])
			return;
		if (encStates[2] == validEncStates[0][2]) {
			if (encStates[3] == validEncStates[0][3]) {
				*val -= *val > min ? mul : 0;
				paramChanged = 1;
			}
		}
		if (encStates[2] == validEncStates[2][2]) {
			if (encStates[3] == validEncStates[2][3]) {
				*val -= *val > min ? mul : 0;
				paramChanged = 1;
			}
		}
		return;
	}
	if (encStates[0] == validEncStates[1][0]) {
		if (encStates[1] != validEncStates[1][1])
			return;
		if (encStates[2] == validEncStates[1][2]) {
			if (encStates[3] == validEncStates[1][3]) {
				*val += *val < max ? mul : 0;
				paramChanged = 1;
			}
		}
		if (encStates[2] == validEncStates[3][2]) {
			if (encStates[3] == validEncStates[3][3]) {
				*val += *val < max ? mul : 0;
				paramChanged = 1;
			}
		}
		return;
	}
}

void Assemble_TX_Packet() {
	if(!(amCtrlByte & AM_CONNECTION_STATE) || !(srlcCtrlByte & SRLC_CONNECTION_STATE)) {
		amCtrlByte &= ~AM_SRLC_ENABLE;
		tftParams[STATE_PARAM].val = 0;
		paramChanged = 1;
	}
	txBuf[0] = SOF_A;
	txBuf[1] = SOF_B;
	txBuf[2] = amCtrlByte;
	if (amCtrlByte & AM_PACKET_TYPE) {
		// OCD limit
		txBuf[3] = tftParams[OCT_PARAM].val;
		txBuf[4] = tftParams[OCT_PARAM].val >> 8;

		// Power
		txBuf[5] = tftParams[PWR_PARAM].val;

		// Pulse duration
		txBuf[6] = tftParams[PD_PARAM].val;
		txBuf[7] = tftParams[PD_PARAM].val >> 8;

		// Pulse period
		txBuf[8] = tftParams[PP_PARAM].val;
		txBuf[9] = tftParams[PP_PARAM].val >> 8;
	} else {
		for (int i = 3; i < TX_BUF_SIZE - 2; i++)
			txBuf[i] = waveforms[tftParams[WAVEFORM_PARAM].val].vals[i - 3];
	}

	uint16_t crcCalc = CRC16_CCITT(txBuf + 2, TX_BUF_SIZE - 4); //  Calculate CRC
	txBuf[TX_BUF_SIZE - 2] = crcCalc;
	txBuf[TX_BUF_SIZE - 1] = crcCalc >> 8;
}

void Process_RX_Packet() {
	uint16_t crc = (uint16_t) rxBuf[RX_BUF_SIZE - 2]
			| ((uint16_t) rxBuf[RX_BUF_SIZE - 1] << 8); // Receive CRC
	uint16_t crcCalc = CRC16_CCITT(rxBuf + 2, RX_BUF_SIZE - 4); //  Calculate CRC
	if (crc == crcCalc) {
		srlcCtrlByte = rxBuf[2];
		iMeas = (uint16_t) rxBuf[3] | ((uint16_t) rxBuf[4] << 8);
//		iMeas -= 10;

		if (srlcCtrlByte & SRLC_WAVEFORM_SET) {
			amCtrlByte |= AM_PACKET_TYPE;
			amCtrlByte &= ~AM_NEW_WAVEFORM;
		}
		else
			amCtrlByte &= ~AM_PACKET_TYPE;
		lastValidRxTime = HAL_GetTick();
		amCtrlByte |= AM_CONNECTION_STATE;
		paramChanged = 1;
	}
	rxByteIndex = 2;
	rxBuf[0] = 0;
	rxBuf[1] = 0;
	rxFrameFull = 0;
}

uint16_t CRC16_CCITT(uint8_t *data, uint16_t len) {
	uint16_t crc = 0xFFFF;

	for (uint16_t i = 0; i < len; i++) {
		crc ^= (uint16_t) data[i] << 8;
		for (uint8_t j = 0; j < 8; j++) {
			if (crc & 0x8000)
				crc = (crc << 1) ^ 0x1021;
			else
				crc <<= 1;
		}
	}
	return crc;
}

uint8_t Check_Duty() {
	float currDuty = tftParams[PD_PARAM].val / tftParams[PP_PARAM].val;
	if(currentParam == PD_PARAM) {

	}
	if(currentParam == PP_PARAM) {

	}
}

void HAL_GPIO_EXTI_Rising_Callback(uint16_t GPIO_Pin) {
	if (GPIO_Pin == ENC_BUT_Pin) {
		currentParam = currentParam < (NUM_PARAMS - 1) ? currentParam + 1 : 0;
		paramChanged = 1;
	} else
		Enc_Handler(&tftParams[currentParam].val, tftParams[currentParam].max,
				tftParams[currentParam].min, tftParams[currentParam].mul);
}

void HAL_GPIO_EXTI_Falling_Callback(uint16_t GPIO_Pin) {
	Enc_Handler(&tftParams[currentParam].val, tftParams[currentParam].max,
			tftParams[currentParam].min, tftParams[currentParam].mul);
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
	if (!rxFrameFull) {
		if (rxVal == SOF_B && prevRxVal == SOF_A) {
			rxByteIndex = 2;
			rxBuf[0] = SOF_A;
			rxBuf[1] = SOF_B;
		} else if ((rxBuf[1] == SOF_B) && (rxBuf[0] == SOF_A)) {
			rxBuf[rxByteIndex] = rxVal;
			rxByteIndex++;
			if (rxByteIndex == RX_BUF_SIZE) {
				rxFrameFull = 1;
			}
		}
		prevRxVal = rxVal;
	}

	HAL_UART_Receive_DMA(huart, &rxVal, 1);
}

volatile uint32_t uartErrorFlags;
volatile uint32_t uartErrorCount;

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance != USART1)
        return;

    uartErrorFlags = HAL_UART_GetError(huart);
    uartErrorCount++;

    HAL_UART_AbortReceive(huart);

    rxByteIndex = 2;
    rxBuf[0] = 0;
    rxBuf[1] = 0;
    prevRxVal = 0;
    rxFrameFull = 0;

    __HAL_UART_CLEAR_OREFLAG(huart);
    __HAL_UART_CLEAR_FEFLAG(huart);
    __HAL_UART_CLEAR_NEFLAG(huart);
    __HAL_UART_CLEAR_PEFLAG(huart);

    HAL_UART_Receive_DMA(huart, &rxVal, 1);
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc) {
	adcVref = adcVals[1];
	vBat = adcVals[0] * ((__HAL_ADC_CALC_VREFANALOG_VOLTAGE(adcVref, ADC_RESOLUTION_12B) * 0.002) / 0xFFF);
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
	while (1) {
	}
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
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
