# STM32F746G-DISCO LCD Pattern Demo

This is a simple LCD pattern display demonstration project for the STM32F746G-DISCO board.

## Features

- **LCD Display**: Shows animated patterns on the 480x272 LCD screen
- **Pattern Cycling**: Automatically cycles through 6 different patterns every 5 seconds:
  1. Test Color Bars - RGB color calibration pattern
  2. Rainbow Gradient - Horizontal rainbow color gradient
  3. Checkerboard - 32x32 pixel checkerboard pattern
  4. Gradient - Grayscale horizontal gradient
  5. Plasma Effect - Animated plasma using sine wave calculations
  6. Animated Circles - Moving circle pattern
  
- **Status LED**: Blinks at 1Hz to indicate system is running
- **Serial Debug**: Debug output on UART1 (115200 baud, COM4)

## Hardware

- **Board**: STM32F746G-DISCO
- **MCU**: STM32F746NGH6 (ARM Cortex-M7 @ 200MHz)
- **LCD**: 480x272 RGB565 format, frame buffer in SDRAM at 0xC0000000
- **Debug UART**: USART1 on CN1 (PA9=TX, PA10=RX)

## Quick Start

1. **Build the firmware:**
   ```bash
   make clean
   make -j8
   ```

2. **Flash to board:**
   ```bash
   Copy-Item build\STM32F746G-DISCO.bin D:\ -Force
   ```

3. **View debug output:**
   ```bash
   python serial_monitor.py
   ```

You should see colorful patterns cycling on the LCD every 5 seconds!

## Building

```bash
make clean
make -j8
```

## Viewing Debug Output (Serial Monitor)

The board outputs detailed debug messages over USB virtual COM port at 115200 baud. A cross-platform Python serial monitor is included.

### First Time Setup

Install the pyserial package (only needed once):

```bash
pip install pyserial
```

### Running the Serial Monitor

**Easiest method** - Auto-detect the board:
```bash
python serial_monitor.py
```

The script will automatically find your STM32 board and connect to it!

**Other options:**
```bash
python serial_monitor.py --list    # List all available serial ports
python serial_monitor.py COM4      # Connect to specific port
python serial_monitor.py --help    # Show all options
```

### Platform-Specific Notes

**Windows**: Should work out of the box!

**Linux**: You may need to add yourself to the `dialout` group:
```bash
sudo usermod -a -G dialout $USER
```
Then log out and back in for the change to take effect.

**macOS**: Should work out of the box!

### What You'll See

```
Auto-detecting STM32 board...
Found STM32 on: COM4
Connecting to COM4 at 115200 baud...
Connected! Listening for debug output. Press Ctrl+C to exit.

============================================================
========================================
STM32F746G-DISCO LCD Pattern Demo
========================================
[..] Initializing SDRAM...
[OK] SDRAM ready
[..] Clearing framebuffer...
[OK] Framebuffer cleared
[..] Initializing LTDC...
[OK] LTDC ready
[OK] LCD enabled
[OK] DMA2D ready
[INFO] Switching to pattern 1
[INFO] Switching to pattern 2
...
```

Press Ctrl+C to exit the serial monitor.

## Code Structure

### Source Files

- **Src/main.c** - Main application code, initialization, pattern cycling loop
- **Src/lcd_patterns.c** - LCD pattern generation functions
- **Inc/lcd_patterns.h** - LCD pattern library header
- **Src/stm32f7xx_it.c** - Interrupt handlers
- **Src/stm32f7xx_hal_msp.c** - HAL MSP initialization
- **serial_monitor.py** - Cross-platform serial monitor with auto-detection

### LCD Pattern API

```c
void LCD_Pattern_Clear(uint32_t color);           // Clear screen
void LCD_Pattern_Rainbow(void);                   // Rainbow gradient
void LCD_Pattern_Checkerboard(uint32_t size);     // Checkerboard
void LCD_Pattern_Gradient(void);                  // Grayscale gradient
void LCD_Pattern_Plasma(uint32_t time);           // Animated plasma
void LCD_Pattern_Circles(uint32_t time);          // Animated circles
void LCD_Pattern_TestColors(void);                // Color test bars
```

## Notes

- Frame buffer is in ARGB8888 format (32-bit color) at address 0xC0000000
- Patterns render at ~30 FPS (33ms frame time)
- Pattern change interval is 5 seconds
- Uses FreeRTOS but main loop runs before scheduler starts

## Development

This project was generated using STM32CubeMX and builds with arm-none-eabi-gcc.

### Project History

This project was originally a DVS (Dynamic Vision Sensor) interfacing project for a Prophesee GenX320 camera. After multiple attempts to get the sensor working (I2C communication successful, chip ID detected as 0x9489, but DCMI/sensor streaming never worked), the project was converted to this simpler LCD pattern demonstration.

All DVS/camera-related code has been removed to create a clean, minimal project for board debugging and LCD testing.

### Removed Features

- DCMI (Digital Camera Interface) peripheral
- I2C3 sensor communication
- GenX320 DVS sensor driver
- DVS event visualization
- DMA2 Stream1 for camera data

## License

This project uses STMicroelectronics HAL drivers and middleware which are provided "AS-IS".
