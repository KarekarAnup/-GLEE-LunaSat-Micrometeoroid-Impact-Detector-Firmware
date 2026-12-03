# 🌕 GLEE LunaSat: Micrometeoroid Impact Detector Firmware

## 📖 Overview
This firmware is designed for the **Great Lunar Expedition for Everyone (GLEE)** mission. It runs on the LunaSat's ATmega328 microcontroller and utilizes the onboard **MPU6050** 6-axis MEMS sensor (configured as a 3-axis accelerometer) to detect transient seismic spikes caused by micrometeoroid impacts on the lunar surface. 

The algorithm uses a lean, interrupt-driven "peak-hold" approach. It continuously monitors the vector magnitude of acceleration, and only triggers an event-capture sequence when a defined g-force threshold is exceeded. This conserves power and prevents data flooding, ensuring the LunaSat only wakes up its power-hungry LoRa radio when a genuine event occurs.

## 🛠️ Hardware Requirements
* **Microcontroller:** ATmega328 (LunaSat V5.WR, Arduino Mini, or equivalent)
* **Sensor:** InvenSense MPU6050 Accelerometer/Gyroscope
* **Communication:** I²C (SDA/SCL)
* **I²C Address:** `0x69` (Ensure the AD0 pin on the MPU6050 is pulled HIGH)

## ⚙️ How It Works
1. **Initialization:** The code wakes the MPU6050 and configures the accelerometer to a **±8g range** (Register `0x1C` = `0x10`). This ensures high-amplitude impact spikes will not clip the ADC.
2. **Calibration:** Upon startup, the code takes 50 rapid samples to establish a `restG` baseline. *The board must be completely still during this phase.*
3. **Continuous Monitoring:** In the main loop, it calculates the 3D vector magnitude: `mag = sqrt(ax² + ay² + az²)`.
4. **Trigger & Peak Hold:** If `mag > restG + DELTA_THRESHOLD_G`, an impact is declared. The code enters a 250ms "event window" to track and capture the absolute peak amplitude of the shockwave.
5. **Cooldown:** A 100ms delay is enforced after an event to prevent double-counting seismic echoes or ringing.

## 🔧 Configuration Macros
You can tune the sensitivity of the detector by modifying these `#define` values at the top of the script:

| Macro | Default | Description |
| :--- | :--- | :--- |
| `DELTA_THRESHOLD_G` | `0.5` | The g-force delta above the resting baseline required to trigger an impact event. *(Lower = more sensitive, but prone to false positives from noise).* |
| `EVENT_WINDOW_MS` | `250` | Time window (in milliseconds) to capture the peak amplitude of the impact shockwave. |
| `COOLDOWN_MS` | `100` | Delay (in milliseconds) after an event to ignore subsequent echoes and prevent double-counting. |

> **💡 Mission Note:** Based on GLEE drop-tower testing in regolith simulants, a threshold between `0.30g` and `0.50g` is optimal for detecting milligram-scale micrometeoroid equivalents while ignoring high-frequency grain-to-grain noise.

## 🚀 Setup & Calibration Instructions
1. Connect the LunaSat (or test board) to your computer via an FTDI serial interface.
2. Open the Arduino IDE (or preferred serial terminal) and set the baud rate to **9600**.
3. **CRITICAL:** Place the board on a stable, vibration-free surface. 
4. Upload the code and immediately open the Serial Monitor.
5. Wait for the `"ARMED!"` message. The board has now calibrated its resting gravity baseline (should be close to `1.0 g` due to Earth's gravity, or `0.0 g` offset depending on orientation).
6. Gently tap the board or perform a drop-test to verify impact detection.

## 📟 Expected Serial Output
```text
=== LUNASAT IMPACT DETECTOR ===
Rest baseline: 1.02 g
ARMED! Tap or gently drop-test the board.
[armed] impacts: 0
*** IMPACT #1 | t=5.23s | peak= 2.15 g ***
[armed] impacts: 1
*** IMPACT #2 | t=12.80s | peak= 1.88 g ***
```

## 🌌 Mission Context (GLEE)
* **Objective:** Map the frequency and amplitude of micrometeorite impacts across the Lunar South Pole to ensure astronaut and habitat safety for the Artemis program.
* **Sensor Coupling:** Lab tests revealed that physical coupling to the regolith simulant affects frequency response. A dense network spacing (≤ 15 cm apart) is recommended to ensure redundancy if one node is poorly coupled.
* **Next Steps for Flight Code:** In the final flight firmware, the `Serial.print` statements will be replaced with a payload packaging routine that transmits the impact timestamp and peak `g`-force via the **SX1272 LoRa transceiver** to the lander/orbiter. Future iterations may also calculate "Arias intensity" (cumulative energy) rather than just peak amplitude.

## 📄 References
* *Great Lunar Expedition for Everyone (GLEE) - Module 1: Understanding Your LunaSat*
* *Elektor Article: "From the Lab to the Lunar South Pole: Testing the GLEE LunaSat Seismic Payload"*

--- 
*Developed for the GLEE Mission under the Colorado Space Grant Consortium.*
