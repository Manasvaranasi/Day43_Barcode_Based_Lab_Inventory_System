#include <Keypad.h>
#include <LiquidCrystal.h>

// ======================================================
// BARCODE-BASED LAB INVENTORY SYSTEM
// Day 43 of 45 Days Embedded & Electronics Challenge
// Team Project Prototype
// ======================================================


// ---------------- LCD CONNECTIONS ----------------

LiquidCrystal lcd(10, 11, 12, 13, A0, A1);


// ---------------- LED PINS ----------------

const int greenLED = A2;
const int redLED = A3;


// ---------------- KEYPAD SETUP ----------------

const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] =
{
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte rowPins[ROWS] = {2, 3, 4, 5};
byte colPins[COLS] = {6, 7, 8, 9};

Keypad keypad = Keypad(
  makeKeymap(keys),
  rowPins,
  colPins,
  ROWS,
  COLS
);


// ---------------- INVENTORY DATA ----------------

// Initial quantities

int arduinoQuantity = 5;
int ultrasonicQuantity = 8;
int servoQuantity = 6;
int temperatureQuantity = 10;


// ---------------- VARIABLES ----------------

String enteredCode = "";

char currentMode = 'S';


// ======================================================
// SETUP
// ======================================================

void setup()
{
  // Configure LEDs

  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);


  // Start Serial Monitor

  Serial.begin(9600);


  // Start LCD

  lcd.begin(16, 2);


  // Initial LED state

  digitalWrite(greenLED, LOW);
  digitalWrite(redLED, LOW);


  // Welcome message

  lcd.setCursor(0, 0);
  lcd.print("LAB INVENTORY");

  lcd.setCursor(0, 1);
  lcd.print("SYSTEM STARTING");

  delay(2000);


  showMainScreen();


  Serial.println("==========================================");
  Serial.println("     BARCODE-BASED LAB INVENTORY");
  Serial.println("==========================================");
  Serial.println();
  Serial.println("A = ISSUE MODE");
  Serial.println("B = RETURN MODE");
  Serial.println("C = STOCK CHECK");
  Serial.println("* = CLEAR CODE");
  Serial.println("# = SCAN / ENTER");
  Serial.println();
}


// ======================================================
// MAIN LOOP
// ======================================================

void loop()
{
  char key = keypad.getKey();


  if (key)
  {
    // --------------------------------------------------
    // SELECT ISSUE MODE
    // --------------------------------------------------

    if (key == 'A')
    {
      currentMode = 'I';
      enteredCode = "";

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("ISSUE MODE");

      lcd.setCursor(0, 1);
      lcd.print("Enter Code:");

      Serial.println("MODE : ISSUE");

      flashModeLED();

      delay(1000);

      showCodeScreen();
    }


    // --------------------------------------------------
    // SELECT RETURN MODE
    // --------------------------------------------------

    else if (key == 'B')
    {
      currentMode = 'R';
      enteredCode = "";

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("RETURN MODE");

      lcd.setCursor(0, 1);
      lcd.print("Enter Code:");

      Serial.println("MODE : RETURN");

      flashModeLED();

      delay(1000);

      showCodeScreen();
    }


    // --------------------------------------------------
    // SELECT STOCK CHECK MODE
    // --------------------------------------------------

    else if (key == 'C')
    {
      currentMode = 'S';
      enteredCode = "";

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("STOCK CHECK");

      lcd.setCursor(0, 1);
      lcd.print("Enter Code:");

      Serial.println("MODE : STOCK CHECK");

      flashModeLED();

      delay(1000);

      showCodeScreen();
    }


    // --------------------------------------------------
    // CLEAR ENTERED CODE
    // --------------------------------------------------

    else if (key == '*')
    {
      enteredCode = "";

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("CODE CLEARED");

      lcd.setCursor(0, 1);
      lcd.print("Enter Again");

      Serial.println("ENTERED CODE CLEARED");

      delay(1000);

      showCodeScreen();
    }


    // --------------------------------------------------
    // PROCESS ENTERED CODE
    // --------------------------------------------------

    else if (key == '#')
    {
      if (enteredCode.length() > 0)
      {
        processItem();
      }
      else
      {
        showInvalidEntry();
      }
    }


    // --------------------------------------------------
    // NUMBER KEY PRESSED
    // --------------------------------------------------

    else if (key >= '0' && key <= '9')
    {
      if (enteredCode.length() < 3)
      {
        enteredCode += key;

        lcd.setCursor(0, 1);
        lcd.print("Code: ");
        lcd.print(enteredCode);
        lcd.print("       ");

        Serial.print("KEY PRESSED : ");
        Serial.println(key);
      }
    }
  }
}


// ======================================================
// PROCESS ITEM CODE
// ======================================================

void processItem()
{
  Serial.println();
  Serial.print("SCANNED CODE : ");
  Serial.println(enteredCode);


  // ----------------------------------------------------
  // ITEM CODE 101 - ARDUINO UNO
  // ----------------------------------------------------

  if (enteredCode == "101")
  {
    handleItem(
      "ARDUINO UNO",
      arduinoQuantity
    );
  }


  // ----------------------------------------------------
  // ITEM CODE 102 - ULTRASONIC SENSOR
  // ----------------------------------------------------

  else if (enteredCode == "102")
  {
    handleItem(
      "ULTRASONIC",
      ultrasonicQuantity
    );
  }


  // ----------------------------------------------------
  // ITEM CODE 103 - SERVO MOTOR
  // ----------------------------------------------------

  else if (enteredCode == "103")
  {
    handleItem(
      "SERVO MOTOR",
      servoQuantity
    );
  }


  // ----------------------------------------------------
  // ITEM CODE 104 - TEMPERATURE SENSOR
  // ----------------------------------------------------

  else if (enteredCode == "104")
  {
    handleItem(
      "TEMP SENSOR",
      temperatureQuantity
    );
  }


  // ----------------------------------------------------
  // INVALID CODE
  // ----------------------------------------------------

  else
  {
    showInvalidCode();
  }


  enteredCode = "";
}


// ======================================================
// HANDLE VALID INVENTORY ITEM
// ======================================================

void handleItem(String itemName, int &quantity)
{
  // ----------------------------------------------------
  // ISSUE MODE
  // ----------------------------------------------------

  if (currentMode == 'I')
  {
    if (quantity > 0)
    {
      quantity--;


      digitalWrite(greenLED, HIGH);
      digitalWrite(redLED, LOW);


      lcd.clear();

      lcd.setCursor(0, 0);
      lcd.print("ITEM ISSUED");

      lcd.setCursor(0, 1);
      lcd.print("Stock: ");
      lcd.print(quantity);


      Serial.print("ITEM         : ");
      Serial.println(itemName);

      Serial.println("ACTION       : ITEM ISSUED");

      Serial.print("REMAINING    : ");
      Serial.println(quantity);
    }

    else
    {
      digitalWrite(greenLED, LOW);
      digitalWrite(redLED, HIGH);


      lcd.clear();

      lcd.setCursor(0, 0);
      lcd.print("OUT OF STOCK");

      lcd.setCursor(0, 1);
      lcd.print(itemName);


      Serial.print("ITEM         : ");
      Serial.println(itemName);

      Serial.println("STATUS       : OUT OF STOCK");
    }
  }


  // ----------------------------------------------------
  // RETURN MODE
  // ----------------------------------------------------

  else if (currentMode == 'R')
  {
    quantity++;


    digitalWrite(greenLED, HIGH);
    digitalWrite(redLED, LOW);


    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("ITEM RETURNED");

    lcd.setCursor(0, 1);
    lcd.print("Stock: ");
    lcd.print(quantity);


    Serial.print("ITEM         : ");
    Serial.println(itemName);

    Serial.println("ACTION       : ITEM RETURNED");

    Serial.print("NEW STOCK    : ");
    Serial.println(quantity);
  }


  // ----------------------------------------------------
  // STOCK CHECK MODE
  // ----------------------------------------------------

  else
  {
    if (quantity > 0)
    {
      digitalWrite(greenLED, HIGH);
      digitalWrite(redLED, LOW);
    }

    else
    {
      digitalWrite(greenLED, LOW);
      digitalWrite(redLED, HIGH);
    }


    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print(itemName);

    lcd.setCursor(0, 1);
    lcd.print("Available: ");
    lcd.print(quantity);


    Serial.print("ITEM         : ");
    Serial.println(itemName);

    Serial.print("AVAILABLE    : ");
    Serial.println(quantity);
  }


  Serial.println("------------------------------------------");


  delay(2500);


  digitalWrite(greenLED, LOW);
  digitalWrite(redLED, LOW);


  showCodeScreen();
}


// ======================================================
// INVALID ITEM CODE
// ======================================================

void showInvalidCode()
{
  digitalWrite(greenLED, LOW);
  digitalWrite(redLED, HIGH);


  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("INVALID CODE");

  lcd.setCursor(0, 1);
  lcd.print("TRY AGAIN");


  Serial.println("STATUS       : INVALID ITEM CODE");
  Serial.println("------------------------------------------");


  delay(2000);


  digitalWrite(redLED, LOW);


  showCodeScreen();
}


// ======================================================
// EMPTY ENTRY
// ======================================================

void showInvalidEntry()
{
  digitalWrite(redLED, HIGH);


  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("NO CODE ENTERED");

  lcd.setCursor(0, 1);
  lcd.print("ENTER CODE");


  delay(1500);


  digitalWrite(redLED, LOW);


  showCodeScreen();
}


// ======================================================
// MAIN SCREEN
// ======================================================

void showMainScreen()
{
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("A:ISS B:RETURN");

  lcd.setCursor(0, 1);
  lcd.print("C:CHECK");
}


// ======================================================
// CODE ENTRY SCREEN
// ======================================================

void showCodeScreen()
{
  lcd.clear();


  if (currentMode == 'I')
  {
    lcd.setCursor(0, 0);
    lcd.print("ISSUE MODE");
  }

  else if (currentMode == 'R')
  {
    lcd.setCursor(0, 0);
    lcd.print("RETURN MODE");
  }

  else
  {
    lcd.setCursor(0, 0);
    lcd.print("STOCK CHECK");
  }


  lcd.setCursor(0, 1);
  lcd.print("Code: ");
}


// ======================================================
// MODE INDICATION
// ======================================================

void flashModeLED()
{
  digitalWrite(greenLED, HIGH);

  delay(200);

  digitalWrite(greenLED, LOW);
}