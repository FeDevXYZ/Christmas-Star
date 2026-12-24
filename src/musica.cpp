#include "musica.h"
#include <FspTimer.h>
extern bool riproduciMusica;
// Arduino Uno R4. Buzzer passivi: pin 10 = melodia, pin 11 = basso.

const uint32_t TICK_HZ = 32000;  // interrupt al secondo

// Converte una frequenza in "passo" per ogni interrupt
constexpr uint16_t nota(float hz) {
  return hz * 65536.0 / TICK_HZ + 0.5;
}

const uint16_t PAUSA = 0;
const uint16_t N_C3 = nota(130.81);
const uint16_t N_G3 = nota(196.00);
const uint16_t N_A3 = nota(220.00);
const uint16_t N_C4 = nota(261.63);
const uint16_t N_D4 = nota(293.66);
const uint16_t N_E4 = nota(329.63);
const uint16_t N_F4 = nota(349.23);
const uint16_t N_G4 = nota(392.00);
const uint16_t N_A4 = nota(440.00);
const uint16_t N_B4 = nota(493.88);
const uint16_t N_C5 = nota(523.25);
const uint16_t N_D5 = nota(587.33);
const uint16_t N_E5 = nota(659.25);
const uint16_t N_F5 = nota(698.46);
const uint16_t N_FS5 = nota(739.99);
const uint16_t N_G5 = nota(783.99);
const uint16_t N_A5 = nota(880.00);
const uint16_t N_B5 = nota(987.77);
const uint16_t N_D6 = nota(1174.66);
const uint16_t N_AS5 = nota(932.33);
const uint16_t N_C6 = nota(1046.50);

// durata in ottavi: 1 = ottavo, 2 = quarto, 4 = meta'
struct Nota {
  uint16_t melodia, basso;
  uint8_t durata;
};
const Nota pause[] = {
  {PAUSA, PAUSA, 32}
};
// Carol of the Bells
const Nota bells[] = {
  {N_AS5, N_G3, 2}, {N_A5, N_G3, 1}, {N_AS5, N_G3, 1}, {N_G5, N_G3, 2},
  {N_AS5, N_G3, 2}, {N_A5, N_G3, 1}, {N_AS5, N_G3, 1}, {N_G5, N_G3, 2},
  {N_AS5, N_C4, 2}, {N_A5, N_C4, 1}, {N_AS5, N_C4, 1}, {N_G5, N_C4, 2},
  {N_AS5, N_D4, 2}, {N_A5, N_D4, 1}, {N_AS5, N_D4, 1}, {N_G5, N_D4, 2},
  {N_D6, N_G3, 2}, {N_D6, N_G3, 1}, {N_D6, N_G3, 1}, {N_C6, N_G3, 1}, {N_AS5, N_G3, 1},
  {N_C6, N_C4, 2}, {N_C6, N_C4, 1}, {N_C6, N_C4, 1}, {N_D6, N_C4, 1}, {N_C6, N_C4, 1},
  {N_AS5, N_G3, 2}, {N_AS5, N_G3, 1}, {N_AS5, N_G3, 1}, {N_C6, N_G3, 1}, {N_AS5, N_G3, 1},
  {N_A5, N_D4, 2}, {N_A5, N_D4, 2}, {N_A5, N_D4, 2},
  {N_AS5, N_G3, 2}, {N_A5, N_G3, 1}, {N_AS5, N_G3, 1}, {N_G5, N_G3, 2}
};

// Jingle Bells
const Nota jingle[] = {
  {N_E5, N_C4, 2}, {N_E5, N_G3, 2}, {N_E5, N_C4, 4},
  {N_E5, N_C4, 2}, {N_E5, N_G3, 2}, {N_E5, N_C4, 4},
  {N_E5, N_C4, 2}, {N_G5, N_G3, 2}, {N_C5, N_C4, 2}, {N_D5, N_G3, 2},
  {N_E5, N_C4, 8},
  {N_F5, N_F4, 2}, {N_F5, N_C4, 2}, {N_F5, N_F4, 3}, {N_F5, N_C4, 1},
  {N_F5, N_F4, 2}, {N_E5, N_C4, 2}, {N_E5, N_G3, 2}, {N_E5, N_C4, 1}, {N_E5, N_C4, 1},
  {N_E5, N_C4, 2}, {N_D5, N_D4, 2}, {N_D5, N_D4, 2}, {N_E5, N_C4, 2},
  {N_D5, N_G3, 4}, {N_G5, N_G4, 4},

  {N_E5, N_C4, 2}, {N_E5, N_G3, 2}, {N_E5, N_C4, 4},
  {N_E5, N_C4, 2}, {N_E5, N_G3, 2}, {N_E5, N_C4, 4},
  {N_E5, N_C4, 2}, {N_G5, N_G3, 2}, {N_C5, N_C4, 2}, {N_D5, N_G3, 2},
  {N_E5, N_C4, 8},
  {N_F5, N_F4, 2}, {N_F5, N_C4, 2}, {N_F5, N_F4, 2}, {N_F5, N_C4, 2},
  {N_F5, N_F4, 2}, {N_E5, N_C4, 2}, {N_E5, N_G3, 2}, {N_E5, N_C4, 1}, {N_E5, N_C4, 1},
  {N_G5, N_G3, 2}, {N_G5, N_G4, 2}, {N_F5, N_D4, 2}, {N_D5, N_G3, 2},
  {N_C5, N_C4, 8}
};

// We Wish You a Merry Christmas
const Nota wish[] = {
  {N_G4, N_G3, 2},
  {N_C5, N_C4, 2}, {N_C5, N_C4, 1}, {N_D5, N_C4, 1}, {N_C5, N_C4, 1}, {N_B4, N_C4, 1},
  {N_A4, N_F4, 2}, {N_A4, N_F4, 2}, {N_A4, N_F4, 2},
  {N_D5, N_D4, 2}, {N_D5, N_D4, 1}, {N_E5, N_D4, 1}, {N_D5, N_D4, 1}, {N_C5, N_D4, 1},
  {N_B4, N_G3, 2}, {N_G4, N_G3, 2}, {N_G4, N_G3, 2},
  {N_E5, N_E4, 2}, {N_E5, N_E4, 1}, {N_F5, N_E4, 1}, {N_E5, N_E4, 1}, {N_D5, N_E4, 1},
  {N_C5, N_A3, 2}, {N_A4, N_A3, 2}, {N_G4, N_C4, 1}, {N_G4, N_C4, 1},
  {N_A4, N_F4, 2}, {N_D5, N_D4, 2}, {N_B4, N_G3, 2},
  {N_C5, N_C4, 6}
};

// Deck the Halls
const Nota deck[] = {
  {N_G5, N_C4, 3}, {N_F5, N_C4, 1}, {N_E5, N_C4, 2}, {N_D5, N_G3, 2},
  {N_C5, N_C4, 2}, {N_D5, N_G3, 2}, {N_E5, N_C4, 2}, {N_C5, N_C4, 2},
  {N_D5, N_G3, 1}, {N_E5, N_G3, 1}, {N_F5, N_G3, 1}, {N_D5, N_G3, 1}, {N_E5, N_C4, 3}, {N_D5, N_C4, 1},
  {N_C5, N_C4, 2}, {N_B4, N_G3, 2}, {N_C5, N_C4, 4},
  {N_G5, N_C4, 3}, {N_F5, N_C4, 1}, {N_E5, N_C4, 2}, {N_D5, N_G3, 2},
  {N_C5, N_C4, 2}, {N_D5, N_G3, 2}, {N_E5, N_C4, 2}, {N_C5, N_C4, 2},
  {N_D5, N_G3, 1}, {N_E5, N_G3, 1}, {N_F5, N_G3, 1}, {N_D5, N_G3, 1}, {N_E5, N_C4, 3}, {N_D5, N_C4, 1},
  {N_C5, N_C4, 2}, {N_B4, N_G3, 2}, {N_C5, N_C4, 4},
  {N_D5, N_G3, 3}, {N_E5, N_G3, 1}, {N_F5, N_G3, 2}, {N_D5, N_G3, 2},
  {N_E5, N_C4, 3}, {N_F5, N_C4, 1}, {N_G5, N_C4, 2}, {N_D5, N_G3, 2},
  {N_E5, N_C4, 1}, {N_FS5, N_D4, 1}, {N_G5, N_G3, 2}, {N_A5, N_D4, 1}, {N_B5, N_D4, 1}, {N_C6, N_D4, 2},
  {N_B5, N_G3, 2}, {N_A5, N_D4, 2}, {N_G5, N_G3, 4},
  {N_G5, N_C4, 3}, {N_F5, N_C4, 1}, {N_E5, N_C4, 2}, {N_D5, N_G3, 2},
  {N_C5, N_C4, 2}, {N_D5, N_G3, 2}, {N_E5, N_C4, 2}, {N_C5, N_C4, 2},
  {N_A5, N_F4, 1}, {N_A5, N_F4, 1}, {N_A5, N_F4, 1}, {N_A5, N_F4, 1}, {N_G5, N_C4, 3}, {N_F5, N_C4, 1},
  {N_E5, N_C4, 2}, {N_D5, N_G3, 2}, {N_C5, N_C4, 4}
};

// Astro del ciel
const Nota astro[] = {
  {N_G4, N_C4, 3}, {N_A4, N_C4, 1}, {N_G4, N_C4, 2}, {N_E4, N_C4, 6},
  {N_G4, N_C4, 3}, {N_A4, N_C4, 1}, {N_G4, N_C4, 2}, {N_E4, N_C4, 6},
  {N_D5, N_G3, 4}, {N_D5, N_G3, 2}, {N_B4, N_G3, 6},
  {N_C5, N_C4, 4}, {N_C5, N_C4, 2}, {N_G4, N_C4, 6},
  {N_A4, N_F4, 4}, {N_A4, N_F4, 2}, {N_C5, N_F4, 3}, {N_B4, N_F4, 1}, {N_A4, N_F4, 2}, {N_G4, N_C4, 3}, {N_A4, N_C4, 1}, {N_G4, N_C4, 2}, {N_E4, N_C4, 6},
  {N_A4, N_F4, 4}, {N_A4, N_F4, 2}, {N_C5, N_F4, 3}, {N_B4, N_F4, 1}, {N_A4, N_F4, 2}, {N_G4, N_C4, 3}, {N_A4, N_C4, 1}, {N_G4, N_C4, 2}, {N_E4, N_C4, 6},
  {N_D5, N_G3, 4}, {N_D5, N_G3, 2}, {N_F5, N_G3, 3}, {N_D5, N_G3, 1}, {N_B4, N_G3, 2},
  {N_C5, N_C4, 6}, {N_E5, N_C4, 6},
  {N_C5, N_C4, 2}, {N_G4, N_C4, 2}, {N_E4, N_C4, 2}, {N_G4, N_G3, 3}, {N_F4, N_G3, 1}, {N_D4, N_G3, 2},
  {N_C4, N_C3, 12}
};

// Joy to the World (unita = sedicesimo)
const Nota joy[] = {
  {N_C6, N_C4, 4}, {N_B5, N_C4, 3}, {N_A5, N_C4, 1},
  {N_G5, N_C4, 6}, {N_F5, N_C4, 2},
  {N_E5, N_C4, 4}, {N_D5, N_C4, 4},
  {N_C5, N_C4, 6}, {N_G5, N_C4, 2},
  {N_A5, N_F4, 6}, {N_A5, N_F4, 2},
  {N_B5, N_G3, 6}, {N_B5, N_G3, 2},
  {N_C6, N_C4, 12},
  {N_C6, N_C4, 4}, {N_C6, N_C4, 2}, {N_B5, N_C4, 2}, {N_A5, N_C4, 2}, {N_G5, N_C4, 2},
  {N_G5, N_C4, 3}, {N_F5, N_C4, 1}, {N_E5, N_C4, 2}, {N_C6, N_C4, 2},
  {N_C6, N_C4, 2}, {N_B5, N_C4, 2}, {N_A5, N_C4, 2}, {N_G5, N_C4, 2},
  {N_G5, N_C4, 3}, {N_F5, N_C4, 1}, {N_E5, N_C4, 2}, {N_E5, N_C4, 2},
  {N_E5, N_C4, 2}, {N_E5, N_C4, 2}, {N_E5, N_C4, 1}, {N_F5, N_C4, 1}, {N_G5, N_C4, 6}, {N_F5, N_C4, 1}, {N_E5, N_C4, 1},
  {N_D5, N_G3, 2}, {N_D5, N_G3, 2}, {N_D5, N_G3, 2}, {N_D5, N_G3, 1}, {N_E5, N_G3, 1}, {N_F5, N_G3, 6}, {N_E5, N_G3, 1}, {N_D5, N_G3, 1},
  {N_C5, N_C4, 2}, {N_C6, N_C4, 4}, {N_A5, N_C4, 2},
  {N_G5, N_C4, 3}, {N_F5, N_C4, 1}, {N_E5, N_C4, 2}, {N_F5, N_C4, 2},
  {N_E5, N_G3, 4}, {N_D5, N_G3, 4},
  {N_C5, N_C4, 8}
};

// Adeste fideles
const Nota adeste[] = {
  {N_G5, N_G3, 4},
  {N_G5, N_C4, 4}, {N_D5, N_C4, 2}, {N_G5, N_C4, 2},
  {N_A5, N_D4, 4}, {N_D5, N_D4, 4},
  {N_B5, N_G3, 2}, {N_A5, N_G3, 2}, {N_B5, N_G3, 2}, {N_C6, N_G3, 2},
  {N_B5, N_G3, 4}, {N_A5, N_G3, 2}, {N_G5, N_G3, 2},
  {N_G5, N_C4, 4}, {N_FS5, N_C4, 2}, {N_E5, N_C4, 2},
  {N_FS5, N_D4, 2}, {N_G5, N_D4, 2}, {N_A5, N_D4, 2}, {N_B5, N_D4, 2},
  {N_FS5, N_D4, 4}, {N_E5, N_D4, 3}, {N_D5, N_D4, 1},
  {N_D5, N_G3, 8},
  {N_D6, N_G3, 4}, {N_C6, N_G3, 2}, {N_B5, N_G3, 2},
  {N_C6, N_C4, 4}, {N_B5, N_C4, 4},
  {N_A5, N_D4, 2}, {N_B5, N_D4, 2}, {N_G5, N_D4, 2}, {N_A5, N_D4, 2},
  {N_FS5, N_D4, 3}, {N_E5, N_D4, 1}, {N_D5, N_D4, 4},
  {N_G5, N_G3, 2}, {N_G5, N_G3, 2}, {N_FS5, N_G3, 2}, {N_G5, N_G3, 2},
  {N_A5, N_D4, 2}, {N_G5, N_D4, 4}, {N_D5, N_D4, 2},
  {N_B5, N_G3, 2}, {N_B5, N_G3, 2}, {N_A5, N_G3, 2}, {N_B5, N_G3, 2},
  {N_C6, N_C4, 2}, {N_B5, N_C4, 4}, {N_A5, N_C4, 2},
  {N_B5, N_G3, 2}, {N_C6, N_G3, 2}, {N_B5, N_G3, 2}, {N_A5, N_G3, 2},
  {N_G5, N_D4, 4}, {N_FS5, N_D4, 4},
  {N_G5, N_G3, 8}
};

// Gloria in excelsis (Angels We Have Heard on High)
const Nota gloria[] = {
  {N_E5, N_C4, 2}, {N_E5, N_C4, 2}, {N_E5, N_C4, 2}, {N_G5, N_C4, 2},
  {N_G5, N_C4, 3}, {N_F5, N_C4, 1}, {N_E5, N_C4, 4},
  {N_E5, N_G3, 2}, {N_D5, N_G3, 2}, {N_E5, N_G3, 2}, {N_G5, N_G3, 2},
  {N_E5, N_C4, 3}, {N_D5, N_C4, 1}, {N_C5, N_C4, 4},
  {N_E5, N_C4, 2}, {N_E5, N_C4, 2}, {N_E5, N_C4, 2}, {N_G5, N_C4, 2},
  {N_G5, N_C4, 3}, {N_F5, N_C4, 1}, {N_E5, N_C4, 4},
  {N_E5, N_G3, 2}, {N_D5, N_G3, 2}, {N_E5, N_G3, 2}, {N_G5, N_G3, 2},
  {N_E5, N_C4, 3}, {N_D5, N_C4, 1}, {N_C5, N_C4, 4},
  {N_G5, N_C4, 4}, {N_A5, N_C4, 1}, {N_G5, N_C4, 1}, {N_F5, N_C4, 1}, {N_E5, N_C4, 1},
  {N_F5, N_F4, 4}, {N_G5, N_F4, 1}, {N_F5, N_F4, 1}, {N_E5, N_F4, 1}, {N_D5, N_F4, 1},
  {N_E5, N_C4, 4}, {N_F5, N_C4, 1}, {N_E5, N_C4, 1}, {N_D5, N_C4, 1}, {N_C5, N_C4, 1},
  {N_D5, N_G3, 3}, {N_G4, N_G3, 1}, {N_G4, N_G3, 4},
  {N_C5, N_C4, 2}, {N_D5, N_C4, 2}, {N_E5, N_C4, 2}, {N_F5, N_C4, 2},
  {N_E5, N_G3, 4}, {N_D5, N_G3, 4},
  {N_G5, N_C4, 4}, {N_A5, N_C4, 1}, {N_G5, N_C4, 1}, {N_F5, N_C4, 1}, {N_E5, N_C4, 1},
  {N_F5, N_F4, 4}, {N_G5, N_F4, 1}, {N_F5, N_F4, 1}, {N_E5, N_F4, 1}, {N_D5, N_F4, 1},
  {N_E5, N_C4, 4}, {N_F5, N_C4, 1}, {N_E5, N_C4, 1}, {N_D5, N_C4, 1}, {N_C5, N_C4, 1},
  {N_D5, N_G3, 3}, {N_G4, N_G3, 1}, {N_G4, N_G3, 4},
  {N_C5, N_C4, 2}, {N_D5, N_C4, 2}, {N_E5, N_C4, 2}, {N_F5, N_C4, 2},
  {N_E5, N_G3, 4}, {N_D5, N_G3, 4},
  {N_C5, N_C4, 8}
};

// Tu scendi dalle stelle (6/8, Fa maggiore)
const Nota tuscendi[] = {
  {N_C6, N_F4, 1},
  {N_C6, N_F4, 2}, {N_D6, N_F4, 1}, {N_C6, N_F4, 2}, {N_AS5, N_F4, 1},
  {N_AS5, N_F4, 1}, {N_A5, N_F4, 4}, {N_G5, N_F4, 1},
  {N_A5, N_F4, 1}, {N_AS5, N_F4, 1}, {N_C6, N_F4, 1}, {N_C6, N_F4, 1}, {N_AS5, N_F4, 1}, {N_A5, N_F4, 1},
  {N_G5, N_C4, 5}, {N_A5, N_C4, 1},
  {N_G5, N_C4, 2}, {N_A5, N_C4, 1}, {N_AS5, N_C4, 2}, {N_A5, N_C4, 1},
  {N_G5, N_C4, 3}, {N_D6, N_C4, 3},
  {N_C6, N_C4, 1}, {N_D6, N_C4, 1}, {N_C6, N_C4, 1}, {N_AS5, N_C4, 1}, {N_A5, N_C4, 1}, {N_G5, N_C4, 1},
  {N_A5, N_F4, 5}, {N_A5, N_F4, 1},
  {N_G5, N_C4, 2}, {N_A5, N_C4, 1}, {N_AS5, N_C4, 2}, {N_A5, N_C4, 1},
  {N_G5, N_C4, 3}, {N_D6, N_C4, 3},
  {N_C6, N_C4, 1}, {N_D6, N_C4, 1}, {N_C6, N_C4, 1}, {N_AS5, N_C4, 1}, {N_A5, N_C4, 1}, {N_G5, N_C4, 1},
  {N_F5, N_F4, 3}, {N_A5, N_F4, 1}, {N_AS5, N_F4, 1}, {N_C6, N_F4, 1},
  {N_AS5, N_C4, 2}, {N_AS5, N_C4, 1}, {N_G5, N_C4, 1}, {N_A5, N_C4, 1}, {N_AS5, N_C4, 1},
  {N_A5, N_F4, 2}, {N_A5, N_F4, 1}, {N_A5, N_F4, 1}, {N_AS5, N_F4, 1}, {N_C6, N_F4, 1},
  {N_AS5, N_C4, 2}, {N_AS5, N_C4, 1}, {N_G5, N_C4, 1}, {N_A5, N_C4, 1}, {N_AS5, N_C4, 1},
  {N_A5, N_F4, 5}, {N_G5, N_F4, 1},
  {N_A5, N_F4, 1}, {N_AS5, N_F4, 1}, {N_C6, N_F4, 1}, {N_C6, N_F4, 1}, {N_AS5, N_F4, 1}, {N_A5, N_F4, 1},
  {N_G5, N_C4, 5}, {N_A5, N_C4, 1},
  {N_G5, N_C4, 2}, {N_A5, N_C4, 1}, {N_AS5, N_C4, 2}, {N_A5, N_C4, 1},
  {N_G5, N_C4, 3}, {N_D6, N_C4, 3},
  {N_C6, N_C4, 1}, {N_D6, N_C4, 1}, {N_C6, N_C4, 1}, {N_AS5, N_C4, 1}, {N_A5, N_C4, 1}, {N_G5, N_C4, 1},
  {N_A5, N_F4, 5}, {N_A5, N_F4, 1},
  {N_G5, N_C4, 2}, {N_A5, N_C4, 1}, {N_AS5, N_C4, 2}, {N_A5, N_C4, 1},
  {N_G5, N_C4, 3}, {N_D6, N_C4, 3},
  {N_C6, N_C4, 1}, {N_D6, N_C4, 1}, {N_C6, N_C4, 1}, {N_AS5, N_C4, 1}, {N_A5, N_C4, 1}, {N_G5, N_C4, 1},
  {N_F5, N_F4, 5}
};

struct Canzone {
  const Nota *note;
  uint16_t lunghezza;
  uint16_t msOttavo;  // piu' basso = piu' veloce
};

#define CANZONE(nome, ms) { nome, sizeof(nome) / sizeof(nome[0]), ms }

// Ordine di riproduzione
const Canzone playlist[] = {
  CANZONE(bells, 150),
  CANZONE(pause, 31),
  CANZONE(jingle, 150),
  CANZONE(pause, 32),
  CANZONE(wish, 180),
  CANZONE(pause, 32),
  CANZONE(deck, 160),
  CANZONE(pause, 32),
  CANZONE(astro, 250),
  CANZONE(pause, 32),
  CANZONE(joy, 130),
  CANZONE(pause, 32),
  CANZONE(adeste, 260),
  CANZONE(pause, 32),
  CANZONE(gloria, 200),
  CANZONE(pause, 32),
  CANZONE(tuscendi, 357),
  CANZONE(pause, 32)
};
const uint8_t music_index[] = {
  0,  // Carol of the Bells
  2,  // Jingle Bells
  4,  // We Wish You a Merry Christmas
  6,  // Deck the Halls
  8,  // Astro del ciel
  10, // Joy to the World
  12, // Adeste fideles
  14, // Gloria
  16  // Tu scendi dalle stelle
};

const uint8_t NUM_CANZONI = sizeof(playlist) / sizeof(playlist[0]);
const uint32_t STACCO = TICK_HZ * 25 / 1000;  // 25 ms tra le note
const uint8_t RIPETIZIONI = 2;    // quante volte suona ogni brano
const uint16_t LENTEZZA = 125;    // 100 = velocita' di prima
volatile uint8_t requestedMusic = 0;
static FspTimer timerMusica;

void selectMusic(uint8_t music) {
  if (music < 9) {
    requestedMusic = music;
  }
  else {
    requestedMusic = random(1,9);
  }
}

static void suona(timer_callback_args_t *) {
  if (riproduciMusica){
    static uint8_t brano = 0, ripetizione = 0;
    static uint16_t indice = 0;
    static uint32_t restanti = 0, totale = 0;
    static uint16_t passo1, passo2, fase1, fase2, soglia;
    if (brano != music_index[requestedMusic]) {
      brano = music_index[requestedMusic];
      indice = 0;
      ripetizione = 0;
      restanti = 0;
    }

    if (restanti == 0) {  // carica la nota successiva
      const Canzone &c = playlist[brano];
      passo1 = c.note[indice].melodia;
      passo2 = c.note[indice].basso;
      uint32_t ms = (uint32_t)c.note[indice].durata * c.msOttavo * LENTEZZA / 100;
      restanti = totale = ms * (TICK_HZ / 1000);
      fase1 = fase2 = 0;
      soglia = 32768;
      if (++indice >= c.lunghezza) {
        indice = 0;
        if (++ripetizione >= RIPETIZIONI) {
          ripetizione = 0;
          brano = (brano + 1) % NUM_CANZONI;
        }
      }
    }
    restanti--;

    if (restanti < STACCO) {
      digitalWrite(10, LOW);
      digitalWrite(11, LOW);
      return;
    }

    if ((restanti & 255) == 0) {  // sfumatura, circa ogni 8 ms
      soglia = 4000 + 28768UL * (restanti >> 4) / (totale >> 4);
    }

    fase1 += passo1;
    fase2 += passo2;
    digitalWrite(10, (passo1 && fase1 < soglia) ? HIGH : LOW);
    digitalWrite(11, (passo2 && fase2 < 10000) ? HIGH : LOW);
  }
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