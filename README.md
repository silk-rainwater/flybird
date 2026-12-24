# FlyBird 1.0
使用 Qt 6.10.0 MinGW 64 位命令行、GCC 13.1、Qt Multimedia、Qt Test 与 PowerShell 7。建议在短英文路径解压。
在源文件所在目录依次运行以下命令。安装程序打包前请确保上一级 dist 是本次构建专用的空目录。
```powershell
qmake FlyBird.pro
mingw32-make -j2
New-Item -ItemType Directory -Force ../dist
Copy-Item FlyBird.exe ../dist
windeployqt --release --no-translations --no-opengl-sw --no-system-d3d-compiler ../dist/FlyBird.exe
./package.ps1
Set-Location tests
qmake tests.pro
mingw32-make -j2
./TestBird.exe
```
安装程序通过 Win32 资源嵌入 dist 文件。命令行 --verify 仅解包到当前目录下新的 install-test 文件夹。游戏使用 QStandardPaths::AppConfigLocation 保存 save.dat。存档标记 FLYBIRD，格式 1，记录版本 1.0。普通档默认，音效 70，音乐 35。难度参数见 src/config.h。图像来自用户提供的 flyBrid 工程，音频为本次合成。

## 测试与交付
本次构建使用 Qt 6.10.0、MinGW GCC 13.1.0、qmake 3.1 和 C++17。测试工程在 tests 目录下构建。QtTest.log 中扣除 5 组初始化和清理步骤，实际执行 22 条单元测试、4 条集成测试，共 26 条，全部通过。
安装验证.txt 对应独立启动及待机观测。性能采样.csv 记录 60.32 秒的静音自动飞行与重开，共 19 局，首个采样区间含初始化，后续 59 个区间用于统计稳定帧率。两组 CPU 数据对应不同运行状态。Multimedia.log 为解码器输出。
