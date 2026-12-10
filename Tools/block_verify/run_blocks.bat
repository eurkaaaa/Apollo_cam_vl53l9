@echo off
rem 由 gen_block_gdb.py 生成：逐 block 上板抓取（一条命令）
rem 两种执行方式：
rem   [1] 已在 STM32CubeIDE 调试会话中：在 Debugger Console 里执行
rem       source D:\STM32\STM32CubeIDE\Apollo_2\Tools\block_verify\block_dump.gdb
rem       continue
rem   [2] 独立命令行：先启动 ST-LINK_gdbserver（见同目录 run_server.bat），
rem       再运行本 bat 连 61234 端口自动抓取。
setlocal
set GDB="E:\STM32CubeCLT_1.21.0\GNU-tools-for-STM32\bin\arm-none-eabi-gdb.exe"
set ELF="D:\STM32\STM32CubeIDE\Apollo_2\STM32CubeIDE\Appli\Debug\Apollo_2_Appli.elf"
set SCRIPT="D:\STM32\STM32CubeIDE\Apollo_2\Tools\block_verify\block_dump.gdb"

echo [0/2] 探测 61234 端口是否有 gdbserver...
powershell -NoProfile -Command "(Test-NetConnection -ComputerName 127.0.0.1 -Port 61234 -InformationLevel Quiet -WarningAction SilentlyContinue)" > "%TEMP%\bv_port.txt" 2>nul
set /p PORT_OK=<"%TEMP%\bv_port.txt"
if /I "%PORT_OK%"=="True" goto :HAS_SERVER

echo.
echo [!] 未检测到 gdbserver。请二选一：
echo     A) 先双击 run_server.bat 启动 ST-LINK gdbserver，再重跑本脚本
echo     B) 在 STM32CubeIDE 已暂停的 Debugger Console 里手动执行：
echo        source D:\STM32\STM32CubeIDE\Apollo_2\Tools\block_verify\block_dump.gdb
echo        continue
echo.
goto :END

:HAS_SERVER
echo [1/2] 连接 gdbserver :61234，载入 ELF 与 dump 脚本...
%GDB% -q -batch -ex "file %ELF%" -ex "target remote 127.0.0.1:61234" -ex "source %SCRIPT%" -ex "continue"
echo [2/2] 抓取完成，输出在 D:\STM32\STM32CubeIDE\Apollo_2\Tools\block_verify\dumps
echo        下一步运行 verify_runner.bat 做逐块分析

:END
pause
