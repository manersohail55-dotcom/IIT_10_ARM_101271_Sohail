
#include "main.h"
#include <stdio.h>
#include <string.h>

/* Peripheral handles */
SPI_HandleTypeDef hspi1;
UART_HandleTypeDef huart2;

/* LIS3DSH register details */
#define LIS3DSH_CS_PORT       GPIOE
#define LIS3DSH_CS_PIN        GPIO_PIN_3

#define LIS3DSH_WHO_AM_I      0x0F
#define LIS3DSH_READ          0x80
#define LIS3DSH_EXPECTED_ID   0x3F

uint8_t device_id = 0;
uint8_t tx_data[2];
uint8_t rx_data[2];

char msg[80];

/* Function declarations */
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SPI1_Init(void);
static void MX_USART2_UART_Init(void);

void Error_Handler(void);
uint8_t LIS3DSH_Read_ID(void);
void UART_Print(char *str);

/* Main function */
int main(void)
{
    HAL_Init();

    SystemClock_Config();

    MX_GPIO_Init();
    MX_SPI1_Init();
    MX_USART2_UART_Init();

    HAL_Delay(100);

    UART_Print("\r\n");
    UART_Print("LIS3DSH Accelerometer ID Reading\r\n");
    UART_Print("--------------------------------\r\n");

    /* Read WHO_AM_I register */
    device_id = LIS3DSH_Read_ID();

    /* Display received device ID */
    sprintf(msg, "Accelerometer ID: 0x%02X\r\n", device_id);
    UART_Print(msg);

    /* Compare with expected ID */
    if (device_id == LIS3DSH_EXPECTED_ID)
    {
        UART_Print("Accelerometer detected successfully!\r\n");
    }
    else
    {
        UART_Print("Accelerometer detection failed!\r\n");
        UART_Print("Check SPI connections and configuration.\r\n");
    }

    while (1)
    {
        HAL_Delay(1000);
    }
}

/* Read LIS3DSH WHO_AM_I register */
uint8_t LIS3DSH_Read_ID(void)
{
    HAL_StatusTypeDef status;

    tx_data[0] = LIS3DSH_READ | LIS3DSH_WHO_AM_I;
    tx_data[1] = 0x00;

    rx_data[0] = 0;
    rx_data[1] = 0;

    /* Select accelerometer */
    HAL_GPIO_WritePin(LIS3DSH_CS_PORT,
                      LIS3DSH_CS_PIN,
                      GPIO_PIN_RESET);

    /* Send register address and receive data */
    status = HAL_SPI_TransmitReceive(&hspi1,
                                     tx_data,
                                     rx_data,
                                     2,
                                     1000);

    /* Deselect accelerometer */
    HAL_GPIO_WritePin(LIS3DSH_CS_PORT,
                      LIS3DSH_CS_PIN,
                      GPIO_PIN_SET);

    if (status != HAL_OK)
    {
        UART_Print("SPI communication error!\r\n");
        return 0x00;
    }

    return rx_data[1];
}

/* UART print function */
void UART_Print(char *str)
{
    HAL_UART_Transmit(&huart2,
                      (uint8_t *)str,
                      strlen(str),
                      HAL_MAX_DELAY);
}

/* SPI1 Initialization */
static void MX_SPI1_Init(void)
{
    hspi1.Instance = SPI1;

    hspi1.Init.Mode = SPI_MODE_MASTER;
    hspi1.Init.Direction = SPI_DIRECTION_2LINES;
    hspi1.Init.DataSize = SPI_DATASIZE_8BIT;

    hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
    hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;

    hspi1.Init.NSS = SPI_NSS_SOFT;
    hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_16;

    hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
    hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
    hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
    hspi1.Init.CRCPolynomial = 10;

    if (HAL_SPI_Init(&hspi1) != HAL_OK)
    {
        Error_Handler();
    }
}

/* USART2 Initialization */
static void MX_USART2_UART_Init(void)
{
    huart2.Instance = USART2;

    huart2.Init.BaudRate = 9600;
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

/* GPIO Initialization */
static void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* Enable GPIO clocks */
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOE_CLK_ENABLE();

    /* Configure PE3 as Chip Select */
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_SET);

    GPIO_InitStruct.Pin = GPIO_PIN_3;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;

    HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);
}

/* System Clock Configuration */
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    /* Use internal 16 MHz HSI clock */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;

    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }

    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK |
                                  RCC_CLOCKTYPE_SYSCLK |
                                  RCC_CLOCKTYPE_PCLK1 |
                                  RCC_CLOCKTYPE_PCLK2;

    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct,
                            FLASH_LATENCY_0) != HAL_OK)
    {
        Error_Handler();
    }
}

/* HAL SPI MSP Initialization */

/* HAL UART MSP Initialization */
void HAL_UART_MspInit(UART_HandleTypeDef *uartHandle)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    if (uartHandle->Instance == USART2)
    {
        __HAL_RCC_USART2_CLK_ENABLE();
        __HAL_RCC_GPIOA_CLK_ENABLE();

        /* PA2 = USART2_TX
           PA3 = USART2_RX */

        GPIO_InitStruct.Pin = GPIO_PIN_2 |
                              GPIO_PIN_3;

        GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
        GPIO_InitStruct.Pull = GPIO_PULLUP;
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
        GPIO_InitStruct.Alternate = GPIO_AF7_USART2;

        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    }
}

/* Error Handler */
void Error_Handler(void)
{
    __disable_irq();

    while (1)
    {
    }
}
