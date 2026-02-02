/**
  ******************************************************************************
  * @file    lcd_patterns.h
  * @brief   LCD Pattern Generation for STM32F746G-DISCO
  ******************************************************************************
  */

#ifndef __LCD_PATTERNS_H
#define __LCD_PATTERNS_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f7xx_hal.h"

/* LCD Frame buffer address */
#define LCD_FRAME_BUFFER  ((uint32_t)0xC0000000)
#define LCD_WIDTH         480
#define LCD_HEIGHT        272

/* Pattern functions */
void LCD_Pattern_Rainbow(void);
void LCD_Pattern_Checkerboard(uint32_t size);
void LCD_Pattern_Gradient(void);
void LCD_Pattern_Plasma(uint32_t time);
void LCD_Pattern_Circles(uint32_t time);
void LCD_Pattern_Clear(uint32_t color);
void LCD_Pattern_TestColors(void);

#ifdef __cplusplus
}
#endif

#endif /* __LCD_PATTERNS_H */
