#ifndef PINOUT_H
#define PINOUT_H

// Single place for every pin of the VMC board used by the Main Lift Controller and the Floor
// Device (both are the same board, so they share this file). Only #defines live here, so it is
// safe to include from any source file. Include <Arduino.h> first: the PIN_Pxn names come from
// the ATmega328PB core.
//
// Three kinds of pin numbers are used below:
//   * Output shift register: bit index 0..31 on the chained 74HC595s (shiftRegOut).
//   * Input shift register:  bit index 0..15 on the chained 74HC165s (shiftRegIn).
//   * Direct MCU pin:        PIN_Pxn name of an ATmega328PB pin.

// OUTPUT SHIFT REGISTERS PINOUT (74HC595) -----------------------------------------------------------

#define ROW1_MOTOR_SR_PIN                   9
#define ROW2_MOTOR_SR_PIN                   8
#define ROW3_MOTOR_SR_PIN                   10
#define ROW4_MOTOR_SR_PIN                   11
#define ROW5_MOTOR_SR_PIN                   12
#define ROW6_MOTOR_SR_PIN                   13
#define ROW7_MOTOR_SR_PIN                   14
#define ROW8_MOTOR_SR_PIN                   15
#define ROW9_MOTOR_SR_PIN                   24
#define ROW10_MOTOR_SR_PIN                  25

#define COL1_MOTOR_SR_PIN                   0
#define COL2_MOTOR_SR_PIN                   1
#define COL3_MOTOR_SR_PIN                   3
#define COL4_MOTOR_SR_PIN                   2
#define COL5_MOTOR_SR_PIN                   5
#define COL6_MOTOR_SR_PIN                   4
#define COL7_MOTOR_SR_PIN                   7
#define COL8_MOTOR_SR_PIN                   6

#define BILL_ACCEPTOR_INH_SIG_PIN           16
#define COIN_ACCEPTOR_INH_SIG_PIN           18
#define MAX485_RE_DE_PIN                    17      // RS485 driver/receiver enable, HIGH = transmit
#define SRO_19                              19      // Spare output, used as winch relay B
#define SRO_20                              20      // Spare output, used as winch relay C
#define RELAY_1_SIG_PIN                     21
#define RELAY_2_SIG_PIN                     22
#define RELAY_3_SIG_PIN                     23
#define SOL_LOCK1_PIN                       28
#define SOL_LOCK2_PIN                       29
#define SOL_LOCK3_PIN                       30
#define SOL_LOCK4_PIN                       31
#define EXT_LED1_PIN                        27
#define EXT_LED2_PIN                        26

// INPUT SHIFT REGISTERS PINOUT (74HC165) -----------------------------------------------------------

#define COL1_LMT_SW_SR_PIN                  0
#define COL2_LMT_SW_SR_PIN                  1
#define COL3_LMT_SW_SR_PIN                  4
#define COL4_LMT_SW_SR_PIN                  7
#define COL5_LMT_SW_SR_PIN                  6
#define COL6_LMT_SW_SR_PIN                  5
#define COL7_LMT_SW_SR_PIN                  3
#define COL8_LMT_SW_SR_PIN                  12

#define SOL1_SW_SR_PIN                      2
#define SOL2_SW_SR_PIN                      9
#define SOL3_SW_SR_PIN                      10
#define SOL4_SW_SR_PIN                      11
#define DROP_SENSOR_SIGNAL_SR_PIN           8

// DIRECT MCU PINOUT -----------------------------------------------------------

#define SHIFT_REGISTER_OUTPUT_SER_PIN       PIN_PD2 // PIN_PE0
#define SHIFT_REGISTER_OUTPUT_SCLK_PIN      PIN_PD3 // PIN_PE1
#define SHIFT_REGISTER_OUTPUT_RCLK_PIN      PIN_PD4 // PIN_PE2

#define SHIFT_REGISTER_INPUT_DATA_PIN       PIN_PD5
#define SHIFT_REGISTER_INPUT_CLK_PIN        PIN_PD6
#define SHIFT_REGISTER_INPUT_LOAD_PIN       PIN_PD7

#define WS2812B_DATA_PIN                    PIN_PB2
#define DHT_PIN                             PIN_PC2

#define BILL_ACC_PULSE_SIG_PIN              PIN_PE2
#define COIN_ACC_PULSE_SIG_PIN              PIN_PE1

#define HOPPER1_SIG_PIN                     PIN_PE3
#define HOPPER2_SIG_PIN                     PIN_PC0
#define HOPPER3_SIG_PIN                     PIN_PC1

// PB0/PB1 are not hardware UART pins on the ATmega328PB, so the MAX485 uses SoftwareSerial.
// UART0 stays free for USB debug.
#define MAX485_TX_PIN                       PIN_PB1
#define MAX485_RX_PIN                       PIN_PB0
#define POWMTR_TX_PIN                       PIN_PB3
#define POWMTR_RX_PIN                       PIN_PB4

#endif
