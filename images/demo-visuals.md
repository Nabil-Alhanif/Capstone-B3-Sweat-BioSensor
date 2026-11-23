# ESP32 test demo visuals

These redraw the key result from the [Capstone Group B3 ESP32 test video](https://youtube.com/shorts/X-sDPcpephI): a potentiometer controls LED brightness while an ESP32 serves live readings to a browser.

| Visual | PNG preview | Editable vector |
| --- | --- | --- |
| Recreated dashboard state (LED on, input `1086 / 4095`, brightness `67 / 255`) | [demo-dashboard.png](demo-dashboard.png) | [demo-dashboard.svg](demo-dashboard.svg) |
| Signal flow, ADC-to-PWM scaling, and browser endpoints | [demo-signal-flow.png](demo-signal-flow.png) | [demo-signal-flow.svg](demo-signal-flow.svg) |
| Recommended bench wiring for potentiometer GPIO35 and LED GPIO25 | [demo-wiring.png](demo-wiring.png) | [demo-wiring.svg](demo-wiring.svg) |

The dashboard is a redraw of the state visible in the video, not a captured video frame. The flow and pin assignments follow `Source/Source.ino`; the wiring diagram is a recommended hookup, including the series LED resistor noted in `ESP32-Pins.md`.
