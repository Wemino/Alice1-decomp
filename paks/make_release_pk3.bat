@echo off

set folders_to_compress=pak6_fixes pak7_extra loc\DEU\base_g_fixes loc\ESN\base_s_fixes loc\FRA\base_f_fixes loc\INT\base_e_fixes
set seven_zip="%ProgramFiles%\7-Zip\7z.exe"

cd /d "%~dp0"

if not exist %seven_zip% (
    echo 7-Zip was not found at %seven_zip%
    pause
    exit /b 1
)

set missing=0
call :check pak6_fixes\a_button_xbox.tga pak6_VorpalFix.pk3 a_button_xbox.tga
call :check pak6_fixes\b_button_xbox.tga pak6_VorpalFix.pk3 b_button_xbox.tga
call :check pak6_fixes\x_button_xbox.tga pak6_VorpalFix.pk3 x_button_xbox.tga
call :check pak6_fixes\y_button_xbox.tga pak6_VorpalFix.pk3 y_button_xbox.tga
call :check pak6_fixes\dpad_xbox.tga pak6_VorpalFix.pk3 dpad_xbox.tga
call :check pak6_fixes\border1_left.tga pak6_VorpalFix.pk3 border1_left.tga
call :check pak6_fixes\gfx\fonts\asrafel.tga pak6_VorpalFix.pk3 gfx/fonts/asrafel.tga
call :check pak7_extra\ui\control\head_1_extra.tga pak7_VorpalFix_menu.pk3 ui/control/head_1_vf.tga
call :check pak7_extra\ui\control\head_2_extra.tga pak7_VorpalFix_menu.pk3 ui/control/head_2_vf.tga
call :check pak7_extra\ui\control\extra_options.tga pak7_VorpalFix_menu.pk3 ui/control/vf_options.tga

if %missing% NEQ 0 (
    echo The images are not part of the source, extract them from the VorpalFix paks.
    pause
    exit /b 1
)

setlocal enabledelayedexpansion

for %%F in (%folders_to_compress%) do (
    set "output_file=%USERPROFILE%\Desktop\base\%%F.pk3"

    for %%D in ("!output_file!") do if not exist "%%~dpD" mkdir "%%~dpD"
    if exist "!output_file!" del "!output_file!"

    echo Compressing %%F to !output_file!...
    %seven_zip% a "!output_file!" "./%%F/*" -tzip -mm=Deflate -mx=9 -mtm- >nul

    if !ERRORLEVEL! NEQ 0 (
        echo Error occurred while compressing %%F
    ) else (
        echo Successfully compressed %%F to !output_file!
    )
)

endlocal
echo All specified folders have been processed.
pause
exit /b

:check
if not exist "%~1" (
    echo Missing %~1, extract %~3 from %~2 of VorpalFix
    set missing=1
)
exit /b
