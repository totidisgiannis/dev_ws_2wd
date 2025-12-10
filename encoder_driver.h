
#ifndef ENCODER_DRIVER_H
#define ENCODER_DRIVER_H

// -------------------------
// Pin definitions (Nano 33 IoT)
// -------------------------
// Βάλε εδώ τα pins που θα χρησιμοrποιήσεις
#define LEFT_ENC_PIN_A   2
#define LEFT_ENC_PIN_B   3
#define RIGHT_ENC_PIN_A  A4
#define RIGHT_ENC_PIN_B  A5

// -------------------------
// Global encoder counters
// -------------------------
volatile long left_enc_count = 0;
volatile long right_enc_count = 0;

// -------------------------
// ISR callbacks
// -------------------------
void leftEncA_ISR() {
  if (digitalRead(LEFT_ENC_PIN_A) == digitalRead(LEFT_ENC_PIN_B)) left_enc_count++;
  else left_enc_count--;
}

void leftEncB_ISR() {
  if (digitalRead(LEFT_ENC_PIN_A) != digitalRead(LEFT_ENC_PIN_B)) left_enc_count++;
  else left_enc_count--;
}

void rightEncA_ISR() {
  if (digitalRead(RIGHT_ENC_PIN_A) == digitalRead(RIGHT_ENC_PIN_B)) right_enc_count++;
  else right_enc_count--;
}

void rightEncB_ISR() {
  if (digitalRead(RIGHT_ENC_PIN_A) != digitalRead(RIGHT_ENC_PIN_B)) right_enc_count++;
  else right_enc_count--;
}

// -------------------------
// API functions
// -------------------------
void resetEncoders() {
  left_enc_count = 0;
  right_enc_count = 0;
}

long readEncoder(int i) {
  long count;
  noInterrupts();
  if (i == LEFT) 
    count = left_enc_count*0.4898;
  else count = right_enc_count;
  interrupts();
  return count;
}

void setupEncoders() {
  pinMode(LEFT_ENC_PIN_A, INPUT_PULLUP); 
  pinMode(LEFT_ENC_PIN_B, INPUT_PULLUP);
  pinMode(RIGHT_ENC_PIN_A, INPUT_PULLUP);
  pinMode(RIGHT_ENC_PIN_B, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(LEFT_ENC_PIN_A), leftEncA_ISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(LEFT_ENC_PIN_B), leftEncB_ISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(RIGHT_ENC_PIN_A), rightEncA_ISR, CHANGE); 
  attachInterrupt(digitalPinToInterrupt(RIGHT_ENC_PIN_B), rightEncB_ISR, CHANGE);
}

#endif