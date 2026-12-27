# Wi-Fi Human Movement Detection Using ESP32 CSI

> A device-free human movement detection system using Wi-Fi Channel State Information (CSI).

## 1. Project Overview

This project explores the use of ordinary Wi-Fi signals to detect human movement without requiring cameras, PIR sensors, wearable devices or dedicated motion sensors.

The system uses an ESP32-WROOM-32 to collect Channel State Information (CSI) from received Wi-Fi packets. Changes in the wireless channel are analyzed to identify movement in the surrounding environment.

Human movement affects wireless propagation through reflection, scattering, absorption and multipath effects. These changes can be observed in CSI measurements.

The collected measurements are transferred to a laptop for signal processing, visualization and movement detection.

### Primary Objective

Develop a low-cost Wi-Fi sensing prototype capable of detecting human movement using an ESP32 and software-based signal processing.

### Project Approach

- Use an existing Wi-Fi router as the wireless access point.
- Use ESP32 as the CSI receiver.
- Use a laptop for firmware development, data collection and processing.
- Analyze CSI variations to distinguish stationary and moving environments.

---

## 2. Hardware Requirements

| Component | Quantity | Purpose |
|---|---:|---|
| ESP32-WROOM-32 | 1 | Wi-Fi CSI receiver |
| Laptop | 1 | Development and data processing |
| 2.4 GHz Wi-Fi router | 1 | Wireless access point and packet source |
| USB data cable | 1 | ESP32 programming, power and serial communication |

### Additional Electronics

No external resistors, capacitors, sensors, breadboards or additional Wi-Fi modules are required for the initial prototype.

---

## 3. Software and Development Environment

| Software / Technology | Purpose |
|---|---|
| Visual Studio Code | Development environment |
| PlatformIO | Project management, compilation and flashing |
| ESP-IDF | ESP32 firmware framework |
| C/C++ | Embedded firmware development |
| Python | CSI data processing |
| NumPy | Numerical computation |
| SciPy | Signal filtering and processing |
| Matplotlib | Signal visualization |

### Firmware Framework

PlatformIO is used as the development environment with the native ESP-IDF framework.

The project uses ESP-IDF rather than Arduino because it provides direct access to the ESP32 Wi-Fi CSI APIs.

---

## 4. System Architecture

### Hardware Architecture

```mermaid
flowchart TD
    A[Wi-Fi Router - Access Point]
    B[Wireless Propagation Environment]
    C[ESP32-WROOM-32 - CSI Receiver]
    D[Laptop]
    E[Python Signal Processing]
    F[Movement Detection]

    A --> B
    B --> C
    C -->|USB Serial| D
    D --> E
    E --> F
    H[Human Movement] -.->|Changes wireless propagation| B
```

### System Operation

1. The Wi-Fi router provides a 2.4 GHz wireless network.
2. The ESP32 connects to the network in Station mode.
3. The ESP32 receives supported Wi-Fi packets.
4. CSI information is extracted from eligible received packets.
5. CSI measurements are transferred to the laptop through USB serial.
6. Python processes the measurements.
7. Signal variations are analyzed to identify movement.

**Important:** CSI collection depends on the type of received packets and their available channel information. Ordinary Wi-Fi connectivity alone does not guarantee a useful CSI dataset.

---

## 5. Working Principle

### 5.1 Wi-Fi Signal Propagation

Wireless signals can reach a receiver through multiple paths.

These paths are created by reflections from walls, furniture, people and other objects.

When a person moves, the propagation paths and resulting received signal characteristics change.

### 5.2 RSSI – Received Signal Strength Indicator

RSSI represents the approximate received Wi-Fi signal strength.

Example:

```text
-45 dBm
-48 dBm
-52 dBm
-47 dBm
```

RSSI provides a relatively simple measurement of received signal strength.

### 5.3 CSI – Channel State Information

CSI provides richer information about the wireless channel across multiple OFDM subcarriers.

For an individual subcarrier:

\[
H_k = |H_k|e^{j\phi_k}
\]

Where:

- \(H_k\): Complex channel response.
- \(|H_k|\): Channel amplitude.
- \(\phi_k\): Channel phase.
- \(k\): Subcarrier index.

Changes in amplitude and phase can indicate changes in the wireless propagation environment.

### 5.4 Why CSI Instead of RSSI?

| RSSI | CSI |
|---|---|
| Single approximate signal-strength value | Multiple channel measurements |
| Less detailed information | Richer channel information |
| Useful for basic signal monitoring | Useful for detailed wireless sensing |
| Limited spatial-frequency information | Subcarrier-level information |

---

## 6. Wireless Networking Concepts

### Infrastructure Mode

The router operates as an Access Point (AP), while the ESP32 operates as a Station (STA).

```mermaid
flowchart LR
    A[Router - AP] <-->|Wi-Fi| B[ESP32 - STA]
    B <-->|USB Serial| C[Laptop]
```

### Important Terminology

| Term | Meaning |
|---|---|
| AP | Access Point |
| STA | Wi-Fi Station |
| SSID | Wireless network name |
| BSSID | MAC address identifying an access point |
| RSSI | Received Signal Strength Indicator |
| CSI | Channel State Information |
| OFDM | Orthogonal Frequency Division Multiplexing |
| Subcarrier | Individual frequency component in an OFDM channel |
| Multipath | Multiple propagation paths of a wireless signal |

### Internet Connectivity

Internet access is not required.

The router is used for local wireless communication between network devices.

---

## 7. Experimental Network Configuration

### Router Information

| Parameter | Current Configuration |
|---|---|
| Manufacturer | NetLink |
| Model | HG323RGW |
| Device type | GPON/EPON ONT |
| Wireless band | 2.4 GHz |
| Wireless standard | 802.11n |
| Channel | 5 |
| Centre frequency | 2432 MHz |
| Authentication | WPA2-Personal |
| Encryption | CCMP |
| Internet requirement | Not required |

### ESP32 Information

| Parameter | Configuration |
|---|---|
| Module | ESP32-WROOM-32 |
| Development board | ESP32 DevKit compatible |
| USB-UART | Silicon Labs CP210x |
| Serial port | COM5 |
| Initial baud rate | 115200 |
| Firmware framework | ESP-IDF |

### Experimental Conditions

- Keep the router on a fixed Wi-Fi channel during experiments.
- Keep router and ESP32 positions fixed during baseline measurements.
- Collect data in stationary and moving conditions.
- Maintain consistent experimental conditions when comparing datasets.
- Avoid changing the wireless environment unnecessarily.

---

## 8. Project Directory Structure

```text
WiFi-Human-Sensing/
│
├── README.md
│
├── receiver/
│   ├── platformio.ini
│   │
│   └── src/
│       └── main.cpp
│
└── python/
    ├── requirements.txt
    ├── receiver.py
    ├── processing.py
    └── visualization.py
```

### Directory Responsibilities

**receiver/**

Contains the ESP32 firmware responsible for Wi-Fi initialization, CSI configuration, packet reception and serial data transmission.

**python/**

Contains laptop-side software for collecting, processing and visualizing CSI measurements.

**README.md**

Contains project objectives, architecture, technical concepts, experimental configuration and development progress.

---

## 9. ESP32 Firmware Architecture

The firmware will use native ESP-IDF Wi-Fi APIs.

### Important CSI APIs

| API | Function |
|---|---|
| `esp_wifi_set_csi_rx_cb()` | Registers the CSI reception callback |
| `esp_wifi_set_csi_config()` | Configures CSI collection |
| `esp_wifi_set_csi()` | Enables or disables CSI collection |

### Firmware Processing Flow

```mermaid
flowchart TD
    A[ESP32 Boot] --> B[Initialize NVS]
    B --> C[Initialize Network Interface]
    C --> D[Initialize Wi-Fi]
    D --> E[Configure Station Mode]
    E --> F[Connect to Router]
    F --> G[Configure CSI]
    G --> H[Register CSI Callback]
    H --> I[Enable CSI]
    I --> J[Receive Wi-Fi Packets]
    J --> K[Extract CSI Measurements]
    K --> L[Transfer Data Through USB Serial]
```

The CSI callback should remain lightweight. Data processing and serial transmission should be handled outside the Wi-Fi callback using an appropriate FreeRTOS queue or buffer.

---

## 10. Signal Processing Architecture

The laptop will process the CSI measurements received from the ESP32.

### Processing Pipeline

```mermaid
flowchart TD
    A[Raw CSI Data] --> B[Data Parsing]
    B --> C[Amplitude Extraction]
    C --> D[Noise Filtering]
    D --> E[Feature Extraction]
    E --> F[Movement Analysis]
    F --> G[Detection Result]
    G --> H[Visualization]
```

### Planned Signal Features

| Feature | Purpose |
|---|---|
| Amplitude | Measure channel magnitude |
| Phase | Analyze phase variations |
| Variance | Measure signal fluctuations |
| Standard deviation | Quantify signal variation |
| Moving average | Smooth short-term fluctuations |
| FFT | Analyze frequency-domain activity |

These features will be evaluated experimentally rather than assuming that any one feature reliably identifies human movement.

---

## 11. Development Roadmap

### Phase 1 – Hardware and Firmware Initialization

- [x] Identify ESP32-WROOM-32.
- [x] Identify Wi-Fi router.
- [x] Verify 2.4 GHz network.
- [x] Identify Wi-Fi channel.
- [x] Identify ESP32 serial port.
- [x] Create PlatformIO receiver project.
- [ ] Compile initial firmware.
- [ ] Flash firmware.
- [ ] Verify serial communication.

### Phase 2 – Wi-Fi Communication

- [ ] Initialize ESP32 Wi-Fi.
- [ ] Configure Station mode.
- [ ] Connect ESP32 to the router.
- [ ] Verify IP address.
- [ ] Understand packet transmission and reception.

### Phase 3 – CSI Collection

- [ ] Configure CSI reception.
- [ ] Register CSI callback.
- [ ] Enable CSI collection.
- [ ] Receive CSI measurements.
- [ ] Verify CSI output.
- [ ] Transfer CSI data to laptop.

### Phase 4 – Python Integration

- [ ] Implement serial data reader.
- [ ] Parse CSI measurements.
- [ ] Save experimental datasets.
- [ ] Visualize amplitude variations.
- [ ] Apply signal filtering.

### Phase 5 – Movement Detection

- [ ] Collect stationary baseline data.
- [ ] Collect human movement data.
- [ ] Compare signal variations.
- [ ] Develop detection features.
- [ ] Implement movement classification.
- [ ] Evaluate false positives and detection reliability.

### Phase 6 – Final System

- [ ] Develop live visualization dashboard.
- [ ] Perform repeated experiments.
- [ ] Evaluate detection performance.
- [ ] Document limitations and results.

---

## 12. Experimental Data Collection

Two primary datasets will be collected.

### Dataset A – Stationary Environment

- No intentional human movement.
- Keep router and ESP32 positions fixed.
- Record background CSI variations.
- Observe environmental noise and signal stability.

### Dataset B – Human Movement

- Keep router and ESP32 positions unchanged.
- Introduce controlled human movement.
- Record CSI measurements.
- Compare the resulting measurements against the baseline.

### Experimental Comparison

The objective is to identify signal characteristics that distinguish movement from normal background fluctuations.

---

## 13. Important Technical Considerations

1. CSI does not directly identify humans. It measures wireless channel characteristics.
2. Other moving objects can also affect CSI.
3. Environmental interference can cause signal variations.
4. Router packet availability and supported packet types affect CSI collection.
5. A basic setup may detect movement without reliably determining direction or number of people.
6. Detection accuracy must be established through experiments.
7. ESP32 CSI measurements are not equivalent to full Wi-Fi radar imaging.

---

## 14. Current Project Status

**Current milestone:** Hardware identification and development environment preparation.

| Item | Status |
|---|---|
| ESP32 hardware identified | Complete |
| Router identified | Complete |
| Network configuration identified | Complete |
| PlatformIO project created | Complete |
| Initial firmware | Pending |
| Wi-Fi connection | Pending |
| CSI collection | Pending |
| Python integration | Pending |
| Movement detection | Pending |

---

## 15. References

- Espressif ESP-IDF documentation: https://docs.espressif.com/projects/esp-idf/
- ESP32 CSI documentation: https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-guides/wifi.html
- PlatformIO documentation: https://docs.platformio.org/
- Python documentation: https://docs.python.org/3/

---