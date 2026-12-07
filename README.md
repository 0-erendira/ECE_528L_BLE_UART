# ECE 528/L - Robotics and Embedded Systems with Lab

**CSU Northridge**

**Department of Electrical and Computer Engineering**

## Bluetooth Low Energy (BLE) Lab

The Bluetooth Low Energy (BLE) lab interfaces with the following:

* User LEDs of the TI MSP432 LaunchPad
* Pololu Gearmotor with Encoder - [Product Link](https://www.pololu.com/product/3675)
* Adafruit Bluefruit LE UART Friend - Bluetooth Low Energy (BLE) Module - [Product Link](https://www.adafruit.com/product/2479)



# Pre-Lab Assignment

## 1. What is Bluetooth Low Energy (BLE)? How does it differ from regular Bluetooth in terms of power consumption and range?

Bluetooth Low Energy is a wireless communication technology designed for low-power devices that transmit small amounts of data. BLE uses shorter communication events, smaller data packets, and sleep periods between transmissions, which reduces its average power consumption.

Regular Bluetooth is better suited for continuous, higher-bandwidth applications. Although BLE and regular Bluetooth can have different ranges, BLE is not limited to a shorter range. The range of both technologies is affected by factors such as transmit power, antenna design, and receiver sensitivity. Increasing the range also increases power consumption.

## 2. What does GAP stand for and what is its purpose? What is the difference between Peripheral and Central devices in the context of BLE?

GAP stands for Generic Access Profile. Its purpose is to define how BLE devices discover each other, advertise their presence, establish connections, and manage device roles.

Peripheral devices advertise their presence and accept connection requests from Central devices. Central devices scan for nearby Peripheral devices and initiate connections.

## 3. What is GATT in BLE, and how does it structure data exchange between connected devices?

GATT defines how connected BLE devices organize and exchange data. GATT organizes data into profiles, services, and characteristics. It also defines procedures for discovering services and characteristics, reading and writing characteristic values, and receiving notifications.

### Profile

A profile describes the overall functionality or use case of a BLE device.

### Service

A service is a collection of related data and behaviors that provides a specific function.

### Characteristic

A characteristic is an individual data value within a service. It can have properties such as read, write, or notify.

## 4. What is an advertising packet in BLE and what information can it contain?

An advertising packet is a short message that a BLE device broadcasts periodically without establishing a connection. It allows nearby devices to discover the device and can indicate whether the device is connectable.

An advertising packet can contain information such as the device name, service UUIDs, manufacturer-specific data, transmit power, and other application-specific information. Since advertising packets have limited space, they can only carry a small amount of data.

## 5. What is a UUID used for in BLE and why are 128-bit UUIDs used?

A UUID, or Universally Unique Identifier, is used in BLE to identify objects such as services and characteristics. Central devices use UUIDs to determine what types of services and characteristics a Peripheral device provides.

128-bit UUIDs are used for custom BLE objects because they reduce the chance that two custom BLE objects will use the same identifier.

## 6. What bit from which register determines if the UART data is received or transmitted MSB or LSB first?

Bit 13, called the UCMSB bit, in the EUSCI_A3 Control Word 0 register determines whether UART data is transmitted and received MSB-first or LSB-first.

When UCMSB is 1, data is transmitted and received MSB-first. When UCMSB is 0, data is transmitted and received LSB-first.

## 7. Provide the mnemonic and primary module function for each pin listed.

| Pin | Mnemonic | Input Pin Primary Function | Output Pin Primary Function |
|---|---|---|---|
| P2.2 | PM_UCA1RXD / PM_UCA1SOMI | UART RXD — Receive data | SPI slave-out/master-in |
| P2.3 | PM_UCA1TXD / PM_UCA1SIMO | UART TXD — Transmit data | SPI slave-in/master-out |
| P3.2 | PM_UCA2RXD / PM_UCA2SOMI | UART RXD — Receive data | SPI slave-out/master-in |
| P3.3 | PM_UCA2TXD / PM_UCA2SIMO | UART TXD — Transmit data | SPI slave-in/master-out |

## 8. Write a void function named P2_2_and_P2_3_Init

The function configures P2.2 and P2.3 to use primary function mode. It is not necessary to set the direction of the pins.

```c
void P2_2_and_P2_3_Init(void)
{
    P2->SEL0 |= 0x0C;
    P2->SEL1 &= ~0x0C;
}
```

## UART Waveform Captures

### 0x55

#### Capture 1

![0x55 UART waveform capture 1](images/0x55_1.jpeg)

#### Capture 2

![0x55 UART waveform capture 2](images/0x55_2.jpeg)

---

### 0xFF

#### Capture 1

![0xFF UART waveform capture 1](images/0xFF_1.jpeg)

#### Capture 2

![0xFF UART waveform capture 2](images/0xFF_2.jpeg)

---

### 0xAA

#### Capture 1

![0xAA UART waveform capture 1](images/0xAA_1.jpeg)

#### Capture 2

![0xAA UART waveform capture 2](images/0xAA_2.jpeg)

---

### 0x00

#### Capture 1

![0x00 UART waveform capture 1](images/0x00_1.jpeg)

#### Capture 2

![0x00 UART waveform capture 2](images/0x00_2.jpeg)

