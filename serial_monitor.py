#!/usr/bin/env python3
"""
Serial monitor for STM32F746G-DISCO debug output
Auto-detects COM port and works on Windows, Linux, and macOS
"""
import sys
import time
import platform

# Check for pyserial dependency
try:
    import serial
    import serial.tools.list_ports
except ImportError:
    print("ERROR: pyserial is not installed!")
    print("\nPlease install it using:")
    print("  pip install pyserial")
    print("  or")
    print("  python -m pip install pyserial")
    sys.exit(1)

BAUD = 115200

def find_stm32_port():
    """Auto-detect STM32 board serial port"""
    ports = serial.tools.list_ports.comports()
    
    if not ports:
        return None
    
    # Try to find STM32 board by VID:PID or description
    # STM32 ST-LINK typically uses VID 0x0483
    for port in ports:
        # Check for STM32 VID
        if port.vid == 0x0483:
            return port.device
        # Check for common STM32 descriptions
        desc_lower = (port.description or "").lower()
        if "stm32" in desc_lower or "stlink" in desc_lower or "st-link" in desc_lower:
            return port.device
    
    # If no STM32 found, return first available port
    return ports[0].device

def list_available_ports():
    """List all available serial ports"""
    ports = serial.tools.list_ports.comports()
    if not ports:
        print("No serial ports found!")
        return
    
    print("\nAvailable serial ports:")
    for i, port in enumerate(ports, 1):
        vid_pid = f"VID:PID={port.vid:04X}:{port.pid:04X}" if port.vid and port.pid else "VID:PID=N/A"
        print(f"  [{i}] {port.device}")
        print(f"      Description: {port.description}")
        print(f"      Hardware ID: {vid_pid}")

def main():
    # Parse command line arguments
    port = None
    if len(sys.argv) > 1:
        if sys.argv[1] in ['-h', '--help', 'help']:
            print("STM32F746G-DISCO Serial Monitor")
            print("\nUsage:")
            print("  python serial_monitor.py           - Auto-detect port")
            print("  python serial_monitor.py COM4      - Use specific port")
            print("  python serial_monitor.py /dev/ttyACM0  - Use specific port (Linux)")
            print("  python serial_monitor.py --list    - List available ports")
            return 0
        elif sys.argv[1] in ['-l', '--list', 'list']:
            list_available_ports()
            return 0
        else:
            port = sys.argv[1]
    
    # Auto-detect port if not specified
    if not port:
        print("Auto-detecting STM32 board...")
        port = find_stm32_port()
        if not port:
            print("ERROR: Could not find STM32 board!")
            list_available_ports()
            print("\nSpecify port manually:")
            print("  python serial_monitor.py <PORT>")
            return 1
        print(f"Found STM32 on: {port}")
    
    print(f"Connecting to {port} at {BAUD} baud...")
    
    ser = None
    try:
        ser = serial.Serial(port, BAUD, timeout=0.5)
        print(f"Connected! Listening for debug output. Press Ctrl+C to exit.\n")
        print("=" * 60)
        
        while True:
            try:
                if ser.in_waiting > 0:
                    data = ser.read(ser.in_waiting)
                    text = data.decode('utf-8', errors='replace')
                    print(text, end='', flush=True)
                else:
                    time.sleep(0.01)
            except KeyboardInterrupt:
                print("\n\nExiting...")
                break
                
    except serial.SerialException as e:
        print(f"\nERROR: {e}")
        print("\nPossible solutions:")
        print("  1. Make sure the board is connected via USB")
        print("  2. Close any other serial monitors or terminals")
        print("  3. Try a different USB cable")
        print("  4. Check Windows Device Manager (or 'ls /dev/tty*' on Linux)")
        if platform.system() == "Linux":
            print("  5. Add yourself to dialout group: sudo usermod -a -G dialout $USER")
            print("     (then log out and back in)")
        list_available_ports()
        return 1
    except Exception as e:
        print(f"\nUnexpected error: {e}")
        return 1
    finally:
        if ser and ser.is_open:
            ser.close()
    
    return 0

if __name__ == "__main__":
    sys.exit(main())
