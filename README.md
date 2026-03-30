# TOBB ETÜ ELE495 - Capstone Project
## Group4 - Design of an SMD Pick and Place Machine

# Table of Contents
- [Introduction](#introduction)
- [Features](#features)
- [Installation](#installation)
- [Usage](#usage)
- [Screenshots](#screenshots)
- [Acknowledgements](#acknowledgements)

---
VIDEO LINK 
https://www.youtube.com/watch?v=NENqdKOYT3E

## Introduction
This repository contains the complete implementation of an autonomous SMD (Surface Mount Device) pick-and-place machine developed as a capstone project at TOBB University of Economics and Technology (ELE 495, 2025–2026).

The system picks electronic components (resistors and diodes) from a feeder platform, transports them to a test station for electrical measurement, and places them onto a PCB at predefined positions.  The project integrates mechanical design, embedded firmware, computer vision, and a web-based control interface into a single autonomous platform.

## Features

### Hardware

| Component | Description |
|---|---|
| [Raspberry Pi 4 (4GB)](https://www.raspberrypi.com/products/raspberry-pi-4-model-b/) | Main controller, runs Flask server inside Docker |
| [Arduino Uno - GRBL](https://www.arduino.cc/en/Guide/ArduinoUno) | CNC motor controller, receives G-code over serial |
| [Arduino Uno - Test Station](https://www.arduino.cc/en/Guide/ArduinoUno) | Measures resistance and diode direction via voltage divider |
| [Raspberry Pi Camera Module V2](https://www.raspberrypi.com/products/camera-module-v2/) | Live MJPEG stream and YOLO inference input |
| NEMA 17 Stepper Motors (×4) | X, Y, Z axis motion |
| CNC Shield V3 + A4988 Drivers | Stepper motor drive |
| 12V Vacuum Pump + IRF520 MOSFET | Component pick and release |
| Sigma Aluminum Profiles | Machine frame |

### Operating System and Packages

- **OS:** Raspberry Pi OS (64-bit)
- **Runtime:** Docker (python:3.13-slim base image)
- **Python packages:** Flask, Flask-SocketIO, OpenCV, 
  ONNX Runtime, NumPy (see `requirements.txt`)
- **Arduino firmware:** GRBL (motor controller), custom test station firmware

#### Firmware Architecture

The system uses two separate Arduino boards:
- **GRBL Controller (Arduino Uno)**  
  Runs the open-source GRBL firmware to control stepper motors via G-code commands sent over serial communication.
- **Test Station Controller (Arduino Uno)**  
  Runs custom firmware for electrical measurement of components (resistance and diode polarity detection).

GRBL is not included in this repository. It can be obtained from:
https://github.com/gnea/grbl

The two microcontrollers operate independently and are coordinated by the Raspberry Pi.

### Applications

- Autonomous 3-axis pick-and-place cycle (8 component slots)
- Electrical component testing via voltage divider circuit
  (resistance measurement and diode polarity detection)
- Real-time browser dashboard (HTML5 + CSS3 + vanilla JavaScript)
- WebSocket-based bidirectional communication (Flask-SocketIO)
- Live MJPEG camera stream with YOLOv8 / ONNX Runtime overlay
- Placement accuracy verification (IoU, pixel distance, error percentage)
- REST API (`/api/status`, `/api/camera/stream`, `/api/vision/detect`, etc.)

### Services

- **camera_server.py** - runs on host OS, captures frames via 
  `rpicam-vid`, serves MJPEG on port 5001
- **Flask app (Docker)** - serves dashboard and handles all 
  WebSocket events on port 5000
- **ZeroTier VPN** - optional remote access without port forwarding

---

## Repository Structure

```
capstoneproject-grup-4/
├── code/
│   ├── app/
│   │   ├── main.py
│   │   ├── process.py
│   │   ├── grbl.py
│   │   ├── tester.py
│   │   ├── camera_server.py
│   │   ├── camera_service.py
│   │   ├── config.py
│   │   ├── entrypoint.sh
│   │   ├── templates/
│   │   │   └── index.html
│   │   ├── static/
│   │   │   └── .gitkeep
│   │   └── vision/
│   │       ├── yolo_runtime.py
│   │       ├── placement_verify.py
│   │       ├── inference.py
│   │       └── __init__.py
│   ├── arduino/
│   │   └── test_istasyonu.ino
│   ├── Dockerfile
│   ├── docker-compose.yml
│   ├── entrypoint.sh
│   └── requirements.txt
├── docs/
│   ├── architecture.png
│   ├── interface_architecture.png
│   ├── dashboard.jpeg
│   └── machine.png
└── README.md
```

## Installation

### Prerequisites

- Raspberry Pi 4 with Raspberry Pi OS (64-bit)
- Docker and Docker Compose installed
- ZeroTier client installed (optional, for remote access)
- Arduino Uno ×2 - one flashed with GRBL firmware, 
  one with test station firmware

### Flash Arduino Firmware
The system uses two Arduino Uno boards.

#### 1. Test Station Firmware (Custom)
- Open Arduino IDE  
- Navigate to: `code/arduino/test_istasyonu/`  
- Open `test_istasyonu.ino`  
- Select the correct board and port  
- Click **Upload**

---

#### 2. GRBL Motor Controller Firmware

GRBL is an external open-source firmware and is not included in this repository.

- Download GRBL from: https://github.com/gnea/grbl  
- In Arduino IDE, go to:  
  `File → Examples → grbl → grblUpload`  
- Select:
  - Board: Arduino Uno  
  - Correct COM port  
- Upload the firmware to the second Arduino
  
---

### Notes

- Upload firmware to each Arduino separately  
- GRBL communicates at **115200 baud rate**  
- Make sure no other program is using the serial port

### Run the Application

```bash
# 1. Clone the repository
git clone https://github.com/ELE495-2526Spring/capstoneproject-grup-4.git
cd capstoneproject-grup-4

# 2. Start the camera server on the host (separate terminal)
cd code
# Start camera server (host OS)
python3 app/camera_server.py

# 3. Build and run the Docker container
docker compose up --build
```

Dashboard will be available at `http://<raspberry-pi-ip>:5000`.

### Remote Access via ZeroTier (Optional)

```bash
# Install ZeroTier
curl -s https://install.zerotier.com | sudo bash

# Join your network
sudo zerotier-cli join <network-id>

# Authorize the device at https://my.zerotier.com
# Access dashboard at http://<zerotier-ip>:5000
```

---

## Usage

1. Open `http://<ip>:5000` in a browser
2. Click **Connect** - establishes serial connections to both Arduinos and opens the camera stream
   - Initializes serial communication with both Arduino boards (GRBL and Test Station)  
   - Starts the camera stream  
   - Loads the YOLO inference pipeline
3. Once all four indicators (GRBL, Test, Camera, YOLO) turn green, click **Start**
4. The system runs the full pick-and-place cycle automatically:
```
vacuum pick → test station → measure → identify component → place on PCB or return to slot → vision check → placement verification
```

5. Monitor component status, test measurements, XYZ coordinates, and placement accuracy in real time on the dashboard
6. Use the G-code input field for manual GRBL commands

---

## Screenshots

### System Architecture

The system consists of three main layers:
- **Hardware Layer:** CNC mechanics, motors, vacuum system, camera, Arduino boards  
- **Control Layer:** Raspberry Pi running Flask and coordinating all subsystems  
- **Perception Layer:** YOLO-based vision system using ONNX Runtime  

Communication is handled via:
- Serial (Raspberry Pi ↔ Arduino)
- WebSocket (Frontend ↔ Backend)
- HTTP (Camera stream)

<p align="center">
  <img src="docs/architecture.png" width="700"/>
</p>

### Interface Architecture
<p align="center">
  <img src="docs/interface_architecture.png" width="700"/>
</p>

### Dashboard
<p align="center">
  <img src="docs/dashboard.jpeg" width="700"/>
</p>

<p align="center">
  <img src="docs/error_rate1.png" width="700"/>
</p>

<p align="center">
  <img src="docs/error_rate2.png" width="700"/>
</p>

### Machine
<p align="center">
  <img src="docs/machine.png" width="700"/>
</p>

---

## Acknowledgements

> [!NOTE]
> GitHub profiles will be added as team members join the repository.

| Contributor | Role | GitHub |
|---|---|---|
| Ayşenur Kurt | Image processing, dataset preparation |  |
| Eda İnan | Web interface, backend | [@inaneda](https://github.com/inaneda) |
| Mustafa Buğrahan Özgün | Mechanical design, GRBL integration |  |
| Mert Şenel | Test station design and firmware | [@mertsenel12](https://github.com/mertsenel12) |

### Supervisor

Prof. Dr. Bülent Tavlı - TOBB University of Economics and Technology

### Resources
| Resource | Link |
|---|---|
| Flask-SocketIO | [flask-socketio.readthedocs.io](https://flask-socketio.readthedocs.io) |
| FastAPI (2nd progress report) | [fastapi.tiangolo.com](https://fastapi.tiangolo.com) |
| ONNX Runtime | [onnxruntime.ai](https://onnxruntime.ai) |
| Docker | [docs.docker.com](https://docs.docker.com) |
| ZeroTier | [docs.zerotier.com](https://docs.zerotier.com) |
| Ultralytics YOLOv8 | [github.com/ultralytics/ultralytics](https://github.com/ultralytics/ultralytics) |
| Protoneer Raspberry-Pi-CNC | [github.com/Protoneer/Raspberry-Pi-CNC](https://github.com/Protoneer/Raspberry-Pi-CNC) |
| Mokey Laser (mechanical inspiration) | - |
