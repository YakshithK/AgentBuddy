---
title: "AgentBuddy"
github: "https://github.com/YakshithK/AgentBuddy"
description: "A wireless (hopefully) buddy for your agents such as claude code, codex and more."
created_at: "2026-12-06"
total_time: "3h 48m"
---

# December 10, 2026: Designed the PCB and enclosure and wrote basic firmware
<!-- fabricate:entry 5854 -->

I worked on the schematic and routing the PCB. I wired up the xiao nrf52840 mcu, the Waveshare screen header, two buttons, and the battery connector header. I put the mcu on the back and the buttons on the front. something that kept tripping me out was kicad flagging the swtich goles even when they cleared the mcu's pads. Once the board was routed, I exported the Gerbers and drill files for JLCPCB.

![](https://fabricate.hackclub-assets.com/64f169042806e5e7c137a284434bbf06115cd82db4cecfa56ba22ea0d815bc2a/image-png/image.png)
![](https://fabricate.hackclub-assets.com/96da6234992bcba0652d480f01d67e47f66ca1d3bfedc0a4dd50052757bb3ece/image-png/image.png)

I also designed a little cube case around the screen and PCB. I exported a normal view and an exploded view so you can see how the screen, board, and lid fit together.

![](https://fabricate.hackclub-assets.com/4ab015ad8d2dacbdd006ba7ec2d510c911218f489ba9b1e79f9243bec8164d74/image-png/image.png)

For the firmware, I wrote a simple sketch that shows a counter for each button on the screen. It compiles now, but I’ll properly test it on the actual hardware once I have the parts. I’m starting with USB power to keep the build under $50. The battery connector is still on the board as I do want to make it portable in the future

Timelapse: https://lapse.hackclub.com/timelapse/_uUnuZo3oLuk
Timelapse: https://lapse.hackclub.com/timelapse/4e_ZA60gn_LD
Timelapse: https://lapse.hackclub.com/timelapse/Vs-Fc0vZjALu

**Total time spent: 3h 48m**
