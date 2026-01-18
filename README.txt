Complete aviation data simulation, decoding, and visualization system using ARINC 429, TCP/IP, and Qt/QML.

🏗️ Architecture
┌─────────────────┐      A429       ┌──────────────┐      TCP/IP      ┌─────────────────┐
│   A429          │  ──────────────> │   Gateway    │ ──────────────>  │   Dashboard     │
│   Simulator     │   (Simulated)    │   (Decoder)  │   (Port 8429)    │   (Qt/QML)      │
└─────────────────┘                  └──────────────┘                  └─────────────────┘
📦 Components
1. Gateway (Server) - Independent Project
Files:

- A429Packet.h/cpp - ARINC 429 packet structure and encoding
- A429Simulator.h/cpp - Flight data simulator
- A429Decoder.h/cpp - A429 packet decoder to JSON
- TCPServer.h/cpp - TCP server distributing data
- main.cpp - Gateway entry point

Functionality:

- Simulates 4 flight parameters: Altitude, Airspeed, Heading, Vertical Speed
- Generates ARINC 429 packets (32 bits) every 100ms
- Automatically decodes to human-readable values
- Transmits via TCP/IP in JSON format to multiple clients

2. Dashboard (Client) - Independent Project
Files:

- DashboardBackend.h/cpp - Qt backend receiving TCP data
- main.qml - Main dashboard interface
- InstrumentPanel.qml - Reusable instrument component
- main.cpp - Client entry point

Functionality:

- Modern graphical interface with Qt/QML
- Configurable connection to gateway
- Real-time visualization of 4 instruments
- Smooth updates with animations

Directory Structure:

a429_project/
│
├── Gateway/                    # Project 1 - Server
│   ├── CMakeLists.txt
│   ├── main.cpp
│   ├── A429Packet.h
│   ├── A429Packet.cpp
│   ├── A429Simulator.h
│   ├── A429Simulator.cpp
│   ├── A429Decoder.h
│   ├── A429Decoder.cpp
│   ├── TCPServer.h
│   └── TCPServer.cpp
│
└── Dashboard/                  # Project 2 - Client
    ├── CMakeLists.txt
    ├── main.cpp
    ├── DashboardBackend.h
    ├── DashboardBackend.cpp
    ├── main.qml
    └── InstrumentPanel.qml

Requirements
Qt 6.x (Core, Network, Quick)

C++17

CMake 3.16+

Modern compiler (GCC 7+, Clang 5+, MSVC 2019+)

Gateway (Terminal 1)
cd Gateway
mkdir build && cd build
cmake ..
cmake --build .
./A429Gateway

Dashboard (Terminal 2)
cd Dashboard
mkdir build && cd build
cmake ..
cmake --build .
./A429Dashboard

Usage:
1. Start Gateway:

./A429Gateway

Expected Output:
========================================
  ARINC 429 Gateway v1.0
========================================

TCP Server started on port 8429
Starting A429 Simulator...
Gateway is running...

2. Start Dashboard

./A429Dashboard

In the interface, host=127.0.0.1 and port=8429

Press "Connect"

Instruments will update in real-time
