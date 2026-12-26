# Fall Monitor

A small radar box for the ceiling of a dry room. It looks for a person who has fallen, beeps, and sends an alarm by radio, without a camera, a microphone or anything to wear. You can print and build it yourself, to learn from or to develop further.

> [!CAUTION]
> **This is an uncertified proof of concept. It can miss falls, and it must not be anyone's only way to get help.**
>
> - Somebody who may fall also needs a phone or a certified call button within reach, and people who look in on them.
> - No alarm does **not** mean that all is well. Power, radio, internet or the radar can fail, and the radar can overlook a fall.
> - **Never fall on purpose to test it, and don't ask anybody else to.** [Check it](#check-it) has harmless checks.
> - Have someone qualified check the ceiling mount before you use it.

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.
>
> **This product works with mains power or safety. Have a qualified person check it before use, and don't rely on it as your only protection.**

| Closed | Battery pack tipped out |
|---|---|
| ![The closed unit: the radar's window and the beeper's slots in the lid, and the battery pack with a bar across](docs/images/closed.png) | ![The bar turned aside and the battery pack tipped out of the case](docs/images/pack_out.png) |

The case is 84 × 123 × 32 mm with the bar. It is drawn lying on its back. In use, this side faces the floor.

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

## What it does

- **Reports a possible fall at once** as `fallen`. It also gives three short beeps every half minute, for the first five minutes.
- **Sends it by radio** to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass it on to [Boodskap](https://boodskap.io), an IoT platform. It can also report to a LoRaWAN gateway instead.
- **Tells whether somebody is in the room,** as `presence`.
- **Tells when its radar has gone silent** or doesn't take its settings, as `sensor_fault`.
- **Goes on in a power cut,** for about five hours by calculation. It runs from a USB phone charger.

## What it can't do

- **Catch every fall.** The radar's maker claims 90 % recognition in its [data sheet](https://files.seeedstudio.com/wiki/mmwave-for-xiao/mr60/datasheet/MR60FDA2_Fall_Detection_Module_Datasheet.pdf). We have not tested that, and even then it would miss one fall in ten. Expect trouble with a slow slide from a chair or bed, or a fall behind furniture.
- **Tell a fall from sitting on the floor.** It goes by height. Prayer, yoga, playing children, pets or a mattress on the floor can cause false alarms.
- **Watch more than one person,** or a large room. It is meant for one person alone, in an area of 3 × 3 m at most.
- **Work in a shower or a wet bathroom.** This box is not sealed against water, and moving water disturbs the radar.
- **Call anybody.** It only passes readings on. Who gets a message, and how, is up to the receiver or platform.

## Where to put it

![The unit flat on the ceiling, 2.2 to 3.0 m above the floor, watching up to 1.5 m to each side](docs/images/where_it_goes.png)

These limits come from Seeed's data sheet and its [guide](https://wiki.seeedstudio.com/getting_started_with_mr60fda2_mmwave_kit/). It has to hang flat on the ceiling and look straight down, not on a wall.

- **Measure the height from the floor to the radar's front** and set it in the program, see [Loading the programs](#loading-the-programs). A wrong height makes it miss falls.
- **Fix it with four screws and anchors that suit your ceiling, never with tape.** Look for cables and pipes before you drill. On a false ceiling, screw into its frame and not into a loose panel. Switch off a ceiling fan before you climb up, and have somebody hold the ladder.
- Keep it away from ceiling fans, moving curtains and plants, large metal parts and mirrors, a second radar, and ceilings that shake.
- Lead the cable along the ceiling and down the wall. Clip it every 30 cm, with the first clip close to the case, so that nobody can trip over it or pull at it.
- Turn the bar over the battery pack every time. If the pack's latch lets go, the bar should still catch it.

## How it fits together

![Cutaway of the fall monitor under a ceiling, with the radar kit behind the open window of the lid and the battery pack beside it](docs/images/cutaway.png)

![Exploded view of the fall monitor with its main parts named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified. The antenna, wires, contacts and screws are left out, and the cutaway also leaves out the beeper's name and the cable.

## Parts and cost

About **₹5,700** before delivery, if you have a spare phone charger and cable. Prices were on Indian shops' pages in December 2026, and those marked "est." are our estimates. The home receiver is separate and costs about ₹3,100. One receiver serves all your sensors.

| Part | About ₹ |
|---|---|
| Seeed MR60FDA2 radar kit, 60 GHz ([Fab.to.Lab](https://www.fabtolab.com/seeed-mr60fda-60ghz-mmwave-fall-detection-sensor-kit-xiao-esp32c6)) | 3,333 |
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| MT3608 step-up board, adjustable ([Robocraze](https://robocraze.com/products/mt3608-dc-dc-boost-module-2v-24v)) | 35 |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 339 |
| TP4056 charger board, USB-C, with protection: B+, B−, OUT+ and OUT− pads ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb), which stops charging when the cell is too hot or cold. Nobody has made or tested that one yet | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 149 |
| 2 Schottky diodes 1N5819 ([Robocraze](https://robocraze.com/products/1n5819-diode-pack-of-5), pack of 5) | 9 |
| Resettable fuse, 750 mA hold current | 10 (est.) |
| Active buzzer board, 3.3 to 5 V, **"low level trigger"** ([Robocraze](https://robocraze.com/products/active-buzzer-module)) | 25 |
| 3 resistors 1 kΩ, 1 resistor 10 kΩ, and a 470 µF 10 V capacitor | 20 (est.) |
| Screws: 4 M2.5 × 10 mm countersunk, 3 M2.5 × 8 mm and 1 M2.5 × 12 mm pan head; 3 pan head screws 4 × 40 mm and 1 countersunk screw 3.5 × 40 mm (head up to 7 mm wide), with anchors for your ceiling | 55 (est.) |
| About 95 g of PETG filament | 115 (est.) |
| Wire, heat-shrink tube, foam, mounting tape, 2.5 mm cable tie, cable clips, epoxy | 100 (est.) |
| USB phone charger with a BIS mark, 5 V and 2 A, and a USB-C cable with a straight plug, long enough to reach the ceiling | have one, or 250 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

These are the parts for wiring by hand. For the [circuit board](#circuit-board), its own [parts list](hardware/pcb/fabrication/fall_monitor_parts_list.csv) replaces the step-up board, the diodes, the fuse, the buzzer board, the resistors and the capacitor.

Buy the **MR60FDA2**, the fall detection kit. The MR60BHA2 looks alike, but it measures breathing and does not look for falls. We saw the radar kit's price in a search result, not on the shop's own page.

## Printing

> [!TIP]
> **Measure the radar kit before you print.** The length and width, 54 × 35 mm, are those of Seeed's own printable case, and the height of 22 mm is from a review. If yours differs, change `kit_l`, `kit_w` and `kit_h` in [`case.part.txt`](hardware/source/case.part.txt). It holds kits up to that size. For the contacts and the charger board, change `contact_l` and `contact_w` there and `board_l` in [`pack.part.txt`](hardware/source/pack.part.txt). The pack is made for a cell of 50 × 34 × 10 mm. Do not press in a larger one.

Use PETG with 4 walls and 0.2 mm layers. Give the case 25 % infill, the lid 30 % and the bar 60 %. Nothing needs supports, and the files already lie the right way up. Do not use PLA: the electronics are always warm.

| File in [`hardware/stl`](hardware/stl) | Copies |
|---|---|
| `case.stl`, `lid.stl`, `pack_lock.stl` | 1 each |
| `pack_shell.stl`, `pack_cover.stl` | 1 each |

[`fall_monitor_plate.3mf`](hardware/fall_monitor_plate.3mf) holds them all together, and [`fall_monitor.step`](hardware/fall_monitor.step) is for changing them in a CAD program. The pack is the same as in our other indoor sensors. **If your `case.stl` has only three holes for ceiling screws, download all files again:** the case, the pack and its cover have been made stronger since.

The lid has an open window over the radar kit, so that no plastic of ours is in the beam.

**These parts hang over people's heads.** Print one again if its layers split, and don't make the bar or the lid thinner. We simulated the loads that seemed worst, at 60 °C:

| Sudden load | Strength compared with the load |
|---|---|
| 50 N (about 5 kg) of pull on the cable, on the case | about 2.6 times |
| 20 N on the case's two far lid screws | about 2.7 times |
| 20 N on the bar's end, about 35 times the pack's weight | about 2.6 times |
| The same 20 N, where the bar pulls on the lid | about 2.2 times |

These are computer estimates for a typical print and not physical tests. In the same simulation, a poor print broke at about half of each load. All four ceiling screws were in place, so don't leave one out. The screws and your ceiling were not part of it.

## Wiring

![Wiring diagram with every part named](docs/images/wiring.png)

Also as a [PDF to print](docs/wiring_diagram.pdf).

| From | To |
|---|---|
| Battery pack +, − | XIAO nRF52840 BAT+, BAT− pads |
| Phone charger's cable | XIAO nRF52840's own USB-C socket |
| 1 kΩ resistor | Between its 5V and GND |
| Its 5V, and battery pack + | Each through its own 1N5819, stripe away from it, to the 750 mA fuse |
| Fuse, GND | Step-up board VIN+, VIN− |
| Step-up board VOUT+, VOUT− (5.0 V) | 5V and GND of the radar kit |
| 470 µF capacitor | Between VOUT+ and VOUT−, stripe to VOUT− |
| D7 of the radar kit, through a 1 kΩ resistor | XIAO nRF52840 D7 |
| D6 of the radar kit, through a 1 kΩ resistor | XIAO nRF52840 D6 |
| Buzzer board VCC, GND, I/O | XIAO nRF52840 3V3, GND, D0 (cut that pin first, see below) |
| 10 kΩ resistor | Between XIAO nRF52840 D0 and 3V3 |

The radar kit has a small board of its own inside, a XIAO **ESP32-C6**. The four wires go to that board's pads 5V, GND, D7 and D6. On D7 the radar speaks. On D6 our board tells it the height and the area to watch. The small board stays where it is. Seeed's [circuit drawing](https://files.seeedstudio.com/wiki/mmwave-for-xiao/mr60/sch/mmWave_Sensor_SCH_V1.0.pdf) shows these connections.

The two diodes pass on whichever voltage is higher, so the battery takes over at once in a power cut. The 1 kΩ resistor at 5V drains an idle charger, so that a power cut is noticed quickly. Leave D1 to D5 and D8 to D10 of the nRF52840 board free of wires. Its BAT pads are underneath: solder that lead before the radio board covers them.

**Cut the D0 pin before you join the two boards.** The radio board has a small button and a 10 kΩ resistor of its own on D0. Pressing that button would sound the beeper and short the pin.

1. Cut the XIAO's D0 pin flush with its black strip, so that it can't enter the radio board. D0 is the first pin on the left with the USB socket at the top.
2. Solder a wire to D0 on the XIAO itself, and leave its other end free. Then join the boards.
3. With no battery and no USB, measure between that wire and 3V3. A meter must **not** show about 10 kΩ. If it does, the pin still touches the radio board.
4. Only now connect the wire to the beeper's I/O, and our own 10 kΩ resistor from it to 3V3. The resistor keeps the beeper quiet while the board starts.

> [!WARNING]
> Once the 5 V wire is on the radar kit, leave the kit's own USB sockets empty. Two supplies would push against each other.

## Circuit board

The pictures of the board are [at the top of this page](#fall-monitor).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change. The radar kit stays a kit of its own and plugs in with four wires.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/fall_monitor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**It is not quite the same circuit as the hand wiring.** Its own MT3608 converter makes a fixed 5.0 V, so there is no screw to turn. A transistor drives a bare beeper instead of the buzzer board. A MOSFET protects against a reversed battery plug. The LoRa board's D0 is not connected, so **don't cut the XIAO's D0 pin** for this board.

| File in [`hardware/pcb`](hardware/pcb) | For |
|---|---|
| [`fall_monitor_gerbers.zip`](hardware/pcb/fabrication/fall_monitor_gerbers.zip) | Ordering the board: 2 layers, 1.6 mm, lead-free finish |
| [`fall_monitor_parts_list.csv`](hardware/pcb/fabrication/fall_monitor_parts_list.csv), [`fall_monitor_placement.csv`](hardware/pcb/fabrication/fall_monitor_placement.csv) | Having the small parts soldered by the board maker |
| [`fall_monitor_assembly_drawing.pdf`](hardware/pcb/fabrication/fall_monitor_assembly_drawing.pdf), [`fall_monitor_schematic.pdf`](hardware/pcb/fabrication/fall_monitor_schematic.pdf) | Building and reviewing it |
| `fall_monitor.kicad_pcb`, `fall_monitor.kicad_sch` | Changing it in KiCad 9 |

You solder these by hand: the XIAO, the LoRa board's pins, the two sockets and the beeper. All the other parts are 0805 or larger, or have legs, but the converter U3 is small and easier for the board maker.

1. Solder the small parts, then the sockets, the capacitor C6 with its stripe away from the "+", and the beeper with its plus at "+".
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Put the XIAO on with these wires through the two inner holes, plus to "+". Check that they touch nothing else, solder the 14 pins and then the two wires, and cut them all to 2 mm or less.
3. Solder two rows of 7 pins for the LoRa board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna. With this board, never plug the LoRa board straight onto the XIAO.
4. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. Power it from USB only, with no battery and no radar. **Measure 5.0 V between "5V" and "G" of the RADAR socket**, and load the program. Don't connect the radar if it is not between 4.8 and 5.2 V.
6. Unplug the USB cable. Check the battery plug with a meter, plus at "+", and plug it in.
7. Unplug the battery again before you connect the radar.

| Socket | Goes to |
|---|---|
| BATTERY, JST PH, 2 pins: +, − | The contacts in the case's tower |
| RADAR, JST XH, 4 pins: 5V, G, D7, D6 | 5V, GND, D7 and D6 of the radar kit's small board |

Ready-made leads come in both orders of wires. Go by the names on the board and a meter, not by the colours.

**In the case:** four M2 × 5 mm screws hold the board on its four posts. Longer ones come out through the back. The board takes the place of the step-up board, the buzzer and the radio in the steps below, and its beeper sits under the slots of the lid. The plug of the charger's cable then lies flat and may be up to 12 mm wide, 7 mm thick and 26 mm long.

**Not confirmed:** the height of the LoRa board's sockets, the beeper's pin spacing (7.6 mm) and the pin order of the SS8550 that you buy (1 B, 2 E, 3 C). Compare them with your parts before you order.

## Loading the programs

### 1. The radar kit's own board, before you wire it

As sold, it runs a home automation program with Wi-Fi. This step replaces that with one that does nothing. **The original is gone after that**; Seeed's wiki tells how to put it back.

1. In the Arduino IDE's Boards Manager, install **esp32 by Espressif Systems**.
2. Connect the kit by the USB socket of its small XIAO board. Open [`firmware/kit_board_quiet`](firmware/kit_board_quiet), choose **XIAO_ESP32C6**, and upload.

### 2. The XIAO nRF52840

**Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. In [`config.h`](firmware/fall_monitor/config.h), set `MOUNT_HEIGHT_M` to the height that you measured, in metres. `WATCH_LEFT_M` and the three after it make the area smaller, for example to leave out a bed. As sold, the radar watches only 0.5 m to each side, so our program sets 1.5 m.
4. Open [`firmware/fall_monitor`](firmware/fall_monitor), choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly. Do the same if an upload breaks off: while the program runs, a safety timer restarts the board after two minutes without a sign of life.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

## Putting it together

![Inside of the case: the radar kit at the top with a ceiling screw beside it, the step-up board, the buzzer and the radio below it, the battery cell and its charger at the bottom](docs/images/inside.png)

These steps are for the unit wired by hand. With the circuit board, skip step 1, and screw the board in at step 7.

1. **Set the step-up board first.** Power it, and turn its small screw until a meter shows 5.0 V between VOUT+ and VOUT−. It can take many turns. Only then connect the radar.
2. Glue the spring half of the contacts into the case's tower, with its wires led out through the opening.
3. Wire the pack: cell red to B+, black to B−, OUT+ and OUT− to the flat half of the contacts. Keep the cell's bare wires apart all the time, and do not solder onto the cell itself.
4. **Before you glue the pack's contacts, check with a meter that plus meets plus, and that the magnets attract.** Let this half find its place on the other one, and then glue it. Screw on the pack's cover, and charge the pack through its own USB-C socket until its light shows that it is full.
5. Open the radar kit and solder its four wires. Close it again, with the wires led out at a side that is free. You may have to file a small notch.
6. Tape the kit down between the low fences, on a little thin foam, front up. Which way round does not matter for the fit.
7. Tape down the step-up board, the radio, with its USB socket toward the cable slot, and the buzzer under its slots. If a sticker covers the buzzer's hole, take it off. Lay the LoRa antenna flat along the wall beside the radio, away from the battery and not in front of the radar.
8. Put the cable tie through the two slots beside the ceiling screw's hole, so that it runs through the groove on the back. Plug the cable into the XIAO nRF52840, lay it to the bottom of its slot, and pull the tie tight around it.
9. Do the first two checks [below](#check-it) on a table, before you climb a ladder. Then unplug the charger and take out the pack.
10. Hold the case against the ceiling and mark its four holes. Drill, and screw it on. The countersunk screw goes into the hole beside the radar kit, and needs a slim screwdriver. The other three heads must be under 8 mm wide and 3 mm high, with no wire under them.
11. Screw on the lid with the four countersunk screws. The kit's front should sit under the lid's two long rims. Then fit the bar with the 12 mm screw, just tight enough to turn it by hand.
12. Put the pack's two tabs into the slots, press the other end in until it clicks, and turn the bar over it. **Pull gently at the case, the pack and the cable.** Nothing may move.
13. Clip the cable to the ceiling close to the case, and plug in the charger.

## Check it

**Nobody has to fall for this.**

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The unit beeps once when it starts, and gets its own card there. After a minute or two, `fallen` and `sensor_fault` should be at no.
2. **Test alarm.** On that page, set `buzzer` to 0, wait until the unit has taken it, and set it back to 1. The unit beeps, and `fallen` is yes for about a minute. This tests the beeper, the radio and the message to your phone, but **not** the radar. Do it once a month, and tell everybody who gets the alarm first.
3. **Presence.** Walk about under it. `presence` turns to yes. Leave the room, and it turns to no after about five minutes.
4. **The radar.** With a second person in the room, a healthy adult lies down **slowly** on a mat below the unit, holding on to a chair, and stays there for a few minutes. An alarm shows that the radar notices somebody low down. If none comes, check the height in the program, and that the mat is inside the area. The radar may also ignore somebody who lies down so slowly. Skip this if getting up again is hard for you.
5. Pull out the charger with the battery in place. Within some seconds `mains_on` turns to no.

**Passing these checks does not show that it will notice a real fall.** If `sensor_fault` is yes, check the D6 and D7 wires and the 5.0 V.

## If it reports a fall

Copy this for everybody who gets the alarm:

> 1. Call the person, or go there at once. Send a neighbour if you are far away.
> 2. No answer, or hurt: call an ambulance. In India the number is **112** or **108**.
> 3. Don't pull the person up. If the head, neck, back or hip hurts, let them lie still, and stay with them.
> 4. Never ignore an alarm because the last ones were false.

`fallen` stays at yes until the radar has seen no fall for ten minutes, also if the person is up again. If the radar goes silent during an alarm, the alarm stays. **When `fallen` goes back to no, it does not mean that the person is well.** The beeps stop after five minutes, so silence does not mean that either.

## What it reports

It reports every five minutes, and at once when something changes. While `fallen` is yes, it reports every two minutes:

| Name | Meaning |
|---|---|
| `fallen` | somebody may have fallen, or a test alarm is on |
| `presence` | somebody has been seen in the last five minutes. Left out while the radar is silent |
| `sensor_fault` | the radar has been silent, or has not taken its settings, for a minute. **Don't count on it to notice a fall then** |
| `mains_on` | whether the charger gives power |
| `battery_mv`, `battery_low`, `charging` | its battery |

The unit can't tell you that it has lost its power or its radio link. Have your platform warn you when no report has come for 15 minutes, when `sensor_fault` is yes and when `mains_on` is no.

### Settings

| Name | First value | Meaning |
|---|---|---|
| `period_s` | 300 | Time between reports |
| `hold_min` | 5 | `presence` turns to no when nobody was seen for this many minutes |
| `buzzer` | 1 | 0 keeps it quiet, but the radio alarm still goes out. Changing 0 to 1 starts a test alarm |

Change these on the receiver's web page, over LoRaWAN, or by USB: connect the XIAO nRF52840 to a computer, open the Arduino IDE's Serial Monitor with line ending "New Line", and type `help`.

## Using a LoRaWAN gateway

For alarms, **we recommend the home receiver.** LoRaWAN limits how often a sensor may send. Only new falls and faults are sent early there, sometimes about a minute late, and the alarm is not repeated every two minutes. A message can also get lost.

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Over USB, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. To change a setting, send a downlink on port 1, such as `{"period_s": 900}`. `{"link": "receiver"}` goes back to the home receiver.

## Battery

The radar kit takes about 0.8 W all the time, so this is not a product for battery alone. In a power cut the pack should last **about five hours** by calculation: about 290 mA from about 1500 usable mAh, less for an ageing cell. This is not measured. When it is nearly empty, it reports only once an hour apart from alarms, and below 3.3 V its regular reports stop. The receiver and your router need power of their own to pass anything on during that time.

The XIAO nRF52840 recharges the pack with about 100 mA and gives up after 10 hours, which may not fill an empty one. After a long power cut, charge the pack through its own USB-C socket, in the case or out of it. To take it out, turn the bar aside, press the button at the pack's end toward the pack, and lift that end. Hold the pack while you do it, because it hangs above you, and stand on something firm. The monitor runs on without it, but not in a power cut.

> [!WARNING]
> - Charge the pack where you can see it, on a hard surface and at room temperature, not on a bed. Its charger board gets warm, so keep the slots open.
> - The pack stays on a charger all the time. Look at it every few months. If it bulges or its cover no longer sits flat, stop using it.
> - Do not use a swollen, dented or unprotected cell.
> - Do not carry a loose pack with keys or coins. Its contacts are live.
> - Some of these charger boards do not charge from a USB-C to USB-C cable. A USB-A to USB-C cable works.

## Privacy

It takes no pictures and records no sound, but when somebody is in a room, or falls, is personal. Ask the person it watches, and everybody who lives there, before you hang it up. Never use it on somebody in secret.

Readings to the home receiver are signed, so they cannot be forged without your key, but they are **not encrypted**. Somebody nearby with a LoRa radio could read them. LoRaWAN encrypts them. Decide who may see the readings on the platform that you send them to.

## Radio rules

The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. The radar sends with low power around 60 GHz. We could not confirm from an official source that this band is free to use in India, so ask before you go beyond an experiment. Other countries have other rules.

## Packaging

![The open box from above, with the fall monitor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 225 x 145 x 85 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

It is meant as a starting point that a company can take further.

- **Test first:** how many falls it catches and how many false alarms it gives in a week, with a crash test dummy or trained stunt people on mats, and never with older people. Then in real rooms with ceiling fans, furniture, pets, walking aids and more than one person. Then the backup time, the beeper's loudness, the warmth inside, the radio's range, and the ceiling mount with real loads and years of heat.
- **Close the known gaps:** a way for the person to call for help or to cancel a false alarm, an alarm that somebody has to confirm, a warning from the platform when the unit is silent, and height and area that can be set without a new upload.
- **Go from our board to a real one:** one board with its own certified radio module, in place of the two plug-on boards. Have the 5 V converter's layout, heat and radio noise measured.
- **Change the hardware:** the bare radar module with its own clean 3.3 V supply on one circuit board, in place of a kit that contains a second computer. A sealed case for bathrooms (such as IP65), where many falls happen. Metal inserts for the screws, a charger made for standby use, and a flame-retardant plastic such as UL 94 V-0.
- **Decide what it is.** A fall alarm for people at risk may count as a medical device or as a social alarm. In India, ask CDSCO how the Medical Devices Rules, 2017 class it. That can bring a quality system (ISO 13485), risk management (ISO 14971), electrical safety (IEC 60601-1) and software rules (IEC 62304). In Europe, look at the EN 50134 series for social alarms.
- **Protect the data:** encryption on the home link, consent, and a way to delete readings. In India, look at the Digital Personal Data Protection Act, 2023.
- **Look into:** WPC equipment type approval for both radios, limits for exposure to radio waves, IEC 62368-1, BIS registration for the cell (IS 16046 Part 2) and the charger, UN 38.3 for shipping the cells, and the rules for battery and electronic waste. Rules change, so ask for the current list.

## What was checked

The main program compiles and links for the XIAO nRF52840. Its logic was tested on a computer against a pretend radar: falls, short falls, a silent radar, lost settings, noise on the line, power cuts and a missing receiver. In the 3D model, no parts were found to collide, closed or in several positions while the pack tips out. The strength of the hanging parts was only simulated. The circuit board passes KiCad's electrical and design rule checks and fits into the 3D model, but it was never made. The small program for the kit's own board was not compiled. The radar's messages were taken from Seeed's [protocol sheet](https://files.seeedstudio.com/wiki/mmwave-for-xiao/mr60/datasheet/Seeed_Studio_TinyFrame_Interface_Fall_detection_V1.1.pdf) and [library](https://github.com/Love4yzp/Seeed-mmWave-library), not from a real kit.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/fall_monitor`](firmware/fall_monitor) | The program. `fall_monitor.ino`, `fall_watch.h` and `radar_link.h` are about the radar. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`firmware/kit_board_quiet`](firmware/kit_board_quiet) | The small program for the board inside the radar kit |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, the source of the 3D model in `source`, and the circuit board in `pcb` |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has an MIT license too. The 3D models of standard parts in the board's STEP file and pictures are from KiCad's library (CC BY-SA 4.0, with an exception for designs).
