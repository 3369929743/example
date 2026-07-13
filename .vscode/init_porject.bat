@echo off
:: 确保 cmd 切换到当前批处理文件所在的目录下运行
cd /d "%~dp0"
python init_project.py
pause