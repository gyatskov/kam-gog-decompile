@echo off
call "%~dp0vc6pp_env.bat"
cl.exe /c /Od /Fo%2 %1
py "%~dp0tools\match.py" %2 %3
