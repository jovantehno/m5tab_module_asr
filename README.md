# M5Tab5 + Module ASR (CI1302) Test Application

Test application for M5Stack Tab5 (ESP32-P4) communicating with the Module ASR offline voice recognition module powered by the CI1302 chip.

## Hardware

| Component | Description |
|-----------|-------------|
| **M5Tab5** | ESP32-P4 based tablet with 5" touchscreen |
| **Module ASR** | CI1302 offline voice recognition module |

### Pin Connections (M5-Bus)

The Module ASR connects to Tab5 via the M5-Bus connector:

| Tab5 Pin | Module ASR | Function |
|----------|------------|----------|
| G37 (TXD0) | RX | Tab5 TX → Module RX |
| G38 (RXD0) | TX | Tab5 RX ← Module TX |
| GND | GND | Ground |
| 5V | HPWR | Power |

## UART Protocol

Communication uses a simple 5-byte packet format at **115200 baud**:

```
AA 55 [CMD_ID] 55 AA
```

### Command IDs

| ID | Command |
|----|---------|
| `0xFF` | Wake word ("Hi M Five") |
| `0x14` | Turn On |
| `0x15` | Turn Off |
| `0x17` | Increase |
| `0x18` | Decrease |
| `0x19` | Play Music |
| `0x1A` | Pause |
| `0x1B` | Next Song |
| `0x1C` | Previous Song |

## Features

- Touch UI with Wake/Query/Clear buttons
- Real-time voice command display
- Command counter
- UART logging via M5.Log

## Building

### Prerequisites

- [PlatformIO](https://platformio.org/)
- USB-C cable

### Build & Upload

```bash
# Build
pio run

# Upload to Tab5
pio run -t upload

# Monitor serial output
pio device monitor
```

## PlatformIO Configuration

This project uses the pioarduino ESP32-P4 platform with latest M5Stack libraries from GitHub for full Tab5/ST7123 display support.

## Custom Firmware

The Module ASR supports custom wake words and commands via the [SmartPi platform](https://flow.m5stack.com/). You can:

- Add up to 300 command words
- Support Chinese, English, Japanese, Korean
- Customize voice responses

## Resources

- [Module ASR Documentation](https://docs.m5stack.com/en/module/Module_ASR)
- [Module ASR Firmware Guide](https://docs.m5stack.com/en/guide/offline_voice/module_asr/firmware)
- [M5Tab5 Documentation](https://docs.m5stack.com/en/core/Tab5)
- [M5Unified Library](https://github.com/M5Stack/M5Unified)

## License

MIT
