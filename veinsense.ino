/*
  VeinSense - Arduino sketch
  --------------------------
  A training hand for injection practice.

  The hand has three injection sites. One of them is the marked site (the
  square drawn on the arm). Each site has a green LED next to it, and there
  is one red LED and one buzzer for a wrong choice.

  When the needle touches the marked site, that site's green LED lights up.
  When it touches any other site, the red LED lights up and the buzzer sounds.
  Every answer is counted and printed to the Serial monitor.

  Board: Arduino Uno (an Arduino Nano works the same, same pin numbers).
*/

// ---------------------------------------------------------------------------
// 1) PINS - every pin is a named constant, so the wiring table matches the code
// ---------------------------------------------------------------------------

const int SITE_COUNT = 3;                     // how many injection sites the hand has

// One input per site. In the prototype this is a contact switch under the
// marked area: it closes (pin goes LOW) when the needle touches the site.
const int SITE_PIN[SITE_COUNT] = {2, 3, 4};

// One green LED per site: it lights when that site is the correct one.
const int SITE_GREEN_PIN[SITE_COUNT] = {5, 6, 7};

const int RED_LED_PIN = 8;                    // lights on a wrong site
const int BUZZER_PIN  = 9;                    // sounds on a wrong site

// ---------------------------------------------------------------------------
// 2) SETTINGS
// ---------------------------------------------------------------------------

const int CORRECT_SITE = 0;      // 0 = the first site = the marked square on the arm
const int FEEDBACK_MS  = 700;    // how long the LED and the buzzer stay on
const int BUZZER_HZ    = 900;    // buzzer tone
const int RELEASE_MS   = 10;     // small pause while we wait for the needle to move away

// ---------------------------------------------------------------------------
// 3) SCORE
// ---------------------------------------------------------------------------

int correctCount = 0;
int wrongCount   = 0;

// ---------------------------------------------------------------------------
// 4) SMALL HELPERS
// ---------------------------------------------------------------------------

// true when the needle is touching this site
bool siteTouched(int index) {
  return digitalRead(SITE_PIN[index]) == LOW;
}

// correct answer: this site's green LED on for a moment
void greenFeedback(int index) {
  digitalWrite(SITE_GREEN_PIN[index], HIGH);
  delay(FEEDBACK_MS);
  digitalWrite(SITE_GREEN_PIN[index], LOW);
}

// wrong answer: red LED on and the buzzer sounds for the same moment
void wrongFeedback() {
  digitalWrite(RED_LED_PIN, HIGH);
  tone(BUZZER_PIN, BUZZER_HZ);
  delay(FEEDBACK_MS);
  noTone(BUZZER_PIN);
  digitalWrite(RED_LED_PIN, LOW);
}

// print the score after every answer
void printScore() {
  Serial.print("Score  correct: ");
  Serial.print(correctCount);
  Serial.print("   wrong: ");
  Serial.println(wrongCount);
}

// ---------------------------------------------------------------------------
// 5) TEST ONE SITE - the heart of the program
// ---------------------------------------------------------------------------

void testSite(int index) {
  if (index == CORRECT_SITE) {
    correctCount = correctCount + 1;
    Serial.print("Site ");
    Serial.print(index + 1);
    Serial.println("  CORRECT - green LED on");
    greenFeedback(index);
  } else {
    wrongCount = wrongCount + 1;
    Serial.print("Site ");
    Serial.print(index + 1);
    Serial.print("  WRONG - the marked site is ");
    Serial.println(CORRECT_SITE + 1);
    wrongFeedback();
  }
  printScore();
}

// ---------------------------------------------------------------------------
// 6) SETUP - runs once when the board is switched on
// ---------------------------------------------------------------------------

void setup() {
  Serial.begin(9600);

  for (int i = 0; i < SITE_COUNT; i++) {
    pinMode(SITE_PIN[i], INPUT_PULLUP);        // the switch pulls the pin to GND
    pinMode(SITE_GREEN_PIN[i], OUTPUT);
    digitalWrite(SITE_GREEN_PIN[i], LOW);
  }

  pinMode(RED_LED_PIN, OUTPUT);
  digitalWrite(RED_LED_PIN, LOW);

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.println("VeinSense ready");
  Serial.print("The marked site is site ");
  Serial.println(CORRECT_SITE + 1);
  Serial.println("Touch a site with the needle.");
}

// ---------------------------------------------------------------------------
// 7) LOOP - runs forever, checking the sites one after another
// ---------------------------------------------------------------------------

void loop() {
  for (int i = 0; i < SITE_COUNT; i++) {
    if (siteTouched(i)) {
      testSite(i);

      // wait until the needle moves away, so one touch is counted once
      while (siteTouched(i)) {
        delay(RELEASE_MS);
      }
    }
  }
}
