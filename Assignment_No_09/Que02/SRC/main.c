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

/* Includes ----------------------------------------------------------*/

#include "main.h"
#include <stdio.h>
#include <string.h>

/* Private variables -------------------------------------------------*/

SPI_HandleTypeDef hspi1;
UART_HandleTypeDef huart2;

/* Private function prototypes ---------------------------------------*/

void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SPI1_Init(void);
static void MX_USART2_UART_Init(void);

/* USER CODE BEGIN PFP */

void ACC_Write(uint8_t reg, uint8_t data);

void ACC_Read(uint8_t reg, uint8_t *data, uint8_t size);

void ACC_Init(void);

uint8_t ACC_DataReady(void);

void ACC_ReadData(uint8_t *x_l, uint8_t *x_h,uint8_t *y_l, uint8_t *y_h,uint8_t *z_l, uint8_t *z_h);

/* USER CODE END PFP */


/* USER CODE BEGIN 0 */

/* Accelerometer register definitions */

#define ACC_CTRL_REG4       0x20
#define ACC_ENABLE_XYZ      0x47

#define ACC_STATUS_REG      0x27
#define ACC_STATUS_MASK     0x07

#define ACC_OUT_X_L         0x28
#define ACC_OUT_X_H         0x29

#define ACC_OUT_Y_L         0x2A
#define ACC_OUT_Y_H         0x2B

#define ACC_OUT_Z_L         0x2C
#define ACC_OUT_Z_H         0x2D


/* Write data into accelerometer register */

void ACC_Write(uint8_t reg, uint8_t data)
{
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_RESET);

    HAL_SPI_Transmit(&hspi1, &reg, 1, HAL_MAX_DELAY);

    HAL_SPI_Transmit(&hspi1, &data, 1, HAL_MAX_DELAY);

    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_SET);
}


/* Read data from accelerometer register */

void ACC_Read(uint8_t reg, uint8_t *data, uint8_t size)
{
    uint8_t spiReg = reg | 0x80;

    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_RESET);

    HAL_SPI_Transmit(&hspi1, &spiReg, 1, HAL_MAX_DELAY);

    HAL_SPI_Receive(&hspi1, data, size, HAL_MAX_DELAY);

    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_SET);
}


/* Initialize accelerometer */

void ACC_Init(void)
{
    ACC_Write(ACC_CTRL_REG4, ACC_ENABLE_XYZ);
}


/* Check accelerometer data availability */

uint8_t ACC_DataReady(void)
{
    uint8_t status = 0;

    do
    {
        ACC_Read(ACC_STATUS_REG, &status, 1);

    } while ((status & ACC_STATUS_MASK) == 0);

    return 1;
}


/* Read X, Y and Z axis data */

void ACC_ReadData(uint8_t *x_l, uint8_t *x_h,uint8_t *y_l, uint8_t *y_h,uint8_t *z_l, uint8_t *z_h)
{
    /* Read X axis */
    ACC_Read(ACC_OUT_X_L, x_l, 1);
    ACC_Read(ACC_OUT_X_H, x_h, 1);

    /* Read Y axis */
    ACC_Read(ACC_OUT_Y_L, y_l, 1);
    ACC_Read(ACC_OUT_Y_H, y_h, 1);

    /* Read Z axis */
    ACC_Read(ACC_OUT_Z_L, z_l, 1);
    ACC_Read(ACC_OUT_Z_H, z_h, 1);
}

/* USER CODE END 0 */


/* Main program ------------------------------------------------------*/

int main(void)
{
    HAL_Init();

    SystemClock_Config();

    MX_GPIO_Init();

    MX_SPI1_Init();

    MX_USART2_UART_Init();

    /* USER CODE BEGIN 2 */

    /* Initialize accelerometer */
    ACC_Init();

    /* Variables for lower and higher bytes */
    uint8_t x_l, x_h;
    uint8_t y_l, y_h;
    uint8_t z_l, z_h;

    /* Variables for 16-bit values */
    int16_t x, y, z;

    /* UART buffer */
    char uart_buffer[100];

    /* USER CODE END 2 */


    /* Infinite loop */

    while (1)
    {
        /* Wait until accelerometer data is ready */
        ACC_DataReady();

        /* Read X, Y and Z axis values */
        ACC_ReadData(&x_l, &x_h, &y_l, &y_h, &z_l, &z_h);

        /* Combine lower and higher bytes */

        x = (int16_t)(((uint16_t)x_h << 8) | x_l);

        y = (int16_t)(((uint16_t)y_h << 8) | y_l);

        z = (int16_t)(((uint16_t)z_h << 8) | z_l);

        /* Prepare UART output */

        sprintf(uart_buffer,"X = %d\r\nY = %d\r\nZ = %d\r\n\r\n", x, y, z);

        /* Send values to UART terminal */

        HAL_UART_Transmit(&huart2,(uint8_t *)uart_buffer,strlen(uart_buffer),HAL_MAX_DELAY);
        HAL_Delay(1000);
    }
}


/* System Clock Configuration ----------------------------------------*/

void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    __HAL_RCC_PWR_CLK_ENABLE();

    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;

    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
    RCC_OscInitStruct.PLL.PLLM = 8;
    RCC_OscInitStruct.PLL.PLLN = 50;
    RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
    RCC_OscInitStruct.PLL.PLLQ = 7;

    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }

    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK |
                                  RCC_CLOCKTYPE_SYSCLK |
                                  RCC_CLOCKTYPE_PCLK1 |
                                  RCC_CLOCKTYPE_PCLK2;

    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct,
                            FLASH_LATENCY_1) != HAL_OK)
    {
        Error_Handler();
    }
}


/* SPI1 Initialization -----------------------------------------------*/

static void MX_SPI1_Init(void)
{
    hspi1.Instance = SPI1;

    hspi1.Init.Mode = SPI_MODE_MASTER;
    hspi1.Init.Direction = SPI_DIRECTION_2LINES;
    hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
    hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
    hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
    hspi1.Init.NSS = SPI_NSS_SOFT;
    hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2;
    hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
    hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
    hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
    hspi1.Init.CRCPolynomial = 10;

    if (HAL_SPI_Init(&hspi1) != HAL_OK)
    {
        Error_Handler();
    }
}


/* USART2 Initialization ---------------------------------------------*/

static void MX_USART2_UART_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* Enable GPIOA and USART2 clocks */
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_USART2_CLK_ENABLE();

    /* Configure PA2 and PA3 for USART2 */

    GPIO_InitStruct.Pin = GPIO_PIN_2 | GPIO_PIN_3;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART2;

    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* UART configuration */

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
}


/* GPIO Initialization -----------------------------------------------*/

static void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* Enable GPIO clocks */
    __HAL_RCC_GPIOE_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();

    /* Set accelerometer CS pin high initially */
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_SET);

    /* Configure PE3 as output */
    GPIO_InitStruct.Pin = GPIO_PIN_3;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

    HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);
}


/* Error Handler -----------------------------------------------------*/

void Error_Handler(void)
{
    __disable_irq();

    while (1)
    {
    }
}

#ifdef USE_FULL_ASSERT

void assert_failed(uint8_t *file, uint32_t line)
{
}

#endif
