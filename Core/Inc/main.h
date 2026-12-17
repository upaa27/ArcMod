/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32g0xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */
struct waveform {
	const char* name;
	uint8_t vals[256];
};

struct param {
	const char* name;
	uint16_t val;
	int mul;
	int max;
	int min;
};
/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define SD_CS_Pin GPIO_PIN_9
#define SD_CS_GPIO_Port GPIOB
#define SD_SCK_Pin GPIO_PIN_0
#define SD_SCK_GPIO_Port GPIOA
#define TFT_SCK_Pin GPIO_PIN_1
#define TFT_SCK_GPIO_Port GPIOA
#define TFT_MOSI_Pin GPIO_PIN_2
#define TFT_MOSI_GPIO_Port GPIOA
#define TFT_RST_Pin GPIO_PIN_3
#define TFT_RST_GPIO_Port GPIOA
#define TFT_CS_Pin GPIO_PIN_4
#define TFT_CS_GPIO_Port GPIOA
#define TFT_DC_Pin GPIO_PIN_5
#define TFT_DC_GPIO_Port GPIOA
#define SD_MISO_Pin GPIO_PIN_2
#define SD_MISO_GPIO_Port GPIOB
#define CHARGE_STAT_Pin GPIO_PIN_12
#define CHARGE_STAT_GPIO_Port GPIOA
#define ENC_A_Pin GPIO_PIN_3
#define ENC_A_GPIO_Port GPIOB
#define ENC_A_EXTI_IRQn EXTI2_3_IRQn
#define ENC_B_Pin GPIO_PIN_4
#define ENC_B_GPIO_Port GPIOB
#define ENC_B_EXTI_IRQn EXTI4_15_IRQn
#define ENC_BUT_Pin GPIO_PIN_5
#define ENC_BUT_GPIO_Port GPIOB
#define ENC_BUT_EXTI_IRQn EXTI4_15_IRQn
#define SD_MOSI_Pin GPIO_PIN_7
#define SD_MOSI_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */
#define RX_BUF_SIZE 7
#define TX_BUF_SIZE 261

#define SOF_A	0x7F
#define SOF_B	0x2F

#define BIT(n) ((uint8_t)(1U << (n)))

#define SRLC_CONNECTION_STATE BIT(0)
#define SRLC_ERROR_STATE BIT(1)
#define SRLC_OCD_LIMIT_SET BIT(2)
#define SRLC_POWER_LEVEL_SET BIT(3)
#define SRLC_PULSE_DURATION_SET BIT(4)
#define SRLC_PULSE_PERIOD_SET BIT(5)
#define SRLC_WAVEFORM_SET BIT(6)
#define SRLC_SYSTEM_STATE BIT(7)

#define AM_PACKET_TYPE BIT(0)
#define AM_CONNECTION_STATE BIT(1)
#define AM_ERROR_HANDLE BIT(2)
#define AM_NEW_WAVEFORM BIT(3)
#define AM_SRLC_ENABLE BIT(7)

#define CONNECTION_TIMEOUT_MS 1000U

#define INC_MAX 256
#define INC_MIN 0

#define NUM_PARAMS 6

#define WAVEFORM_PARAM 0
#define PD_PARAM 1
#define PP_PARAM 2
#define OCT_PARAM 3
#define PWR_PARAM 4
#define STATE_PARAM 5

#define SRLC_ENABLE 1
#define SRLC_DISABLE 0

#define NUM_WAVEFORMS 3

#define GRAPH_WIDTH 256
#define GRAPH_HEIGHT 64

#define GRAPH_X_MIN	20
#define GRAPH_X_MAX	GRAPH_X_MIN + GRAPH_WIDTH
#define GRAPH_Y_MIN	160
#define GRAPH_Y_MAX	GRAPH_Y_MIN + GRAPH_HEIGHT

#define BAT_HYSTERESIS 1
#define BAT_LOW 0
#define BAT_MID 1
#define BAT_FULL 2

#define V_LOW_T 35
#define V_MID_T 37

#define I_P_MAX			600
#define N_CAP_STRINGS	25
#define IRMS_MAX	2.5 * N_CAP_STRINGS

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
