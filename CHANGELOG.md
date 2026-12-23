# Changelog

本项目遵循 Semantic Versioning。

## [1.0.1] - 2026-12-23

### Changed

- 调整 README 中关于时间和原工程来源的措辞，统一项目对外口径。
- 重新生成 Windows x64 发布包；功能与 1.0.0 一致。

## [1.0.0] - 2026-12-23

### Added

- 首个公开版本：完整的 SDL2 竖版飞机大战源码与 Visual Studio 2022 工程。
- Windows x64 预编译版 `bin/PlaneWar.exe`（MinGW-w64 构建，静态链接 libgcc/libstdc++/libwinpthread，仅依赖 SDL2.dll）。
- `build-mingw.bat` 一键构建脚本。
- `third_party/SDL2-2.30.3-mingw`：MinGW-w64 可用的 SDL2 头文件与导入库。
- 完善的 README、项目结构说明和关键代码索引。

### Notes

- 预编译版本适用于 Windows 10/11 x64。
- 如需使用 Visual Studio 2022 构建，请打开 `PlaneWar.sln` 并选择 x64 平台。
