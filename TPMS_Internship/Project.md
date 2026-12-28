https://wokwi.com/projects/484669885851291649

Project title: STM32-Based Tyre Pressure Monitoring System (TPMS) Prototype

The following points explain the project from its aim to implementation, covering both practical hardware and Wokwi simulation.

Component-name clarification: I am assuming you mean BMP280, TCA9548A, STM32F1 Discovery board and 0.96-inch OLED display. Please correct me if your actual part numbers differ.
1. Project Aim
- To develop a microcontroller-based pressure and temperature monitoring system.
- To acquire sensor data and process it using an STM32 microcontroller.
- To display real-time sensor readings on an OLED display.
- To implement warning indications using RGB LEDs.
- To classify sensor readings into normal, caution and critical conditions.
- To demonstrate embedded hardware and software integration through practical implementation and simulation.
2. Hardware Components Implemented
1. STM32F1 Discovery Board
- Main controller of the project.
- Based on ARM Cortex-M architecture.
- Handles sensor communication, data processing and output control.
- Controls OLED display and RGB LED indications.
- Executes the embedded firmware.
2. BMP280 Pressure and Temperature Sensor
- Measures atmospheric pressure and temperature.
- Provides digital sensor readings.
- Communicates with STM32 through I2C.
- Provides the input data for monitoring and threshold comparison.
- Uses calibration and compensation calculations to obtain pressure and temperature values.
3. TCA9548A I2C Multiplexer
- Used to manage multiple I2C devices.
- Communicates with STM32 through the I2C bus.
- Provides eight selectable I2C channels.
- Helps connect multiple devices, particularly when devices have the same I2C address.
- Allows the controller to select the required channel before communicating with a sensor or display.
4. 0.96-inch OLED Display (SSD1306)
- Displays pressure and temperature readings.
- Displays system status and warning messages.
- Uses I2C communication.
- Provides a compact visual monitoring interface.
5. RGB LED
- Provides visual warning indications.
- Red indicates critical pressure conditions.
- Blue indicates caution conditions.
- Green indicates normal conditions.
- Controlled using STM32 GPIO output pins.
6. Resistors and connecting wires
- Resistors limit current through the RGB LED.
- Connecting wires establish power, ground and communication connections.
- Common ground is maintained between the connected components.
3. Hardware Connections and Interfaces
- STM32 acts as the central controller.
- BMP280 communicates through I2C.
- TCA9548A is connected to the STM32 I2C bus.
- OLED communicates through the I2C interface, directly or through the multiplexer depending on the actual circuit.
- RGB LED channels are connected to separate GPIO output pins.
- Components receive their required supply voltage and share a common ground.
Important interfaces implemented:
- GPIO – RGB LED control.
- I2C – Sensor and OLED communication.
- Serial UART – Debugging and monitoring through Serial Monitor.
- Power and ground – Hardware interfacing.
4. Software Implementation
- Developed embedded firmware using C/C++.
- Configured STM32 GPIO pins for output operations.
- Initialized I2C communication.
- Implemented sensor initialization and communication.
- Read sensor registers and acquired pressure and temperature measurements.
- Implemented pressure and temperature compensation calculations.
- Processed sensor readings using conditional statements.
- Implemented OLED display functions.
- Developed RGB LED control logic.
- Used Serial Monitor for debugging and checking sensor readings.
5. Pressure Monitoring and Warning Logic
- Sensor readings are continuously acquired.
- Pressure values are compared against predefined limits.
- The controller identifies the pressure condition.
- The RGB LED changes according to the detected condition.
Implemented demonstration threshold logic:
- Pressure below 100 – Red LED.
- Pressure from 100 to 149 – Blue LED.
- Pressure from 150 to 300 – Green LED.
- Pressure from 301 to 350 – Blue LED.
- Pressure above 350 – Red LED.
- The OLED displays the measured values.
- The LED provides an immediate visual indication.
These thresholds are demonstration values, not validated tyre-pressure limits. BMP280 measures atmospheric pressure, so a dedicated tyre-pressure sensor is required for actual vehicle TPMS operation.
6. Practical Hardware Implementation
- Connected the STM32 controller with the sensor and display modules.
- Established I2C communication between connected devices.
- Configured the microcontroller GPIO pins.
- Tested individual sensor communication.
- Verified sensor readings through serial output.
- Tested OLED initialization and display operation.
- Implemented LED output control.
- Integrated the hardware components into one monitoring system.
7. Simulator Implementation
- Created the circuit using Wokwi.
- Configured the STM32 board and electronic components.
- Established virtual hardware connections.
- Implemented the embedded program in the simulator.
- Tested sensor communication and data acquisition.
- Verified OLED display output.
- Tested RGB LED warning logic.
- Used Serial Monitor to debug firmware execution.
- Compared the expected hardware operation with simulated behaviour.
8. Testing and Verification
- Sensor detection and initialization testing.
- I2C communication testing.
- Sensor reading verification.
- OLED display testing.
- RGB LED individual channel testing.
- Pressure threshold testing.
- Serial communication debugging.
- Complete system integration testing.
- Practical hardware and simulator behaviour verification.
9. Final Project Result
- Developed an STM32-based embedded monitoring prototype.
- Integrated pressure and temperature sensing.
- Implemented I2C-based peripheral communication.
- Displayed sensor readings using an OLED display.
- Implemented threshold-based warning logic.
- Integrated RGB LED status indication.
- Demonstrated embedded firmware operation in both practical hardware and simulation environments.
