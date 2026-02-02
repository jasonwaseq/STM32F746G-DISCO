/**
  ******************************************************************************
  * @file    lcd_patterns.c
  * @brief   LCD Pattern Generation for STM32F746G-DISCO
  ******************************************************************************
  */

#include "lcd_patterns.h"
#include <math.h>

/* Helper function to set a pixel */
static inline void LCD_SetPixel(uint16_t x, uint16_t y, uint32_t color)
{
    if (x < LCD_WIDTH && y < LCD_HEIGHT)
    {
        ((uint32_t*)LCD_FRAME_BUFFER)[y * LCD_WIDTH + x] = color;
    }
}

/* Clear screen with a color */
void LCD_Pattern_Clear(uint32_t color)
{
    uint32_t *fb = (uint32_t*)LCD_FRAME_BUFFER;
    for (uint32_t i = 0; i < LCD_WIDTH * LCD_HEIGHT; i++)
    {
        fb[i] = color;
    }
}

/* Rainbow gradient */
void LCD_Pattern_Rainbow(void)
{
    for (uint16_t y = 0; y < LCD_HEIGHT; y++)
    {
        for (uint16_t x = 0; x < LCD_WIDTH; x++)
        {
            uint8_t hue = (x * 255) / LCD_WIDTH;
            uint8_t r, g, b;
            
            if (hue < 85)
            {
                r = hue * 3;
                g = 255 - hue * 3;
                b = 0;
            }
            else if (hue < 170)
            {
                hue -= 85;
                r = 255 - hue * 3;
                g = 0;
                b = hue * 3;
            }
            else
            {
                hue -= 170;
                r = 0;
                g = hue * 3;
                b = 255 - hue * 3;
            }
            
            uint32_t color = 0xFF000000 | (r << 16) | (g << 8) | b;
            LCD_SetPixel(x, y, color);
        }
    }
}

/* Checkerboard pattern */
void LCD_Pattern_Checkerboard(uint32_t size)
{
    for (uint16_t y = 0; y < LCD_HEIGHT; y++)
    {
        for (uint16_t x = 0; x < LCD_WIDTH; x++)
        {
            uint32_t color = ((x / size + y / size) & 1) ? 0xFFFFFFFF : 0xFF000000;
            LCD_SetPixel(x, y, color);
        }
    }
}

/* Horizontal gradient */
void LCD_Pattern_Gradient(void)
{
    for (uint16_t y = 0; y < LCD_HEIGHT; y++)
    {
        for (uint16_t x = 0; x < LCD_WIDTH; x++)
        {
            uint8_t intensity = (x * 255) / LCD_WIDTH;
            uint32_t color = 0xFF000000 | (intensity << 16) | (intensity << 8) | intensity;
            LCD_SetPixel(x, y, color);
        }
    }
}

/* Plasma effect */
void LCD_Pattern_Plasma(uint32_t time)
{
    float t = time * 0.01f;
    
    for (uint16_t y = 0; y < LCD_HEIGHT; y++)
    {
        for (uint16_t x = 0; x < LCD_WIDTH; x++)
        {
            float fx = (float)x / 20.0f;
            float fy = (float)y / 20.0f;
            
            float v = sinf(fx + t) + sinf(fy + t) + 
                     sinf((fx + fy + t) * 0.5f) +
                     sinf(sqrtf(fx * fx + fy * fy) + t);
            
            v = (v + 4.0f) / 8.0f;  // Normalize to 0-1
            
            uint8_t r = (uint8_t)(255 * (0.5f + 0.5f * sinf(v * 3.14159f)));
            uint8_t g = (uint8_t)(255 * (0.5f + 0.5f * sinf(v * 3.14159f + 2.0f)));
            uint8_t b = (uint8_t)(255 * (0.5f + 0.5f * sinf(v * 3.14159f + 4.0f)));
            
            uint32_t color = 0xFF000000 | (r << 16) | (g << 8) | b;
            LCD_SetPixel(x, y, color);
        }
    }
}

/* Animated circles */
void LCD_Pattern_Circles(uint32_t time)
{
    LCD_Pattern_Clear(0xFF000000);
    
    float t = time * 0.02f;
    int cx = LCD_WIDTH / 2 + (int)(100 * sinf(t));
    int cy = LCD_HEIGHT / 2 + (int)(50 * cosf(t * 1.3f));
    
    for (uint16_t y = 0; y < LCD_HEIGHT; y++)
    {
        for (uint16_t x = 0; x < LCD_WIDTH; x++)
        {
            int dx = x - cx;
            int dy = y - cy;
            int dist = (int)sqrtf(dx * dx + dy * dy);
            
            if (dist < 80)
            {
                uint8_t intensity = 255 - (dist * 255) / 80;
                uint32_t color = 0xFF000000 | (intensity << 16) | (intensity << 8) | 0xFF;
                LCD_SetPixel(x, y, color);
            }
        }
    }
}

/* Test color bars */
void LCD_Pattern_TestColors(void)
{
    uint32_t colors[] = {
        0xFFFFFFFF,  // White
        0xFFFFFF00,  // Yellow
        0xFF00FFFF,  // Cyan
        0xFF00FF00,  // Green
        0xFFFF00FF,  // Magenta
        0xFFFF0000,  // Red
        0xFF0000FF   // Blue
    };
    
    uint16_t bar_width = LCD_WIDTH / 7;
    
    for (uint16_t y = 0; y < LCD_HEIGHT; y++)
    {
        for (uint16_t x = 0; x < LCD_WIDTH; x++)
        {
            uint8_t bar = x / bar_width;
            if (bar < 7)
            {
                LCD_SetPixel(x, y, colors[bar]);
            }
        }
    }
}
