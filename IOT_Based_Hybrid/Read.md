Project objective:

To develop an IoT-based hybrid renewable energy system that combines solar and wind energy generation, monitors electrical parameters, and automatically distributes the generated power using a relay-controlled switching mechanism.

Main technologies used:
- ESP32 – Main microcontroller.
- Solar panel – Solar energy generation.
- Vertical-axis wind turbine – Wind energy generation.
- DC motor/generator – Converts mechanical wind energy into electrical energy.
- Voltage divider – Voltage measurement.
- Hall-effect sensor – RPM measurement.
- Current sensor – Current measurement.
- Relay module – Power switching and distribution.
- AC inverter/converter – DC-to-AC conversion, if this was the unit you used.
- MQTT – IoT data communication.
- Node-RED – Monitoring dashboard and data visualization.
- Web interface – Live monitoring of system parameters.
2. Hardware architecture and working
Your project can be explained through these five functional blocks.
Block 1: Solar power generation
- A solar panel converts sunlight into DC electrical energy.
- The solar panel produces an output voltage depending on sunlight intensity and load conditions.
- The voltage is measured using a resistor-based voltage divider.
- The scaled voltage is supplied to an ESP32 ADC input for monitoring.
Example:

Suppose the solar panel produces 24 V, but the ESP32 ADC cannot directly accept 24 V.

This scaled voltage can be measured by the ESP32 ADC, provided the circuit is properly designed and protected.
Block 2: Wind power generation
- Wind rotates the vertical-axis turbine.
- The turbine shaft drives a DC motor operating as a generator.
- Mechanical energy is converted into electrical energy.
- The generator output voltage is monitored through another voltage divider.
- A Hall-effect sensor detects rotational pulses to calculate turbine RPM.

Block 3: Electrical parameter measurement
Your system monitored three major parameters:
Parameter	Measurement technique	Purpose
Voltage	Voltage divider	Solar and wind generator voltage
Current	Current sensor	Generated/load current
RPM	Hall-effect sensor	Turbine rotational speed
One technical clarification: the Hall-effect sensor used for RPM measurement and the current sensor may be different components. If your current sensor was ACS712, for example, it also uses the Hall-effect principle.
Block 4: ESP32 and relay-controlled power distribution
instructables.com


The ESP32 was the central controller.

Its responsibilities:
- Read solar panel voltage.
- Read wind generator voltage.
- Read current sensor output.
- Count Hall sensor pulses and calculate RPM.
- Control relay switching.
- Send measurement data to the IoT monitoring platform.
The relay mechanism was used to control power distribution between two output lines or power paths.

The inverter/converter was used to convert DC power into AC, if it was a DC-to-AC inverter.

Important: The actual relay switching logic depends on your circuit. We should establish whether you switched between solar and wind sources, or between two AC output lines, before documenting the exact operation.
Block 5: IoT monitoring using MQTT and Node-RED
communityarchive.victronenergy.com

A technical distinction for interviews: MQTT is the messaging protocol, the MQTT broker handles message distribution, and Node-RED processes messages and creates dashboard flows. If you used Mosquitto, that was likely your MQTT broker.
3. Sample experimental results (illustrative values)
Since you haven't provided your original experimental readings, the following are assumed demonstration values, not actual project measurements. They are useful for understanding how your project results table and dashboard can be presented.
3.1 Sample data table
Time	Solar V	Wind V	Current (A)	Turbine RPM
10:00	18.2	8.5	0.35	180
10:10	19.5	10.2	0.42	220
10:20	21.0	12.4	0.51	280
10:30	22.5	14.1	0.63	340
10:40	23.1	15.8	0.72	390
10:50	24.0	17.2	0.80	430
3.2 Solar panel voltage monitoring
Solar Panel Voltage
Illustrative assumed readings over time, not measured project data.

15 V18 V21 V24 V27 V10:0010:1010:2010:3010:4010:50

Observation: Solar panel voltage increases in this illustrative dataset, representing changing sunlight conditions.
3.3 Wind generator voltage monitoring
Wind Generator Voltage
Illustrative assumed readings, not measured project data.

6 V9 V12 V15 V18 V10:0010:1010:2010:3010:4010:50

Observation: Wind generator voltage increases as turbine rotational speed increases in this illustrative dataset. Actual generator voltage also depends on load and generator characteristics.
3.4 Current monitoring
Generated / Load Current
Illustrative assumed current readings, not measured project data.

0.3 A0.45 A0.6 A0.75 A0.9 A10:0010:1010:2010:3010:4010:50

Observation: Current increases in this example as the electrical output/load conditions change.
3.5 Wind turbine RPM monitoring
Wind Turbine RPM
Illustrative assumed readings, not measured project data.

150 RPM225 RPM300 RPM375 RPM450 RPM10:0010:1010:2010:3010:4010:50

Observation: Turbine speed increases in the example, corresponding to the increase in wind-generator voltage.
4. Final project working summary
Your complete project can be explained in these seven points:
1. Designed a hybrid renewable energy generation prototype integrating a solar panel with a vertical-axis wind turbine.
2. Used a DC generator coupled to the wind turbine to convert mechanical energy into electrical energy.
3. Implemented voltage measurement circuits using resistor-based voltage dividers to monitor solar and wind generator outputs.
4. Integrated current sensing and Hall-effect RPM measurement for electrical and mechanical parameter monitoring.
5. Used ESP32 as the central controller for sensor data acquisition and relay-based power distribution.
6. Implemented MQTT-based wireless communication to transmit real-time measurements to Node-RED.
7. Developed a web-based IoT monitoring dashboard to visualize voltage, current, and turbine RPM using live readings and graphical representations.
5. Resume-ready project description
I recommend this version for your Embedded/IoT resume:

IoT-Based Hybrid Power Generation and Monitoring System (Solar + Wind)

Technologies: ESP32, Embedded C, MQTT, Node-RED, IoT, Sensors
- Developed a hybrid renewable energy prototype integrating a solar panel with a vertical-axis wind turbine for combined power generation.
- Implemented voltage and current measurement circuits and Hall-effect sensor-based turbine RPM monitoring using ESP32.
- Integrated relay-based power switching and distribution with DC-to-AC conversion for output supply.
- Implemented MQTT communication and Node-RED dashboard for real-time monitoring and graphical visualization of voltage, current, and RPM parameters.
