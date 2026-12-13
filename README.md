# 🔄 Arduino Potentiometer Motor Controller

Control the **speed and direction** of a DC motor with a single potentiometer (or any analog sensor) using an Arduino and an H-bridge motor driver.

Turn the knob one way and the motor spins forward, turn it the other way and it spins in reverse. The further you turn from the center, the faster it goes. At the center, the motor stops.

---

## ✨ Features

- Bidirectional motor control from one analog input
- Smooth variable speed using PWM
- Natural stop position at the center of the knob
- Under 40 lines of code, easy to read and modify

## 🧰 Hardware Required

| Component | Notes |
|---|---|
| Arduino Uno / Nano (or compatible) | Pin 9 must support PWM |
| H-bridge motor driver | L298N, L293D, or similar |
| DC motor | Match the voltage to your driver and power supply |
| Potentiometer (10 kΩ) | Or any analog sensor |
| External power supply | For the motor, do not power it from the Arduino |
| Jumper wires | |

## 🔌 Wiring

| Arduino Pin | Connects To | Purpose |
|---|---|---|
| `A0` | Potentiometer wiper (middle pin) | Analog input |
| `9` | Driver `ENA` (enable) | Speed control (PWM) |
| `8` | Driver `IN1` | Direction control |
| `7` | Driver `IN2` | Direction control |
| `GND` | Driver `GND` + potentiometer one side | Common ground |
| `5V` | Potentiometer other side | Reference voltage |

> ⚠️ **Important:** The Arduino and the motor power supply must share a common ground.

## ⚙️ How It Works

Each pass through `loop()` does the following:

1. **Read** the potentiometer on `A0` (a value from `0` to `1023`).
2. **Map** that value to a signed speed from `-100` (full reverse) to `+100` (full forward).
3. **Convert** the speed magnitude to a PWM value from `0` to `255`.
4. **Set direction** using pins 7 and 8.
5. **Set speed** by writing the PWM value to pin 9.

### Direction logic

| `motorSpeed` | Pin 8 | Pin 7 | Result |
|---|---|---|---|
| `> 0` | HIGH | LOW | Forward |
| `< 0` | LOW | HIGH | Reverse |
| `= 0` | LOW | LOW | Stop |

## 💻 Code

```cpp
void setup() {
  pinMode(9, OUTPUT);
  pinMode(8, OUTPUT);
  pinMode(7, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  int gaugeValue = analogRead(A0);
  int motorSpeed = map(gaugeValue, 0, 1023, -100, 100);
  int pwmValue = map(abs(motorSpeed), 0, 100, 0, 255);

  if (motorSpeed > 0) {
    digitalWrite(8, HIGH);
    digitalWrite(7, LOW);
  }
  else if (motorSpeed < 0) {
    digitalWrite(8, LOW);
    digitalWrite(7, HIGH);
  }
  else {
    digitalWrite(8, LOW);
    digitalWrite(7, LOW);
  }

  analogWrite(9, pwmValue);
}
```

## 🚀 Getting Started

1. Wire up the components as shown above.
2. Open the sketch in the [Arduino IDE](https://www.arduino.cc/en/software).
3. Select your board and port under **Tools**.
4. Click **Upload**.
5. Turn the potentiometer and watch the motor respond.

## 🛠️ Customization

- **Different pins:** Change the pin numbers in `setup()` and `loop()`. Keep the speed pin on a PWM-capable pin.
- **Swap direction:** Reverse the motor wires, or swap the `HIGH`/`LOW` values on pins 7 and 8.
- **Limit top speed:** Lower the last argument of the second `map()` (for example, `0, 128` for about half speed).
- **Debugging:** `Serial.begin(9600)` is already set up. Add `Serial.println(gaugeValue);` inside `loop()` to see live readings in the Serial Monitor.

## 📝 Notes

- **Small dead zone:** Because `map()` uses integer math, a few values near the center of the knob (about 512–516) all map to `0`, so the motor stays still there instead of jittering.
- **No delay:** The loop runs continuously with no `delay()`, which keeps the response instant.
- **Unused serial:** `Serial.begin(9600)` is included for debugging but is not used by default.

## 📄 License

This project is released under the [MIT License](LICENSE). Feel free to use, modify, and share it.
