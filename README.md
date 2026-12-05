# ECE 528/L - Robotics and Embedded Systems with Lab
**CSU Northridge**

**Department of Electrical and Computer Engineering**

## Light Detection (I2C)
The Light Detection (I2C) lab introduces the basics of I2C, through the integreation of a light sensor onto the MSP432P401 + TI-RSLK MAX. The light sensor in particular is called the BP-BASSENSORSMKII BoosterPack by Texas Instruments, which is used to measure light intensity and to control the behavior of the robot depending on the light exposure.

By the completion of this lab assignment, we were able to:
* Gain familiarity with the I2C Communication Protocol
* Configure the eUSCI module, in order to support I2C specifically
* Utilize the BP-BASSENSORSMKII, and developing the corresponding driver for experiementation 
* Verify the correctness of our outputs using an oscilloscope, and use the oscilloscope to observe the I2C transactions 
* Gather light data from the OPT3001 Light sensor


### Pre-lab Questions

1. Lux is illuminance: one lumen per square metre. The formula is `lux = 0.01 * 2^E * R`, where E is its upper four bits and R is its lower twelve bits. 

2. 
| ADDR pin connection | Hex address |
| --- | --- |
| GND | 0x44 |
| VDD | 0x45 |
| SDA | 0x46 |
| SCL | 0x47 |

3. A struct in C is a tool that groups named data members in one object, useful for related values such as a sensor reading. 

```c
#include <stdio.h>

struct Pair {
    int a;
    int b;
};

int main(void)
{
    struct Pair values = {12, 34};
    printf("first = %d, second = %d\n", values.a, values.b);
    return 0;
}
```

### Components Used
| Description | Quantity | Manufacturer |
| ----------- | -------- | ------------ |
| BP-BASSENSORSMKII BoosterPack | 1 | Texas Instruments |
| MSP432 Launch Pad | 1 | Texas Instruments |
| USB-A to Micro-USB Cable | 1 | N/A |
| TI-RSLK MAX Chassis  | 1 | Pololu |
| Oscilloscope  | 1 | N/A |
| Oscilloscope Probes  | 3 | N/A |
| Jumper Wires | 4+ | N/A |
| Breadboard | 1 | N/A |


## Analysis and Results
This is the terminal output of the ambient light sensor, which initializes the transaction: 
![I2C Transaction](images/ece528L_i2c_transaction.jpeg)

## Known Issues and Limitations
Our implementation successfully demonstrated communication between the MSP432 and BP-BASSENSORSMKII, and the oscilloscope results were verified by the instructor.  However, the output results don't look as sharp as the example demonstrated in the lab instructions file. Although the displayed waveforms differed visually from the lab example, our capture used different acquisition settings. This exercise reinforced the importance of considering both firmware timing and oscilloscope settings when interpreting measured signals.


### Author Contribution
| Lab Report Contributions| Group Member | Implementation Contributions | Group Member |
| ---- | ------------ | ------- | ------- |
|Overview | Feranmi | Source Code | Feranmi |
| Analysis and Results | Brandon | Oscilliscope Testing | Brandon |
| Known Issues and Limitations | Brandon | bug fixes to code |
| Author Contribution | Brandon & Feranmi |
| References | Feranmi |


### Post-lab Questions
1. This would increase the RC time constant. SCL and SDA rising edges become slower and more rounded, reducing the time at a valid high level; sufficiently large resistance causes timing violations. 

2. Devices share SDA, SCL, and a common ground, with distinct addresses on the same bus. The controller begins a transaction with START, an address, and a read/write bit. The addressed peripheral acknowledges and participates. The software then selects when to communicate and which internal register to access. 

3. Advantages of I2C: (1) only two shared signal lines, (2) multiple addressable peripherals without a separate chip-select wire for each, (3) and ACK/NACK feedback after each byte. Disadvantages of 12C: (1) pull-up resistance and bus capacitance would constrain the speed and wiring length, (2) address and acknowledgement overhead reduce payload throughput, and (3) fixed address collisions require address selection, a multiplexer, or a separate bus.

4. 2.6 µs, which is between the serial clock falling edges. Frequency = 384.8 kHz. This would be slightly lower than the expected 400 kHz.

### References
[1] Texas Instruments, MSP432P401R SimpleLink Microcontroller LaunchPad Development Kit (MSP-EXP432P401R) User’s Guide, SLAU597F, rev. F, Mar. 2018. Accessed: Oct. 9, 2026. [Online]. Available: LaunchPad user’s guide.

[2] Texas Instruments, Texas Instruments Robotics System Learning Kit User Guide, SEKP166, 2019. Accessed: Oct. 9, 2026. [Online]. Available: TI-RSLK MAX user guide.

[3] Pololu Corporation, “Bumper switch assemblies for Romi/TI-RSLK MAX,” schematic diagram, 2019. Accessed: Oct. 9, 2026. [Online]. Available: Bumper switch assemblies schematic.

[4] Texas Instruments, "BP-BASSENSORSMKII Evaluation board," [Online]. Available: https://www.ti.com/tool/BP-BASSENSORSMKII#tech-docs. [Accessed: Dec. 4, 2026].

[5] Texas Instruments, Code Composer Studio User’s Guide, ver. 20.2.0. Accessed: Oct. 9, 2026. [Online]. Available: Code Composer Studio documentation.

[6] Microsoft, “Documentation for Visual Studio Code.” Accessed: Oct. 9, 2026. [Online]. Available: Visual Studio Code documentation.

[7] Keysight Technologies, Keysight InfiniiVision 1200 X-Series and EDUX1052A/G Oscilloscopes User’s Guide, 3rd ed., manual no. N2137-97015, Jan. 2020. Accessed: Oct. 9, 2026. [Online]. Available: Oscilloscope user’s guide.

[8] Texas Instruments, “Debounce a switch,” application brief SCEA094, Oct. 2020. Accessed: Oct. 9, 2026. [Online]. Available: Debounce a switch.