# EyesTalk
Mind to Word(s), a HCI + BCI application for assisting ALS patients to use brain and eye signals for expressing emotions.

## Device connection

This app uses Web Serial to read eye-blink signals from an Arduino UNO over USB.

- Use a Chromium-based browser with Web Serial support.
- Click "Connect" in the UI and select the Arduino serial port.
- The app expects simple newline-delimited messages like:
  - `0` → menu activate
  - `127` → menu timeout
  - `S,1` → selection changed to index 1
  - `A,3` → activate/select index 3

An Arduino sketch scaffold is provided under `arduino/` to fill in with your sensor logic.