***__WIP__***

# Project Description
A small attachable bike dashboard, which displays speed and GPS directions. Why not use your phone? My phone's battery life sucks 🥀  

# Design
## Hardware
### Hardware Choices
- **STM32L4** - Since this is mainly going to be powered by a power bank or a battery pack, I opted to go for the L4. You might ask why overcomplicate things with an STM32, when there's the ESP32, well... (explanation is in progress)
- **SSD1306** - Tons of existing examples/libraries for STM32 support and also BRIGHT (+ Small)
- **NEO-6M** - Cheaper than alternatives and looks easy to use 
- **ATWINC1500** - Good support and existing libraries + cheaper than alternatives + easy to design PCB for (Other alternatives looked at were the CC3135 & ESP8089)
### Schematic + PCB
Work in Progress

## Software
![Architectureeee](arch.svg)

### How are we calculating speed?
Well this is where the GPS module comes in, we take in two sets of measurements {latitude, longitude, time}:
- `φ, λ` – latitude & longitude (**in radians**)

```math
a = \sin^2\left(\frac{\Delta \phi}{2}\right) + \cos(\phi_1) \cdot \cos(\phi_2) \cdot \sin^2\left(\frac{\Delta \lambda}{2}\right)
``` 
```math
c = 2 \cdot \text{atan2}(\sqrt{a}, \sqrt{1 - a})
```
```math
d = R \cdot c
```
```math
v = d / \Delta t
```



