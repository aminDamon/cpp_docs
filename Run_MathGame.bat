@echo off
:: Set up colors and title
title Math Game
:: color F0
cls

:: Welcome banner
echo.
echo                 =============================
echo                      Math Game
echo                 =============================
echo.
echo  Welcome to the Math Game!
echo  Solve math questions, avoid mines, and collect points!
echo.
echo  Input Format:
echo  ---------------------------------------------
echo    Line 1: m n                (board dimensions)
echo    Next m lines: n questions  (math questions for each cell)
echo    Next line: k               (number of mines)
echo    Next k lines: x y          (mine coordinates)
echo    Next line: t               (number of moves)
echo    Next 2t lines:             (move coordinates and your answer)
echo.
echo  Example:
echo  ---------------------------------------------
echo    2 2
echo    OP:2+3  OP:5*2
echo    OP:10-4  OP:8/2
echo    1
echo    1 1
echo    2
echo    0 0
echo    5
echo    1 0
echo    6
echo.
echo  ---------------------------------------------
echo  Now type your input below. When finished, press Ctrl+Z then Enter.
echo  ---------------------------------------------
echo.
final.exe
echo.
echo  =============================
echo      Thank you for playing!
echo  =============================
echo.
echo  Press any key to close this window...
pause >nul
