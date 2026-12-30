1. Project working principle
The project was developed in two stages.

Stage 1: Analog temperature detection using NTC thermistor and BC547 Darlington pair
- Used a 10 kΩ NTC thermistor (25°C rating).
- Connected the NTC thermistor in a voltage-divider circuit.
- Designed a BC547 BJT Darlington configuration to verify the thermistor's temperature-dependent response.
- Connected an LED at the transistor collector side to indicate the temperature threshold condition.
- Varied the pull-up resistor to adjust the voltage-divider output and establish the switching threshold around 45°C.
- Observed the LED switching response as the thermistor temperature increased.

Stage 2: Arduino-based temperature monitoring
- Integrated the NTC thermistor with an Arduino Uno through a voltage-divider circuit.
- Connected the divider output to an Arduino analog input pin.
- Developed an Arduino program to read the analog voltage and calculate the corresponding temperature.
- Displayed the temperature readings on a 16×2 LCD.
- Monitored temperature changes in real time.

Battery Temperature Monitoring System (BMS)

Technologies: Embedded C, Arduino Uno, NTC Thermistor, BC547 BJT, Analog Electronics, 16×2 LCD.
- Developed an NTC thermistor-based battery temperature monitoring system using a 10 kΩ sensor.
- Designed a BC547 Darlington transistor circuit for temperature-dependent switching and LED indication.
- Calibrated the voltage-divider circuit by varying the pull-up resistor to establish an approximate 45°C switching threshold.
- Implemented Arduino Uno-based analog temperature acquisition and displayed real-time temperature readings on a 16×2 LCD.

