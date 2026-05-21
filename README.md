# rounddisplay-real-app

基于 Seeed XIAO ESP32S3 Round Display 的真实项目最小骨架。

## 目录

- `src/main.cpp`: 业务入口和示例首页
- `lib/round_display_port`: 可复用的圆屏端口层，封装 TFT、触摸和 LVGL 初始化
- `tft_user_setup.h`: 项目本地的 `TFT_eSPI` 屏幕配置
- `platformio.ini`: 已验证的 PlatformIO 依赖与编译参数

## 设计思路

- 调试基座和真实项目解耦
- 端口层单独沉淀，业务代码只依赖 `round_display_port`
- 后续可以直接在 `src/` 下增加 `app/`、`screens/`、`services/` 等目录

## 常用命令

```bash
python3 -m platformio run -e seeed_xiao_esp32s3
python3 -m platformio run -e seeed_xiao_esp32s3 -t upload --upload-port /dev/cu.usbmodem1101
```
