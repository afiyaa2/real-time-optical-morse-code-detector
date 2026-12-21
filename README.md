# Arduino-Based Optical Morse Code Detector

An optical wireless communication system that uses a laser and an LDR sensor to transmit and receive Morse code messages. An Arduino Uno detects incoming light pulses, decodes the Morse sequences, and displays the corresponding characters on the Serial Monitor.

## Components Used

- Arduino Uno
- LDR sensor
- LM358 operational amplifier
- Laser module
- Potentiometer
- Resistors and jumper wires
- Breadboard

## Working Principle

1. **Transmission:** The laser generates short and long light pulses representing Morse code dots (.) and dashes (-).
2. **Detection:** The LDR detects changes in light intensity, and the LM358-based circuit converts them into digital signals.
3. **Processing:** The Arduino measures pulse durations using `millis()` and identifies each pulse as a dot or dash.
4. **Decoding:** The received Morse sequences are matched against a predefined lookup table containing alphabets (A–Z) and digits (0–9).
5. **Output:** The decoded message is displayed on the Arduino Serial Monitor.

## Technologies Used

- **Microcontroller:** Arduino Uno
- **Programming Language:** Embedded C/C++
- **Development Environment:** Arduino IDE
- **Signal Detection:** LDR and LM358
- **Communication:** Optical wireless communication

## Applications

- Optical communication systems
- Morse code transmission and decoding
- Embedded systems and sensor interfacing
- Light-based wireless data transmission

## Future Improvements

- Improve detection accuracy using a photodiode or phototransistor.
- Implement automatic Morse code transmission.
- Introduce noise filtering to minimise ambient light interference.
- Develop a graphical interface for displaying decoded messages.

## Learning Outcomes

- Arduino programming and embedded systems
- Sensor interfacing and signal conditioning
- Pulse duration measurement
- Morse code encoding and decoding
- Optical wireless communication
