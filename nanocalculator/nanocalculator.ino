#include <Keypad.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <math.h>

// ================= LCD =================
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ================= KEYPAD =================
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','+'},
  {'4','5','6','-'},
  {'7','8','9','C'},
  {'*','0','=','/'}
};

byte rowPins[ROWS] = {2, 3, 4, 5};
byte colPins[COLS] = {6, 7, 8, 9};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// ================= CALCULATOR STATE =================
String input = "";
double storedValue = 0;
char op = 0;
bool newNumber = true;

// ================= STAR COMBO =================
bool starPending = false;

// ================= SETUP =================
void setup() {
  lcd.begin();
  lcd.backlight();
  lcd.clear();
  lcd.print("Calculator");
  lcd.setCursor(0, 1);
  lcd.print("Ready");
}

// ================= LOOP =================
void loop() {
  char key = keypad.getKey();

  if (!key) return;

  // ===== STAR PRESSED (WAIT FOR COMBO) =====
  if (key == '*') {
    starPending = true;
    return;
  }

  // ===== STAR COMBO HANDLING =====
  if (starPending) {
    starPending = false;

    // * + - → decimal
    if (key == '-') {
      if (input.indexOf('.') == -1) {
        if (input == "") input = "0";
        input += '.';
        showLine();
      }
      return;
    }

    // * + / → square root
    if (key == '/') {
      if (input.length() > 0) {
        double v = input.toDouble();
        if (v >= 0) {
          input = String(sqrt(v), 6);
          showLine();
        } else {
          errorMsg("SQRT ERR");
        }
      }
      return;
    }

    // Otherwise treat * as operator
    calculate();
    op = '*';
    newNumber = true;
    showLine();
    return;
  }

  // ===== CLEAR =====
  if (key == 'C') {
    resetCalc();
    return;
  }

  // ===== EQUALS =====
  if (key == '=') {
    calculate();
    lcd.clear();
    lcd.print("Result");
    lcd.setCursor(0, 1);
    lcd.print(input);
    newNumber = true;
    return;
  }

  // ===== OPERATORS =====
  if (key == '+' || key == '-' || key == '*' || key == '/') {
    calculate();
    op = key;
    newNumber = true;
    showLine();
    return;
  }

  // ===== NUMBERS =====
  if (key >= '0' && key <= '9') {
    if (newNumber) {
      input = "";
      newNumber = false;
    }
    if (input.length() < 7) {
      input += key;
      showLine();
    }
  }
}

// ================= FUNCTIONS =================
void calculate() {
  double val = input.toDouble();

  if (op == 0) {
    storedValue = val;
  } else {
    switch (op) {
      case '+': storedValue += val; break;
      case '-': storedValue -= val; break;
      case '*': storedValue *= val; break;
      case '/':
        if (val == 0) {
          errorMsg("DIV 0");
          return;
        }
        storedValue /= val;
        break;
    }
  }

  input = String(storedValue, 6);
}

void showLine() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(input);
  if (op) {
    lcd.print(" ");
    lcd.print(op);
  }
}

void resetCalc() {
  input = "";
  storedValue = 0;
  op = 0;
  newNumber = true;
  lcd.clear();
  lcd.print("Cleared");
}

void errorMsg(const char *msg) {
  lcd.clear();
  lcd.print("Error");
  lcd.setCursor(0, 1);
  lcd.print(msg);
  delay(1200);
  resetCalc();
}
