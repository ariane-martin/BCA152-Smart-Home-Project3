# Server and Monitoring Documentation

## 1. Overview

The server components of the BCA152 Smart Home Project 3 provide centralized data storage, visualization, and communication services.

The system uses:

- InfluxDB for time-series sensor data storage.
- Grafana for monitoring and dashboard visualization.
- Mosquitto for MQTT messaging and remote door-control communication.

The ESP32 room nodes communicate with these services over the local Wi-Fi network.

## 2. System Architecture

The server-side data flow is organized as follows:

1. ESP32 room nodes collect environmental readings.
2. Sensor records are transmitted to InfluxDB through HTTP requests.
3. InfluxDB stores the timestamped sensor records.
4. Grafana retrieves data from InfluxDB.
5. The Grafana dashboard displays room monitoring information.
6. The living-room ESP32 communicates with the MQTT broker for remote door control.

## 3. InfluxDB Database

InfluxDB is used as the time-series database for storing environmental readings and system information from the four ESP32 room nodes.

### 3.1 Demonstrated Installation

The demonstrated project setup used:

| Component | Version |
|---|---|
| Database | InfluxDB OSS |
| Version | 2.10.3 |
| Installation | Windows |

The demonstrated database configuration used:

| Setting | Value |
|---|---|
| Organization | BCA152 |
| Bucket | SMART HOME |
| API Port | 8086 |
| Data Format | InfluxDB Line Protocol |

The ESP32 nodes send data to the InfluxDB v2 write API.

### 3.2 Data Collection

The database receives sensor and system information from the room nodes.

The collected fields include:

- Temperature in degrees Celsius.
- Relative humidity percentage.
- Raw LDR ADC reading.
- Calculated light percentage.
- Darkness status.
- Motion detection status.
- Wi-Fi signal strength.
- Free heap memory.
- System uptime.
- DHT error count.
- Sequence number.

Room and node identification are included as tags.

### 3.3 Authentication

The firmware authenticates its write requests using an InfluxDB API token.

The token and database connection details are stored in the private `include/secrets.h` file.

Do not publish the actual API token in the repository.

## 4. Grafana Dashboard

Grafana is used to visualize sensor readings stored in InfluxDB.

### 4.1 Demonstrated Installation

The demonstrated project setup used:

| Component | Version |
|---|---|
| Monitoring Platform | Grafana |
| Version | 13.4.0 |
| Installation | Windows MSI |

The Grafana interface was connected to the local InfluxDB instance.

### 4.2 Data Source

The demonstrated Grafana installation used the local InfluxDB server at:

`http://127.0.0.1:8086`

The manually configured data source used the name:

`SmartHome-InfluxDB`

### 4.3 Dashboard Provisioning Files

The repository contains Grafana provisioning files under:

`server/grafana/provisioning/`

The datasource configuration is:

`server/grafana/provisioning/datasources/influxdb.yml`

The dashboard provider configuration is:

`server/grafana/provisioning/dashboards/provider.yml`

The dashboard JSON file is:

`server/grafana/provisioning/dashboards/smarthome.json`

These files provide a separate provisioning configuration for the Docker-based deployment.

### 4.4 Dashboard Purpose

The Grafana dashboard provides a visual overview of environmental monitoring data collected from the different rooms.

It supports monitoring of:

- Temperature.
- Humidity.
- Light level.
- Motion detection.
- Room-based sensor readings over time.

The dashboard allows users to observe recorded sensor conditions and compare information from the room nodes.

## 5. MQTT Broker

Mosquitto is used as the MQTT broker for remote communication with the living-room ESP32 node.

The MQTT broker handles messages related to door commands, door state, events, and connection status.

### 5.1 Broker Configuration

The repository configuration is located at:

`server/mosquitto/mosquitto.conf`

Its main settings include:

| Setting | Configuration |
|---|---|
| Listener Port | 1883 |
| Anonymous Access | Disabled |
| Authentication | Password file |
| Persistence | Enabled |
| Log Destination | Standard output |

The broker configuration requires authenticated clients.

The password file is stored separately and must not be committed to the public repository.

### 5.2 MQTT Namespace

The project uses the following MQTT namespace:

`bca152/smarthome`

The living-room node uses room-specific topics for door commands and status messages.

Refer to the MQTT documentation in `docs/mqtt/README.md` for the detailed topic structure and supported commands.

## 6. Docker Compose Configuration

The repository includes an optional Docker Compose configuration at:

`server/docker-compose.yml`

It defines three services:

| Service | Container Image | Purpose |
|---|---|---|
| InfluxDB | influxdb:2.7 | Time-series database |
| Grafana | grafana/grafana-oss:11.3.0 | Monitoring dashboard |
| Mosquitto | eclipse-mosquitto:2 | MQTT broker |

### 6.1 Docker Service Ports

| Service | Port |
|---|---:|
| InfluxDB | 8086 |
| Grafana | 3000 |
| Mosquitto | 1883 |

### 6.2 Persistent Storage

The Docker Compose configuration defines persistent volumes for:

- InfluxDB data.
- Grafana data.
- Mosquitto data.

This allows service data to persist when containers are restarted.

### 6.3 Environment Variables

The Docker deployment expects private environment variables for administrator credentials, authentication tokens, and other sensitive settings.

These values must be provided through a private `server/.env` file.

Do not commit the actual `.env` file or broker password file to GitHub.

### 6.4 Deployment Configuration Difference

The Docker Compose configuration is separate from the demonstrated Windows installation.

Its initial organization and bucket values are:

| Setting | Docker Configuration |
|---|---|
| InfluxDB Organization | bca152 |
| InfluxDB Bucket | smarthome |
| InfluxDB Image | influxdb:2.7 |
| Grafana Image | grafana-oss:11.3.0 |

The demonstrated Windows setup instead used organization `BCA152`, bucket `SMART HOME`, InfluxDB 2.10.3, and Grafana 13.4.0.

The Docker configuration should therefore be adjusted before being used as a replacement for the demonstrated deployment.

## 7. Security Considerations

The project uses authentication for database and MQTT communication.

Important security practices include:

- Keep Wi-Fi passwords private.
- Keep InfluxDB API tokens private.
- Keep MQTT usernames and passwords private.
- Do not commit `include/secrets.h`.
- Do not commit `server/.env`.
- Do not commit the Mosquitto password file.
- Use appropriate InfluxDB token permissions.
- Disable anonymous MQTT access.

The `.gitignore` file excludes the project's private credential files.

## 8. Server Components Summary

| Component | Main Responsibility |
|---|---|
| InfluxDB | Stores timestamped sensor readings |
| Grafana | Displays sensor data and monitoring dashboards |
| Mosquitto | Handles MQTT communication |
| Docker Compose | Provides an optional container-based deployment configuration |

Together, these services support the monitoring, logging, visualization, and remote-control features of the BCA152 Smart Home Project 3.
