# RFID-Based Student Attendance System using Arduino

An RFID-based student attendance management system built using **Arduino, RC522 RFID Reader, 16x2 LCD Display, and DS1307 RTC Module**. The system identifies students using RFID cards, records their attendance with the current date and time, and sends the attendance data to the Serial Monitor in CSV format, making it easy to export into Microsoft Excel.

![RFID Attendance System](images/rfid.jpg)

## Features

- **RFID-Based Identification:** Detects and identifies students using unique RFID card UIDs.
- **Teacher Authentication:** Recognizes a predefined teacher RFID card separately.
- **Automatic Student Registration:** Automatically registers new RFID cards when scanned.
- **Attendance Logging:** Records UID, name/category, time, and date.
- **Real-Time Clock:** Uses the DS1307 RTC module to maintain accurate date and time.
- **LCD Display:** Displays scanning status and card recognition messages.
- **Excel-Compatible Output:** Sends attendance records in CSV format through the Serial Monitor.
- **Student Limit:** Supports up to 10 student registrations in the current implementation.

## Components Required

| Component | Quantity |
|---|---:|
| Arduino Uno | 1 |
| RC522 RFID Reader Module | 1 |
| RFID Cards / Tags | As required |
| 16x2 LCD Display | 1 |
| DS1307 RTC Module | 1 |
| Jumper Wires | As required |
| Breadboard | 1 |
| USB Cable | 1 |

## Circuit Connections

### RC522 RFID Reader to Arduino Uno

| RC522 Pin | Arduino Pin |
|---|---|
| SDA / SS | D10 |
| SCK | D13 |
| MOSI | D11 |
| MISO | D12 |
| RST | D7 |
| GND | GND |
| 3.3V | 3.3V |

**Important:** The RC522 module operates at 3.3V. Do not connect its power pin to 5V.

### 16x2 LCD to Arduino Uno

| LCD Pin | Arduino Pin |
|---|---|
| RS | D6 |
| E | D5 |
| D4 | D4 |
| D5 | D3 |
| D6 | D2 |
| D7 | D8 |
| Contrast | D9 (PWM, as configured in code) |

### DS1307 RTC to Arduino Uno

| RTC Pin | Arduino Pin |
|---|---|
| SDA | A4 |
| SCL | A5 |
| VCC | 5V |
| GND | GND |

**Note:** Ensure that the LCD contrast circuit is compatible with your display and that the LCD and RTC share a common ground with the Arduino.

![RFID Attendance System Architecture](images/architecture.png)

## Required Arduino Libraries

Install the following libraries through the Arduino IDE Library Manager:

1. `MFRC522` – RFID reader communication.
2. `RTClib` – Real-time clock communication.
3. `SPI` – SPI communication for the RFID module.
4. `Wire` – I2C communication for the RTC.
5. `LiquidCrystal` – LCD display control (included with the Arduino environment).

## Installation and Setup

1. Clone this repository:

   ```bash
   git clone https://github.com/your-username/rfid-student-attendance.git
   ```

2. Open the project `.ino` file in Arduino IDE.

3. Install the required libraries.

4. Connect all components according to the circuit connection tables.

5. Configure the teacher RFID card UID in the code:

   ```cpp
   byte teacherUID[4] = {0x44, 0x74, 0xBB, 0x02};
   ```

   Replace these values with your actual teacher card UID.

6. Upload the code to your Arduino Uno.

7. Open the Serial Monitor and set the baud rate to **9600**.

8. Scan RFID cards to register students and record attendance.

## Working Principle

1. The system initializes the RFID reader, LCD display, and RTC module.
2. The LCD displays `Scan RFID...`, indicating that the system is ready.
3. When an RFID card is scanned, the RC522 reads its unique UID.
4. The Arduino compares the scanned UID with the predefined teacher UID.
5. If the UID belongs to the teacher, the system displays `Teacher Scanned` and logs the teacher entry.
6. If the UID belongs to an already registered student, the system displays `Student Scanned` and records the attendance.
7. If the UID is new, the system registers it as a new student, provided the registration limit has not been reached.
8. The DS1307 RTC provides the current date and time.
9. Attendance information is transmitted through the Serial Monitor in CSV format.

## Sample Attendance Output

The Serial Monitor generates output in the following format:

```csv
UID,Name,Time,Date
44 74 BB 02,TEACHER,10:30:15 AM,3/12/2026
A1 B2 C3 D4,NEW STUDENT,10:31:20 AM,3/12/2026
A1 B2 C3 D4,STUDENT,10:35:42 AM,3/12/2026
```

You can copy the CSV output into Microsoft Excel or another spreadsheet application for attendance management.

## Project Structure

```text
RFID-Student-Attendance/
│
├── RFID_Student_Attendance.ino
├── README.md
└── LICENSE
```

## Current Limitations

- Supports a maximum of 10 registered students.
- Student names are currently categorized as `STUDENT` rather than mapped to individual names.
- Student registration is stored in RAM and is lost when the Arduino restarts.
- Attendance records are transmitted through Serial Monitor; they are not permanently stored on an SD card.
- The current implementation logs every scan, including repeated scans of the same card.
- The system uses a fixed four-byte UID comparison.

## Future Improvements

- Store student records permanently using EEPROM.
- Add individual student names and roll numbers.
- Prevent duplicate attendance entries within a defined time period.
- Integrate an SD card module for offline attendance storage.
- Develop a web-based attendance dashboard.
- Add Wi-Fi connectivity for online attendance monitoring.
- Generate automated daily and monthly attendance reports.

## Applications

- Schools and colleges
- Classroom attendance management
- Educational institutions
- Laboratories and training centers
- RFID-based entry monitoring

## Contributing

Contributions, suggestions, and improvements are welcome!

1. Fork the repository.
2. Create a new branch.
3. Make your changes.
4. Submit a Pull Request.

## License

This project is open-source. You can modify and use it for educational and learning purposes.

---

**Developed using Arduino, RFID, and Embedded Systems Technology.**
