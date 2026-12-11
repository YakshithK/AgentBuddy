# AgentBuddy

AgentBuddy is a small desk companion I'm building to show what my coding agents (Claude Code, Codex, OpenCode, etc.) are doing. I wanted to able to glance at something on my desk and see what was going on without checking each ADE.

## Hardware

I designed a custom PCB using the Seeed Studio XIAO nRF52840 and a Waveshare 1.83-inch display. Along with two tactile buttons.

The first build runs from the MCU's USB-C port. I still kept the battery connector on the PCB so later I can buy a proper battery to make it truly wireless.

[KiCad project](agentbuddy_pcb/agentbuddy_pcb.kicad_pro) · [Schematic](agentbuddy_pcb/agentbuddy_pcb.kicad_sch) · [PCB layout](agentbuddy_pcb/agentbuddy_pcb.kicad_pcb) · [Gerbers and drill files](agentbuddy_pcb/gerbers.zip)

![AgentBuddy KiCad screenshot 1](https://fabricate.hackclub-assets.com/64f169042806e5e7c137a284434bbf06115cd82db4cecfa56ba22ea0d815bc2a/image-png/image.png)

![AgentBuddy KiCad screenshot 2](https://fabricate.hackclub-assets.com/96da6234992bcba0652d480f01d67e47f66ca1d3bfedc0a4dd50052757bb3ece/image-png/image.png)

### Display wiring

The display mounts in the front of the case and connects to the PCB through its eight-wire cable.

```text
USB-C ──> XIAO on the carrier PCB ──> J2 ── 8-wire cable ──> Waveshare LCD
```

| J2 pin | Display signal | XIAO connection |
|---|---|---|
| 1 | VCC | 3V3 |
| 2 | GND | GND |
| 3 | DIN | D10 |
| 4 | CLK | D8 |
| 5 | CS | D0 |
| 6 | DC | D1 |
| 7 | RST | D2 |
| 8 | BL | D3 |

## Casing

I designed a simple cube with the screen recessed into the front and the PCB tucked inside. The exploded view speaks for itself.

![Assembled AgentBuddy enclosure](images/assembled.png)

![Exploded AgentBuddy assembly](images/exploded.png)

[Assembled STEP](CAD/AgentBuddy.step) · [Exploded STEP](CAD/AgentBuddy_Exploded.step) · [Editable Fusion archive](CAD/AgentBuddy_Case.f3z)

## Firmware

The first Arduino sketch initializes the display and shows a counter for each button. It compiles for the XIAO nRF52840 Sense.

[Arduino sketch](firmware/AgentBuddy/AgentBuddy.ino)

## Bill of materials

| Part | Quantity | Supplier |
|---|---:|---|
| Seeed Studio XIAO nRF52840 Sense | 1 | Newark |
| Waveshare 1.83-inch LCD Rev2 | 1 | Amazon.ca |
| Right-angle 2-pin JST-PH header | 1 | Newark |
| Straight 8-pin 2.54 mm male header | 1 | Newark |
| 6 × 6 mm tactile switches | 2 | Newark |
| Bare copper test pads | 2 | Included on the PCB |
| Two-layer carrier PCB | 1 fabrication order | JLCPCB |

My checkout estimate for the USB-powered build is **US$47.42 including shipping and tax**. [Full BOM with part links and checkout totals](BOM.csv)
