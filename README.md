# OBS Record Assistant

一个用 C++ 编写的 OBS Studio 录制辅助插件。第一步是在 OBS 日志中准确记录每段录像的开始与结束，后续再增加快捷键标记。

参考 [OBS 官方模板](https://github.com/obsproject/obs-plugintemplate) 的模块入口和生命周期，使用 GPL-2.0-or-later。项目独立维护，非 OBS 官方产品。

## v0.1.0 · 录制事件日志

只监听事件，不启动录制，不读取视频或音频。当前没有设置窗口或快捷键。使用 [OBS Frontend API](https://docs.obsproject.com/reference-frontend-api) 的 STARTED 和 STOPPED 事件，忽略重复通知和暂停。EXIT 时解除监听，直接卸载时也有兜底清理。

## 构建

使用 Windows x64、Visual Studio 2022 的 C++ 桌面开发组件和 CMake 3.20+。解压 [OBS 31.0.3 源码](https://github.com/obsproject/obs-studio/archive/refs/tags/31.0.3.zip) 到仓库的同级目录。在 VS 开发者 PowerShell 中从仓库根目录执行：

~~~powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 "-DOBS_SOURCE=$((Resolve-Path ../obs-studio-31.0.3).Path)"
cmake --build build --config Release
ctest --test-dir build -C Release -V
~~~

imports 下的两个 DEF 文件列出所需的三个宿主函数，MSVC 据此生成导入库。运行时由 OBS 提供对应 DLL。测试程序使用模拟回调，覆盖重复事件、暂停恢复、连续两次录制、前端退出和直接卸载。

## 真实 OBS 验收

关闭测试实例后，将 build/Release/obs-record-assistant.dll 复制到 [OBS 31.0.3 Windows 便携版](https://github.com/obsproject/obs-studio/releases/tag/31.0.3) 的 obs-plugins/64bit 目录。用 --portable 启动，录制两段测试场景。每次等上一段完全停止后再开始。退出后在 config/obs-studio/logs 最新日志中搜索 [obs-record-assistant]，预期依次出现：

~~~text
loaded
recording started
recording stopped
recording started
recording stopped
unloaded
~~~

本地实测使用隔离的空场景、320×240、10 fps、x264。由独立测试工具发起两次录制，输出两份 MKV，各 25 帧，日志符合上述顺序。首次测试发现仅在模块卸载时移除回调过晚，改在前端退出时注销后警告消失。对照组和插件组退出时均报告 1 条内存泄漏，来源未定位。仅验证了上述环境。
