A revolver module (no actual projectiles) containing and ESP32 and an IMU designed for a quick draw game between 2 devices. The device could theoreticlaly be reprogrammed as a game controller. This was made for week 5 of hack club's half life event. Note that the BOM.csv is for 2 devices.

![alt text](images/Wiring.png)


## How it works
A built in speaker annouces when to fire, The trigger is connected to a microswitch which the ESPs uses to detect a fire. The 2 devices compare the time of shot to figure out which of 2 devices fired firs. The IMU ensures the shot would have hit the other person.
A solenoid is included to simulate recoil, the 12V solenoid is overloaded with a voltage of around 28V, which is controlled by a mosfet. A capacitor is used so the batteries can properly keep up with the demand.

## Wiring
![Wiring](images/Wiring.png)

## Assmebling
![Top View](images/Top_view.png)
Figure out the rough length of the wires first, leave plenty of slack.
Solder all the wires onto the Esp, before slotting it in position in the first half
Do the same for the oled screen

![Inside1](images/Inside1.png)
Place the solenoid in its slot and screw in the first 2 screws at the top using self threading M3 screws (I'm not sure if these screws would actually have an impact but even if they don't, it should still be structually sound)

Place the rest of the components in their respective slots and wire them up, most can be secured with a little hot glue or foam tape. The button is the only one requiring screws (M2). Seperate the circuit involving the ESP with the circuit involving the solenoid. The 2 slots near the top is meant for the 3300uf capacitor and the mosfet.

The IMU doesn't have a clear outline on where it should go. Use foam tape, place it on the walls just below the MCU with a straight orientation (this is so vibration has less of an effect on it).

For other components without a clear position such as the resistors and the 470 uf capacitor, they can be placed after everything else. Wire them first, then simply attach them with tap or hot glue. 

![Inside2](images/Inside2.png)
The MAX98357 and Speaker are last as they are going to be attached to the other half, use a little bit of hot glue or foam tape to secure both after wiring them

The 2 halfs can now be screwed together, make sure the axle for the trigger cleanly connects.

Screw in the top cover for the IMU.

Finally, add batteries and screw in the battery cover.


## Flashing firmwware
The firmware can be flashed by downloading the firmware folder, opening as an esp-idf project, and flashing. However if you don't have the esp-idf framework installed or don't know how to use it, you can use python to flash the precompiled binaries through esptool

1. Install esptool``` pip install esptool ```
2. navigate to Firmware
3. run the following command
```python -m esptool --port PORT --baud 460800 write_flash @build/flashing_args```
replace PORT with the COM number of the esp if you're on windows, or the port on mac or linux.
