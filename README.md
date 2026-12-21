# Greenhouse Climate Controller

## Purpose

This is a C++17 learning project created while studying object-oriented programming (LearnCPP Chapter 14 – Classes).  

The goal is to practice real class design by building a small but complete system that models a greenhouse climate controller. Instead of writing isolated examples, the project combines several important concepts into one working program:

- Encapsulation
- Constructors and member initializer lists
- `const` correctness
- Access control (`public` / `private`)
- Simple control logic

The project is intentionally kept in a single file (`greenhouse.cpp`) so it is easy to build, read, and experiment with.

## What the program does

The program simulates a basic greenhouse that tries to keep the temperature close to a target value.

It contains three classes that work together:

### 1. `TempSensor`
- Represents a temperature sensor
- Stores the temperature in tenths of a degree (e.g. 21.5 °C is stored as 215)
- Silently ignores any reading that is outside the valid range (-40 °C to 85 °C)
- Provides read-only access to the current temperature and the sensor ID
- Has no setter — a sensor reading is treated as a fact, not something the user can freely change

### 2. `Heater`
- Represents the greenhouse heater
- Stores power as a percentage (0–100)
- Automatically clamps any value given to `setPower()` into the legal range
- Can report whether it is currently on (`isOn()`)

### 3. `Greenhouse`
- The main controller
- Owns a `TempSensor` and a `Heater`
- Also tracks a target temperature, a tolerance band, and a fan state
- Constructor forces the target temperature into a safe range (10 °C – 35 °C)
- `tick(double measuredC)` is the control function:
  - Too cold → turn heater to 100 % and fan off
  - Too hot → turn heater to 0 % and fan on
  - Comfortable zone → heater at 30 % and fan off
- `report()` prints a clear one-line status of the current state

## Building and running

```bash
clang++ -std=c++17 -Wall -Wextra -Wconversion -Wshadow -Werror -fsanitize=address,undefined greenhouse.cpp -o greenhouse
./greenhouse