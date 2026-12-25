# Hardware Documentation

## 1. Hardware Overview

The BCA152 Smart Home Project 3 uses four ESP32-based room nodes to monitor environmental conditions in different areas of a house.

Each node collects temperature, humidity, ambient light, and motion data. The living-room node also provides remote door control through an MQTT-connected servo motor.

## 2. Room Node Assignments

| Room | Development Board | Connected Components |
|---|---|---|
| Kitchen | ESP32 #1 | DHT11, HC-SR501 PIR, LDR |
| Bathroom | ESP32 #2 | DHT11, HC-SR501 PIR, LDR |
| Bedroom | ESP32 #3 | DHT11, HC-SR501 PIR, LDR |
| Living Room | NodeMCU ESP32-32S V1.1 | DHT11, HC-SR501 PIR, LDR, Servo Motor |

All four development boards use the classic ESP32 configuration.

## 3. Hardware Components

| Component | Quantity | Purpose |
|---|---:|---|
| ESP32 development board | 4 | Main processing and wireless communication |
| DHT11 temperature and humidity sensor | 4 | Measures temperature and relative humidity |
| HC-SR501 PIR motion sensor | 4 | Detects movement |
| Photoresistor (LDR) | 4 | Measures ambient light level |
| 10 kΩ resistor | 4 | LDR voltage-divider circuit |
| Servo motor | 1 | Demonstrates remote door locking and unlocking |
| Jumper wires | As required | Electrical connections |
| Breadboard | As required | Circuit assembly |

## 4. GPIO Pin Assignments

The following pin assignments are used by the classic ESP32 boards.

| Component | ESP32 GPIO | Function |
|---|---:|---|
| DHT11 DATA | GPIO25 | Digital sensor communication |
| PIR OUT | GPIO26 | Motion detection input |
| LDR analog output | GPIO34 | Analog light measurement |
| Servo signal | GPIO18 | PWM servo control |

The servo connection is used only by the living-room node.

## 5. Sensor Wiring

### 5.1 DHT11 Temperature and Humidity Sensor

| DHT11 Pin | ESP32 Connection |
|---|---|
| VCC | 3.3V |
| DATA / OUT | GPIO25 |
| GND | GND |

The DHT11 provides digital temperature and humidity readings through a single-wire communication interface.

### 5.2 HC-SR501 PIR Motion Sensor

| PIR Pin | ESP32 Connection |
|---|---|
| VCC | VIN / 5V |
| OUT | GPIO26 |
| GND | GND |

The PIR sensor detects changes in infrared radiation associated with movement. Its digital output is read by the ESP32.

### 5.3 Light-Dependent Resistor (LDR)

The LDR uses a voltage-divider circuit to provide an analog voltage to the ESP32.

**Voltage-divider arrangement:**

1. Connect 3.3V to one terminal of the LDR.
2. Connect the other LDR terminal to a junction.
3. Connect a 10 kΩ resistor between the junction and GND.
4. Connect the junction to GPIO34.

GPIO34 is used as the analog input for light measurement. The firmware converts the ADC reading into a percentage.

**Important:** Keep the voltage applied to GPIO34 within the ESP32's supported input range and never exceed 3.3V.

### 5.4 Servo Motor

The servo motor is connected to the living-room ESP32 node.

| Servo Wire | Connection |
|---|---|
| Signal | GPIO18 |
| VCC | External regulated supply matching the servo rating |
| GND | Common ground with ESP32 |

The servo is controlled using the ESP32 LEDC PWM peripheral.

Do not power the servo directly from the ESP32 3.3V output. Use an appropriate external supply and connect the supply ground to the ESP32 ground.

## 6. Power and Ground Considerations

- Each ESP32 board must have a suitable power source.
- Sensor and ESP32 grounds must be connected appropriately.
- The PIR sensor uses its 5V supply connection.
- The DHT11 and LDR voltage-divider circuit use 3.3V.
- The servo uses an appropriately rated external supply.
- All connected components must have a common ground where required.

## 7. Hardware Functionality

The four room nodes perform environmental monitoring independently.

The collected readings include:

- Temperature in degrees Celsius.
- Relative humidity in percent.
- Ambient light level.
- Motion detection status.

The living-room node additionally controls a servo-based door mechanism using remote MQTT commands.

**Note:** The servo mechanism is a project prototype for demonstrating remote locking and unlocking. It is not a certified physical security lock.
