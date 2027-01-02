# 构建与测试

从 `airplay2-sender-core/` 执行以下命令。构建需要 CMake/CTest 3.25 以上、Ninja 和 C11 编译器，产物位于忽略的 `out/`。

## Windows

使用原生 MinGW-w64 GCC 13.2.0（Win32 线程、SEH、MSVCRT）。准备静态依赖还需要 Git for Windows 和 Perl，脚本会下载 gettext。

```text
cmake -DOUTPUT_DIR=out/windows-toolchain -P platform/windows/prepare-toolchain.cmake
cmake -DBUILD_DIR=<依赖构建目录> -DTOOLCHAIN_DIR=<mingw64目录> -DARCHIVE_DIR=<下载目录> -P platform/windows/build-native-dependencies.cmake
cmake -DBUILD_DIR=<依赖构建目录> -DTOOLCHAIN_DIR=<mingw64目录> -P platform/windows/verify-native-dependencies.cmake
cmake --preset windows-native -DAIRPLAY2_WINDOWS_DEPENDENCIES=<依赖安装目录>
cmake --build --preset windows-native
ctest --preset windows-native --parallel 4 --output-on-failure
```

依赖构建目录使用无空格且不含 `#` 的绝对路径；安装目录为 `<依赖构建目录>/prefix`，包含 `include/`、`lib/` 和 `native-validation.json`。共享 DLL 使用 `windows-app-dll` 预设，同样可指定 `AIRPLAY2_WINDOWS_DEPENDENCIES`。

中断后用 `-DRESUME=ON` 继续构建。只重建一个库时，传入带引号的参数，例如 `"-DDEPENDENCIES=gpg-error-1.43"`。使用 Git Bash 时设置 `MSYS_NO_PATHCONV=1`。

## Linux

通过 pkg-config 提供 libevent、libsodium、libgcrypt、libgpg-error、libplist、FFmpeg 4.4 和 uuid 的开发文件。

```text
cmake -S . -B out/linux -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build out/linux
sudo ctest --test-dir out/linux --parallel 4 --output-on-failure --no-tests=error
```

完整配对夹具需要 root 权限以绑定本地 PTP 319/320 端口。执行前退出占用这些端口的发送程序。

## 测试

用 `ctest -L` 选择 `unit`、`platform`、`contract` 或 `integration`。本地测试无法测量接收器的实际发声时间。

## Release

```text
cmake --preset windows-app-dll-release -DAIRPLAY2_WINDOWS_DEPENDENCIES=<依赖安装目录>
cmake --build --preset windows-app-dll-release
ctest --preset windows-app-dll-release
```

Linux 使用单独的构建目录并设置 `-DCMAKE_BUILD_TYPE=Release`。发布时保留许可文本和源码版权声明。

调用接口见 [使用指南](usage.md)，版本及模块来源见 [上游来源与同步](upstream.md)。
