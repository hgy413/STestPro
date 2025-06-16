//
// Created by 80718 on 2023/9/24.
//
#include <cstdint>
#include <cstdio>
#include "log.h"

void printMemory(unsigned long base, unsigned long offset, int length) {
    uint8_t *addr = reinterpret_cast<uint8_t *>(base + offset);
    char buffer[128]; // Buffer to store the formatted string
    unsigned long current_address = base + offset;

    for (size_t i = 0; i < length; i += 16) {
        int pos = sprintf(buffer, "%016lX  ", current_address - base);

        // Print 16 bytes in one line
        for (int j = 0; j < 16 && (i + j) < length; j++) {
            pos += sprintf(buffer + pos, "%02X ", addr[i + j]);
            if (j == 7) pos += sprintf(buffer + pos, " "); // extra space in the middle
        }

        RLOGE("%s", buffer);
        current_address += 16;
    }
}