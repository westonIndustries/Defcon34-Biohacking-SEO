# ☣️ DEF CON 34 Biohacking SAO Badge - ESP32 Starter Kit

This repository serves as a hardware development starter kit for developing, testing, and customizing the **Texas Instruments LP55231** 9-channel LED driver found on the **DEF CON 34 Biohacking Simple Add-On (SAO)**. 

Using an **ESP32 DevKitC** (ESP32-D0WD-V3) as your host microcontroller, this kit demonstrates how to interface with the badge via raw I2C communications. The included starter code features a biomimetic logarithmic "respiratory breathing" cycle across all 9 LED nodes, creating a smooth, organic pulsing effect ideal for badge customization.

---

## ⚡ The SAO Hardware Framework

The DEF CON SAO V1.69bis standard uses an open I2C bus to connect host badges to hardware peripherals. By hooking your ESP32 up to the target SAO header, you can communicate directly with the slave chip (`0x32`), configure its startup registers, and program custom brightness levels.

### Pinout Configurations & Diagrams

The SAO V1.69bis uses a standard 2x3 female socket header on the peripheral side and a male pin layout on the badge/host controller side.

#### 1. Standard SAO Header Layout
Looking directly at the front of the male pin header (or the top view of the socket), the pin layout is standardized as follows:

```mermaid
matrix
    [3.3V (VCC)] [SDA (I2C)] [GPIO 1]
    [GND (VSS)]  [SCL (I2C)] [GPIO 2]
```

#### 2. Physical Intercept Schematic
Your ESP32 board skips the physical label `D3` (as that layout traces straight to the hardware serial RX0 pin). Use standard jumper wires to bridge your dev board to the SAO hardware header using this schematic mapping:

```mermaid
graph LR
    subgraph ESP32 DevKitC
        3V3[Pin 3V3 / 3.3V]
        GND_E[Pin GND]
        D21[Pin D21 / SDA]
        D22[Pin D22 / SCL]
        D2[Pin D2 / GPIO 2]
        D4[Pin D4 / GPIO 4]
    end

    subgraph SAO V1.69bis Connector
        VCC[Pin 1: VCC 3.3V]
        GND_S[Pin 2: GND]
        SDA[Pin 3: SDA]
        SCL[Pin 4: SCL]
        GP1[Pin 5: GPIO 1]
        GP2[Pin 6: GPIO 2]
    end

    3V3 -->|Power| VCC
    GND_E -->|Ground| GND_S
    D21 -->|I2C Data| SDA
    D22 -->|I2C Clock| SCL
    D2 -.->|Optional Enable 1| GP1
    D4 -.->|Optional Enable 2| GP2

    style 3V3 fill:#ff9999,stroke:#333,stroke-width:2px
    style VCC fill:#ff9999,stroke:#333,stroke-width:2px
    style GND_E fill:#cccccc,stroke:#333,stroke-width:2px
    style GND_S fill:#cccccc,stroke:#333,stroke-width:2px
```

⚠️ **HARDWARE SAFETY NOTICE:** Carefully verify your VCC and GND connections before powering on your devices. Swapping Pin 1 and Pin 2 will cause an immediate short circuit across your ESP32's power regulation rails.

---

## 💾 Uploading the Starter Code

1. **Install the IDE**: Download and install the latest stable compilation engine of the Arduino IDE.
2. **Add ESP32 Platform Support**:
   * Navigate to **File** > **Preferences**.
   * Insert the official Espressif package index URL into the *Additional Boards Manager URLs* box.
   * Open **Tools** > **Board** > **Boards Manager**, search for `esp32`, and install the framework.
3. **Select Your Target Board**:
   * Navigate to **Tools** > **Board** > **ESP32 Arduino**.
   * Choose **ESP32 Dev Module**. This configuration automatically sets up Pin 21 (SDA) and Pin 22 (SCL) as your hardware I2C channels.
4. **Compile and Flash**:
   * Attach your ESP32 board to your computer using a data-capable USB cable.
   * Select the appropriate interface port under **Tools** > **Port**.
   * Click the **Upload** arrow button to build and push the sketch to your board.
   * Open the Serial Monitor set at **115200 baud** to track device diagnostics.

---

## 📑 Hardware & Datasheet Reference

* **Silicon Datasheet**: Review the official [Texas Instruments LP55231 Product Folder](https://ti.com) or download the full [LP55231 PDF Datasheet](https://ti.com) to explore detailed register blocks, investigate internal microcode execution engines, or adjust maximum channel drive thresholds.

---

## 🔗 Open-Source Community Development Examples

If you want to study alternative implementation styles or expand this kit into a full software library, check out these community resources:

* **Hardware Breakdown**: Review the [SparkFun LP55231 Hookup Guide](https://sparkfun.com) for basic schematic tracking.
* **Reference Driver Implementations**: Check out the [SparkFun LP55231 GitHub Repository](https://github.com) to dissect their pattern structure logic.
* **Low-Level Register Registries**: Audit the [Kris Winer LP55231 Wearable Driver](https://github.com) for alternative device power profiles.
* **Direct Script Engines**: Analyze the [Jonathan Pereira LP55231 Layout Repository](https://github.com) to learn how to load standalone execution patterns into the chip's internal RAM banks.
