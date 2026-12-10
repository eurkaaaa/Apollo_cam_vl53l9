@echo off
rem 启动 ST-LINK gdbserver，监听 61234（与 CubeIDE launch 一致）
set SERVER="E:\STM32CubeCLT_1.21.0\STLink-gdb-server\bin\ST-LINK_gdbserver.exe"
if not exist %SERVER% (echo [!] 找不到 gdbserver: %SERVER% & pause & exit /b 1)
echo 启动 gdbserver ...（保持此窗口打开；抓取完后关掉）
%SERVER% -p 61234 -cp "ST-LINK_gdbserver_config.txt" -d -r -s 0
pause
