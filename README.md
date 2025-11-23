***__WIP__***

If you have the misfortune of reading this, it's too late to turn back now!
# Project Description
A small attachable bike dashboard, which displays speed and GPS directions. As an avid cyclist and someone really bad with directions, I decided to put my embedded knowledge to good use and make this project! 

# Design
## Software
![Architectureeee](architechture.svg)

### How are we calculating speed?
Well this is where the GPS module comes in! Now it's NMEA sentences also provide speed, but I thought it'd be a bit more fun if we calculated speed from the coordinates. We take in two sets of measurements {latitude, longitude, time} from the RMC message as it provides all three: 
- `φ, λ` – latitude & longitude (**in radians**)

Below we use Haversine formula (https://en.wikipedia.org/wiki/Haversine_formula) 

```math
a = \sin^2\left(\frac{\Delta \phi}{2}\right) + \cos(\phi_1) \cdot \cos(\phi_2) \cdot \sin^2\left(\frac{\Delta \lambda}{2}\right)
``` 
Now we can calculate the angular distance of the Earth (getting fancy)
```math
c = 2 \cdot \text{atan2}(\sqrt{a}, \sqrt{1 - a})
```
```math
d = R \cdot c
```
```math
v = d / \Delta t
```
### Interfacing with the WINC1500
The WINC1500 software library was built for Atmel host MCUs... so rather than switching MCUs, I decided to create my own bsp and my own bus wrapper. 

## Hardware
### Hardware Design Choices
- **STM32L4** - Since this is mainly going to be powered by a power bank or a battery pack, I opted to go for the STM32L4 (Might switch to F4 since cheaper) since it is known for being a low power MCU. Why the STM over the ESP32? I wanted to try using an external SoC and interface it with a host MCU. 
- **SSD1306** - Tons of existing examples/libraries for STM32 support and also BRIGHT (+ Small)
- **NEO-6M** - Cheaper than alternatives and looks easy to use 
- **ATWINC1500** - Good support and existing libraries + cheaper than alternatives + easy to design PCB for (Other alternatives looked at were the CC3135 & ESP8089)
### Schematic + PCB
Work in Progress

