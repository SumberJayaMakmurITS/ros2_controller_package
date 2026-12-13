import serial
import threading

ser = serial.Serial('/dev/ttyUSB0', 115200, timeout=1)

def receive():
    while True:
        data = ser.readline().decode('utf-8', errors='replace').strip()
        if data:
            print(f'\nReceived: {data}')

threading.Thread(target=receive, daemon=True).start()

try:
    while True:
        msg = "input('Send: ')"
        ser.write((msg + '\n').encode('utf-8'))
except KeyboardInterrupt:
    pass
finally:
    ser.close()