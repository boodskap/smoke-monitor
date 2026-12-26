# Smoke Monitor

A box for the ceiling that beeps when its optical sensor sees smoke, and reports it by radio. You can print and build it yourself, to learn from or to develop further. It runs from a battery pack that snaps out and charges with an ordinary USB cable.

> [!CAUTION]
> **This is an uncertified proof of concept. It must not replace a certified smoke alarm.** Nobody has tested it with smoke. Do not rely on it to protect anybody. If you need a smoke alarm, buy a certified one.
>
> - **Never test it with real smoke or fire**, and that includes matches, incense, cigarettes and smoke spray. That belongs in a laboratory that is equipped for it. There is a [harmless check of the electronics](#checking-it-without-smoke) below.
> - **Its alarm level is an estimate.** It can sound too late, or not at all.
> - **Print all five parts from this version, and do not mix them with older ones.** The first case, lid, pack shell and pack cover were too weak in our simulation, and the pack could have fallen. In all files from before 25 December 2026, 17:30 UTC, the bar and the button also sit in other places.

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.
>
> **This product works with mains power or safety. Have a qualified person check it before use, and don't rely on it as your only protection.**

| Closed | Battery pack tipped out |
|---|---|
| ![The closed monitor: a vented hood over the sensor, a red test button and the word SMOKE](docs/images/closed.png) | ![The turning bar set aside and the battery pack tipped out of the case](docs/images/pack_out.png) |

The case is 85 × 101 × 24 mm, and 37 mm at the hood. A turning bar holds the battery pack in. The pictures show it lying on its back. On the ceiling, the hood points down.

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

## If it sounds

Behave as if there were a fire, also when you think that it is a false alarm:

1. Wake everybody and get out. Stay low if there is smoke, and close doors behind you. Do not stop to look for the cause or to collect things. Use the stairs and not the lift.
2. Call from outside. 112 is India's emergency number, and 101 is the usual one for the fire service. Check the numbers for your area before you need them.
3. Do not go back in.

## What it does

- **Beeps by itself**, with or without the receiver, once its sensor has read above the alarm level three times in a row. That is about five seconds. The alarm also runs while the radio is busy.
- **Reports it** to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass it on to [Boodskap](https://boodskap.io), an IoT platform. It can also report to a LoRaWAN gateway instead.
- **Watches its own sensor.** The chamber always scatters a little light. If that light disappears, or dust builds up, it chirps and reports `sensor_fault`.
- **Warns of a low battery** with two chirps a minute, for as long as the battery can. When there is little left, it stops the radio first and keeps the alarm.
- **Has a button** that tests the sound and the radio, and silences an alarm for nine minutes.

## What it can't do

- **Work without its battery.** While you charge the pack, **there is no alarm**. Build a second pack to swap in.
- **Notice every fire.** Smoke has to reach it. A closed door, a draught or a high ceiling can keep smoke away, and a fire can spread faster than smoke gets there.
- **Tell smoke from steam**, cooking fumes, dust, incense or insect spray. Expect false alarms.
- **Notice gases.** It does not notice carbon monoxide or cooking gas.
- **Wake everybody.** Its beeper is small, and we have not measured how loud it is. It does not set off other alarms in the house.
- **Say how much smoke there is.** It only reports yes or no.

## How it fits together

![Cutaway of the smoke monitor under a ceiling: the sensor behind its vented hood, the buzzer and the radio in the middle, the battery pack at the other end with a turning bar under it](docs/images/cutaway.png)

![Exploded view of the smoke monitor with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model and show the hand-wired version. Small details on the bought boards are simplified. The cutaway leaves out the test button and the radio, so that the rest can be seen.

## Parts and cost

About **₹9,900** before delivery, and three quarters of that is the sensor board. The prices that are not marked "est." were on shops' pages in December 2026. The home receiver is separate and costs about ₹3,100. One receiver serves all your sensors.

| Part | About ₹ |
|---|---|
| Smoke 2 Click by MikroElektronika, MIKROE-4299, with Analog Devices' ADPD188BI sensor and its smoke chamber ([Tanotis](https://www.tanotis.com/products/sparkfun-mikroe-smoke-2-click)) | 7,475 |
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| Active buzzer board, 3.3 to 5 V, **"low level trigger"** ([Robocraze](https://robocraze.com/products/active-buzzer-module)) | 25 |
| Push button PBS-110, normally open, 7 mm thread ([FlyRobo](https://www.flyrobo.in/pbs-110-push-button-switch-press-through-green)) | 29 |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 339 |
| TP4056 charger board, USB-C, with protection: B+, B−, OUT+ and OUT− pads ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb), which stops charging when the cell is too hot or cold. Nobody has made or tested that one yet | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 149 |
| Screws: 3 M2.5 × 8 mm pan head, 4 M2.5 × 8 mm countersunk, 1 M3 × 16 mm pan head | 35 (est.) |
| About 95 g of PETG filament | 110 (est.) |
| Wire, heat-shrink tube, foam mounting tape, foam, fine steel mesh, epoxy, 4 ceiling screws 4 × 40 mm with plugs that suit your ceiling. Heads at most 8 mm wide and 4 mm high | 180 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

> [!NOTE]
> **Check that the sensor board can be had before you buy the rest.** We could not confirm that an Indian shop has it in stock. Another board with the ADPD188BI can work too, if it brings out the sensor's I²C wires, powers its blue light and carries the maker's smoke chamber. It then needs its own place in the case and a new look at the alarm level. The usual MQ-2 gas sensors are no substitute. They need a heater, which would empty this battery in hours, and they react to gases rather than to smoke.

## Printing

> [!TIP]
> Measure the sensor board, the spring contacts, the charger board and the battery cell before you print. Their sellers do not state every size. If yours differ, change `sensor_l`, `contact_l` and `contact_w` in [`case.part.txt`](hardware/source/case.part.txt) and `board_l` in [`pack.part.txt`](hardware/source/pack.part.txt). The sensor board was taken as 57.2 × 25.4 mm, with a chamber up to 20 mm across and 12 mm high in its middle. The pack is made for a cell of 50 × 34 × 10 mm and leaves about 2 mm above it, because these cells vary and swell a little with age. Do not press in a larger one.

Use PETG and 0.2 mm layers. Do not use PLA, which slowly gives way under a load. Nothing needs supports, and the files already lie the right way up. The roof of the hood bridges 26 mm. **The walls and the infill carry the weight, so do not print with less than this:**

| File in [`hardware/stl`](hardware/stl) | Copies | Walls | Infill |
|---|---|---|---|
| `case.stl`, `lid.stl` | 1 each | 6 | 50 % |
| `pack_shell.stl` | 1, or 2 with a second pack | 4 | 30 % |
| `pack_cover.stl` | 1, or 2 with a second pack | 4 | 60 % |
| `pack_lock.stl`, the turning bar | 1 | 4 | 60 % |

[`smoke_monitor_plate.3mf`](hardware/smoke_monitor_plate.3mf) holds all five together. Check that your slicer shows the settings above, and [`smoke_monitor.step`](hardware/smoke_monitor.step) is for changing them in a CAD program. The pack is the final one of our other indoor sensors. Do not use a pack shell or cover that was printed from older files.

### Will it hold?

It hangs over people's heads, so we simulated the printed parts at 40 °C. The number says how many times the load the part would carry before it gives way. We aimed for at least 2.

| Load | Weakest part | Times |
|---|---|---|
| 5 kg pull at the hood | lid / case | 2.3 / 4.0 |
| 2 kg pull at the pack, bar closed | bar / case at the bar | 4.2 / 3.4 |
| 2 kg pull at the pack, bar open | catch (rough result) / pack cover / pack tabs / case at the tabs | 2.3 / 2.6 / 2.4 / 2.1 |
| Its own weight and more for ten years, bar closed | case / bar | 12 / 16 |
| Pressing the catch to let the pack out | pack shell | 3.0 |
| 100 g for ten years on the catch alone, bar open and without the cover's help | pack shell | **1.0, too low** |

**So always close the bar.** The catch only holds the pack while you turn it.

These are computer estimates, not a test. They leave out the ceiling, its plugs and all the screws, a fall, and a hotter place than 40 °C. A poor print can be less than half as strong, so do the pull test below.

## Wiring

![Wiring diagram with every part named](docs/images/wiring.png)

Also as a [PDF to print](docs/wiring_diagram.pdf).

| From | To |
|---|---|
| Battery pack +, − | XIAO BAT+, BAT− pads |
| Sensor board 3V3, GND | 3V3, GND |
| Sensor board SDA, SCL | D0, D7 |
| Buzzer board VCC, GND, I/O | 3V3, GND, D6 |
| Test button | D6 and GND |

The buzzer and the button share one pin, because the radio leaves only three free. The program pulls the pin low to sound the buzzer, and a press does the same. So a press sounds the buzzer even if the program has stopped.

The radio board uses D1 to D5 and D8 to D10, so leave those free. The BAT pads are under the XIAO: solder that lead before the radio board covers them.

### Cut the XIAO's D0 pin first

The radio board has a 10 kΩ resistor from D0 to 3V3 and a small button from D0 to GND. We found both in Seeed's board files. The sensor's data wire uses D0, so a press of that button, or a damaged one, would stop the sensor from being read. Do this **before you join the two boards**:

1. Hold the XIAO with its USB socket at the top, seen from above. D0 is the first pin on the left. Cut that pin flush with its black strip, so that it cannot reach into the radio board. If the pin strip is not soldered yet, pull that one pin out of it instead.
2. Solder the wire for SDA to D0 on the XIAO itself.
3. Join the boards. With no battery, no USB and nothing else on the D0 wire, measure between D0 and 3V3. **The meter must not show about 10 kΩ.** If it does, the pin still touches the radio board.

If the data wire is ever held low or comes off, the monitor reports `sensor_fault` and chirps.

### Preparing the sensor board

Compare each step with the maker's page and schematic, because we have not had the board in our hands.

1. Set **all** of its interface jumpers to I²C. With some of them on SPI, it does not answer.
2. Set its logic voltage to 3.3 V. Leave its 5V pin unconnected.
3. Set the supply of its blue light to the board's own boosted voltage.
4. Take off its power light, or the resistor beside it. We guess that the light uses about 1 mA. That alone would shorten the battery's life from about a year to about two months.
5. Leave the smoke chamber on. Keep glue, solder smoke and dust away from it.

## Circuit board

The pictures of the board are [at the top of this page](#smoke-monitor).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/smoke_monitor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

What is different from the hand wiring:

- **No pin has to be cut.** The board leaves the radio board's D0 pin open, so its resistor and its button are gone. The radio board plugs into the board and **not** onto the XIAO.
- A transistor and a bare 3 V buzzer replace the buzzer board. A press of the test button still sounds it without the program.
- A MOSFET keeps a reversed battery away from the XIAO. Check the polarity with a meter all the same.
- The smoke sensor stays on its bought board and gets a plug. By calculation, the battery lasts as long as before.

### Ordering it

Everything is in [`hardware/pcb`](hardware/pcb): the KiCad 9 project, and in [`fabrication`](hardware/pcb/fabrication) the [files for the board maker](hardware/pcb/fabrication/smoke_monitor_gerbers.zip), the [parts list](hardware/pcb/fabrication/smoke_monitor_parts_list.csv), the placement file, the [schematic](hardware/pcb/fabrication/smoke_monitor_schematic.pdf) and an [assembly drawing](hardware/pcb/fabrication/smoke_monitor_assembly_drawing.pdf). Order 2 layers, 1.6 mm, with a lead-free finish. The small parts can be fitted by the maker or by hand. The sockets, the buzzer and the two radio boards are soldered by hand. We have not priced the board.

Not confirmed, so measure first: the height of the radio board's sockets (8.5 mm assumed) and the buzzer's pins (7.6 mm apart). Compare the pins of the SS8550 transistor with its data sheet: 1 base, 2 emitter, 3 collector.

| Plug | Goes to |
|---|---|
| `BATT`, JST PH, 2 pins | Spring half of the pack's contacts, + and − as marked |
| `SENSOR`, JST XH, 4 pins | Sensor board: 3V to 3V3, G to GND, DA to SDA, CL to SCL |
| `TEST`, JST XH, 2 pins | Test button, either way round |

### Putting the board together

1. Solder the small parts, then the sockets. The buzzer's plus goes to the hole marked + inside its circle.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Put the XIAO on with these wires through the two inner holes marked + and −. Check that they touch nothing else. Solder the 14 pins and the two wires, and cut everything under the board to 2 mm or less.
3. Solder two rows of 7 pins for the radio board.
4. With a meter, check that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. Plug the radio board on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
6. Give it power by USB, without the battery, and load the program. **Do this before the board goes into the case**, because a wall is in front of the USB socket there.
7. Unplug the USB cable and take the radio board off once more. Fasten the board with three **M2 × 5 mm** screws, one of them under the radio board. Longer ones come through the back of the case. Plug the radio board on again, the same way round.
8. Check the polarity of the battery lead with a meter, and plug it in with no USB connected.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/smoke_monitor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

It beeps once when it starts. If it beeps all the time instead, your buzzer board is of the "high level trigger" kind. That one does not work here: change the board, not the program.

## Checking it without smoke

Do this on the table. It tests the electronics, the program and the radio. It does **not** show that the sensor notices smoke. Only a laboratory can show that.

1. Connect the battery pack. It beeps once.
2. Press the button briefly. You hear a beep, then the alarm's pattern once: three beeps. The receiver shows a new report.
3. Leave it alone for three minutes in clean air. Then hold the button for ten seconds and let go. The buzzer sounds while you hold it. Two short beeps afterwards mean that it has learnt clean air, and the receiver shows that `sensor_fault` is off.
4. Pull the SDA wire off the sensor board. After about 20 seconds, the receiver shows `sensor_fault`, and it chirps once a minute.
5. Put the wire back. The fault goes off within about 15 seconds.

## Putting it together

![Inside of the case: the sensor board in its own compartment at the far end, the radio and the buzzer in the middle, the battery pack at the front](docs/images/inside.png)

1. Glue the spring half of the contacts into the case's tower, with its wires led out through the opening.
2. Wire the pack: cell red to B+, black to B−, OUT+ and OUT− to the flat half of the contacts. Keep the cell's bare wires apart all the time, and do not solder onto the cell itself.
3. **Before you glue the pack's contacts, check with a meter that plus meets plus, and that the magnets attract.** Let this half find its place on the other one, and then glue it. Screw on the pack's cover, and charge the pack until its light shows that it is full.
4. With hand wiring, stick in the radio, and the buzzer so that it lies under its slots. With the [circuit board](#circuit-board), screw the board onto its three posts instead. Keep the antenna flat along the outer wall, away from the battery.
5. Lay the sensor board's four wires through the notch at the top of the dividing wall. Tape the board's short ends onto the two ledges, with the chamber facing you. Then **close the notch with foam**, so that air from inside the case does not push the smoke away.
6. Stick fine steel mesh, with holes of about 1 mm, behind the hood's slots if you can. It keeps insects out. Fit the button into the lid. Leave the lid off until the case is on the ceiling.

### Teaching it clean air

Each sensor sees a little light in clean air, and a different amount in every unit. Until it has learnt that, it reports `sensor_fault` and chirps every ten minutes. It then takes its lowest reading so far for clean air, and **may miss smoke that was there when it started**.

1. Hang it in its place, in clean air: no cooking, steam, incense or dust. Wait three minutes.
2. Hold the button for ten seconds and let go. Two short beeps mean that it has learnt. One long beep means that the reading was not steady for two minutes, or not believable: try again a little later.

Do it again after you clean it or change the sensor. Do **not** do it to stop an alarm that keeps coming back.

### Where to put it

Smoke rises, so the ceiling is the place. Common advice for bought smoke alarms is:

- one in every bedroom, one outside the bedrooms, and one on every floor;
- near the middle of the ceiling, at least 30 cm from walls and lamps;
- not in the kitchen, the bathroom or the garage, and not close to a fan, an AC or a window.

Four screws hold the case: two behind the pack, and two beside the sensor board. The boards go into the case first. Then fit it in this order:

1. Screw the case to the ceiling with all four screws, with the lid still off. Hold a card over the sensor's chamber to keep the dust out. Drive the screws in fully, so that their heads cannot press on the battery.
2. Have someone hold the lid while you put it on, because the button's wires join it to the case. Fasten it with its four countersunk screws.
3. Screw the bar onto the lid with the M3 × 16 screw, just tight enough that it still turns by hand but does not turn by itself.
4. Turn the bar toward the word SMOKE. Put the pack's two tabs into the slots, and press the other end up until it clicks.
5. **Turn the bar over the pack.**

> [!WARNING]
> - **Pull before you trust it.** With the bar closed, pull down at the pack and at the hood with about 2 kg, first on the table and then on the ceiling. Nothing may crack, move or come loose. Look at the bar, the catch and the screws at every charge, and print a part again if it has a crack or white marks.
> - Do not hang it over a bed or a cot. The hold has not been tried with printed parts.
> - Use the plugs that are made for your ceiling. A false ceiling board needs its own kind.
> - Use a steady ladder, switch off the ceiling fan first, and check that no cable runs where you drill.

## Setting it up

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The monitor has its own card there.
2. Open the card's settings to give it a name.

It reports every hour, at once when something changes, and every two minutes while there is smoke:

| Name | Meaning |
|---|---|
| `smoke` | the alarm is on |
| `sensor_fault` | the sensor is missing, much weaker than before or dusty, or it has not learnt clean air |
| `battery_mv`, `battery_low`, `charging` | its battery |

The time between reports, `period_s`, is the only setting of its own. **The alarm cannot be turned off or made less sensitive by radio.** Its levels are in `config.h`. You can also change `period_s` by USB: connect the XIAO to a computer, open the Arduino IDE's Serial Monitor with line ending "New Line", and type `help`.

If no report has come for a few hours, the monitor may be dead. Look at it.

### What the sounds mean

| Sound | Meaning |
|---|---|
| Three beeps, a pause, and again | Smoke alarm. Once only, after a press of the button, is the test |
| A chirp every 10 seconds | Smoke alarm that you have silenced. It sounds again after nine minutes, or if the smoke doubles |
| A chirp every minute | The sensor needs checking or cleaning |
| Two chirps every minute | The battery is low |
| A chirp every ten minutes | It has not learnt clean air yet |
| One beep | It has started |

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Over USB, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. To change a setting, send a downlink on port 1, such as `{"period_s": 7200}`. `{"link": "receiver"}` goes back to the home receiver.

A gateway does not say whether it heard a report, and it limits how often a sensor may send. The home receiver is the better choice here.

## How it decides

Every two seconds, the sensor sends 14 very short flashes of blue light and 14 of infrared light into its chamber. Smoke scatters some of it back. The program compares both with what it learnt in clean air. If either is above its alarm level three times in a row, the alarm sounds. It ends after a minute at less than half of that level.

Slow changes by dust and age are followed, at most by half of the alarm level and over at least 24 hours. When that limit is reached, it reports a fault instead of becoming less sensitive.

**The alarm levels are starting points.** They are 600 counts for blue and 400 for infrared, `BLUE_ALARM` and `INFRARED_ALARM` in `config.h`. We estimate them at about 1.4 and 0.6 nW/mW, a little below the values that Analog Devices names in its application note AN-1567. That estimate uses typical figures. It does not include the spread between sensors or their change with temperature. Smouldering and flaming fires also look different in the two colours. Comparing them would help to tell smoke from steam, and this program does not do that.

## Battery

By calculation, a full pack lasts **about a year**: roughly 3.7 mAh a day from about 1500 usable mAh. This is not measured. The largest unknown is what the sensor board's own converters use. With the board's power light left on, expect about two months.

It chirps when the battery gets low. Charge it within a few days. To take the pack out, hold it with one hand and turn the bar toward the word SMOKE. Press the catch at the pack's end toward the pack, and pull that end down. It comes free, so keep hold of it. Charge it with a USB cable, and put it back at once or swap in a second pack. **Turn the bar over it again**, and press the test button.

> [!WARNING]
> - **No pack, no alarm.** It gives no sign of its own while the pack is out.
> - Charge the pack on a hard surface where you can see it, at room temperature, not on the ceiling and not while you sleep. Its charger board gets warm, so keep the slots open.
> - Lithium cells can burn. Do not use a swollen, dented or unprotected cell. If the pack bulges, stop using it.
> - Do not carry a loose pack with keys or coins. Its contacts are live.
> - Some of these charger boards do not charge from a USB-C to USB-C cable. A USB-A to USB-C cable works.

## More cautions

- **The button does not test the sensor.** It tests the sound and the radio. The sensor's own check notices a dead or much weaker sensor, but not blocked slots.
- **Keep the slots open.** Do not paint or cover the hood. Dust it with a soft brush every few months.
- **The case can burn.** PETG and ASA are ordinary plastics, not flame-retardant ones.
- **News needs power.** If the receiver, the Wi-Fi router or the internet box is off, only the beeps tell you.
- **Uploading a new program** has to finish within two minutes, because a watchdog starts the chip again when the alarm program stops. Pressing reset twice avoids that.
- **Privacy.** Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the smoke monitor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 200 x 135 x 75 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

It is meant as a starting point that a company can take further. A smoke alarm is a safety product, so most of that work is testing and approval.

- **Test first, in a fire laboratory:** the response to smouldering and flaming test fires, time to alarm, and the airflow into this hood from every side. Then false alarms from steam, cooking and dust; heat, cold and damp; and drift over months.
- **Set the alarm properly.** Read the calibration that the sensor's maker stores in each chip, correct for temperature, and compare the two colours. Analog Devices offers its own smoke algorithm for this sensor.
- **Measure** the current, the battery's life, the loudness, the radio's range from a ceiling, and the hold of the pack, bar and ceiling screws after hundreds of changes, months of heat and a drop.
- **Make it louder.** Alarms to EN 14604 are commonly specified at 85 dB(A) at 3 m. A small buzzer at 3.3 V will hardly reach that. It takes a piezo horn with its own driver.
- **Make failure visible.** Add a light that blinks while it works, refuse to close without a pack, keep a small reserve so that it can chirp while the pack is out, and count down to a fixed end of life. Many bought alarms are replaced after ten years.
- **Electronics and case:** the next step after the circuit board above is one board with its own certified radio module and the bare sensor chip, which should also remove much of the cost and of the standby current. A flame-retardant plastic such as UL 94 V-0, an insect screen, a bar that cannot be left open, encryption on the home link, and alarms that set each other off.
- **Look into:** EN 14604 (smoke alarm devices) and UL 217 for home smoke alarms. For India, ask BIS and a test laboratory what applies now: IS 11360 is about smoke detectors for fire alarm systems, and IS 2189 about installing such systems. Also WPC equipment type approval for the radio, BIS registration for the cell (IS 16046 Part 2), UN 38.3 for shipping the cells, and the rules for battery and electronic waste. Rules change, so ask for the current list.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/smoke_monitor`](firmware/smoke_monitor) | The program. `smoke_monitor.ino`, `smoke_sensor.h` and `smoke_watch.h` are about smoke. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, the circuit board in `pcb`, and the source of the 3D model and its strength tests in `source` |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

The program compiles and links for the XIAO, and its computer tests pass with an imitated sensor. It has not run on a real board.

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has an MIT license too. The sensor's settings follow those in MikroElektronika's MIT-licensed driver.
