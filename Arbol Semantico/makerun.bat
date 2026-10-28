@echo off
cd /d "%~dp0"
g++ -std=c++17 -Wall -finput-charset=UTF-8 -fexec-charset=UTF-8 src\main.cpp -lsfml-graphics -lsfml-window -lsfml-system -o arbol_semantico.exe
if exist arbol_semantico.exe (
    echo Compilado correctamente.
    arbol_semantico.exe
) else (
    echo Error: no se pudo compilar.
    exit /b 1
)
