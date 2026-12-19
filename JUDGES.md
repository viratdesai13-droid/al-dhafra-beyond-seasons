# Judges' Proof of Working MVP — Souq Beyond Seasons

* **Working Core Video Demo (YouTube):** [Watch on YouTube](https://youtu.be/YRBhvAVvtJE) (`https://youtu.be/YRBhvAVvtJE`)
* **GitHub Repository:** [viratdesai13-droid/al-dhafra-beyond-seasons](https://github.com/viratdesai13-droid/al-dhafra-beyond-seasons) (`https://github.com/viratdesai13-droid/al-dhafra-beyond-seasons`)
* **Live Interactive Website (GitHub Pages):** [Souq Beyond Seasons](https://viratdesai13-droid.github.io/al-dhafra-beyond-seasons/) (`https://viratdesai13-droid.github.io/al-dhafra-beyond-seasons/`)
* **Firmware & Robotics Source Code:** [`firmware/souq_cold_hub.ino`](./firmware/souq_cold_hub.ino) | [`firmware/spike_optical_sorter.py`](./firmware/spike_optical_sorter.py)
* **Focused Technical & Cooperative Guides:**
  * [`01_Wiring_Schematics_and_Hardware_Specs.pdf`](./01_Wiring_Schematics_and_Hardware_Specs.pdf) (End-to-End Flowchart, Electrical Block Diagram & Pinout Tables)
  * [`02_Assembly_Diagram_and_Test_Cases.pdf`](./02_Assembly_Diagram_and_Test_Cases.pdf) (3-Zone Cold-Hub Assembly Diagram & All 8 Validation Test Cases)
  * [`03_Cooperative_Model_Diagram_and_Sources.pdf`](./03_Cooperative_Model_Diagram_and_Sources.pdf) (80/20 Value Waterfall Diagram, Zero-Waste Loop & Official References)
  * [`Souq_Beyond_Seasons_Wiring_and_Code_Reference.pdf`](./Souq_Beyond_Seasons_Wiring_and_Code_Reference.pdf) (Complete Circuit Schematics, Hardware Photo, SPIKE Word Blocks & Tested C++ Code)
  * [`Souq_Prototype_Technical_Manual.pdf`](./Souq_Prototype_Technical_Manual.pdf) (Step-by-Step Mechanical Build Guide, Safety Checks & Alignment Test)
* **Story, Pitch Decks & Full Blueprints (PDF):**
  * [`Souq_Beyond_Seasons_Story_and_Demo_Script.pdf`](./Souq_Beyond_Seasons_Story_and_Demo_Script.pdf) | [`Souq_Beyond_Seasons_Final_Presentation.pdf`](./Souq_Beyond_Seasons_Final_Presentation.pdf)
  * [`Souq_Beyond_Seasons_Al_Dhafra_Pitch_Deck.pdf`](./Souq_Beyond_Seasons_Al_Dhafra_Pitch_Deck.pdf) | [`Souq_Beyond_Seasons_Complete_Project_Guide.pdf`](./Souq_Beyond_Seasons_Complete_Project_Guide.pdf)
  * [`Souq_Beyond_Seasons_Al_Dhafra_Blueprint.pdf`](./Souq_Beyond_Seasons_Al_Dhafra_Blueprint.pdf)

---

## 1. Hardware Proof (Working Physical Prototype)
Our integrated benchtop MVP demonstrates the **Madinat Zayed Solar Cold-Chain & Optical Sorting Hub** using a **LEGO SPIKE Prime** optical sorting system paired with an **ELEGOO Mega 2560** solar-powered cold-storage and RFID traceability controller.

* **Watch Working Core Demo (YouTube):** [https://youtu.be/YRBhvAVvtJE](https://youtu.be/YRBhvAVvtJE)
* **Prototype Physical Setup Photo:**
  ![Prototype Physical Setup](./Prototype%20Physical%20Setup%201.jpeg)
* **Local Repository Video Files (Backup — click "View raw" to download, or watch the combined video on YouTube above):**
  * [`S1 Introduction (1).mp4`](./S1%20Introduction%20(1).mp4)
  * [`S2 Empathize (1).mp4`](./S2%20Empathize%20(1).mp4)
  * [`S3 Define (1).mp4`](./S3%20Define%20(1).mp4)
  * [`S4 Ideate (1).mp4`](./S4%20Ideate%20(1).mp4)
  * [`S5 Prototype (1).mp4`](./S5%20Prototype%20(1).mp4)
  * [`1st tester (1) (1).mp4`](./1st%20tester%20(1)%20(1).mp4)
  * [`2nd tester 1_compressed.mp4`](./2nd%20tester%201_compressed.mp4)

---

## 2. How It Works (End-to-End Data Flow, Wiring & Schematics)

![End-to-End Prototype Operational Flowchart](./souq_beyond_seasons_flowchart.jpg)

The prototype executes a 5-stage intake, grading, payout, and cold-chain traceability pipeline (with detailed circuit schematics and test cases in [`Souq_Beyond_Seasons_Wiring_and_Code_Reference.pdf`](./Souq_Beyond_Seasons_Wiring_and_Code_Reference.pdf), [`01_Wiring_Schematics_and_Hardware_Specs.pdf`](./01_Wiring_Schematics_and_Hardware_Specs.pdf), and [`02_Assembly_Diagram_and_Test_Cases.pdf`](./02_Assembly_Diagram_and_Test_Cases.pdf)):

1. **Producer Check-In (`MFRC522 RFID`, SPI Pins `50–53`, RST `Pin 5`):** Producer taps their White RFID Card (`uidByte[0] % 2 == 0`); buzzer beeps (`1500 Hz`) and the 16×2 LCD logs `ID: SBS-2026-LD / Fatima (Liwa)`.
2. **Optical Harvest Grading (`LEGO SPIKE Prime` Color Sensor + Medium Motor):**
   * **Grade A (Red/Dark Crate):** Diverter motor swings to route the crate onto the yellow solar cold-storage platform.
   * **Grade B (Yellow/Light Crate):** Diverter motor swings to route lower-grade dates to the Al Mirfa Date Dibs kitchen tray (`0 AED` Grade A payout added; zero food wasted).
3. **Instant Crate Counting & Cash Advance (`HC-SR04 Ultrasonic`, Pins `9 & 10`):** Fast polling loop detects Grade A crates entering the cold-hub doorway, increments `+1` crate, and calculates **65 AED** upfront cash advance (65% of a 100 AED crate) live on the LCD.
4. **3-Zone Solar Climate Monitoring & Heat Alarm (`DHT11` Pin `2`, Zone Button Pin `4`):** Cycles LCD Line 2 across `Z1 Freezer: -18C`, `Z2 Chiller: 3.5C`, and live `Z3 Vault` DHT11 temperature. If temperature exceeds `> 28.0°C`, Green LED (`Pin 6`) turns OFF, Red LED (`Pin 7`) turns ON, and Buzzer (`Pin 8`) sounds a `2000 Hz` spoilage alarm.
5. **Batch Provenance & Buyer Verification (`Blue RFID Keyfob`, `uidByte[0] % 2 != 0`):** QC operator and hospitality buyers tap the Blue Batch Tag (`BCH-26-310: OK / ADAFSA GRADE A`), while online/Amazon shoppers scan the matching QR sticker.

---

## 3. Technical Notes: How to Run the Code & Web App

### A. ELEGOO Mega 2560 Cold-Hub Firmware ([`firmware/souq_cold_hub.ino`](./firmware/souq_cold_hub.ino))
* **Required Libraries:** `MFRC522` (by GithubCommunity), `DHT sensor library` (by Adafruit), plus built-in `SPI.h` and `LiquidCrystal.h`.
* **Pinout & Pre-Power Safety:** Full pin-by-pin wiring table and `3.3V` RFID isolation checklist are in [`Souq_Beyond_Seasons_Wiring_and_Code_Reference.pdf`](./Souq_Beyond_Seasons_Wiring_and_Code_Reference.pdf) and [`Souq_Prototype_Technical_Manual.pdf`](./Souq_Prototype_Technical_Manual.pdf).
* **Upload:** Open [`firmware/souq_cold_hub.ino`](./firmware/souq_cold_hub.ino) in **Arduino IDE**, select **Tools > Board > Arduino Mega or Mega 2560**, and click **Upload**.

### B. LEGO Education SPIKE Prime Code ([`firmware/spike_optical_sorter.py`](./firmware/spike_optical_sorter.py))
* Open the **LEGO Education SPIKE App > New Project > Python**, paste [`firmware/spike_optical_sorter.py`](./firmware/spike_optical_sorter.py), connect the Large Hub, and press **Play** (or view the visual Word Blocks logic in [`Souq_Beyond_Seasons_Wiring_and_Code_Reference.pdf`](./Souq_Beyond_Seasons_Wiring_and_Code_Reference.pdf)).

### C. Live Interactive Cooperative Blueprint ([`index.html`](./index.html))
* Open **[https://viratdesai13-droid.github.io/al-dhafra-beyond-seasons/](https://viratdesai13-droid.github.io/al-dhafra-beyond-seasons/)** (or open [`index.html`](./index.html) locally in any browser) to explore all 5 interactive chapters (`The Story`, `4-Stage Journey`, `Doorstep Experience`, `Risk Safeguards`, and `12-Month Cycle`).

---

## 4. What Is Novel & Where to See It
1. **Dual-UID RFID Producer Payout + Batch Provenance Logic ([`firmware/souq_cold_hub.ino`](./firmware/souq_cold_hub.ino)):** Uses a single MFRC522 reader (`uidByte[0] % 2 == 0` vs. `!= 0`) to distinguish farmer check-in passes (`SBS-2026-LD`, triggering 65% instant upfront cash calculation) from ADAFSA Grade A shipping seals (`BCH-26-310`) without needing cloud connectivity in remote desert hubs.
2. **Automated SPIKE-to-ELEGOO Handoff & Spoilage Alarm ([`firmware/spike_optical_sorter.py`](./firmware/spike_optical_sorter.py) & [`firmware/souq_cold_hub.ino`](./firmware/souq_cold_hub.ino)):** Pairs optical color grading with an ultrasonic vault door trigger and `>28.0°C` thermal alert to cut post-harvest loss from 28% to <2%.
3. **Producer-Owned `80/20` Cooperative & Reverse-Souq Model ([`index.html`](./index.html), Chapters 02–04 & [`03_Cooperative_Model_Diagram_and_Sources.pdf`](./03_Cooperative_Model_Diagram_and_Sources.pdf)):** Combines zero-waste Grade B upcycling (Al Mirfa Date Dibs kitchens) with sponsored corporate pop-ups and QR-linked Majlis unboxing boxes.

---

## 5. What Is Real vs. Simulated

| Subsystem / Component | Status in Current MVP | Details |
| :--- | :--- | :--- |
| **Optical Grade Sorting (`LEGO SPIKE Prime`)** | **LIVE (Real)** | Physical LEGO SPIKE Prime hub, Color Sensor, and Medium Motors actively sort Red (Grade A) vs. Yellow (Grade B) crates in real time. |
| **RFID Check-In, Crate Counter & Heat Alarm (`ELEGOO Mega 2560`)** | **LIVE (Real)** | Physical MFRC522 RFID reader, HC-SR04 ultrasonic sensor, DHT11 temperature sensor (`>28°C` alarm), zone push button, LEDs, buzzer, and 16×2 LCD execute live firmware. |
| **Interactive Cooperative Web Blueprint (`index.html`)** | **LIVE (Deployed Web App)** | Hosted live at [https://viratdesai13-droid.github.io/al-dhafra-beyond-seasons/](https://viratdesai13-droid.github.io/al-dhafra-beyond-seasons/). |
| **Z1 Freezer (`-18°C`) & Z2 Chiller (`3.5°C`) Readings** | **SIMULATED (Display Modes)** | Zones 1 and 2 display target setpoints (`-18C` / `3.5C`) on the LCD toggle, while Zone 3 (`Dry Vault`) displays live ambient temperature from the physical DHT11 sensor. |
| **248-Family Cooperative Scale & Micro-Depots** | **ARCHITECTURAL PROJECTION** | Full-scale 5-town milk-run logistics, ADAFSA commercial facility, and `80/20` financial waterfall are modeled in [`03_Cooperative_Model_Diagram_and_Sources.pdf`](./03_Cooperative_Model_Diagram_and_Sources.pdf) and [`Souq_Beyond_Seasons_Al_Dhafra_Blueprint.pdf`](./Souq_Beyond_Seasons_Al_Dhafra_Blueprint.pdf). |
