# ESP32 Pin Reference

Notes for the classic ESP32 (ESP32-WROOM-32 / DevKit). Pin behaviour differs on
the S2, S3 and C3 (see the end of this file).

![ESP32 DevKitC v4 pin layout](images/esp32_devkitC_v4_pinlayout.png)

Source: [Espressif ESP32-DevKitC docs](https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32/esp32-devkitc/index.html)

## Input-only pins

**GPIO34, 35, 36 (VP) and 39 (VN)** cannot output. GPIO37 and 38 are also
input-only, but dev boards rarely break them out.

These pins have **no internal pull-up or pull-down**, so `INPUT_PULLUP` does
nothing on them. They are good for analog reads, and need an external resistor
if used for buttons.

Every other broken-out GPIO can do both input and output.

> Example from this project: `ledPin = 34` did nothing because GPIO34 has no
> output driver. `pinMode(34, OUTPUT)` and `analogWrite(34, ...)` silently fail.

## Pins to avoid or be careful with

| GPIO | Issue |
|---|---|
| 6, 7, 8, 9, 10, 11 | Wired to the on-module flash. Never use them. |
| 0 | Strapping pin. It is the BOOT button, and holding it low at reset enters flash mode. Outputs PWM at boot. |
| 2 | Strapping pin. Must be low or floating to flash. Onboard LED on many boards. |
| 5 | Strapping pin. Outputs PWM at boot. |
| 12 (MTDI) | Strapping pin that sets the flash voltage. If pulled high at boot, the board may fail to boot. |
| 15 (MTDO) | Strapping pin. If low at boot, the boot log is silenced. Outputs PWM at boot. |
| 1 (TX0), 3 (RX0) | UART0, shared with USB serial and `Serial`. Using them breaks serial output and flashing. |
| 16, 17 | Fine on WROOM. On WROVER / PSRAM modules they are used by PSRAM. |
| 14 | Outputs PWM at boot. |

The strapping pins are 0, 2, 5, 12 and 15. They are usable, but whatever is
wired to them can interfere with booting or flashing.

## Safe general-purpose pins

**4, 13, 16, 17, 18, 19, 21, 22, 23, 25, 26, 27, 32, 33.**
GPIO21 and 22 are the default I2C pins.

## ADC (analog input)

- **ADC1:** GPIO32, 33, 34, 35, 36, 39. Works at any time, including while
  Wi-Fi is on.
- **ADC2:** GPIO0, 2, 4, 12, 13, 14, 15, 25, 26, 27. **Cannot be read while
  Wi-Fi or Bluetooth is active.**
- The ADC is non-linear near 0 V and near 3.3 V. Call
  `analogSetAttenuation(ADC_11db)` for the full 0 to about 3.3 V range.
- Readings are noisy, so average a few samples.
- Maximum input is 3.3 V. Never feed it 5 V.

> Example from this project: the potentiometer on GPIO2 (ADC2) stopped reading
> once `WiFi.mode(WIFI_AP_STA)` was added. Moving it to GPIO35 (ADC1) fixes it.

## Other special functions

- **DAC:** GPIO25 (DAC1) and GPIO26 (DAC2) give true analog output.
- **Touch:** GPIO0, 2, 4, 12, 13, 14, 15, 27, 32, 33.
- **PWM:** LEDC can drive any output-capable pin. `analogWrite` needs
  Arduino-ESP32 core 3.x. On 2.x use `ledcAttach` and `ledcWrite`.
- **Default buses** (all can be remapped):
  - I2C: 21 (SDA), 22 (SCL)
  - VSPI: 23 (MOSI), 19 (MISO), 18 (SCK), 5 (CS)
  - HSPI: 13 (MOSI), 12 (MISO), 14 (SCK), 15 (CS)

## Electrical

- Logic is 3.3 V and **not 5 V tolerant**.
- Absolute maximum is 40 mA per pin. Keep it to about 12 mA or less in practice.
- Always put a resistor (about 220 to 330 ohm) in series with an LED.

## How to check a specific pin

1. **Your board's pinout diagram.** Search "<board name> pinout".
2. **Espressif's docs.** The ESP32 datasheet (GPIO and IO MUX tables) and the
   "GPIO & RTC GPIO" page of the ESP-IDF API reference.
3. **In code**, test at runtime (verify this compiles on your core version):
   ```cpp
   if (!GPIO_IS_VALID_OUTPUT_GPIO(ledPin)) Serial.println("Pin can't output!");
   ```
   Arduino-ESP32 3.x may also provide `digitalPinCanOutput(pin)`.

## If the board is an ESP32-S2

- GPIO0 to 21 and 26 to 46 exist. **There is no GPIO25.**
- GPIO46 is input-only.
- ADC1 is GPIO1 to 10, and ADC2 is GPIO11 to 20.
- On the S2, GPIO2 would have been fine for the pot.

## Recommended pins for this project

- Potentiometer: **GPIO35** (ADC1, input-only, works with Wi-Fi).
- LED: **GPIO25, 26, 27, 32 or 33** (output-capable). Not 34.
