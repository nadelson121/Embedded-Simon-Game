#include <Arduino.h>

// --- Define color indices for readability ---
#define RED 0
#define YELLOW 1
#define GREEN 2
#define BLUE 3
#define UNDEFINED -1   // return value if no button is pressed

// --- Hardware connections ---
int buttonIDs[] = {2, 3, 4, 5};    // Pin numbers for pushbuttons
int ledIDs[]    = {12, 11, 10, 9}; // Pin numbers for LEDs (must correspond to buttons)
const int numButtons = sizeof(buttonIDs) / sizeof(int);

const int buzzerPin = 7;  // Pin connected to buzzer

// --- Game parameters ---
const int numLevels = 5;  // Number of levels in the game (sequence length)
int rndNums[numLevels];   // Stores the random sequence

// --- Tone frequencies for each color (Hz) ---
int tonesForColors[] = {
  261,  // RED = C4
  329,  // BLUE = E4
  392,  // YELLOW = G4
  523   // GREEN = C5
};

// --- Initialize pushbuttons ---
void initButtons() {
  for (int i = 0; i < numButtons; i++) {
    pinMode(buttonIDs[i], INPUT);
  }
  Serial.println("Buttons initialized.");
}

// --- Initialize LEDs ---
void initLEDs() {
  for (int i = 0; i < numButtons; i++) {
    pinMode(ledIDs[i], OUTPUT);
    digitalWrite(ledIDs[i], LOW);
  }
  Serial.println("LEDs initialized.");
}

// --- Generate a random sequence of colors ---
void initRndNums() {
  randomSeed(analogRead(A0)); // Seed with analog noise for randomness
  for (int i = 0; i < numLevels; i++) {
    rndNums[i] = random(4); // Random number between 0–3 (corresponds to RED, BLUE, YELLOW, GREEN)
  }
  Serial.println("New random sequence generated:");
  for (int i = 0; i < numLevels; i++) {
    Serial.print("Step ");
    Serial.print(i + 1);
    Serial.print(": ");
    Serial.println(rndNums[i]);
  }
}

// --- Detect if any button is pressed ---
int detectPress() {
  for (int i = 0; i < numButtons; i++) {
    if (digitalRead(buttonIDs[i]) == HIGH) {  // HIGH = pressed
      delay(30); // debounce
      if (digitalRead(buttonIDs[i]) == HIGH) {  // Button pressed
        // Wait for button release with debounce delay
        while (digitalRead(buttonIDs[i]) == HIGH) {
          delay(5);
        }
        Serial.print("Button pressed: ");
        Serial.println(i);
        return i; // Return the index of the button pressed
      }
    }
  }
  return UNDEFINED; // No button pressed
}

// --- Play a single LED + buzzer tone for a color ---
void playColor(int color, int duration = 400) {
  Serial.print("Playing color: ");
  switch (color) {
    case RED: Serial.println("RED"); break;
    case BLUE: Serial.println("BLUE"); break;
    case YELLOW: Serial.println("YELLOW"); break;
    case GREEN: Serial.println("GREEN"); break;
  }

  digitalWrite(ledIDs[color], HIGH);                 // Turn LED ON
  tone(buzzerPin, tonesForColors[color], duration);  // Play tone for that color
  delay(duration);                                   // Keep it lit for duration
  digitalWrite(ledIDs[color], LOW);                  // Turn LED OFF
  delay(100);                                        // Small gap between notes
}

// --- Pattern shown when user passes a level ---
void successPattern() {
  Serial.println("SUCCESS! Level completed.");
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < numButtons; j++) {
      digitalWrite(ledIDs[j], HIGH);
    }
    tone(buzzerPin, 800, 200); // Happy beep
    delay(250);

    for (int j = 0; j < numButtons; j++) {
      digitalWrite(ledIDs[j], LOW);
    }
    delay(250);
  }
}

// --- Pattern shown when user fails ---
void failPattern() {
  Serial.println("FAILURE! Sequence entered incorrectly.");
  for (int i = 0; i < 5; i++) {
    digitalWrite(ledIDs[RED], HIGH); // Flash RED LED
    tone(buzzerPin, 150, 300);       // Sad/low buzz
    delay(350);
    digitalWrite(ledIDs[RED], LOW);
    delay(200);
  }
}

// --- Pattern shown when user wins the full game ---
void victoryPattern() {
  Serial.println("CONGRATULATIONS! You won the game!");
  for (int i = 0; i < 10; i++) {
    int c = i % numButtons; // Wrap index back to 0 after reaching 3
    playColor(c, 200);      // Play LED + tone for 200 ms
  }
  tone(buzzerPin, 1000, 800); // Long happy tone
  delay(1000);
}

// --- Setup runs once at startup ---
void setup() {
  Serial.begin(9600);   // For debugging messages
  delay(3000);
  Serial.println("Starting Simon Game...");
  initButtons();        // Initialize pushbuttons
  initLEDs();           // Initialize LEDs
  pinMode(buzzerPin, OUTPUT);
  initRndNums();        // Generate initial random sequence
  Serial.println("Game setup complete.\n");
}

// --- Main game loop ---
void loop() {
  for (int level = 1; level <= numLevels; level++) {
    Serial.print("\n--- Level ");
    Serial.print(level);
    Serial.println(" ---");

    // --- Arduino shows the sequence (up to current level) ---
    Serial.println("Displaying sequence...");
    for (int i = 0; i < level; i++) {
      playColor(rndNums[i]);
      delay(300);
    }

    Serial.println("Waiting for user input...");

    // --- Collect player inputs for the entire sequence ---
    int playerInputs[level]; // Array to store player inputs
    for (int i = 0; i < level; i++) {
      int btn = UNDEFINED;

      // Wait until a button is pressed
      while (btn == UNDEFINED) {
        btn = detectPress();
      }

      playerInputs[i] = btn;  // Store input
      playColor(btn);          // Provide feedback when pressed
    }

    // --- After full sequence, check correctness ---
    bool success = true;
    for (int i = 0; i < level; i++) {
      if (playerInputs[i] != rndNums[i]) {
        success = false;
        break;
      }
    }

    // --- Trigger success or failure patterns ---
    if (success) {
      successPattern();
      Serial.println("Level completed successfully!");
    } else {
      failPattern();
      delay(1000);
      initRndNums();  // Reset sequence for a new game
      return;         // Restart game
    }

    delay(1000);  // Short pause before next level
  }

  // --- If player survives all levels, they win ---
  victoryPattern();
  delay(2000);

  Serial.println("Restarting game...\n");
  initRndNums();  // Reset sequence for next playthrough
}