#include "chip8.hpp"
#include <iostream>
#include <string>
#include <cstring>
#include <bits/stdc++.h>
#include <sstream>
#include <fstream>

const uint8_t fontSet[80] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};



chip8* chip8_init(){
    chip8* myChip8 = new chip8();
    if (myChip8 == nullptr)
    {
        std::cerr << "[Error] could not allocate memory" << std::endl;
    }

    std::memset(myChip8, 0, sizeof(chip8));

    for (int i = 0; i < 80; i++)
    {
        myChip8->memory[i] = fontSet[i]; 
    }

    myChip8->running = 1;
    myChip8->index_register = 0;
    myChip8->program_counter = 0x200;
    myChip8->stack_pointer = 0;

    myChip8->delay_timer = 0;
    myChip8->sound_timer = 0;

    srand(time(NULL));

    return myChip8; 
}

void chip8LoadProgram(chip8* chip8, char* program){
    std::ifstream file(program);
    if (!file.is_open())
    {
        std::cerr << "[Error] File Error" << std::endl;
        exit(1);
    }

    std::stringstream buffer;
    buffer << file.rdbuf();

    const std::string tmp = buffer.str();
    const char* cstr = tmp.c_str();
    int length = std::strlen(cstr);

    for (int i = 0; i < length; i++)
    {
        chip8->memory[0x200 + i] = cstr[i];
    }
    
}

void chip8ExecuteOpCode(chip8* chip8, short opcode){
    unsigned char X = (opcode & 0x0F00) >> 8;
    unsigned char Y = (opcode & 0x00F0) >> 4;
    unsigned short N = opcode & 0x000F;
    unsigned short NN = opcode & 0x00FF;
    unsigned short NNN = opcode & 0x0FFF;

    chip8->program_counter += 2;

    switch ((opcode & 0xF000) >> 12)
    {
    case 0x0:
        if ((opcode & 0x000F) == 0x0000)
        {
            memset(chip8->display, 0 , 64 * 32);
        }else if ((opcode & 0x00FF) == 0x00EE){
            chip8->program_counter = chip8->stack[chip8->stack_pointer];
            chip8->stack_pointer--;
            chip8->program_counter += 2;
        }
        break;
    case 0x1:
        chip8->program_counter = NNN;
        break;
    case 0x2:
        chip8->stack_pointer++;
        chip8->stack[chip8->stack_pointer] = chip8->program_counter;
        chip8->program_counter = NNN;
        break;
    case 0x3:
        if (chip8->registers[X] == opcode & 0x00FF){
            chip8->program_counter += 2;
        }
        break;
    case 0x4:
        if (chip8->registers[X] != opcode & 0x00FF){
            chip8->program_counter += 2;
        }
        break;
    case 0x5:
        if (chip8->registers[X] == chip8->registers[Y])
        {
            chip8->program_counter +=2;
        }
        break;
    case 0x6:
        chip8->registers[X] = NN;
        break;
    case 0x7:
        chip8->registers[X] = chip8->registers[X] + NN;
        break;
    case 0x8:
        if ((opcode & 0x000F) == 0x0001)
        {
            chip8->registers[X] = chip8->registers[X] | chip8->registers[Y];
        }else if ((opcode & 0x000F) == 0x0002)
        {
            chip8->registers[X] = chip8->registers[X] & chip8->registers[Y];
        }else if ((opcode & 0x000F) == 0x0003)
        {
            chip8->registers[X] = chip8->registers[X] ^ chip8->registers[Y];
        }else if ((opcode & 0x000F) == 0x0004)
        {
            int result = chip8->registers[X] + chip8->registers[Y];

            chip8->registers[X] = result & 0xFF;

            if ((result > 255))
            {
                chip8->registers[15] = 1;
            }else
            {
                chip8->registers[15] = 0;
            }
            
        }else if ((opcode & 0x000F) == 0x0005)
        {
            int result = chip8->registers[X] - chip8->registers[Y];
            chip8->registers[X] = result & 0xFF;  
            if (result >= 0)
            {
                chip8->registers[15] = 1;
            }else
            {
                chip8->registers[15] = 0;
            }
        }else if ((opcode & 0x000F) == 0x0006)
        {
            int temp = chip8->registers[X] & 1;
            chip8->registers[X] = chip8->registers[X] >> 1;
            if (temp == 1){
                chip8->registers[15] = 1;
            }else{
                chip8->registers[15] = 0;
            }
        }else if ((opcode & 0x000F) == 0x0007){
            int result = chip8->registers[Y] - chip8->registers[X];
            chip8->registers[X] = result & 0xFF;
            if (result >= 0)
            {
                chip8->registers[15] = 1;
            }else{
                chip8->registers[15] = 0;
            }
        }else if((opcode & 0x000F) == 0x000E)
        {
            int temp = chip8->registers[X] & 0x80;
            chip8->registers[X] = (chip8->registers[X] << 1) & 0xFF;
            if (temp != 0){
                chip8->registers[15] = 1;
            }else{
                chip8->registers[15] = 0;
            }
        }  
        break;
    case 0x9:
        if (chip8->registers[X] != chip8->registers[Y])
        {
            chip8->program_counter += 2;
        }
        break;
    case 0xA:
        chip8->index_register = NNN;
        break;
    case 0xB:
        chip8->program_counter = NNN + chip8->registers[0];
        break;
    default:
        break;
    }
}