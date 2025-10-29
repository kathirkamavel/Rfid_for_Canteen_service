# RFID for Canteen Service

This project is a comprehensive canteen management system that utilizes RFID technology for seamless user authentication and payment processing. The system integrates a hardware-based point-of-sale (POS) terminal with a Flask web application, connected via a central SQLite database.

## System Architecture

The system is composed of three main parts that work together:

1.  **Flask Web Application:** A user-friendly web interface for new users to register their accounts and RFID cards. It also provides a digital menu.
2.  **SQLite Database:** A central database (`canteen.db`) that stores all user information, including RFID numbers and account balances.
3.  **Arduino POS Terminal:** A physical device for placing orders and making payments. It syncs user data from the database via the bridge script.
4.  **Python Bridge Script:** The `arduino_bridge.py` script acts as a communication link, syncing user data from the database to the Arduino and relaying transaction information from the Arduino back to the database.

## Features

- **Database Integration:** User data is stored in a persistent SQLite database.
- **Web-based User Registration:** A clean web interface for users to create and manage their accounts.
- **Real-time Data Sync:** A bridge script keeps the Arduino's local data in sync with the central database.
- **Hardware POS:** An Arduino-powered terminal with a keypad and LCD for easy ordering and payment.
- **RFID-based Authentication:** Quick and secure user authentication using RFID cards.

## Hardware Requirements

- Arduino Uno (or compatible board)
- MFRC522 RFID Reader
- 16x2 or 20x4 I2C LCD Display
- 4x3 or 4x4 Matrix Keypad
- Jumper wires and a breadboard

## Software Requirements

- [Arduino IDE](https://www.arduino.cc/en/software)
- [Python 3](https://www.python.org/downloads/)
- Flask
- pyserial

## Setup and Installation

1.  **Clone the repository:**
    ```bash
    git clone <your-repository-url>
    cd Rfid_for_Canteen_service
    ```

2.  **Set up the Python environment:**
    It is recommended to use a virtual environment.
    ```bash
    python3 -m venv venv
    source venv/bin/activate  # On Windows use `venv\Scripts\activate`
    ```

3.  **Install Python dependencies:**
    ```bash
    pip install -r requirements.txt
    ```

4.  **Initialize the Database:**
    Run the `database.py` script once to create the `canteen.db` file.
    ```bash
    python3 database.py
    ```

5.  **Set up the Arduino:**
    - Open the `RFID_Array/RFID_Array.ino` file in the Arduino IDE.
    - Install the required libraries: `Keypad`, `LiquidCrystal_I2C`, and `SoftwareSerial` from the Arduino IDE's Library Manager.
    - Connect the Arduino board to your computer and upload the sketch.

## Usage

The system requires two separate processes to be run in two different terminals.

**Terminal 1: Run the Flask Web Application**

This allows users to register and view the menu.
```bash
cd Canteen_app
flask run
```
Navigate to `http://127.0.0.1:5000` in your web browser.

**Terminal 2: Run the Arduino Bridge Script**

This script syncs the database with the Arduino.

1.  **Find your Arduino's serial port** using the Arduino IDE (under **Tools > Port**).
2.  **Update the `arduino_bridge.py` file:** Change the `SERIAL_PORT` variable on line 6 to your Arduino's port.
3.  **Run the script:**
    ```bash
    python3 arduino_bridge.py
    ```

Once both processes are running, you can register users on the web app, and the data will automatically be available on the Arduino terminal for transactions.

## Project Structure

```
.
├── Canteen_app/
│   ├── app.py              # Main Flask application logic
│   └── templates/          # HTML templates for the web interface
│       ├── base.html
│       ├── home.html
│       ├── login.html
│       ├── menu.html
│       └── register.html
├── RFID_Array/
│   └── RFID_Array.ino      # Arduino source code (updated for DB integration)
├── arduino_bridge.py       # Python script to sync Arduino and database
├── database.py             # Script to initialize the SQLite database
├── canteen.db              # SQLite database file
├── requirements.txt        # Python dependencies
└── README.md               # This file
```