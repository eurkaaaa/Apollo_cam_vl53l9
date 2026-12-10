@echo off
rem 写入探针分析：比对 probe_*_start/end.bin，判断 SRAM 是否被真实写入
set PY="D:\pystudy\pystudy\senior\venv\Scripts\python.exe"
if not exist %PY% (echo [!] 找不到 Python: %PY% & pause & exit /b 1)
cd /d D:\STM32\STM32CubeIDE\Apollo_2\Tools\block_verify
%PY% probe_compare.py
pause
