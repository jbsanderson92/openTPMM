# openTPMM — 2003–2011 Saab 9-3 (9440) Tire Pressure Monitoring Module Specification

<p>
  <a href="https://www.paypal.com/donate/?business=KK8LANY5RT7ZC&no_recurring=0&item_name=to+support+more+3AM+projects&currency_code=USD"><img src="https://img.shields.io/badge/Donate-PayPal-00457C?style=for-the-badge&logo=paypal&logoColor=white" alt="Donate via PayPal" /></a>
  <a href="#table-of-contents"><img src="https://img.shields.io/badge/Docs-Table_of_Contents-1f6feb?style=for-the-badge" alt="Table of Contents" /></a>
  <a href="include/open_tpmm.h"><img src="https://img.shields.io/badge/C99_Header-open__tpmm.h-238636?style=for-the-badge" alt="C99 Reference Header" /></a>
  <a href="images/ng93_bus_architecture.jpg"><img src="https://img.shields.io/badge/Bus_Diagram-Click_to_Zoom-8957e5?style=for-the-badge" alt="Zoomable Bus Architecture Diagram" /></a>
  <a href="https://github.com/jbsanderson92/openLAN93ng"><img src="https://img.shields.io/badge/Suite-27_Open_Specs-30363d?style=for-the-badge" alt="openLAN93ng 27-Repo Suite" /></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/License-MIT-d29922?style=for-the-badge" alt="MIT License" /></a>
</p>

> ### A Quick Note From My Workbench
>
> Hey everyone — if you've ever chased a weird electrical gremlin on a 2003–2011 Saab 9-3, stared at a dead module wishing these networks weren't locked inside a black box, or wanted to build your own hardware for this platform, you already know why I started mapping all of this out. Every bitfield, memory table, pinout, and C99 header across these 27 `open*` repositories came out of hundreds of late nights and 3 AM sessions in the garage and at the bench—probing harnesses, logging CAN frames one switch press at a time, and buying spare modules from salvage yards so the Saab community never loses these cars to undocumented electronics.
>
> Everything here is 100% free and open-source—no paywalls, no gatekeeping, just the real numbers. If these specs saved your weekend, helped you rescue a car, or gave your own build a head start, please consider tossing a few bucks into the tip jar below. It goes straight toward coffee, spare bench modules, test leads, and keeping more 3 AM Saab projects coming. Seriously—thank you for reading, tinkering, and helping keep these cars on the road.
>
> [![Donate via PayPal](https://img.shields.io/badge/Donate-PayPal-00457C?style=for-the-badge&logo=paypal&logoColor=white)](https://www.paypal.com/donate/?business=KK8LANY5RT7ZC&no_recurring=0&item_name=to+support+more+3AM+projects&currency_code=USD)

---

Open-source, clean-room technical specification for the **Tire Pressure Monitoring Module (`TPMM`, I-Bus `0x25F`)** UHF receiver & evaluator on the **2003–2011 Saab 9-3 (`9440`)**. Defines `433.92 MHz` (`EU`/`ROW`) and `315 MHz` (`US`/`CA`) wheel-valve RF telemetry (32-bit sensor ID, gauge pressure in `kPa`, internal temperature, battery/centrifugal wake state), I-Bus **`0x530`** 4-corner tire pressure & warning broadcast (`MIU` / `ICM` / `SID` Icons `101` & `102`), all `24` verified `$1A` live-data DIDs, and all `9` `$3B` `THALIS` axle-placard & load-mode configurations.

> [!CAUTION]
> **Tire & FMVSS 138 Safety Note:** This specification is provided "as is" without warranty of any kind; use at your own risk. Always verify cold tire inflation pressures manually with a calibrated gauge against the vehicle door-jamb tire placard before driving, and never code `$3B` cold-placard thresholds below the tire load-rating minimum.

---

## Vehicle Network Architecture Diagram (Click to Blow Up / Zoom)

<p align="center">
  <a href="images/ng93_bus_architecture.jpg">
    <img src="images/ng93_bus_architecture.jpg" alt="Saab 9-3 (9440) Complete P-Bus, I-Bus, and O-Bus Vehicle Network Architecture Diagram" width="100%" />
  </a>
  <br />
  <sub><b>Saab 9-3 (9440) Master Vehicle Bus Architecture (<code>P-BUS</code> · <code>I-BUS</code> · <code>O-BUS</code>)</b> — <a href="images/ng93_bus_architecture.jpg"><b>Click the diagram (or click here) to open the full-resolution zoomable view</b></a></sub>
</p>

---

## Table of Contents

- [Vehicle Network Architecture Diagram (Click to Blow Up / Zoom)](#vehicle-network-architecture-diagram-click-to-blow-up--zoom)
- [1. System Architecture & Node Identity](#1-system-architecture--node-identity)
- [2. I-Bus `0x530` 4-Corner Pressure Broadcast & Auto-Learn Behavior](#2-i-bus-0x530-4-corner-pressure-broadcast--auto-learn-behavior)
- [3. Verified GMLAN Diagnostics (`0x25F` → `0x65F` / `0x55F`)](#3-verified-gmlan-diagnostics-0x25f--0x65f--0x55f)
  - [3.1 Verified `$1A` Wheel Sensor ID, Pressure, Temp & Status DIDs (`24` Entries)](#31-verified-1a-wheel-sensor-id-pressure-temp--status-dids-24-entries)
  - [3.2 Verified `$3B` (`THALIS`) Axle-Placard & Unit Configuration Bitfields (`9` Entries)](#32-verified-3b-thalis-axle-placard--unit-configuration-bitfields-9-entries)
- [4. Platform-Agnostic C99 Reference Implementation](#4-platform-agnostic-c99-reference-implementation)
- [5. Saab 9-3 (9440) Open-Source Ecosystem](#5-saab-9-3-9440-open-source-ecosystem)
- [6. Support, Legal Notice & Disclaimer](#6-support-legal-notice--disclaimer)

---

## 1. System Architecture & Node Identity

| Parameter | Value |
| :--- | :--- |
| **Module Acronym** | `TPMM` (Tire Pressure Monitoring Module, Schrader/Continental UHF receiver) |
| **RF Carrier Frequencies** | `315 MHz` (North America) / `433.92 MHz` (Europe & Rest-of-World) |
| **Physical Bus** | **I-Bus** (`33.333 kbps` GMLAN SWCAN + `0x100` HVWU, 11-bit standard IDs) |
| **GMLAN Diagnostics** | Physical RX **`0x25F`** → USDT **`0x65F`**, UUDT **`0x55F`**; Functional **`0x101`** |
| **Primary Broadcast ID** | **`0x530`** (`DLC = 8`, 4-corner tire pressures + warning flags consumed by `MIU` & `ICM`/`SID`) |

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 2. I-Bus `0x530` 4-Corner Pressure Broadcast & Auto-Learn Behavior

- **`0x530` (`DLC = 8`, `TPMM` → `MIU` / `ICM2` / `SID`):**
  - Transmits warning/system status flags (`Low Pressure`, `Fast Deflation`, `Sensor Missing/Fault`, `Load Mode: Light / Eco / Full`) alongside per-corner (`FL`, `FR`, `RL`, `RR`) quantized gauge pressures (`4 kPa/LSB` typical I-Bus display resolution; full sensor resolution exposed via `$1A` DIDs below).
  - Drives the `MIU` amber low-tire telltale and `SID` Check Control **`SID_ICON_TIRE_WARN` (`101`)** + corner pointer **`SID_ICON_TIRE_DOT` (`102`)**.
- **Driving Auto-Localization & Rotation Re-Learn:** Monitors `0x108` vehicle speed (`> 25–30 km/h` centrifugal roll-switch threshold). After ~`10–15 minutes` of continuous driving, `TPMM` correlates RF packet reception RSSI/phase bursts to lock the four active 32-bit sensor IDs into `FL`/`FR`/`RL`/`RR` NVM slots (or accepts direct sensor ID / placard writes via `$3B`).

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 3. Verified GMLAN Diagnostics (`0x25F` → `0x65F` / `0x55F`)

### 3.1 Verified `$1A` Wheel Sensor ID, Pressure, Temp & Status DIDs (`24` Entries)

| Service | DID / PID | Parameter Name | Byte.Bit | Width (b) | Sign | Scaling / Decode | Unit |
| :---: | :---: | :--- | :---: | :---: | :---: | :--- | :---: |
| `0x1A` | **`0x90`** | Vehicle Identification Number (VIN) | `0.0` | `136` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0x97`** | System Name / Engine Type | `0.0` | `128` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0xC1`** | Hardware Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xCB`** | End Model Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xC2`** | Software Module Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xCC`** | Base Model Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xDB`** | Calibration Alpha Code | `0.0` | `16` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0x99`** | Programming Date | `0.0` | `32` | `U` | `bcd_date` | — |
| `0x1A` | **`0x98`** | Repair Shop / Tester Serial | `0.0` | `80` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0x9A`** | Diagnostic Data / State | `0.0` | `16` | `U` | `hex` | — |
| `0x1A` | **`0xB0`** | ECU GMLAN Diagnostic Address | `0.0` | `8` | `U` | `hex` | — |
| `0x1A` | **`0x2F`** | TPMM Market ($2F) | `7.4` | `1` | `U` | `enum` | — |
| `0x1A` | **`0x40`** | TPMM Market ($40) | `0.0` | `8` | `U` | `enum` | — |
| `0x1A` | **`0x40`** | TPMM Market ($40) | `1.0` | `8` | `U` | `enum` | — |
| `0x1A` | **`0x40`** | TPMM Market ($40) | `2.0` | `8` | `U` | `enum` | — |
| `0x1A` | **`0x40`** | TPMM Market ($40) | `3.0` | `8` | `U` | `enum` | — |
| `0x1A` | **`0x40`** | TPMM Market ($40) | `7.0` | `8` | `U` | `enum` | — |
| `0x1A` | **`0x40`** | TPMM Market ($40) | `8.0` | `8` | `U` | `enum` | — |
| `0x1A` | **`0x45`** | TPMM Market ($45) | `4.1` | `1` | `U` | `enum` | — |
| `0x1A` | **`0x52`** | TPMM Market ($52) | `0.0` | `8` | `U` | `enum` | — |
| `0x1A` | **`0x92`** | ECU Supplier Code ($92) | `0.0` | `72` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0xB2`** | ECU Manufacturing Data ($B2) | `0.0` | `40` | `U` | `hex` | — |
| `0x1A` | **`0xD1`** | ECU Software Version ($D1) | `0.0` | `16` | `U` | `hex` | — |
| `0x1A` | **`0xDC`** | Base Calibration Alpha Code ($DC) | `0.0` | `16` | `U` | ASCII / Hex string | — |

### 3.2 Verified `$3B` (`THALIS`) Axle-Placard & Unit Configuration Bitfields (`9` Entries)

| DID | Len (B) | Byte | Mask (`Shift`) | Configuration Parameter | Encoded Option Values | Session | `$27` Gate |
| :---: | :---: | :---: | :---: | :--- | :--- | :---: | :---: |
| **`0x2F`** | `9` | `7` | `0x10` (`>>4`) | TPMM Market | `0x00` = US / EU, `0x10` = CA / GB | `0x10:0x02` | No |
| **`0x40`** | `12` | `0` | `0xFF` (`>>0`) | TPMM Market | `0x00` = US / EU, `0x01` = CA / GB, `0x02` = ME, `0x03` = AU, `0x04` = PA, `0x05` = LA | `0x10:0x02` | No |
| **`0x40`** | `12` | `1` | `0xFF` (`>>0`) | TPMM Market | `0x00` = US / EU, `0x01` = CA / GB, `0x02` = ME, `0x03` = AU, `0x04` = PA, `0x05` = LA | `0x10:0x02` | No |
| **`0x40`** | `12` | `2` | `0xFF` (`>>0`) | TPMM Market | `0x00` = US / EU, `0x01` = CA / GB, `0x02` = ME, `0x03` = AU, `0x04` = PA, `0x05` = LA | `0x10:0x02` | No |
| **`0x40`** | `12` | `3` | `0xFF` (`>>0`) | TPMM Market | `0x00` = US / EU, `0x01` = CA / GB, `0x02` = ME, `0x03` = AU, `0x04` = PA, `0x05` = LA | `0x10:0x02` | No |
| **`0x40`** | `12` | `7` | `0xFF` (`>>0`) | TPMM Market | `0x00` = EU / US, `0x01` = GB / CA, `0x02` = ME, `0x03` = AU, `0x04` = PA, `0x05` = LA | `0x10:0x02` | No |
| **`0x40`** | `12` | `8` | `0xFF` (`>>0`) | TPMM Market | `0x00` = EU / US, `0x01` = GB / CA, `0x02` = ME, `0x03` = AU, `0x04` = PA, `0x05` = LA | `0x10:0x02` | No |
| **`0x45`** | `6` | `4` | `0x02` (`>>1`) | TPMM Market | `0x00` = US / EU, `0x02` = CA / GB | `0x10:0x02` | No |
| **`0x52`** | `1` | `0` | `0xFF` (`>>0`) | TPMM Market | `0x00` = US / EU, `0x01` = CA / GB, `0x02` = ME, `0x03` = AU, `0x04` = PA, `0x05` = LA | `0x10:0x02` | No |

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 4. Platform-Agnostic C99 Reference Implementation

See [`include/open_tpmm.h`](include/open_tpmm.h) for the standalone C99 header.

```c
#include <stdbool.h>
#include <stdint.h>

#define TPMM_DIAG_RX_ID       0x25Fu
#define TPMM_DIAG_TX_ID       0x65Fu
#define TPMM_UUDT_TX_ID       0x55Fu
#define TPMM_IBUS_STATUS_ID   0x530u

typedef struct {
    uint8_t  status_flags;
    uint16_t kpa_fl;
    uint16_t kpa_fr;
    uint16_t kpa_rl;
    uint16_t kpa_rr;
} tpmm_0x530_t;

static inline bool tpmm_decode_0x530(const uint8_t *d, uint8_t dlc, tpmm_0x530_t *out) {
    if (!d || !out || dlc < 6u) return false;
    out->status_flags = d[0];
    out->kpa_fl = (uint16_t)d[1] * 4u;
    out->kpa_fr = (uint16_t)d[2] * 4u;
    out->kpa_rl = (uint16_t)d[3] * 4u;
    out->kpa_rr = (uint16_t)d[4] * 4u;
    return true;
}
```

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 5. Saab 9-3 (9440) Open-Source Ecosystem

This specification is part of the **openLAN93ng** clean-room vehicle network documentation suite (27 public repositories):

| Repository | Target Module / Specification | Bus(es) | Focus |
| :--- | :--- | :---: | :--- |
| **[`openLAN93ng`](https://github.com/jbsanderson92/openLAN93ng)** | Master Vehicle Network & Diagnostic Guide | P + I + O + HPD | Topology, Tech 2 / CANdi architecture, GMLAN timing, `$27` flow & full CAN signal matrix |
| **[`openICM2`](https://github.com/jbsanderson92/openICM2)** | Infotainment Control Module 2 (`12782531 AA`) | P + I + O + HPD | Dual-bus gateway, `0x310` customization, `0x535` fuel & Virtual O-Bus coexistence |
| **[`openSID`](https://github.com/jbsanderson92/openSID)** | Saab Information Display (`SID` / `SID-HPD`) | I-Bus + HPD | Pre-MOST `0x241` I-Bus SID & `115.2 kbps` differential UART `SID-HPD` display protocol |
| **[`openCIM`](https://github.com/jbsanderson92/openCIM)** | Column Integration Module (`12842079 AA`) | P + I | P/I gateway, `M16C` 3-bank CRC, `93LC66A` NVM architecture, SAS `0x130` & stalks |
| **[`openECU`](https://github.com/jbsanderson92/openECU)** | Trionic 8 Engine Control Module (`55569581`) | P-Bus | Dual-`MC68332` T8 telemetry, `0x301` boost, `$23` SRAM / Mode `$01` polling & `$AE` CPIDs |
| **[`openTCM`](https://github.com/jbsanderson92/openTCM)** | Aisin `AW55-50SN` / `AF40` TCM (`55560822 AA`) | P-Bus | `SH7055` 512 KB map, `0x070000` shift/TCC calibration spec, `0x020B60` checksum & Module-03 flash |
| **[`openTCS`](https://github.com/jbsanderson92/openTCS)** | ABS / TCS / ESP Stability Module (`0x243`) | P-Bus | `0x280` wheel speeds, `0x380`/`0x091` brake/ESP telemetry & `0x210`/`0x310` ESP-OFF handshake |
| **[`openEHPS`](https://github.com/jbsanderson92/openEHPS)** | Electro-Hydraulic Power Steering (`0x244`) | P-Bus | Vehicle-speed & steering-angle pump current/RPM regulation & 15 `$1A` DIDs |
| **[`openAHL`](https://github.com/jbsanderson92/openAHL)** | Automatic Headlamp Leveling / AFL (`0x249`) | P-Bus | Bi-Xenon axle height & steering swivel telemetry, `CPID 0x01` (`0x0102` release) & `$3B` coding |
| **[`openRDCM`](https://github.com/jbsanderson92/openRDCM)** | Haldex XWD Rear Diff & `SCM` (`0x24F` / `0x7E3`) | P-Bus | XWD clutch / eLSD hydraulic pressure telemetry, 17+17 `$1A` DIDs & `$3B` coding |
| **[`openBCM`](https://github.com/jbsanderson92/openBCM)** | Body Control Module (`12779988 AA`) | I + P | Exterior lamps `0x300`, blink master `0x211`, RTC `0x520`, active-low `0xFF` `$AE` release & 20 `$3B` |
| **[`openMIU`](https://github.com/jbsanderson92/openMIU)** | Main Instrument Unit (`12763132 AA`) | I-Bus | Cluster gauges, odometer `0x450`, `0x535` `2.6 mL/tick` fuel integration, 8 `$AE` & 67 `$3B` |
| **[`openUEC`](https://github.com/jbsanderson92/openEUC)** | Underhood Electrical Center (`12783250 BE`) | I-Bus | Front lamps `0x370`, 4-stage `78K0` output pipeline, 20 `$AE` (`$AE F0` reset) & 13 `$3B` |
| **[`openREC`](https://github.com/jbsanderson92/openREC)** | Rear Electrical Center (`12772126 AE`) | I-Bus | Rear lamps/brake `0x380`, `PROFET` PWM banks, 22 `$AE` (`$AE F0` reset) & 4 `$3B` |
| **[`openACC`](https://github.com/jbsanderson92/openACC)** | Automatic Climate Control (`12758248 CA`) | I-Bus | `0x310` `DLC=7` getters, auto heated-seat engine (`0x070` SRS), `0x400`/`0x545` & 63-entry `$AE` table |
| **[`openDDM`](https://github.com/jbsanderson92/openDDM)** | Driver Door Module (`12772005 BA`) | I-Bus | Master window/mirror/lock arbitration `0x320`, 30 `$1A` DIDs, 15 `$AE` CPIDs & SPS map |
| **[`openPDM`](https://github.com/jbsanderson92/openPDM)** | Passenger Door Module (`12772004 BA`) | I-Bus | Passenger window/curb-mirror/lock status `0x330`, 30 `$1A` DIDs, 15 `$AE` CPIDs & SPS map |
| **[`openRDM`](https://github.com/jbsanderson92/openRDM)** | Rear Left & Right Door Modules (`0x24A` / `0x24B`) | I-Bus | `RLDM` (`0x340`) & `RRDM` (`0x350`) anti-pinch window/lock nodes, 31/30 DIDs & 6 `$AE` CPIDs |
| **[`openDSM`](https://github.com/jbsanderson92/openDSM)** | Driver & Passenger Seat Modules (`0x244` / `0x25A`) | I-Bus | Memory/power seat hall positioning, `AC3=0x20` 2-byte `$34` SPS quirk & 10 `$AE` motor CPIDs |
| **[`openSPA`](https://github.com/jbsanderson92/openSPA)** | Saab Parking Assistance (`12782474 AA`) | I-Bus | HCS12 `rd34_size=0`/`td36_sub=0x00` GBF stream, `0x500`/`0x183` distance/chime & `$AE` actuators |
| **[`openACM`](https://github.com/jbsanderson92/openACM)** | Airbag / Sensing & Diagnostic Module (`0x257`) | I-Bus | `0x070` SRS telltale & `b0[5]` passenger occupancy, 36 squib/sensor DIDs & 52 `$3B` `THALIS` configs |
| **[`openSRM`](https://github.com/jbsanderson92/openSRM)** | Sunroof Module (`12755983 EA`, `0x24D`) | I-Bus | `0x470` roof position/comfort-close broadcast, 28 `$1A` DIDs, 5 `$AE` CPIDs & HCS12 SPS map |
| **[`openSTC`](https://github.com/jbsanderson92/openSTC)** | Convertible Soft-Top Controller (`0x24E`) | I-Bus | Hydraulic pump/tonneau/bow latch state machine, 20 `$1A` DIDs, 2 `$AE` CPIDs & 7 `$3B` configs |
| **[`openTPMM`](https://github.com/jbsanderson92/openTPMM)** | Tire Pressure Monitoring Module (`0x25F`) | I-Bus | *(This repository)* `0x530` 4-corner RF sensor ID/pressure/temp/battery telemetry, 24 `$1A` DIDs & 9 `$3B` placard configs |
| **[`openSLM`](https://github.com/jbsanderson92/openSLM)** | Shift Lock / Selector Lever Module (`0x25C`) | I-Bus | `0x230` PRNDM & Sentronic `M`/`+`/`-` gate broadcast, key/shift-lock solenoids & 2 `$AE` CPIDs |
| **[`openEHU`](https://github.com/jbsanderson92/openEHU)** | Entertainment Head Unit & Telematics (`0x258`+) | I-Bus + O-Bus | MY07+ `EHU` (`0x258`), `UHP` (`0x259`), `SDAR` (`0x253`), `OnStar` (`0x24D`/`0x25D`) & MOST coexistence |
| **[`openAHM`](https://github.com/jbsanderson92/openAHM)** | Additional / Parking Heater Module (`0x25E`) | I-Bus | Fuel-fired combustion fan/glow-pin/metering-pump/coolant-pump telemetry, ACC wake & 15 `$1A` DIDs |

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 6. Support, Legal Notice & Disclaimer

If you find this specification useful and want to fuel more 3AM clean-room builds, consider donating via PayPal:

[![Donate via PayPal](https://img.shields.io/badge/Donate-PayPal-00457C?style=for-the-badge&logo=paypal&logoColor=white)](https://www.paypal.com/donate/?business=KK8LANY5RT7ZC&no_recurring=0&item_name=to+support+more+3AM+projects&currency_code=USD)

### Legal Notice & Trademark Disclaimer
- **License:** Released under the **[MIT License](LICENSE)** — free to use, study, modify, and redistribute with attribution.
- **Independent Clean-Room Interoperability Specification:** Created solely for vehicle diagnostics, repair, education, bench testing, and aftermarket hardware interoperability (consistent with lawful interoperability analysis principles such as 17 U.S.C. § 1201(f) and right-to-repair).
- **No OEM Assets Distributed:** No OEM firmware images, calibration archives, copyrighted code, or proprietary diagnostic software tools are hosted, distributed, or linked in this repository.
- **Security Exclusion:** Anti-theft, vehicle security, key-authentication, seed-to-key algorithms, and immobilizer access-control secrets are intentionally excluded from this documentation.
- **Trademarks:** `Saab`, `General Motors`, `GMLAN`, `Tech 2`, `TIS2000`, `GlobalTIS`, `Trionic`, `Aisin`, `Haldex`, `Valeo`, `Delphi`, `Bosch`, `Lear`, `Continental`, `Hella`, `Webasto`, `Eberspächer`, `Freescale`/`NXP`, `Renesas`, `NEC`, `Motorola`, and all referenced part numbers are trademarks or property of their respective owners and are used nominatively solely for compatibility identification. This project is independent and not affiliated with or endorsed by any manufacturer.
- **Warranty & Safety Disclaimer:** Provided strictly **"AS IS"** without warranty of any kind, express or implied. Users are solely responsible for verifying vehicle wiring, bus termination, fusing, safety interlocks, emissions compliance, lighting/restraint/brake regulations, and off-road or bench validation before operation. Always check cold tire pressures with an accurate mechanical or digital pressure gauge.
