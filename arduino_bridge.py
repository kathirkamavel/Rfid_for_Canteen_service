import sqlite3
import serial
import time

DATABASE = 'canteen.db'
SERIAL_PORT = '/dev/tty.usbmodem14201'  # Change this to your Arduino's serial port
BAUD_RATE = 9600

def get_db_connection():
    conn = sqlite3.connect(DATABASE)
    conn.row_factory = sqlite3.Row
    return conn

def sync_data_to_arduino(ser):
    conn = get_db_connection()
    users = conn.execute('SELECT rfid_number, balance FROM users').fetchall()
    conn.close()

    ser.write(b'<sync_start>\n')
    for user in users:
        line = f"{user['rfid_number']},{user['balance']}\n"
        ser.write(line.encode('utf-8'))
        time.sleep(0.1) # Give Arduino time to process
    ser.write(b'<sync_end>\n')
    print(f"Synced {len(users)} users to Arduino.")

def listen_for_transactions(ser):
    print("Listening for transactions from Arduino...")
    while True:
        if ser.in_waiting > 0:
            line = ser.readline().decode('utf-8').rstrip()
            print(f"Received from Arduino: {line}")

            if line.startswith("TXN:"):
                parts = line.split(':')[1].split(',')
                if len(parts) == 2:
                    rfid_number, amount_spent = parts
                    update_balance_in_db(rfid_number, float(amount_spent))

def update_balance_in_db(rfid_number, amount_spent):
    conn = get_db_connection()
    try:
        # First, get the current balance
        current_balance = conn.execute('SELECT balance FROM users WHERE rfid_number = ?', (rfid_number,)).fetchone()['balance']
        new_balance = current_balance - amount_spent

        conn.execute('UPDATE users SET balance = ? WHERE rfid_number = ?', (new_balance, rfid_number))
        conn.commit()
        print(f"Updated balance for {rfid_number}. New balance: {new_balance}")
    except Exception as e:
        print(f"Error updating balance: {e}")
    finally:
        conn.close()

if __name__ == '__main__':
    try:
        with serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1) as ser:
            time.sleep(2) # Wait for the serial connection to initialize
            sync_data_to_arduino(ser)
            listen_for_transactions(ser)
    except serial.SerialException as e:
        print(f"Error: Could not open serial port '{SERIAL_PORT}'. {e}")
        print("Please make sure your Arduino is connected and you have selected the correct serial port in the script.")
