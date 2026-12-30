# amberUniverse · 星轨

[English](README.md) · [离线模拟器](simulator/AmberCube-Paths.html) · [MIT 许可](LICENSE)

如果记忆能摆在书桌上，它会是什么样子？十二颗像素星体在透明棱镜里缓缓转动。琥珀色虚线勾勒轨道，浅蓝色虚线连接彼此相关的星体。

<p align="center"><img src="simulator/AmberCube-Paths.png" width="480" alt="透明棱镜中的像素星体与虚线星轨模拟图"></p>

这是 [amberMemory](https://github.com/sichenli129/amberMemory) 的独立可视化配套项目。初版使用虚构数据，可离线运行，不读取个人记忆，也不发送网络请求。上图是模拟效果，尚未完成实机测试。

## 先看看星空

1. [下载源码 ZIP](https://github.com/sichenli129/amberUniverse/archive/refs/heads/main.zip)，解压后用浏览器打开 `simulator/AmberCube-Paths.html`。
2. 点击 **Pause** 暂停旋转，分别开关 **Orbits**（轨道）和 **Links**（关联线），在同一帧比较四种效果。
3. 拖动棱镜改变视角，调节环境光和亮度。切换 **Raw TFT** 查看屏幕原图，回到 **Prism** 查看反射效果。还可以重播星体诞生动画。

棱镜通过单块屏幕的反射形成悬浮感。模拟器把黑色区域处理为透明，实物可能受到背光影响。

## 设备和应用

[AmberCube](firmware/main/cube.c) 管理屏幕、串口和应用切换。[AmberUniverse](firmware/main/universe.c) 是其中一个内置应用，通过 [CubeApp 接口](firmware/main/app.h) 绘制画面。目前添加其他应用需要重新编译主程序。

## 编译固件

在 ESP-IDF 5.5.4 环境中，从新下载的项目根目录执行以下命令。

```sh
cd firmware
idf.py set-target esp32s3
idf.py build
```

仓库已包含生成的像素素材。修改模拟器中的星体数据或像素图案后，在 `firmware/` 中执行 `node assets.cjs` 再重新编译。生成器会执行本地模拟器中的部分代码，请使用可信源码。

目标开发板为 ESP32-S3 N16R8。暂按 240 × 240 ST7789 屏幕、RGB 色序、反色开启和零偏移配置。SPI 引脚为 SCLK 12、MOSI 11、RESET 10、DC 9、CS 8。Clang 编译产物已通过 esptool 镜像校验，实际屏幕型号、接线和棱镜朝向仍需核实。

**烧录会替换设备上的主程序。** 请先备份并验证原厂固件。此版本尚未在实机上烧录或测试。

UART0 波特率为 115200。按 `1` 启动，`0` 退出，`p` 暂停，`o` 切换轨道，`l` 切换关联线，`b` 重播星体诞生。
