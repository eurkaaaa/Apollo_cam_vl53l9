@echo off
rem 逐 block 分析：板端 dump vs ONNX 参考，输出 report/report.md|json|csv
set PY="D:\pystudy\pystudy\senior\venv\Scripts\python.exe"
if not exist %PY% (echo [!] 找不到 Python: %PY% & pause & exit /b 1)
cd /d D:\STM32\STM32CubeIDE\Apollo_2\Tools\block_verify
%PY% verify_blocks.py --top 0
echo.
echo 报告: D:\STM32\STM32CubeIDE\Apollo_2\Tools\block_verify\report\report.md
pause
