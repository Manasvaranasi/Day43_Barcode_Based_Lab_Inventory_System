# 📦 Barcode-Based Lab Inventory System

## 📌 Project Description

The **Barcode-Based Lab Inventory System** is an Arduino UNO-based inventory management prototype designed to manage electronic components and laboratory equipment.

In this project, a **4×4 keypad simulates barcode scanning**. Each laboratory item is assigned a unique identification code. The user enters the item code and selects an operation to:

- 📤 Issue an item
- 📥 Return an item
- 🔍 Check available stock

The Arduino automatically identifies the item, updates its quantity, and displays the result on a **16×2 LCD**.

The system also uses:

- 🟢 Green LED for successful operations and available stock
- 🔴 Red LED for invalid codes and out-of-stock conditions

This project demonstrates the basic concepts of digital inventory management, item identification, stock tracking, and embedded system automation.

---

# 🚀 Features

- Unique code-based item identification
- Issue mode
- Return mode
- Stock check mode
- Automatic quantity update
- Real-time LCD display
- Invalid code detection
- Out-of-stock detection
- Visual LED status indication
- Serial Monitor output
- Multiple inventory item management
- Simple keypad-based user interface

---

# 🛠️ Components Used

- Arduino UNO
- 4×4 Keypad
- 16×2 LCD
- Green LED
- Red LED
- 2 × 220Ω Resistors
- Breadboard
- Jumper Wires

> The LCD contrast pin is connected directly to GND, so a potentiometer is not used in this circuit.

---

# 💡 Project Concept

In a real barcode inventory system, a barcode scanner reads the unique code printed on an item.

In this prototype:

```text
4×4 Keypad → Simulated Barcode Scanner
```

The user manually enters a unique three-digit item code.

Example:

```text
101 → Arduino UNO
102 → Ultrasonic Sensor
103 → Servo Motor
104 → Temperature Sensor
```

After entering the code, pressing `#` acts as the **Scan / Enter** command.

---

# 🔌 Circuit Connections

## 🔢 4×4 Keypad

The keypad contains four rows and four columns.

| Keypad Pin | Arduino Connection |
|---|---|
| R1 | D2 |
| R2 | D3 |
| R3 | D4 |
| R4 | D5 |
| C1 | D6 |
| C2 | D7 |
| C3 | D8 |
| C4 | D9 |

---

# 📟 16×2 LCD Connections

The LCD operates in **4-bit mode**.

| LCD Pin | Connection |
|---|---|
| VSS / GND | GND |
| VDD / VCC | 5V |
| VO | GND directly |
| RS | D10 |
| RW | GND |
| E | D11 |
| DB0 | Not Connected |
| DB1 | Not Connected |
| DB2 | Not Connected |
| DB3 | Not Connected |
| DB4 | D12 |
| DB5 | D13 |
| DB6 | A0 |
| DB7 | A1 |
| LED+ | 5V |
| LED− | GND |

### LCD Contrast

The LCD `VO` pin is connected directly to:

```text
GND
```

This provides high contrast without using a potentiometer.

---

# 🟢 Green LED

The Green LED indicates:

- Successful item issue
- Successful item return
- Item available in stock
- Valid operation

### Connection

```text
Arduino A2 → Green LED Anode (+)

Green LED Cathode (-) → 220Ω Resistor → GND
```

---

# 🔴 Red LED

The Red LED indicates:

- Invalid item code
- No code entered
- Out-of-stock condition
- Failed inventory operation

### Connection

```text
Arduino A3 → Red LED Anode (+)

Red LED Cathode (-) → 220Ω Resistor → GND
```

---

# 📌 Arduino Pin Summary

| Arduino Pin | Component |
|---|---|
| D2 | Keypad R1 |
| D3 | Keypad R2 |
| D4 | Keypad R3 |
| D5 | Keypad R4 |
| D6 | Keypad C1 |
| D7 | Keypad C2 |
| D8 | Keypad C3 |
| D9 | Keypad C4 |
| D10 | LCD RS |
| D11 | LCD Enable |
| D12 | LCD DB4 |
| D13 | LCD DB5 |
| A0 | LCD DB6 |
| A1 | LCD DB7 |
| A2 | Green LED |
| A3 | Red LED |

---

# 🎛️ Keypad Controls

| Key | Function |
|---|---|
| `A` | Issue Mode |
| `B` | Return Mode |
| `C` | Stock Check Mode |
| `*` | Clear Entered Code |
| `#` | Scan / Enter |

---

# 📦 Inventory Database

The following items are stored in the Arduino program:

| Item Code | Lab Item | Initial Quantity |
|---|---|---:|
| `101` | Arduino UNO | 5 |
| `102` | Ultrasonic Sensor | 8 |
| `103` | Servo Motor | 6 |
| `104` | Temperature Sensor | 10 |

---

# ⚙️ Working Principle

The system follows this process:

```text
Select Operation Mode
        ↓
Enter Item Code
        ↓
Press #
        ↓
Arduino Checks Code
        ↓
Identify Item
        ↓
Perform Selected Operation
        ↓
Update Inventory
        ↓
Display Result on LCD
```

The process repeats continuously.

---

# 📤 Issue Mode

Press:

```text
A
```

The LCD enters:

```text
ISSUE MODE
Code:
```

Enter an item code and press `#`.

### Example

To issue one Arduino UNO:

```text
Press A
Press 1
Press 0
Press 1
Press #
```

Initial stock:

```text
Arduino UNO = 5
```

After issuing one item:

```text
Arduino UNO = 4
```

### LCD Output

```text
ITEM ISSUED
Stock: 4
```

### System Response

- Green LED ON
- Quantity decreases by 1
- Updated stock displayed
- Transaction shown in Serial Monitor

---

# 📥 Return Mode

Press:

```text
B
```

Enter the item code and press `#`.

### Example

```text
Press B
Enter 101
Press #
```

The returned item is automatically added to inventory.

Before return:

```text
Stock = 4
```

After return:

```text
Stock = 5
```

### LCD Output

```text
ITEM RETURNED
Stock: 5
```

### System Response

- Green LED ON
- Quantity increases by 1
- Updated stock displayed

---

# 🔍 Stock Check Mode

Press:

```text
C
```

Enter an item code and press `#`.

### Example

```text
Press C
Enter 102
Press #
```

### LCD Output

```text
ULTRASONIC
Available: 8
```

The system displays the current available quantity without changing the stock.

---

# ❌ Invalid Code Detection

If the entered code does not exist in the inventory database:

### Example

```text
999#
```

### LCD Output

```text
INVALID CODE
TRY AGAIN
```

### System Response

- Green LED OFF
- Red LED ON
- Inventory remains unchanged

---

# 📭 Out-of-Stock Detection

If an item's quantity reaches zero and the user tries to issue another item:

### LCD Output

```text
OUT OF STOCK
```

### System Response

- Green LED OFF
- Red LED ON
- Quantity remains at zero
- Item cannot be issued

---

# 🧹 Clear Code Function

If an incorrect number is entered, press:

```text
*
```

The system clears the entered code.

### LCD Output

```text
CODE CLEARED
Enter Again
```

The user can then enter the correct item code.

---

# 🧠 Inventory Logic

## Issue Operation

```text
Current Quantity > 0
        ↓
Quantity = Quantity - 1
        ↓
Item Issued Successfully
```

## Return Operation

```text
Item Returned
        ↓
Quantity = Quantity + 1
        ↓
Stock Updated
```

## Stock Check

```text
Read Current Quantity
        ↓
Display Available Stock
```

---

# 🖥️ Serial Monitor Output

The Serial Monitor displays:

- Selected operation mode
- Entered item code
- Identified item name
- Issue operation
- Return operation
- Available quantity
- Invalid code status
- Out-of-stock status

### Example

```text
SCANNED CODE : 101

ITEM         : ARDUINO UNO
ACTION       : ITEM ISSUED
REMAINING    : 4
```

---

# 🌍 Applications

- Electronics Laboratories
- College Laboratories
- Research Laboratories
- Component Storage Rooms
- Engineering Workshops
- Equipment Issue Counters
- Library Inventory Systems
- Tool Management Systems
- Small Warehouses
- Educational Inventory Projects

---

# ✅ Advantages

- Simple inventory management
- Automatic stock updating
- Reduces manual counting
- Easy item identification
- Real-time stock checking
- Invalid code detection
- Out-of-stock warning
- Low-cost prototype
- Easy to expand
- Beginner-friendly interface

---

# ⚠️ Current Limitations

- Keypad simulates barcode scanning
- Inventory data is stored in Arduino memory
- Stock resets when the program is restarted
- Limited number of stored items
- No permanent database
- No user authentication
- No date and time tracking

---

# 🔮 Future Enhancements

- Real Barcode Scanner Integration
- QR Code Scanner
- RFID-Based Item Identification
- ESP32 Wi-Fi Connectivity
- Cloud Database Integration
- Permanent EEPROM Storage
- SD Card Data Logging
- Web-Based Inventory Dashboard
- Mobile Application
- Low-Stock Notifications
- User Authentication
- Issue and Return History
- Date and Time Tracking
- Automatic Report Generation
- Multi-Laboratory Inventory Management

---

# 📚 Learning Outcomes

This project helped in understanding:

- Arduino Programming
- 4×4 Keypad Interfacing
- 16×2 LCD Interfacing
- Inventory Management Logic
- String Comparison
- User Input Processing
- Dynamic Quantity Updating
- LED Status Indication
- Multi-Mode System Design
- Embedded User Interfaces
- Real-Time Data Management

---

# 🚀 Future System Concept

```text
Current Prototype
        ↓
Real Barcode Scanner
        ↓
Wi-Fi Connectivity
        ↓
Cloud Database
        ↓
Web and Mobile Dashboard
        ↓
Smart Laboratory Inventory System
```

---

# 👨‍💻 Project

### 🚀 Day 43 of 45 Days Embedded & Electronics Challenge

### 📦 Barcode-Based Lab Inventory System

Building one project every day to strengthen skills in Embedded Systems, Electronics, Arduino Programming, Digital Inventory Management, User Interface Design, and Real-World Engineering Applications.