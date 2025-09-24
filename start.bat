@echo off
REM Активация виртуального окружения
call .venv\Scripts\activate.bat
REM Запуск скрипта
Software\mainuniversal.py
REM Чтобы окно не закрылось после завершения
pause