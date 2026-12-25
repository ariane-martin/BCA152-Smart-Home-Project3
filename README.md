# Smart Home Logging, Monitoring, and Remote Control Using ESP32

A four-node ESP32-based Smart Home IoT system developed for **BCA152 – Microcontrollers, Project 3** at Mindanao State University – Iligan Institute of Technology.

The project monitors environmental conditions in four areas of a model home: kitchen, bathroom, bedroom, and living room. Each room has an independent ESP32 node that collects sensor readings and sends timestamped data to InfluxDB. Grafana is used to visualize and monitor the collected measurements.

The living-room node also implements MQTT-based remote door control using a servo motor to simulate a locking mechanism.

---

## Table of Contents

1. [Project Overview](#project-overview)
2. [Project Objectives](#project-objectives)
3. [Features](#features)
4. [System Architecture](#system-architecture)
5. [Hardware Requirements](#hardware-requirements)
6. [Software and Technologies](#software-and-technologies)
7. [Repository Structure](#repository-structure)
8. [Hardware Configuration](#hardware-configuration)
9. [Firmware Configuration](#firmware-configuration)
10. [Database and Dashboard](#database-and-dashboard)
11. [MQTT Door Control](#mqtt-door-control)
12. [Demonstration Videos](#demonstration-videos)
13. [Project Documentation](#project-documentation)
14. [Security and Limitations](#security-and-limitations)

---

## Project Overview

The Smart Home project implements a distributed environmental monitoring and remote-control system using four ESP32 development boards.

Each ESP32 board represents a specific room and independently monitors:

- Temperature
- Relative humidity
- Light level
- Motion detection

Sensor readings are collected by the firmware and transmitted through Wi-Fi to a centralized InfluxDB database. Grafana connects to the database to visualize the measurements and provide an overview of the environmental conditions in all four rooms.

In addition to environmental monitoring, the living-room ESP32 controls a servo motor that simulates a main-door locking mechanism. An MQTT client sends commands through an MQTT broker, allowing the ESP32 to validate and execute authorized door-control requests.

The firmware is developed using the native ESP-IDF framework and FreeRTOS through PlatformIO.

## Project Objectives

The main objectives of this project are:

1. Develop four independent ESP32-based environmental monitoring nodes.
2. Implement native ESP-IDF firmware using FreeRTOS.
3. Collect and transmit environmental sensor readings through Wi-Fi.
4. Store timestamped sensor measurements in InfluxDB.
5. Develop a Grafana dashboard for monitoring and comparing room conditions.
6. Implement MQTT-based remote control of the living-room servo motor.
7. Demonstrate reliable system operation, communication, and recovery.
8. Maintain a documented and reproducible GitHub repository.

## Features

### Four-Room Environmental Monitoring

- Independent ESP32 nodes for four rooms.
- Temperature and humidity monitoring using DHT11 sensors.
- Light-level monitoring using LDR sensors.
- Motion detection using PIR sensors.
- Room-specific device identification.

### Data Logging

- Wi-Fi communication between ESP32 nodes and InfluxDB.
- Timestamped environmental measurements.
- Centralized storage of readings from all four rooms.
- Periodic data transmission.
- Connection monitoring and recovery mechanisms.

### Grafana Dashboard

- Centralized monitoring of all four rooms.
- Temperature and humidity visualization.
- Light and motion monitoring.
- Historical data visualization.
- Room-based data comparison.

### MQTT-Based Door Control

- Remote commands through an MQTT client.
- Command validation before execution.
- Servo-based locking and unlocking simulation.
- Automatic relocking after five seconds.
- MQTT door-state reporting.
- Rejection of invalid commands.

### FreeRTOS-Based Firmware

- Separate tasks for sensor acquisition, data uploading, and system monitoring.
- Queue-based communication between tasks.
- Event-group-based connection status management.
- Diagnostic logging and connection recovery.

---

## System Architecture

The project consists of four independent ESP32 room nodes connected to centralized monitoring and communication services.

### Room Node Assignments

| Room | ESP32 Node | Sensors | Additional Component |
|---|---|---|---|
| Kitchen | ESP32 #1 | DHT11, PIR, LDR | None |
| Bathroom | ESP32 #2 | DHT11, PIR, LDR | None |
| Bedroom | ESP32 #3 | DHT11, PIR, LDR | None |
| Living Room | ESP32 #4 | DHT11, PIR, LDR | Servo motor |

### Environmental Monitoring Flow

1. Each ESP32 reads the sensors assigned to its room.
2. The firmware processes and organizes the sensor readings.
3. The node connects to the Wi-Fi network.
4. Timestamped measurements are transmitted to InfluxDB.
5. InfluxDB stores the sensor records.
6. Grafana retrieves the stored measurements and displays them through the dashboard.

### Remote Door-Control Flow

1. A user publishes a door command using an MQTT client.
2. The MQTT broker receives and forwards the message.
3. The living-room ESP32 receives the command.
4. The firmware validates the topic and command payload.
5. The door-control task executes the corresponding servo movement.
6. The current door state is published through MQTT.
7. The door automatically relocks after the configured five-second interval.

---

## Hardware Requirements

The following components are used in the four-room monitoring system.

| Component | Quantity |
|---|---:|
| ESP32 development boards | 4 |
| DHT11 temperature and humidity sensors | 4 |
| HC-SR501 PIR motion sensors | 4 |
| LDR photoresistors | 4 |
| 10 kΩ resistors | 4 |
| Servo motor | 1 |
| Breadboards | As needed |
| Jumper wires | As needed |
| USB cables | As needed |
| Suitable power supplies | As needed |

**Note:** The implemented hardware uses DHT11 sensors. The original project requirements specify DHT22 sensors; the actual component substitution should be acknowledged in the project documentation.

---

## Software and Technologies

| Technology | Purpose |
|---|---|
| Visual Studio Code | Development environment |
| PlatformIO | Firmware build and upload |
| ESP-IDF | Native ESP32 development framework |
| FreeRTOS | Task scheduling and synchronization |
| InfluxDB | Time-series database |
| Grafana | Data visualization and monitoring |
| MQTT | Remote door-control communication |
| Git | Version control |
| GitHub | Source code hosting and documentation |

The firmware uses native ESP-IDF APIs and FreeRTOS. The Arduino framework and Arduino-based programming structure are not used.

---

## Repository Structure

The repository is organized into firmware source files, hardware and system documentation, server configuration, and project configuration files.

```text
BCA152-Smart-Home-Project/
│
├── docs/
│   │
│   ├── documentary/
│   │   └── README.md
│   │
│   ├── firmware/
│   │   └── README.md
│   │
│   ├── hardware/
│   │   └── README.md
│   │
│   ├── mqtt/
│   │   └── README.md
│   │
│   └── server/
│       └── README.md
│
├── include/
│   └── README
│
├── lib/
│   └── README
│
├── server/
│   │
│   ├── grafana/
│   │   └── provisioning/
│   │
│   ├── mosquitto/
│   │   └── mosquitto.conf
│   │
│   └── docker-compose.yml
│
├── src/
│   └── Firmware source files
│
├── test/
│   └── README
│
├── .gitignore
├── CMakeLists.txt
├── partitions.csv
├── platformio.ini
├── sdkconfig.defaults
│
└── README.md
```

### Root Configuration Files

| File | Description |
|---|---|
| `.gitignore` | Specifies files and directories that should not be tracked by Git, including private configuration files. |
| `CMakeLists.txt` | Defines the CMake build configuration used by the ESP-IDF project. |
| `partitions.csv` | Defines the ESP32 flash memory partition layout. |
| `platformio.ini` | Configures PlatformIO environments, board settings, framework, and project build options. |
| `sdkconfig.defaults` | Contains default ESP-IDF configuration settings. |
| `README.md` | Provides the main project overview, setup information, and links to detailed documentation. |

### Project Directories

| Directory | Description |
|---|---|
| `docs/` | Contains detailed project documentation. |
| `include/` | Contains project configuration and header-related documentation. |
| `lib/` | Reserved for project-specific libraries. |
| `server/` | Contains server-related configuration for InfluxDB, Grafana, and Mosquitto. |
| `src/` | Contains the ESP32 firmware source files. |
| `test/` | Reserved for project testing documentation and test files. |

---

## Hardware Configuration

Each room has its own ESP32 board connected to the required environmental sensors.

### GPIO Pin Assignments

| Component | ESP32 GPIO |
|---|---|
| DHT11 Data | GPIO25 |
| PIR Output | GPIO26 |
| LDR Analog Input | GPIO34 |
| Servo Signal | GPIO18 (Living Room Only) |

### Important Electrical Considerations

- DHT11 sensors are powered using the appropriate 3.3 V connection.
- PIR sensors use the appropriate supply connection, with output-level compatibility verified before connecting to ESP32 GPIO.
- The LDR voltage-divider midpoint is connected to GPIO34.
- The LDR analog input must remain within the ESP32's permitted voltage range.
- The servo uses a suitable external regulated power supply.
- The servo power supply and ESP32 must share a common ground.

For detailed wiring information and hardware connections, refer to:

[Hardware Documentation](docs/hardware/README.md)

---

## Firmware Configuration

The project uses PlatformIO with the ESP-IDF framework.

The firmware contains four environments corresponding to the four room nodes.

### PlatformIO Environments

| Environment | Node Identifier |
|---|---|
| `kitchen` | `NODE_ROOM_KITCHEN` |
| `bathroom` | `NODE_ROOM_BATHROOM` |
| `bedroom` | `NODE_ROOM_BEDROOM` |
| `livingroom` | `NODE_ROOM_LIVINGROOM` |

### Firmware Responsibilities

The firmware is responsible for:

- Initializing the ESP32 and sensor interfaces.
- Identifying the assigned room.
- Establishing Wi-Fi connectivity.
- Synchronizing system time.
- Acquiring sensor readings.
- Managing FreeRTOS tasks and queues.
- Uploading sensor records to InfluxDB.
- Monitoring system operation.
- Handling MQTT communication on the living-room node.
- Controlling the servo motor.
- Recovering from communication interruptions.

### Private Configuration

Private configuration is maintained in:

```text
include/secrets.h
```

This file contains sensitive settings such as:

- Wi-Fi credentials.
- InfluxDB connection details and authentication token.
- MQTT broker settings and credentials.
- Door access configuration.

The file is excluded from Git tracking through `.gitignore`.

**Do not upload credentials, passwords, authentication tokens, or access codes to GitHub.**

For additional information about the firmware structure and operation, refer to:

[Firmware Documentation](docs/firmware/README.md)

---

## Database and Dashboard

### InfluxDB

InfluxDB is used as the centralized time-series database for storing environmental readings from the four ESP32 nodes.

Each record identifies its originating room and contains the corresponding sensor measurements and diagnostic information.

The demonstrated Windows deployment uses:

| Configuration | Value |
|---|---|
| InfluxDB Version | OSS 2.10.3 |
| Organization | `BCA152` |
| Bucket | `SMART HOME` |
| Server URL | `http://127.0.0.1:8086` |

### Grafana

Grafana is connected to InfluxDB to visualize and monitor the collected data.

The demonstrated Grafana deployment uses:

| Configuration | Value |
|---|---|
| Grafana Version | 13.4.0 |
| Data Source | `SmartHome-InfluxDB` |
| Database | InfluxDB |

The dashboard provides visualizations for environmental measurements from the four rooms.

The repository also contains an optional Docker Compose configuration. Its versions and settings are documented separately from the manually deployed Windows demonstration environment.

For database and dashboard setup, refer to:

[Server Documentation](docs/server/README.md)

---

## MQTT Door Control

The living-room ESP32 implements MQTT-based remote control of a servo motor.

The MQTT namespace used by the project is:

```text
bca152/smarthome
```

### Command Topic

```text
bca152/smarthome/livingroom/cmd/door
```

### Door State Topic

```text
bca152/smarthome/livingroom/state/door
```

### Supported Commands

| Command | Description |
|---|---|
| `UNLOCK:<ACCESS_CODE>` | Unlocks the simulated door when the access code is valid. |
| `LOCK` | Locks the simulated door. |

When the access code is configured as empty, the firmware accepts the plain `UNLOCK` command.

### Door States

| State | Description |
|---|---|
| `LOCKED` | The simulated door is in the locked position. |
| `UNLOCKED` | The simulated door is in the unlocked position. |

### Automatic Relocking

After a successful unlock command, the servo moves to the unlocked position.

The firmware automatically returns the servo to the locked position after five seconds.

Invalid or unsupported commands are rejected by the firmware.

For more details about MQTT topics, command validation, and door-control operation, refer to:

[MQTT Documentation](docs/mqtt/README.md)

---

## Demonstration Videos

The project includes recorded demonstrations showing the hardware setup, environmental monitoring, database logging, Grafana dashboard, MQTT communication, and remote door-control functionality.

### Video Collection

[Open the Complete Smart Home Project Demonstration Videos](https://drive.google.com/drive/folders/1tEddi0mCsk3YtYgW-pC8eF4Xc-ehDdRz?usp=sharing)

The demonstration collection includes:

1. Hardware and sensor demonstration of the four ESP32 nodes.
2. Environmental sensor monitoring.
3. InfluxDB data logging.
4. Grafana dashboard monitoring.
5. MQTT communication.
6. Authorized door unlocking.
7. Automatic door relocking.
8. Manual door locking.
9. Incorrect access-code rejection.

For additional descriptions of the recorded demonstrations, refer to:

[Documentary and Demonstration Guide](docs/documentary/README.md)

---

## Project Documentation

Detailed documentation is provided in the `docs/` directory.

| Documentation | Contents |
|---|---|
| [Hardware Documentation](docs/hardware/README.md) | Hardware components, wiring, and GPIO assignments. |
| [Firmware Documentation](docs/firmware/README.md) | Firmware architecture, FreeRTOS tasks, and system operation. |
| [Server Documentation](docs/server/README.md) | InfluxDB, Grafana, and server configuration. |
| [MQTT Documentation](docs/mqtt/README.md) | MQTT topics, commands, and door-control behavior. |
| [Documentary Documentation](docs/documentary/README.md) | Demonstration video collection and descriptions. |

Additional directory documentation is available in:

- `include/README`
- `lib/README`
- `test/README`

---

## Security and Limitations

### Security

- Keep Wi-Fi credentials, database tokens, MQTT passwords, and door access codes private.
- Do not commit `include/secrets.h` or other files containing sensitive information.
- Use appropriate authentication when accessing the database and MQTT broker.
- Do not expose private configuration values in screenshots or demonstration recordings.

### System Limitations

- Sensor measurements depend on the accuracy and limitations of the installed sensor modules.
- System operation depends on Wi-Fi connectivity and the availability of the database, dashboard, and MQTT services.
- The servo-based door mechanism is a prototype demonstration of remote actuator control.
- The servo mechanism is not a certified or security-rated physical door-locking system.
- The optional Docker Compose configuration is separate from the manually deployed Windows demonstration environment.

---

## Project Information

**Project Title:** Smart Home Logging, Monitoring, and Remote Control Using ESP32

**Course:** BCA152 – Microcontrollers

**Institution:** Mindanao State University – Iligan Institute of Technology

**College:** College of Computer Studies

**Department:** Department of Computer Applications

**Development Framework:** ESP-IDF with FreeRTOS

**Development Environment:** Visual Studio Code and PlatformIO

**Version Control:** Git and GitHub