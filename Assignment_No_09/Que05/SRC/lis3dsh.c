/*
 * lis3dsh.c
 *
 *  Created on: 30-Dec-2026
 *      Author: HP
 */
#include "lis3dsh.h"
extern SPI_HandleTypeDef hspi1;



void ACC_Write(uint8_t reg, uint8_t data)
{
	//start
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_RESET);

    //send address
    HAL_SPI_Transmit(&hspi1, &reg, 1, HAL_MAX_DELAY);

    //send data
    HAL_SPI_Transmit(&hspi1, &data, 1, HAL_MAX_DELAY);

    //stop
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_SET);
}


void ACC_Read(uint8_t reg, uint8_t *data, uint8_t size)
{
	//Make A7 bit 1 to read opration
    uint8_t spiReg = reg | 0x80;

    // start
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_RESET);

    // add send
    HAL_SPI_Transmit(&hspi1, &spiReg, 1, HAL_MAX_DELAY);

    // recevie data
    HAL_SPI_Receive(&hspi1, data, size, HAL_MAX_DELAY);

    //stop
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_SET);
}


void ACC_Init(void)
{
    /* Enable X, Y and Z axis of accelerometer */
    ACC_Write(ACC_CTRL_REG4, ACC_ENABLE_XYZ);
}


uint8_t ACC_DataReady(void)
{
	uint8_t status;
	do
	{
		ACC_Read(ACC_STATUS_REG, &status, 1);
	}while(  (status &ACC_STATUS_MASK )  == 0 );
	return 1;

}


void ACC_ReadData(uint8_t *x_l, uint8_t *x_h,uint8_t *y_l, uint8_t *y_h,uint8_t *z_l, uint8_t *z_h)
{
  // Read X axis values
	ACC_Read(ACC_OUT_X_L, x_l, 1);
	ACC_Read(ACC_OUT_X_H, x_h, 1);
	ACC_Read(ACC_OUT_Y_L, y_l, 1);
	ACC_Read(ACC_OUT_Y_H, y_h, 1);
  // Read Y axis values

  // Read Y axis values

}
