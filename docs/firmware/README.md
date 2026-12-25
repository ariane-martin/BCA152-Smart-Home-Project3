# Firmware Documentation

## 1. Overview

The BCA152 Smart Home Project 3 firmware is developed in C using the ESP-IDF framework through PlatformIO.

Each ESP32 room node operates independently and performs sensor acquisition, timestamp management, wireless communication, and data transmission.

The living-room node includes additional MQTT-based door-control functionality.

## 2. Development Environment

| Component | Configuration |
|---|---|
| Microcontroller | ESP32 |
| Programming Language | C |
| Framework | ESP-IDF |
| Build Environment | PlatformIO |
| Operating System | FreeRTOS |
| Wireless Communication | Wi-Fi |
| Data Transmission | HTTP |
| Database | InfluxDB |
| Remote Control | MQTT |
| Monitoring | Grafana |

The project uses ESP-IDF rather than the Arduino framework.

## 3. PlatformIO Environments

The project defines four build environments in `platformio.ini`.

| Environment | Build Flag | Room |
|---|---|---|
| kitchen | NODE_ROOM_KITCHEN | Kitchen |
| bathroom | NODE_ROOM_BATHROOM | Bathroom |
| bedroom | NODE_ROOM_BEDROOM | Bedroom |
| livingroom | NODE_ROOM_LIVINGROOM | Living Room |

All environments use the `esp32dev` board configuration and ESP-IDF framework.

The default PlatformIO environment is `kitchen`.

## 4. Firmware Initialization

The main application entry point is `app_main()` in `src/main.c`.

The startup sequence is:

1. Initialize Non-Volatile Storage (NVS).
2. Create the shared FreeRTOS event group.
3. Create the sensor-reading queue.
4. Initialize application statistics.
5. Display the room identity, node ID, and MAC address.
6. Initialize the connected sensors.
7. Start the Wi-Fi manager.
8. Start time synchronization.
9. Create the SensorTask, UploadTask, and MonitorTask.
10. Start door-control services on the living-room node only.

## 5. FreeRTOS Task Architecture

The firmware uses separate FreeRTOS tasks for sensor acquisition, data transmission, and system monitoring.

### 5.1 SensorTask

Source file: `src/sensor_task.c`

Responsibilities:

- Collect sensor readings periodically.
- Read temperature and humidity from the DHT11.
- Read motion status from the PIR sensor.
- Read analog light measurements from the LDR.
- Obtain Wi-Fi signal strength.
- Attach sequence numbers and timestamps.
- Place sensor records into the shared FreeRTOS queue.

The sensor task runs on a one-second schedule. DHT11 readings are limited by a minimum two-second interval.

### 5.2 UploadTask

Source file: `src/upload_task.c`

Responsibilities:

- Retrieve sensor records from the shared queue.
- Format readings using InfluxDB Line Protocol.
- Send records through HTTP POST requests.
- Handle successful uploads and transmission errors.
- Retry temporary network errors, HTTP 429 responses, and server-side HTTP errors.

The configured upload interval is 10 seconds, with a maximum batch size of 30 records.

### 5.3 MonitorTask

Source file: `src/main.c`

Responsibilities:

- Monitor system uptime.
- Report available and minimum free heap memory.
- Display Wi-Fi and time synchronization status.
- Monitor the sensor queue.
- Report sensor samples, DHT errors, dropped records, and upload statistics.
- Display remaining FreeRTOS task stack space.

The configured monitoring interval is 30 seconds.

### 5.4 Door Control Task

The living-room node uses a separate door-control task implemented in `src/door_mqtt.c`.

Responsibilities:

- Process queued door commands.
- Control the servo motor.
- Maintain the door's locked and unlocked states.
- Automatically relock the door after the configured delay.

The door-control service is started only when `NODE_HAS_SERVO` is enabled.

## 6. Shared FreeRTOS Resources

Source file: `src/app_shared.h`

### Event Group

The application uses a shared FreeRTOS event group to track network readiness.

| Event Flag | Purpose |
|---|---|
| EVT_WIFI_CONNECTED | Indicates that Wi-Fi is connected |
| EVT_TIME_SYNCED | Indicates that system time has been synchronized |
| EVT_MQTT_CONNECTED | Indicates that the MQTT client is connected |

### Sensor Reading Queue

The `sensor_reading_t` structure contains:

- Sequence number
- UTC timestamp in milliseconds
- Temperature
- Humidity
- Motion status
- Raw light ADC reading
- Calculated light percentage
- Darkness status
- Wi-Fi RSSI

The configured queue capacity is 120 records.

When the queue is full, the sensor task removes the oldest record before inserting the newest reading.

### Application Statistics

Source file: `src/stats.c`

A FreeRTOS mutex protects shared application counters. Tasks can increment statistics and retrieve a protected copy of the current statistics.

## 7. Sensor Drivers

### 7.1 DHT11 Driver

Source files:

- `src/dht11.h`
- `src/dht11.c`

The DHT11 driver implements single-wire communication using ESP-IDF GPIO functions.

It reads temperature and humidity, checks the communication response, validates the checksum, and checks the returned sensor values.

### 7.2 PIR Motion Sensor

Source file: `src/sensors.c`

The PIR sensor is configured as a digital input with an interrupt.

The interrupt records detected motion using a latched flag. The sensor-reading task retrieves and clears the latched motion status.

### 7.3 LDR Light Sensor

Source file: `src/sensors.c`

The LDR is connected to GPIO34 and read using the ESP-IDF ADC oneshot driver.

The firmware averages eight ADC samples and converts the result into a light percentage.

A darkness status is calculated using the configured light threshold.

## 8. Wi-Fi Management

Source file: `src/wifi_mgr.c`

The Wi-Fi manager operates in station mode.

Its functions include:

- Connecting using the configured Wi-Fi credentials.
- Setting the ESP32 hostname using the node ID.
- Monitoring Wi-Fi connection events.
- Automatically reconnecting after disconnection.
- Increasing retry intervals using exponential backoff.
- Recording Wi-Fi signal strength in dBm.

The reconnection delay starts at one second and is capped at 30 seconds.

Wi-Fi credentials are stored in the private `include/secrets.h` file.

## 9. Time Synchronization

Source file: `src/time_sync.c`

The firmware synchronizes system time using Network Time Protocol (NTP).

The configured NTP servers are:

- pool.ntp.org
- time.google.com
- 162.159.200.1

If NTP synchronization is unsuccessful, the firmware attempts to retrieve the HTTP Date header from the InfluxDB server's `/ping` endpoint.

The system uses Philippine Time (UTC+8) for log display. Sensor timestamps are stored as UTC-based Unix milliseconds.

## 10. InfluxDB Data Upload

Source file: `src/upload_task.c`

Sensor readings are formatted using InfluxDB Line Protocol and sent to the InfluxDB v2 write API.

The uploaded records include room and node identification tags and sensor or system fields such as:

- Temperature
- Humidity
- Raw light reading
- Light percentage
- Darkness status
- Motion status
- Wi-Fi signal strength
- Free heap memory
- Uptime
- DHT error count
- Sequence number

The InfluxDB URL, organization, bucket, and authentication token are configured through the private secrets header.

## 11. MQTT Door Control

Source file: `src/door_mqtt.c`

The MQTT door-control service is available only on the living-room node.

It subscribes to the living-room door command topic and validates incoming commands before placing them in the door-control queue.

The supported command types are:

- Authorized unlock command.
- Manual lock command.

The firmware rejects invalid, malformed, oversized, or unauthorized commands.

The MQTT service also publishes door-state information and connection status. It reconnects after disconnection and subscribes again after reconnecting.

## 12. Servo PWM Control

Source files:

- `src/servo.h`
- `src/servo.c`

The servo is controlled using the ESP32 LEDC PWM peripheral.

| Parameter | Configuration |
|---|---:|
| PWM Frequency | 50 Hz |
| PWM Period | 20,000 microseconds |
| PWM Resolution | 14-bit |
| Minimum Pulse Width | 500 microseconds |
| Maximum Pulse Width | 2,500 microseconds |

The door-control configuration determines the locked and unlocked servo positions.

## 13. Private Configuration and Credentials

The project uses `include/secrets.h` for private configuration values, including:

- Wi-Fi credentials.
- InfluxDB connection details.
- InfluxDB authentication token.
- MQTT broker connection details.
- MQTT authentication credentials.
- Door access configuration.

The private secrets file must not be committed to the public repository.

The `.gitignore` file excludes sensitive configuration files from Git tracking.

## 14. Firmware Build Commands

Build the individual room environments using PlatformIO:

```powershell
pio run -e kitchen
pio run -e bathroom
pio run -e bedroom
pio run -e livingroom
```

Upload firmware to a connected ESP32 using:

```powershell
pio run -e kitchen -t upload
```

Replace `kitchen` with the appropriate environment when programming another room node.

To monitor serial output:

```powershell
pio device monitor
```

## 15. Firmware Design Summary

The firmware separates sensor acquisition, data transmission, network management, and system monitoring into independent modules and FreeRTOS tasks.

This structure helps prevent network operations from being placed directly inside the sensor-acquisition task.

The living-room node extends the monitoring system with MQTT-based remote door control and servo operation.
