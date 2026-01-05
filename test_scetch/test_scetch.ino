// RGB-LED
const uint8_t PIN_BUZZER     = 23; 
const uint8_t PIN_RGB_RED    = 22;
const uint8_t PIN_RGB_GREEN  = 21;
const uint8_t PIN_RGB_BLUE   = 20;

// 3x3 knappmatris
// Rader
const uint8_t ROW_PINS[3] = { 2, 3, 4 };   // R1, R2, R3
// Kolumner
const uint8_t COL_PINS[3] = { 5, 0, 1 };   // C1, C2, C3

// Lösenord (4 siffror + avslutande '\0')
const char password[5] = "4789";
char inputPassword[5];
// Lösenords räknare
uint8_t inputIndex = 0;

// --- RGB-LED ---
void setRgb(bool redOn, bool greenOn, bool blueOn)
{
  digitalWrite(PIN_RGB_RED,   redOn   ? HIGH : LOW);
  digitalWrite(PIN_RGB_GREEN, greenOn ? HIGH : LOW);
  digitalWrite(PIN_RGB_BLUE,  blueOn  ? HIGH : LOW);
}

// --- BUZZER ---
// Enkel ton
void buzzerShort()
{
  // kort ton (ca 150 ms)
  for (int i = 0; i < 150; i++) {
    digitalWrite(PIN_BUZZER, HIGH);
    delayMicroseconds(500);
    digitalWrite(PIN_BUZZER, LOW);
    delayMicroseconds(500);
  }
}

void buzzerLong()
{
  // lång ton (ca 600 ms)
  for (int i = 0; i < 600; i++) {
    digitalWrite(PIN_BUZZER, HIGH);
    delayMicroseconds(500);
    digitalWrite(PIN_BUZZER, LOW);
    delayMicroseconds(500);
  }
}

// --- Läs knappmatrisen ---
// Returnerar '1'..'9' om en knapp trycks.
// Returnerar 0 om ingen knapp.
char readKeypadOnce()
{
  // Gå igenom alla rader
  for (uint8_t row = 0; row < 3; row++) {

    // Sätt alla rader HIGH (inaktiva)
    for (uint8_t r = 0; r < 3; r++) {
      digitalWrite(ROW_PINS[r], HIGH);
    }

    // Aktivera aktuell rad (LOW)
    digitalWrite(ROW_PINS[row], LOW);
    delayMicroseconds(5); // liten stabilisering

    // Läs alla kolumner
    for (uint8_t col = 0; col < 3; col++) {
      int state = digitalRead(COL_PINS[col]);

      // Vi använder INPUT_PULLUP, så:
      // HIGH = ingen knapp
      // LOW  = knapp nedtryckt
      if (state == LOW) {
        // Vänta tills knappen släpps (enkel debounce)
        while (digitalRead(COL_PINS[col]) == LOW) {
          delay(10);
        }

        // Gör om (row, col) till tecken '1'..'9'
        char key = '1' + row * 3 + col;
        return key;
      }
    }
  }

  return 0; // ingen knapp
}

void setup()
{
  Serial.begin(19200);
  delay(1000);
  Serial.println("BOOT SUCCESSFUL!");

  // RGB som utgångar
  pinMode(PIN_RGB_RED,   OUTPUT);
  pinMode(PIN_RGB_GREEN, OUTPUT);
  pinMode(PIN_RGB_BLUE,  OUTPUT);

  // BUZZER som utgång
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);

  // Rader: OUTPUT, start som HIGH (inaktiva)
  for (uint8_t i = 0; i < 3; i++) {
    pinMode(ROW_PINS[i], OUTPUT);
    digitalWrite(ROW_PINS[i], HIGH);
  }

  // Kolumner: INPUT_PULLUP
  for (uint8_t i = 0; i < 3; i++) {
    pinMode(COL_PINS[i], INPUT_PULLUP);
  }

  // Börja med blå tänd
  setRgb(false, false, true);
  inputIndex = 0;
}

void loop()
{
  // Läs EN knapptryckning (eller 0 om ingen)
  char key = readKeypadOnce();

  if (key != 0) {
    Serial.print("Knapp: ");
    Serial.println(key);

    // Spara i inmatade lösenordet om vi inte redan har 4 tecken
    if (inputIndex < 4) {
      inputPassword[inputIndex] = key;
      inputIndex++;
    }

    // När vi fått 4 tecken: jämför med password
    if (inputIndex == 4) {
      inputPassword[4] = '\0';  // avsluta strängen

      if (strcmp(inputPassword, password) == 0) {
        // Rätt lösenord -> grön + kort ton
        setRgb(false, true, false);
        buzzerShort();

        //Vänta 10 sek
        delay(10000);
      } else {
        // Fel lösenord -> röd + lång ton
        setRgb(true, false, false);
        buzzerLong();
      }

      setRgb(false, false, true);  // tillbaka till blå
      // Börja om med ny inmatning
      inputIndex = 0;
    }
  }
}
