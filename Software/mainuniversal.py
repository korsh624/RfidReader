import serial
import serial.tools.list_ports
import time
import pyautogui


def find_serial_ports():
    """Вернёт список доступных COM-портов"""
    ports = serial.tools.list_ports.comports()
    return [p.device for p in ports]


print("Поиск доступных COM-портов...")

ports = find_serial_ports()
if not ports:
    print("❌ COM-порты не найдены.")
    exit()

print(f"Найдены порты: {ports}")

connections = []
for port in ports:
    try:
        ser = serial.Serial(port, 115200, timeout=1)
        time.sleep(2)  # пауза для инициализации
        connections.append(ser)
        print(f"✅ Открыл {port}")
    except Exception as e:
        print(f"⚠️ Не удалось открыть {port}: {e}")

if not connections:
    print("❌ Не удалось открыть ни один порт.")
    exit()

print("Слушаю все открытые COM-порты...")

try:
    while True:
        for ser in connections:
            if ser.in_waiting > 0:
                data = ser.readline().decode(errors="ignore").strip()
                if data:
                    print(f"[{ser.port}] {data}")
                    pyautogui.typewrite(data)
                    # Если нужно — включи Enter:
                    # pyautogui.press("enter")

except KeyboardInterrupt:
    print("Остановлено пользователем.")
finally:
    for ser in connections:
        ser.close()
