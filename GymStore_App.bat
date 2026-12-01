@echo off
title Launching GymStore Pro...
cd /d "%~dp0"
start "" pythonw "%~dp0run_qt_app.py"
exit
