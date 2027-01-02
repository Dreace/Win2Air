# 构建 Win2Air

安装 Visual Studio 2026 的“使用 C++ 的桌面开发”工作负载、MSVC v145、C++ CMake 工具、Windows SDK 26100 和 .NET 10 SDK。按[发送器构建说明](../../airplay2-sender-core/docs/build.md#windows)准备 MinGW 和静态依赖，将 `WIN2AIR_DEPENDENCY_PREFIX` 设为依赖安装目录。

## 本地开发

打开 `win2air-app/Win2Air.sln`，还原 NuGet 包，选择 `Debug | x64`，将 `Win2Air` 设为启动项目，按 F5。

也可以在 Visual Studio 开发者终端中从仓库根目录执行以下命令，生成 `win2air-app/out/bin/Debug/Win2Air.exe`。

```powershell
msbuild win2air-app/Win2Air.sln /restore /m /p:Configuration=Debug /p:Platform=x64
```

运行离线测试前，先退出正在占用 UDP 319 和 320 端口的程序。在仓库根目录构建发送器测试 DLL 并运行测试。

```powershell
cmake -P win2air-app/scripts/build-sender.cmake
cmake -P win2air-app/tests/run-offline.cmake
```

## 构建商店包

在仓库根目录的 `.env` 中设置 `MSSTORE_PACKAGE_NAME`、`MSSTORE_PUBLISHER` 和 `MSSTORE_PUBLISHER_DISPLAY_NAME`。

```powershell
git submodule update --init --recursive
./build-tools/scripts/build_windows.ps1 -Config .build-tools.env
```

生成的 `win2air-app/out/msix/Release/Win2Air.msix` 不会自动上传。
