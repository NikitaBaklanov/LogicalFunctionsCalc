@echo off
echo ========================================
echo  ЗАПУСК ПОКРЫТИЯ КОДА ТЕСТАМИ
echo ========================================

echo Преобразование путей в Windows-формат...
set SOURCES_PATH=%cd%\src
set MODULES_PATH=%cd%\build\Debug
set REPORT_PATH=%cd%\build\coverage_report
set TEST_APP=%cd%\build\Debug\test_app.exe

echo.
echo Запуск тестов с анализом покрытия...
OpenCppCoverage ^
    --sources "%SOURCES_PATH%" ^
    --export_type html:"%REPORT_PATH%" ^
    --modules "%MODULES_PATH%" ^
    --cover_children ^
    -- "%TEST_APP%"

echo.
echo ========================================
echo ОТЧЕТ ПОКРЫТИЯ КОДА ТЕСТАМИ СОЗДАН!
echo ========================================
echo Отчет: %REPORT_PATH%\index.html
echo Откройте в браузере для просмотра.
echo.
pause