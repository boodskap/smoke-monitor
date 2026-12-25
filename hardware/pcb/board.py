"""Smoke monitor board for the ceiling case. x and y are the case's own (as in case.part.txt)."""
from boardkit import Board, run
b = Board("smoke_monitor", "Smoke monitor board",
          # Leaves out the lid's screw posts, the post of the turning bar and the room below the test button
          outline=[(-32.4, 41.8), (4.7, 41.8), (4.7, 52.0, .5), (30.6, 52.0, .5), (30.6, 48.3), (39.0, 48.3), (39.0, 65.9), (-39.0, 65.9), (-39.0, 48.3), (-32.4, 48.3, .5)],
          radius=0.8, holes=[(-35.8, 57.0, 2.2), (28.6, 55.0, 2.2), (-4.7, 47.4, 2.2)],
          texts=[("+", 9.7, 59.0), ("BATT", 35.0, 56.2, {"size": 0.8})],
          notes=["Pins as in smoke_monitor.ino: D0 SDA, D7 SCL, D6 buzzer and test button (LOW = sound).",
                 "UNCERTIFIED PROOF OF CONCEPT. It must not replace a certified smoke alarm."])
b.core(xiao=(-23.3, 53.6), wio=(-4.7, 53.6), rot=0, d0="SDA", d6="SOUND", d7="SCL")
b.battery(plug=(33.7, 51.4), fet=(-8.4, 60.6), res=(-3.2, 60.6))
b.radio_caps(c10u=(-8.4, 50.9), c100n=(-3.2, 50.9))
B = "Smoke sensor board (Smoke 2 Click, I2C, 3.3 V)"
b.jst("J2", "XH", 4, "SENSOR", {1: "+3V3", 2: "GND", 3: "SDA", 4: "SCL"}, (28.6, 62.6), 0, {1: "3V", 2: "G", 3: "DA", 4: "CL"}, B)
b.cap("C3", "10uF", {1: "+3V3", 2: "GND"}, (21.8, 62.0), 90, "0805", "X5R 10 V", B)
B = "Buzzer and test button (a press sounds it without the program)"
b.pnp_switch(2, "SOUND", "BUZZ+", q=(-8.4, 57.0), rb=(-8.4, 53.7), rp=(-3.2, 57.4), block=B)
b.add("BZ1", "Device:Buzzer", "Buzzer_Beeper:Buzzer_12x9.5RM7.6", "3V active", {1: "BUZZ+", 2: "GND"}, (7.5, 59.0), 0, "Active 3 V, 12 x 9.5 mm, pins 7.6 mm", "Active buzzer 3 V, 12 mm, at most 30 mA", B)
b.add("D1", "Diode:1N4148W", "Diode_SMD:D_SOD-123", "1N4148W", {1: "BUZZ+", 2: "GND"}, (-3.0, 54.2), 0, "1N4148W", "Diode, SOD-123, takes the buzzer coil's kick", B)
b.jst("J3", "XH", 2, "TEST", {1: "SOUND", 2: "GND"}, (20.7, 55.6), 0, None, B)
run(b)
