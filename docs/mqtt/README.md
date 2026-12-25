# MQTT Door Control Documentation

## 1. Overview

The BCA152 Smart Home Project 3 uses MQTT for remote door-control communication.

The MQTT door-control functionality is implemented exclusively on the living-room ESP32 node.

The system uses an MQTT broker to receive remote commands and communicate door status information.

## 2. MQTT Architecture

The communication process follows these steps:

1. The living-room ESP32 connects to the MQTT broker.
2. The node subscribes to its door-command topic.
3. A remote MQTT client publishes a door-control command.
4. The ESP32 receives and validates the command.
5. A valid command is placed in the door-control queue.
6. The DoorTask processes the command and controls the servo.
7. The ESP32 publishes the resulting door state and event information.

The MQTT callback does not directly perform servo movement. Door operations are handled by the separate door-control task.

## 3. MQTT Broker

The project uses an MQTT broker for communication between the remote client and the living-room ESP32.

The repository includes an Eclipse Mosquitto configuration at:

`server/mosquitto/mosquitto.conf`

The broker configuration uses:

| Setting | Value |
|---|---|
| Protocol | MQTT |
| Listener Port | 1883 |
| Anonymous Access | Disabled |
| Authentication | Password file |
| Persistence | Enabled |

The MQTT broker requires authenticated connections.

## 4. MQTT Namespace

The project uses the following namespace:

`bca152/smarthome`

The living-room node uses room-specific topics under this namespace.

### 4.1 Door Command Topic

The exact door command topic is:

`bca152/smarthome/livingroom/cmd/door`

The firmware subscribes to the living-room command topic structure and validates the received topic before processing a command.

### 4.2 Door State Topic

The door state is published under:

`bca152/smarthome/livingroom/state/door`

The published state values include:

- `LOCKED`
- `UNLOCKED`

Door-state messages are published as retained MQTT messages so that a newly connected subscriber can receive the latest reported state.

### 4.3 Other Status and Event Information

The firmware also publishes diagnostic event information and connection status under the living-room MQTT namespace.

The connection status uses online and offline values. The offline status is configured as the MQTT Last Will message.

## 5. Supported Door Commands

The firmware supports two main door operations.

### 5.1 Unlock Command

An authorized unlock command uses the following payload format:

`UNLOCK:<ACCESS_CODE>`

The access-code value must match the private door access configuration in the firmware.

If the configured access code is empty, the firmware accepts the plain `UNLOCK` payload.

The actual access code must never be published in this documentation or committed to the public repository.

### 5.2 Lock Command

The manual lock command uses:

`LOCK`

When accepted, the command is placed in the door-control queue and processed by the DoorTask.

## 6. Command Validation

Before processing a received command, the firmware performs validation.

The implementation checks:

- The command topic.
- The received payload length.
- Empty payloads.
- Fragmented MQTT messages.
- Non-printable payload characters.
- Supported command format.
- Unlock access-code correctness.

The firmware rejects malformed, unsupported, or unauthorized commands.

Rejected commands do not trigger the requested servo operation.

## 7. Servo Door Operation

The living-room node uses an ESP32 LEDC PWM-controlled servo motor.

The door-control configuration defines the locked and unlocked positions.

| Operation | Configured Servo Position |
|---|---:|
| Locked | 0 degrees |
| Unlocked | 90 degrees |

The servo is controlled by the DoorTask rather than directly by the MQTT event callback.

## 8. Automatic Relocking

After an authorized unlock command, the door-control task starts the automatic relocking interval.

The configured automatic relocking delay is:

**5 seconds (5000 milliseconds).**

After the delay, the DoorTask returns the servo to the locked position and updates the reported door state.

## 9. MQTT Reconnection

The MQTT service includes connection recovery behavior.

Its functions include:

- Connecting to the configured broker.
- Reconnecting after disconnection.
- Resubscribing to the door-command topic after reconnection.
- Publishing connection status.
- Using an offline Last Will message.

The configured reconnection delay is 3000 milliseconds.

## 10. MQTT Security

The door-control system uses MQTT authentication and an application-level access code for authorized unlocking.

Security measures include:

- Authenticated MQTT broker connections.
- Disabled anonymous broker access.
- Access-code validation for unlock commands.
- Command topic validation.
- Payload length and content validation.
- Rejection of unsupported commands.
- Private storage of MQTT credentials and door access configuration.

The actual MQTT password and door access code must remain private.

## 11. Demonstrated Door-Control Functions

The recorded project demonstrations include:

1. MQTT broker connection.
2. Living-room node connection and online status.
3. Authorized door unlocking.
4. Publication of the unlocked door state.
5. Automatic relocking after the configured delay.
6. Manual door locking.
7. Rejection of an incorrect access code.

The corresponding video recordings are available in the project's documentary collection:

`docs/documentary/README.md`

## 12. MQTT Module

The main MQTT door-control implementation is located in:

`src/door_mqtt.c`

The servo-control implementation is located in:

- `src/servo.c`
- `src/servo.h`

The door-control configuration is defined in `src/node_config.h`.

Together, these modules provide remote command handling, validation, servo operation, door-state reporting, and automatic relocking.
