@echo off
rem Dump flash weight pool at 0x71000000 and compare it with the generated raw image.
setlocal
set GDB="E:\STM32CubeCLT_1.21.0\GNU-tools-for-STM32\bin\arm-none-eabi-gdb.exe"
set ELF="D:\STM32\STM32CubeIDE\Apollo_2\STM32CubeIDE\Appli\Debug\Apollo_2_Appli.elf"
set SCRIPT="D:\STM32\STM32CubeIDE\Apollo_2\Tools\block_verify\dump_weights.gdb"
set DUMP="D:\STM32\STM32CubeIDE\Apollo_2\Tools\block_verify\dumps\board_weights.bin"
set RAW="D:\STM32\STM32CubeIDE\Apollo_2\network_atonbuf.xSPI2.raw"
set PY="D:\pystudy\pystudy\senior\venv\Scripts\python.exe"

echo [0/2] Check gdbserver on port 61234 ...
powershell -NoProfile -Command "(Test-NetConnection -ComputerName 127.0.0.1 -Port 61234 -InformationLevel Quiet -WarningAction SilentlyContinue)" > "%TEMP%\bv_port.txt" 2>nul
set /p PORT_OK=<"%TEMP%\bv_port.txt"
if /I "%PORT_OK%"=="True" goto HAS_SERVER

echo.
echo [!] gdbserver not found. Start run_server.bat first, or run inside CubeIDE:
echo     source D:\STM32\STM32CubeIDE\Apollo_2\Tools\block_verify\dump_weights.gdb
echo.
goto END

:HAS_SERVER
echo [1/2] Dumping board weights ...
%GDB% -q -batch -ex "file %ELF%" -ex "target remote 127.0.0.1:61234" -ex "source %SCRIPT%"

echo [2/2] Comparing with generated raw ...
%PY% -c "import hashlib,pathlib; a=pathlib.Path(r'D:\STM32\STM32CubeIDE\Apollo_2\Tools\block_verify\dumps\board_weights.bin').read_bytes(); b=pathlib.Path(r'D:\STM32\STM32CubeIDE\Apollo_2\network_atonbuf.xSPI2.raw').read_bytes(); print('size board / raw:',len(a),len(b)); print('sha256 board:',hashlib.sha256(a).hexdigest()); print('sha256 raw  :',hashlib.sha256(b).hexdigest()); print('RESULT:', 'MATCH' if a==b else 'MISMATCH')"

:END
pause
