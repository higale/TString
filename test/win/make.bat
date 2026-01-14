cls
echo 初始化VsDevCmd ...

call "C:\Program Files\Microsoft Visual Studio\18\Community\Common7\Tools\VsDevCmd.bat"

echo 清理...

nmake /f Makefile clean

echo make...

nmake /f Makefile

pause