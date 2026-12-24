#include "musica.h"
#include <FspTimer.h>

// Arduino Uno R4. Buzzer passivi: pin 10 = melodia, pin 11 = basso.

const uint32_t TICK_HZ = 32000;  // interrupt al secondo

// Converte una frequenza in "passo" per ogni interrupt
constexpr uint16_t nota(float hz) {
  return hz * 65536.0 / TICK_HZ + 0.5;
}

const uint16_t PAUSA = 0;
const uint16_t N_G3 = nota(196.00), N_C4 = nota(261.63), N_D4 = nota(293.66);
const uint16_t N_F4 = nota(349.23), N_G4 = nota(392.00);
const uint16_t N_C5 = nota(523.25), N_D5 = nota(587.33), N_E5 = nota(659.25);
const uint16_t N_F5 = nota(698.46), N_G5 = nota(783.99);

const uint16_t Q = 300;  // un quarto in ms

struct Nota {
  uint16_t melodia, basso, ms;
};

// Jingle Bells (ritornello)
const Nota canzone[] = {
  {N_E5, N_C4, Q}, {N_E5, N_G3, Q}, {N_E5, N_C4, 2*Q},
  {N_E5, N_C4, Q}, {N_E5, N_G3, Q}, {N_E5, N_C4, 2*Q},
  {N_E5, N_C4, Q}, {N_G5, N_G3, Q}, {N_C5, N_C4, Q}, {N_D5, N_G3, Q},
  {N_E5, N_C4, 4*Q},
  {N_F5, N_F4, Q}, {N_F5, N_C4, Q}, {N_F5, N_F4, 3*Q/2}, {N_F5, N_C4, Q/2},
  {N_F5, N_F4, Q}, {N_E5, N_C4, Q}, {N_E5, N_G3, Q}, {N_E5, N_C4, Q/2}, {N_E5, N_C4, Q/2},
  {N_E5, N_C4, Q}, {N_D5, N_D4, Q}, {N_D5, N_D4, Q}, {N_E5, N_C4, Q},
  {N_D5, N_G3, 2*Q}, {N_G5, N_G4, 2*Q},

  {N_E5, N_C4, Q}, {N_E5, N_G3, Q}, {N_E5, N_C4, 2*Q},
  {N_E5, N_C4, Q}, {N_E5, N_G3, Q}, {N_E5, N_C4, 2*Q},
  {N_E5, N_C4, Q}, {N_G5, N_G3, Q}, {N_C5, N_C4, Q}, {N_D5, N_G3, Q},
  {N_E5, N_C4, 4*Q},
  {N_F5, N_F4, Q}, {N_F5, N_C4, Q}, {N_F5, N_F4, Q}, {N_F5, N_C4, Q},
  {N_F5, N_F4, Q}, {N_E5, N_C4, Q}, {N_E5, N_G3, Q}, {N_E5, N_C4, Q/2}, {N_E5, N_C4, Q/2},
  {N_G5, N_G3, Q}, {N_G5, N_G4, Q}, {N_F5, N_D4, Q}, {N_D5, N_G3, Q},
  {N_C5, N_C4, 4*Q},

  {PAUSA, PAUSA, 8*Q}  // silenzio prima di ricominciare
};

const uint8_t NUM_NOTE = sizeof(canzone) / sizeof(canzone[0]);
const uint32_t STACCO = TICK_HZ * 40 / 1000;  // 40 ms tra le note

static FspTimer timerMusica;

static void suona(timer_callback_args_t *) {
  static uint8_t indice = 0;
  static uint32_t restanti = 0;
  static uint16_t passo1, passo2, fase1, fase2;

  if (restanti == 0) {  // carica la nota successiva
    passo1 = canzone[indice].melodia;
    passo2 = canzone[indice].basso;
    restanti = canzone[indice].ms * (TICK_HZ / 1000);
    fase1 = fase2 = 0;
    indice = (indice + 1) % NUM_NOTE;
  }
  restanti--;

  if (restanti < STACCO) {
    digitalWrite(10, LOW);
    digitalWrite(11, LOW);
    return;
  }

  fase1 += passo1;
  fase2 += passo2;
  digitalWrite(10, (fase1 & 0x8000) ? HIGH : LOW);
  digitalWrite(11, (fase2 & 0x8000) ? HIGH : LOW);
}

void startMusic() {
  pinMode(10, OUTPUT);
  pinMode(11, OUTPUT);

  uint8_t tipo;
  int8_t canale = FspTimer::get_available_timer(tipo);
  if (canale < 0) return;  // nessun timer libero

  timerMusica.begin(TIMER_MODE_PERIODIC, tipo, canale, TICK_HZ, 50.0f, suona);
  timerMusica.setup_overflow_irq();
  timerMusica.open();
  timerMusica.start();
}