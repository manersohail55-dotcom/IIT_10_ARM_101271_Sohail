/*
 * lis3dsh.h
 *
 *  Created on: 30-Dec-2026
 *      Author: HP
 */

#ifndef INC_LIS3DSH_H_
#define INC_LIS3DSH_H_



#include "main.h"

/* Accelerometer Configuration */
#define ACC_CTRL_REG4       0x20
#define ACC_ENABLE_XYZ      0x47

/* Accelerometer Status Register */
#define ACC_STATUS_REG      0x27
#define ACC_STATUS_MASK     0x07

/* Accelerometer Output Registers */

/* X Axis */
#define ACC_OUT_X_L         0x28
#define ACC_OUT_X_H         0x29

/* Y Axis */
#define ACC_OUT_Y_L         0x2A
#define ACC_OUT_Y_H         0x2B

/* Z Axis */
#define ACC_OUT_Z_L         0x2C
#define ACC_OUT_Z_H         0x2D

/* Function declarations */
void ACC_Write(uint8_t reg, uint8_t data);

void ACC_Read(uint8_t reg, uint8_t *data, uint8_t size);

void ACC_Init(void);

uint8_t ACC_DataReady(void);

void ACC_ReadData(uint8_t *x_l, uint8_t *x_h,
                  uint8_t *y_l, uint8_t *y_h,
                  uint8_t *z_l, uint8_t *z_h);




#endif /* INC_LIS3DSH_H_ */
