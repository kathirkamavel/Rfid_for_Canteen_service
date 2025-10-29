/*
  RFID for Canteen Service - Updated for Database Integration

  This code is designed to work with the `arduino_bridge.py` script.
  It receives user data from the script at startup and sends transaction
  details back to the script for database updates.
*/

#include <Keypad.h>
#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>

// Define the maximum number of users the system can handle
#define MAX_USERS 50

// User data structure
struct User {
  char rfid[13];
  float balance;
};

User users[MAX_USERS];
int user_count = 0;

enum State {
  MENU_SELECTION,
  QUANTITY_INPUT,
  RFID_READING,
  WAITING_FOR_SYNC
};

const int MAX_QUANTITY = 10;

// Food menu (can still be hardcoded or synced as well)
char food[][20] = {"Dosa", "C.Roll", "Fried Rice", "Fresh Juice"};
int price[4] = {20, 25, 90, 30};

const byte ROWS = 4;
const byte COLS = 3;
char keys[ROWS][COLS] = {
    {'1', '2', '3'},
    {'4', '5', '6'},
    {'7', '8', '9'},
    {'*', '0', '#'}
};
byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {4, 3, 2};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);
LiquidCrystal_I2C lcd(0x27, 20, 4);
SoftwareSerial gsm(10, 11); // Assuming GSM is still used for SMS

char card_no[13];
int food_selector;
int quantity;
float total_price;
State currentState = WAITING_FOR_SYNC;

void setup() {
  Serial.begin(9600);
  gsm.begin(9600);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Waiting for data...");
}

void loop() {
  switch (currentState) {
    case WAITING_FOR_SYNC:
      if (Serial.available() > 0) {
        String line = Serial.readStringUntil('\n');
        if (line.startsWith("<sync_start>")) {
          user_count = 0;
        } else if (line.startsWith("<sync_end>")) {
          currentState = MENU_SELECTION;
          lcd.clear();
        } else if (user_count < MAX_USERS) {
          // Parse the line: rfid,balance
          int commaIndex = line.indexOf(',');
          if (commaIndex > 0) {
            String rfid = line.substring(0, commaIndex);
            float balance = line.substring(commaIndex + 1).toFloat();
            rfid.toCharArray(users[user_count].rfid, 13);
            users[user_count].balance = balance;
            user_count++;
          }
        }
      }
      break;
    case MENU_SELECTION:
      selectFood();
      break;
    case QUANTITY_INPUT:
      getQuantity();
      break;
    case RFID_READING:
      readRFID();
      break;
  }
}

void readRFID() {
  if (Serial.available() >= 12) {
    Serial.readBytesUntil('\n', card_no, sizeof(card_no) - 1);
    checkRFID();
    currentState = MENU_SELECTION;
  }
}

void checkRFID() {
  lcd.clear();
  for (int i = 0; i < user_count; i++) {
    if (strcmp(card_no, users[i].rfid) == 0) {
      lcd.setCursor(0, 0);
      lcd.print("Welcome!");
      finalizeTransaction(i);
      return;
    }
  }
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Card not registered");
  delay(2000);
  selectFood();
}

void selectFood() {
  lcd.setCursor(0, 0);
  for (int i = 0; i < sizeof(food) / sizeof(food[0]); i++) {
    lcd.setCursor(0, i);
    lcd.print(food[i]);
  }
  for (int i = 0; i < sizeof(price) / sizeof(price[0]); i++) {
    lcd.setCursor(16, i);
    lcd.print(price[i]);
  }
  char key = keypad.getKey();
  if (key >= '1' && key <= '4') { // Adjusted for 4 food items
    food_selector = key - '1';
    currentState = QUANTITY_INPUT;
    quantity = 1;
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Food: ");
    lcd.print(food[food_selector]);
    lcd.setCursor(0, 1);
    lcd.print("Quantity: 1");
  }
}

void getQuantity() {
  char key = keypad.getKey();
  if (key == '*') { // Use * to decrease quantity
    quantity--;
    if (quantity < 1) {
      quantity = 1;
    }
  } else if (key == '#') { // Use # to increase quantity
    quantity++;
    if (quantity > MAX_QUANTITY) {
      quantity = MAX_QUANTITY;
    }
  } else if (key == '0') { // Use 0 to confirm
    total_price = quantity * price[food_selector];
    currentState = RFID_READING;
    lcd.clear();
    lcd.print("Total: ");
    lcd.print(total_price);
    lcd.setCursor(0, 1);
    lcd.print("Scan your card...");
    return;
  }
  lcd.setCursor(0, 1);
  lcd.print("Quantity: ");
  lcd.print(quantity);
}

void finalizeTransaction(int user_index) {
  lcd.clear();
  if (users[user_index].balance >= total_price) {
    users[user_index].balance -= total_price;
    lcd.setCursor(0, 0);
    lcd.print("Transaction Success!");
    lcd.setCursor(0, 1);
    lcd.print("New Balance: ");
    lcd.print(users[user_index].balance);

    // Send transaction details back to the Python script
    Serial.print("TXN:");
    Serial.print(users[user_index].rfid);
    Serial.print(",");
    Serial.println(total_price);

    // Optional: Send SMS
    // message(users[user_index].name, ...);

  } else {
    lcd.setCursor(0, 0);
    lcd.print("Insufficient Balance!");
  }
  delay(3000);
  lcd.clear();
  currentState = MENU_SELECTION;
}

// The message function for SMS can be kept if needed, but you'll need to get
// user details like name and phone number from the database as well.
