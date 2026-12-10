# Why your ESP32 analogRead returns garbage when WiFi is on

Companion code for the EngTecks Short of the same name.

The ESP32 has two SAR analog to digital converters. ADC2 is shared with the Wi-Fi
driver, so while the radio is running an ADC2 conversion is blocked or comes back
empty. ADC1 does not have that problem. Nothing about your sensor or your wiring
changed, only which converter the pin belongs to.

## What is in here

| Folder | Board | What it shows |
| --- | --- | --- |
| `esp32_adc2_wifi/` | ESP32 DevKit (classic ESP32) | Reads one signal on an ADC1 pin and an ADC2 pin, before and after Wi-Fi connects |
| `uno_adc_compare/` | Arduino Uno | The same idea on a board with one ADC and no radio, as the control |

## Wiring

Both sketches expect the same signal on two pins, so you can compare readings
side by side.

ESP32:

```
signal (0 - 3.3 V) ---+--- GPIO34   (ADC1 channel 6)
                      |
                      +--- GPIO27   (ADC2 channel 7)
GND ----------------------- GND
```

Uno:

```
signal (0 - 5 V) ---+--- A0
                    |
                    +--- A1
GND --------------------- GND
```

Never put more than 3.3 V on an ESP32 pin. If your signal is 5 V, use a divider
(2 x 10 kOhm gives you half the voltage) before it reaches the ESP32.

## What you should see

ESP32, radio off: both pins read the same number, a few counts apart.

ESP32, radio on: the ADC1 pin keeps reading the real voltage, the ADC2 pin
reads 0 or jumps around.

Uno: both pins track each other the whole time, because there is no radio to
preempt the conversion.

## The pin map

Classic ESP32:

| Converter | Pins | Notes |
| --- | --- | --- |
| ADC1 | GPIO32, 33, 34, 35, 36, 37, 38, 39 | Safe while Wi-Fi runs. GPIO34 to GPIO39 are input only |
| ADC2 | GPIO0, 2, 4, 12, 13, 14, 15, 25, 26, 27 | Shared with Wi-Fi. GPIO0, 2 and 15 are strapping pins, so some dev kits cannot use them at all |

The Arduino core names differ from the datasheet numbers, which is why people
get confused: in the Arduino ESP32 core `analogRead()` takes the GPIO number,
not the ADC channel.

## The fix

1. Move the analog signal to an ADC1 pin (GPIO32 to GPIO39).
2. If you have run out of ADC1 pins, add an external ADC (ADS1115 or similar)
   over I2C. That also gives you 16 bit resolution and a stable reference.
3. Read the converter while the radio is off only if you can afford the gaps:
   `WiFi.mode(WIFI_OFF)` before the read, then back on. This is slower and it
   drops the connection, so it is the last resort.

## Tweak it

- Average 16 samples in software and print the average. ADC1 gets much quieter,
  ADC2 still fails while the radio is up.
- Change the attenuation with `analogSetPinAttenuation()` and watch the range
  change. `ADC_11db` gives you roughly 0 to 3.3 V.
- Log `WiFi.status()` next to the readings and you can see the exact moment the
  ADC2 readings collapse.
- Try `adc2_get_raw()` through the ESP-IDF driver instead of `analogRead()`. It
  returns an error code when the Wi-Fi driver holds the converter, which is
  clearer than a silent zero.

## Sources

- Espressif ESP-IDF ADC documentation, section "ADC Limitations":
  https://docs.espressif.com/projects/esp-idf/en/v4.4.7/esp32/api-reference/peripherals/adc.html
- ESP32 Arduino core `analogRead()` reference:
  https://docs.espressif.com/projects/arduino-esp32/en/latest/api/adc.html

## License

MIT. Use it, change it, ship it.
