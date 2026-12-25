"""Fall monitor board for the ceiling case. x and y are the case's own (as in case.part.txt)."""
import boardkit
from boardkit import Board, run

# The converter is fed through diodes and a fuse, which KiCad's electrical check can't see as a supply
_symbol = boardkit.symbol
def symbol(lib_id):
    s = _symbol(lib_id)
    if lib_id.endswith(":MT3608"):
        for unit in boardkit.kids(s, "symbol"):
            for pin in boardkit.kids(unit, "pin"):
                if boardkit.bare(boardkit.kids(pin, "number")[0][1]) == "5": pin[1] = "passive"
    return s
boardkit.symbol = symbol

b = Board("fall_monitor", "Fall monitor board",
          outline=[(-32.4, 44.2), (-25.2, 44.2), (-25.2, 41.7, .5), (32.4, 41.7), (32.4, 48.4), (38.8, 48.4), (38.8, 79.8), (-38.8, 79.8), (-38.8, 48.4), (-32.4, 48.4)],
          radius=0.6, holes=[(29.6, 43.9, 2.2), (-21.0, 43.9, 2.2), (-35.8, 76.6, 2.2), (35.8, 76.6, 2.2)],
          notes=["Pins as in fall_monitor.ino: D0 beeper (LOW = on), D6 to the radar, D7 from the radar.",
                 "5 V for the radar kit: 0.6 V x (1 + 22k / 3.0k) = 5.0 V. Measure it at J2 before the kit is plugged in."])
b.core(xiao=(28.7, 59.4), wio=(-8.5, 60.2), rot=0, d0="BEEPER", d6="TO_RADAR", d7="FROM_RADAR")
b.battery(plug=(-29.2, 48.0), fet=(-21.4, 50.4), res=(-21.4, 54.4))
b.radio_caps(c10u=(-8.5, 64.4), c100n=(-8.5, 61.2))
SMA = "Diode_SMD:D_SMA"
B = "Supply: USB charger or battery, whichever is higher"
b.res("R2", "1k", {1: "+5V", 2: "GND"}, (15.6, 66.6), 90, block=B)
b.add("D1", "Diode:1N5819", SMA, "SS24", {1: "SRC_PWR", 2: "+5V"}, (14.4, 44.0), 0, "SS24", "Schottky diode 40 V 2 A, SMA", B)
b.add("D2", "Diode:1N5819", SMA, "SS24", {1: "SRC_PWR", 2: "BAT+"}, (14.4, 47.6), 0, "SS24", "Schottky diode 40 V 2 A, SMA", B)
b.add("F1", "Device:Polyfuse", "Fuse:Fuse_1210_3225Metric", "750mA", {1: "IN_PWR", 2: "SRC_PWR"}, (6.4, 45.8), 0, "Resettable fuse, hold 0.75 A, 1210", "Resettable fuse 0.75 A hold, 6 V or more, 1210", B)
B = "5.0 V for the radar kit"
b.cap("C3", "22uF", {1: "IN_PWR", 2: "GND"}, (15.4, 54.2), 270, "1206", "X5R 16 V", B)
b.add("L1", "Device:L", "Inductor_SMD:L_Changjiang_FNR6045S", "10uH", {1: "IN_PWR", 2: "SW_PWR"}, (6.0, 57.4), 0, "10 uH, 2.5 A or more, 6 x 6 mm (FNR6045S or NR6045 type)", "Shielded inductor 10 uH, 2.5 A, 6 x 6 mm", B)
b.add("U3", "Regulator_Switching:MT3608", "Package_TO_SOT_SMD:SOT-23-6", "MT3608", {1: "SW_PWR", 2: "GND", 3: "FEEDBACK", 4: "IN_PWR", 5: "IN_PWR", 6: None}, (11.8, 56.0), 0, "MT3608", "Step-up converter, SOT-23-6", B)
b.add("D3", "Diode:1N5819", SMA, "SS24", {1: "RADAR_5V_PWR", 2: "SW_PWR"}, (13.0, 60.4), 180, "SS24", "Schottky diode 40 V 2 A, SMA", B)
b.res("R3", "22k", {1: "RADAR_5V_PWR", 2: "FEEDBACK"}, (11.6, 52.4), 180, block=B)
b.res("R4", "3.0k", {1: "FEEDBACK", 2: "GND"}, (7.2, 52.4), 180, block=B)
b.cap("C4", "22uF", {1: "RADAR_5V_PWR", 2: "GND"}, (11.8, 65.0), 90, "1206", "X5R 16 V", B)
b.cap("C5", "22uF", {1: "RADAR_5V_PWR", 2: "GND"}, (8.6, 65.0), 90, "1206", "X5R 16 V", B)
b.add("C6", "Device:C_Polarized", "Capacitor_THT:CP_Radial_D8.0mm_P3.50mm", "470uF", {1: "RADAR_5V_PWR", 2: "GND"}, (-9.6, 75.5), 0, "470 uF 10 V, 8 mm, low impedance", "Electrolytic capacitor 470 uF 10 V, 8 x 11.5 mm", B)
B = "Radar kit"
b.jst("J2", "XH", 4, "RADAR", {1: "RADAR_5V_PWR", 2: "GND", 3: "RADAR_D7", 4: "RADAR_D6"}, (5.4, 75.4), 0, {1: "5V", 2: "G", 3: "D7", 4: "D6"}, B)
b.res("R5", "1k", {1: "FROM_RADAR", 2: "RADAR_D7"}, (20.0, 73.0), 0, block=B)
b.res("R6", "1k", {1: "TO_RADAR", 2: "RADAR_D6"}, (20.0, 76.6), 0, block=B)
B = "Beeper"
b.res("R7", "1k", {1: "BEEPER", 2: "BEEP_B"}, (-33.6, 60.6), 0, block=B)
b.res("R8", "100k", {1: "+3V3", 2: "BEEP_B"}, (-33.6, 57.2), 0, block=B)
b.add("Q2", "Transistor_BJT:SS8550", "Package_TO_SOT_SMD:SOT-23", "SS8550", {1: "BEEP_B", 2: "+3V3", 3: "BUZZ+"}, (-33.6, 65.0), 0, "SS8550", "PNP transistor, SOT-23, pins 1 B, 2 E, 3 C", B)
b.add("BZ1", "Device:Buzzer", "Buzzer_Beeper:Buzzer_12x9.5RM7.6", "3V active", {1: "BUZZ+", 2: "GND"}, (-28.8, 73.0), 0, "Active 3 V, 12 x 9.5 mm, pins 7.6 mm", "Active buzzer 3 V, 12 mm, at most 30 mA", B, {1: "+"})
b.add("D4", "Diode:1N4148W", "Diode_SMD:D_SOD-123", "1N4148W", {1: "BUZZ+", 2: "GND"}, (-26.0, 63.8), 0, "1N4148W", "Diode, SOD-123, takes the beeper coil's kick", B)
run(b)
