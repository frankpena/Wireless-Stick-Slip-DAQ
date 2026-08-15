# A Wireless Open-Source Data Acquisition Architecture for High-Fidelity Dynamic Metrology: Validation via Stick-Slip Friction

## Abstract
This repository contains the meticulously organized open-source hardware designs, firmware, and processing software for a low-cost, ultra-lightweight, and wireless Data Acquisition (DAQ) architecture explicitly designed for unperturbed high-frequency stick-slip friction modeling. Traditional wired DAQ systems introduce parasitic mass, mechanical stiffness, and triboelectric noise that alter the natural dynamics of the sliding block. To overcome these limitations, this Free and Open-Source Hardware (FOSH) solution utilizes a dual ESP8266 microcontroller architecture communicating via the peer-to-peer ESP-NOW protocol. This achieves stable, sub-millisecond transmission latency without relying on local Wi-Fi networks. The emitter node fuses data from an MPU9250 Inertial Measurement Unit (IMU) and an HX711 Analog-to-Digital Converter (ADC) paired with a load cell, providing synchronous, high-resolution measurements of the block's acceleration and the pulling string's tension.

## Hardware Overview
The proposed hardware architecture is conceptually and physically partitioned into two primary nodes communicating via a peer-to-peer (P2P) network topology:

* **Emitter Node (Sensor Unit):** Built around a Wemos D1 mini (ESP8266) selected specifically for its minimal footprint and low weight. It integrates an MPU9250 IMU for instantaneous kinematic response and an HX711 24-bit ADC coupled with a miniature single-point load cell to measure string traction. It is powered by a 3.7V 18650 lithium-ion battery managed by a TP4056 charging module. All electronic components are securely housed in a custom, ultra-lightweight Fused Deposition Modeling (FDM) enclosure to isolate the tribological variables without adding parasitic mass.
* **Receiver Node (Base Station):** Operates as a non-blocking transparent data bridge utilizing a NodeMCU ESP8266 microcontroller. It continuously listens for incoming ESP-NOW data packets via interrupt-driven callbacks and streams the unpacked IMU and load cell data via high-speed USB serial communication to a host PC. It is equipped with a 0.96-inch bi-color I2C OLED display module for real-time visual monitoring.

*(Drag and drop your `foto_externa.png` file here to show the assembled enclosure)*

## Repository Structure and Design Files
* `espemisor_3.ino`: Source code for the Wemos D1 mini emitter node operating via ESP-NOW.
* `espreceptor_3.ino`: Source code for the NodeMCU receiver node operating via ESP-NOW.
* `calibracionHX711.ino`: Arduino script used to determine the scaling factor for the HX711 load cell amplifier.
* `analisis_sismos.m`: Custom MATLAB script that handles real-time visualization, filtering, and mathematical characterization of the stick-slip limit cycles.
* `hardware_schematic.pdf`: Complete electronic wiring diagram for both nodes.
* `enclosure_parts.stl`: 3D printable models for the hardware casing.

## System Performance & Operation Highlights
* **Metrological Validation:** The system achieves a highly deterministic empirical sampling rate of 99.24 Hz and a stable transmission latency of 0.83 ms.
* **Accessibility:** The total cost of the electronic components and structural materials is approximately $30 USD.
* **Efficiency:** The mobile DAQ unit achieves an uninterrupted operational autonomy of over 23 hours on a single 18650 battery charge.
* **Data Acquisition:** To initiate synchronous high-frequency data logging, the `analisis_sismos.m` MATLAB script must send a "START" string command via the Serial port to the receiver node.
* **Calibration:** The load cell calibration requires opening the Arduino IDE Serial Monitor at 115200 baud and using the '+', '-', 'a', 'z', 'A', or 'Z' keys to adjust the on-screen reading until it matches a known weight.

## Licenses
Software and firmware are licensed under GNU GPL v3.0. Hardware files and schematics are licensed under CC BY-SA 4.0.
