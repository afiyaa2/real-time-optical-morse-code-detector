const int sensorPin = 2;

const unsigned long DOT_DASH_THRESHOLD = 4000;
const unsigned long LETTER_GAP = 6000;
const unsigned long WORD_GAP = 14000;

const unsigned long MIN_PULSE = 500;
const unsigned long MAX_PULSE = 20000;

bool lightActive = false;
bool letterDecoded = false;
bool wordSpacePrinted = false;

unsigned long lightStartTime = 0;
unsigned long lastPulseEnd = 0;

String morse = "";

const char* morseTable[] = {
  ".-", "-...", "-.-.", "-..", ".", "..-.",
  "--.", "....", "..", ".---", "-.-", ".-..",
  "--", "-.", "---", ".--.", "--.-", ".-.",
  "...", "-", "..-", "...-", ".--", "-..-",
  "-.--", "--..",

  "-----", ".----", "..---", "...--", "....-",
  ".....", "-....", "--...", "---..", "----."
};

const char characterTable[] =
  "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

char decodeMorse(String code) {
  for (int i = 0; i < 36; i++) {
    if (code == morseTable[i]) {
      return characterTable[i];
    }
  }
  return '?';
}

void setup() {
  pinMode(sensorPin, INPUT);
  Serial.begin(9600);
  Serial.println("Morse Receiver Ready");
}

void loop() {
  unsigned long now = millis();

  // Your sensor reads LOW when the torch is ON
  bool lightNow = (digitalRead(sensorPin) == LOW);

  // Beginning of a light pulse
  if (lightNow && !lightActive) {
    lightActive = true;
    lightStartTime = now;

    // Print a space between words
    if (letterDecoded &&
        !wordSpacePrinted &&
        now - lastPulseEnd >= WORD_GAP) {
      Serial.print(' ');
      wordSpacePrinted = true;
    }
  }

  // End of a light pulse
  if (!lightNow && lightActive) {
    lightActive = false;

    unsigned long pulseDuration = now - lightStartTime;

    if (pulseDuration >= MIN_PULSE &&
        pulseDuration <= MAX_PULSE) {

      if (pulseDuration < DOT_DASH_THRESHOLD) {
        morse += ".";
      } else {
        morse += "-";
      }

      lastPulseEnd = now;
      letterDecoded = false;
      wordSpacePrinted = false;
    }
  }

  // Decode and print each letter on the SAME line
  if (!lightActive && morse.length() > 0 &&
      now - lastPulseEnd >= LETTER_GAP) {

    char decoded = decodeMorse(morse);

    Serial.print(decoded);

    morse = "";
    letterDecoded = true;
  }

  // Add a space after a long word gap
  if (!lightActive && letterDecoded &&
      !wordSpacePrinted &&
      now - lastPulseEnd >= WORD_GAP) {

    Serial.print(' ');
    wordSpacePrinted = true;
  }
}