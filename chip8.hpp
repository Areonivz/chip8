#pragma once

#include <stdint.h>

struct chip8{
    unsigned char running;
    unsigned short opcode;

    char memory[4096];
    uint8_t registers[16];
    uint16_t stack[16];

    unsigned short index_register;
    uint16_t program_counter;
    uint8_t  stack_pointer;
    
    uint8_t delay_timer;
    uint8_t sound_timer;

    char display[64*32];
    unsigned char draw;

    unsigned char key[16];

};

chip8* chip8_init();


void chip8ExecuteOpCode(chip8* chip8, short opcode);
void chip8UpdateTimers(chip8* chip8);

void chip8ClearKeys(chip8* chip8);
void chip8SetKeyDown(chip8* chip8);
void chip8SetKeyUp(chip8* chip8);
void chip8DrawGraphics(chip8* chip8);

void chip8LoadProgram(chip8* chip8, char* program);