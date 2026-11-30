
#include <Arduino.h>
#include "USBAPI.h"
#include "PluggableUSB.h"
#include "MIDIUSB.h"
#include <stm32f1xx.h>

// =====================================
// USB MIDI - JANGAN UBAH PIN USB
// PA11 = USB D-
// PA12 = USB D+
// =====================================

// MAPPING SEMENTARA MATRIX 8 x 8
// Belum diverifikasi dengan kabel keyboard.
const uint32_t rowPins[8] = {
    PC13, PC14, PC15, PA0,
    PA1, PA2, PA3, PA4
};

const uint32_t colPins[8] = {
    PA15, PB3, PB4, PB5,
    PB6, PB7, PB8, PB9
};

// Pengaturan MIDI
const uint8_t MIDI_CHANNEL = 0;
const uint8_t BASE_NOTE = 36;
const uint8_t VELOCITY = 100;

// Debounce
const uint8_t DEBOUNCE_LIMIT = 5;

uint8_t debounceCount[8][8] = {};
bool keyState[8][8] = {};

// =====================================
// KIRIM MIDI NOTE
// =====================================

void sendNoteOn(uint8_t note) {
    midiEventPacket_t packet = {
        0x09,
        (uint8_t)(0x90 | MIDI_CHANNEL),
        note,
        VELOCITY
    };

    MidiUSB.sendMIDI(packet);
    MidiUSB.flush();
}

void sendNoteOff(uint8_t note) {
    midiEventPacket_t packet = {
        0x08,
        (uint8_t)(0x80 | MIDI_CHANNEL),
        note,
        0
    };

    MidiUSB.sendMIDI(packet);
    MidiUSB.flush();
}

// =====================================
// PENGATURAN MATRIX
// =====================================

void setupMatrix() {

    // Nonaktifkan JTAG, pertahankan SWD.
    // Diperlukan untuk PA15, PB3, dan PB4.
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;

    AFIO->MAPR =
        (AFIO->MAPR & ~(0x7UL << 24)) |
        (0x2UL << 24);

    // Semua jalur ROW dalam keadaan input
    for (uint8_t r = 0; r < 8; r++) {
        pinMode(rowPins[r], INPUT_PULLUP);
    }

    // Semua jalur COLUMN menggunakan pull-up
    for (uint8_t c = 0; c < 8; c++) {
        pinMode(colPins[c], INPUT_PULLUP);
    }
}

// =====================================
// PEMBACAAN MATRIX
// =====================================

void scanKeyboard() {

    for (uint8_t r = 0; r < 8; r++) {

        // Aktifkan satu ROW saja.
        // Open-drain LOW, ROW lain tetap input.
        pinMode(rowPins[r], OUTPUT_OPEN_DRAIN);
        digitalWrite(rowPins[r], LOW);

        delayMicroseconds(100);

        for (uint8_t c = 0; c < 8; c++) {

            bool pressed = (digitalRead(colPins[c]) == LOW);

            if (pressed == keyState[r][c]) {
                debounceCount[r][c] = 0;
            } else {

                if (debounceCount[r][c] < DEBOUNCE_LIMIT) {
                    debounceCount[r][c]++;
                }

                if (debounceCount[r][c] >= DEBOUNCE_LIMIT) {

                    keyState[r][c] = pressed;
                    debounceCount[r][c] = 0;

                    uint8_t note = BASE_NOTE + (r * 8) + c;

                    if (pressed) {
                        sendNoteOn(note);
                    } else {
                        sendNoteOff(note);
                    }
                }
            }
        }

        // Lepaskan ROW kembali menjadi input
        pinMode(rowPins[r], INPUT_PULLUP);
    }
}

// =====================================
// SETUP
// =====================================

void setup() {

    MidiUSB.available();

    setupMatrix();

    // Inisialisasi USB MIDI yang sudah berhasil
    USB_Begin();

    while (!USB_Running()) {
        delay(5);
    }
}

// =====================================
// LOOP
// =====================================

void loop() {

    // Pertahankan pembacaan USB MIDI
    midiEventPacket_t packet;

    do {
        packet = MidiUSB.read();
    } while (packet.header != 0);

    // Baca tuts keyboard
    scanKeyboard();

    delay(1);
}
