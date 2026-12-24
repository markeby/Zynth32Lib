# Zynth32Lib

The core Arduino library behind Zynth32, a hardware synthesizer built on the ESP32. The modules can also be used in other ESP32 projects.

| Header | Global object | Purpose |
|---|---|---|
| `ZynthTime.h` | `ZyTime` | Loop timing, run statistics and a heartbeat LED |
| `SoftLFO.h` | | Software sine wave oscillators for modulation and tremolo |
| `Envelope.h` | `EnvelopeGenerator` | Any number of ADSR envelopes, written to D/A channels |
| `I2Cdevices.h` | `I2cDevices` | Analog, digital and EEPROM devices behind I2C multiplexers |
| `Debug.h` | | Formatted debug and error messages, and the reason for the last reset |

## Requirements

- An ESP32 board, with the [Arduino core for ESP32](https://github.com/espressif/arduino-esp32) 3.3.5 or later
- No other libraries

## Installation

Download the repository as a ZIP file and choose **Sketch > Include Library > Add .ZIP Library** in the Arduino IDE, or clone it into your `libraries` folder:

```
git clone https://github.com/markeby/Zynth32Lib.git
```

## Timing

The LFOs and envelopes get their time step from `ZyTime`, which must be set up before it is used:

1. Call `ZyTime.Begin (pin, state)` once in `setup ()`. **This is required before `Start ()` or `End ()`.** `pin` is the GPIO for the heartbeat LED, and `state` is the level that turns the LED on.
2. Call `ZyTime.Start ()` at the top of `loop ()` and `ZyTime.End ()` at the bottom.

## Software LFO

```cpp
#include <ZynthTime.h>
#include <SoftLFO.h>

LFO_STACK_C Lfo (2);                // number of channels

void setup ()
    {
    ZyTime.Begin     (2, HIGH);     // heartbeat LED pin and its on level
    Lfo.Create       (1);           // channels are numbered from 1
    Lfo.SetFrequency (1, 0.5f);     // Hz
    }

void loop ()
    {
    ZyTime.Start ();
    Lfo.Process  ();
    float level = *Lfo.Output (1);  // -1 to +1
    ZyTime.End   ();
    }
```

The [LfoPlot](examples/LfoPlot/LfoPlot.ino) example draws two LFOs in the Serial Plotter and needs no extra hardware. Set its heartbeat pin to suit your board.

## I2C devices and envelopes

Describe the boards in a table that ends with `NULL_COMP`. Channels are numbered in table order, starting at 0.

```cpp
#include <ZynthTime.h>
#include <I2Cdevices.h>
#include <Envelope.h>
using namespace ZYNTH_I2C;

I2C_LOCATION_T Boards[] =
    {
    // Cluster  Slice  Address  Component   Pack  Name
    {  0,       0,     0x60,    MCP47FXBX8, 0,    "D/A 0 - 7" },
    {  0,       0,     0,       NULL_COMP,  0,    nullptr     }
    };

ENVELOPE_C* Env;
uint8_t     UseCount = 0;

void setup ()
    {
    Serial.begin (115200);
    ZyTime.Begin (2, HIGH);                     // heartbeat LED pin and its on level
    if ( I2cDevices.Begin (Boards, PCA9848, I2C_SPEED_1000) < 1 )
        {
        Serial.println ("I2C boards not found");
        while ( true )
            delay (1000);
        }

    Env = EnvelopeGenerator.NewADSR (0, "VCA", 0, 4095, UseCount);
    Env->SetTime  (ESTATE::ATTACK,  50);        // milliseconds
    Env->SetTime  (ESTATE::DECAY,   200);
    Env->SetTime  (ESTATE::RELEASE, 400);
    Env->SetLevel (ESTATE::ATTACK,  1.0f);      // peak, 0 to 1
    Env->SetLevel (ESTATE::SUSTAIN, 0.6f);
    Env->Start ();
    }

void loop ()
    {
    ZyTime.Start ();
    EnvelopeGenerator.Loop ();                  // also sends changes to the I2C devices
    ZyTime.End ();
    }
```

- Call `I2cDevices.Begin ()` **before** creating envelopes. Creating one writes to its D/A channel.
- *Cluster* selects the multiplexer chip and *Slice* its output.
- *Pack* 0 marks a required board: `Begin ()` returns -1 if it is missing. Other values mark optional boards. Otherwise `Begin ()` returns the number of boards found.
- `Begin ()` uses the board's default I2C pins unless you add the SDA and SCL pin numbers at the end.

### Supported parts

| Part | Function |
|---|---|
| TCA9548, PCA9848 | 8-channel I2C multiplexers |
| MCP4728 | 4-channel, 12-bit D/A |
| MCP47FXBX8 | 8-channel, 12-bit D/A |
| ADS1115 | 4-channel, 16-bit A/D |
| PCF8574, PCF8575 | 8 and 16 digital outputs |
| MCP23008 | 8 digital outputs with pull-ups |
| TCA9536 | 4 digital outputs with pull-ups |
| AT24C08 | 1 KB EEPROM (`AT24C08osc`) |

## Documentation

The source is fully commented for [Doxygen](https://www.doxygen.nl). To build the reference pages, run `doxygen` in the library folder and open `docs/html/index.html`.

## License

MIT. See [LICENSE](LICENSE).
