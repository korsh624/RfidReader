import serial
import time
import pyautogui

# Укажи свой COM-порт и скорость обмена
# Например: COM3 для Windows или /dev/ttyUSB0 для Linux
ser = serial.Serial('COM10', 115200, timeout=1)
time.sleep(2)  # небольшая пауза для инициализации

print("Слушаю COM-порт и печатаю в активное окно...")

try:
    while True:
        if ser.in_waiting > 0:
            # Читаем строку
            data = ser.readline().decode(errors="ignore").strip()
            if data:
                print(f"Получено: {data}")
                # Печатаем её как клавиатура
                pyautogui.typewrite(data)
                # Если нужно имитировать Enter после каждой строки — раскомментируй
                # pyautogui.press("enter")

except KeyboardInterrupt:
    print("Остановлено пользователем.")
finally:
    ser.close()
