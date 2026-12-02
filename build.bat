@echo off
setlocal DisableDelayedExpansion
"%~dp0tools\launch-python.bat" "%~dp0tools\build_project.py" --root "%~dp0." --project jsd.editor --expected 1.3.3 -- %*
