<!--
 * @Author        陈佳辉 1946847867@qq.com
 * @Date          2025-12-09 14:18:22
 * @LastEditTime  2025-12-09 14:30:08
 * @Description   
 * 
-->
# Yuru Conductor Music Box

## 系统概览
- 指挥棒 + 彩色贴纸：提供视觉锚点，摄像头追踪位置和速度并映射为音符。
- IMU (MPU6050) + 穿戴式盒子：检测腿部踏步/抬腿等动作，由 ESP8266 通过 Wi-Fi 将姿态数据推送到主控。
- Sony Spresense 主控：多核协同执行视觉识别、动作融合、音频合成，并驱动 Audio/SD 子系统和 TTF LCD。
- 音频输出链路：DSP 生成的音符经 SDSink/SD Src 模块输出到耳机或扬声器。

| 内容 | 预览 |
| --- | --- |
| PCB | ![Architecture](media/images/architecture_sketch.png) |
| 组装后 | ![Scene Sketch](media/images/image.png) |
| 组装前 | ![Scene Alt](media/images/image2.png) |
| 架构示意 | ![Heat Map](media/images/热点示意.png) |

## 方案实施步骤
1. **硬件准备**：按照 `hardware/cad` 中的 SolidWorks/STL 模型 3D 打印主控盒和 IMU 佩戴盒；为指挥棒贴色块；装配摄像头、LCD、音频等外设。
2. **视觉识别**：使用 Sony Neural Network Console 训练色块检测 DNN，在 `firmware/spresense/semaseg_camera` 中实时推理，得到 CamImg 中的轨迹速度向量并映射音调。
3. **动作识别**：`firmware/imu-node/mpu6050_basic` 负责读取 MPU6050，滤波并提取特征；`firmware/esp8266/sony_udp_bridge` 通过 UDP/Wi-Fi 上传至 Spresense；腿部动作与打击乐节奏做映射。
4. **音频生成**：`firmware/spresense/yuru_player_core` 与 `sony_player_multicore` 将视觉/动作事件翻译为乐句，结合 Yuru 音乐库和 `assets/audio` 中的样本，经 Spresense Audio 子系统播放。
5. **系统集成**：摄像头与 IMU 在主控多核环境中同步；ESP8266 Wi-Fi 和板间 UART 保证实时数据；在 `legacy/sony_car` 和 `legacy/archive` 可查历史验证代码。
6. **设计与制造**：`hardware/cad` 下的模型考虑了固定、佩戴舒适度以及传感器开孔，可直接交给 3D 打印与加工。

## 仓库结构
```
├─assets/audio           # 样本、PKF 以及钢琴 wav 资源
├─docs                   # 研究文档、表单与演示稿
├─firmware               # 所有可编译固件（Spresense / ESP8266 / IMU）
│  ├─spresense           # 多个主控应用，含多核版本
│  ├─esp8266             # Wi-Fi 网桥与 UDP 客户端
│  └─imu-node            # MPU6050 采集节点
├─hardware/cad           # SolidWorks / STL 外壳模型
├─legacy/archive         # 原始 Arduino 归档，保留历史参考
├─legacy/sony_car        # Sony_Car 旧工程及其 VSCode 配置
├─media/images           # 架构草图与示意图
└─scripts/build.ps1      # 统一构建脚本
```

## 固件目标
| 位置 | 说明 |
| --- | --- |
| `firmware/spresense/semaseg_camera` | 视觉 DNN 推理与轨迹提取。
| `firmware/spresense/yuru_player_core` | 音乐盒主核，包含 `yinfu.h` 的音阶映射。
| `firmware/spresense/sony_player_multicore` | 分为 `main/`, `player_subcore/`, `semaseg_camera/`，示例多核协作。
| `firmware/esp8266/sony_udp_bridge` | ESP8266 UDP 桥，负责将 IMU 数据送到 Spresense。
| `firmware/esp8266/wifi_udp_client` | Wi-Fi UDP 测试 & 服务器脚本 (Python/Ruby)。
| `firmware/imu-node/mpu6050_basic` | MPU6050 基础读取示例，适合作为腿部动作采集固件。

## 构建与依赖管理
1. 安装 [`arduino-cli`](https://arduino.github.io/arduino-cli/latest/installation/) 并初始化：
   ```powershell
   arduino-cli config init
   arduino-cli core update-index
   arduino-cli core install SPRESENSE:spresense
   arduino-cli core install esp8266:esp8266
   arduino-cli core install arduino:avr
   ```
2. 设置可选 FQBN 环境变量（若与默认不同）：
   ```powershell
   $env:SPRESENSE_FQBN="SPRESENSE:spresense"
   $env:SPRESENSE_SUB_FQBN="SPRESENSE:spresense"
   $env:ESP8266_FQBN="esp8266:esp8266:nodemcuv2"
   $env:IMU_FQBN="arduino:avr:nano"
   ```
3. 运行统一脚本（默认会编译全部目标，可用 `-Skip*` 开关）：
   ```powershell
   pwsh scripts/build.ps1
   pwsh scripts/build.ps1 -SkipEsp8266   # 只编译 Spresense 与 IMU
   pwsh scripts/build.ps1 -ArduinoCli "C:\Tools\arduino-cli.exe"
   ```

脚本在 PowerShell 5.1+ 下工作，会依次调用 `arduino-cli compile --fqbn ...` 并在失败时立即停止。

## 文档与素材
- `docs/research`：Spresense 技术汇总与音乐开发文档。
- `docs/presentations`：项目路演幻灯，如 `[A05]跃动音符.pptx`。
- `docs/forms`、`docs/notes`：报名/评审表与随记。
- `media/images`：结构草图，可直接嵌入报告。
- `hardware/cad`：IMU 盒、主控盒子 STL/SLDPRT。
- `assets/audio`：通用音色（`cat.wav`）与钢琴音阶 (40~51.wav)。

## 后续建议
1. 在 `firmware/spresense/semaseg_camera` 中加入 DNN 权重与模型转换脚本，避免手动复制。
2. 为 IMU 节点增加 Kalman/互补滤波与动作标签输出，简化主控解码。
3. 将 `legacy/archive` 中仍有价值的代码逐步迁移或删除，保持主树干净。
4. 在 `docs` 中补充测试记录与性能指标，便于后续评审与量产调优。
