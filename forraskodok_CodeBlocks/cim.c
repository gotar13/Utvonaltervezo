//
// Created by Gothar Gergo on 11/1/2025.
//
#include <stdio.h>
#include "cim.h"

#define ANSI_RESET     "\x1B[0m"
#define ANSI_BOLD      "\x1B[1m"
#define ANSI_YELLOW    "\x1B[33m"

void header(void){
    printf(ANSI_BOLD ANSI_YELLOW);
    printf("     _   _ _______   _____  _  _   _   _  _____ ___ _____   _____ _______  \n");
    printf("    | | | |_   _\\ \\ / / _ \\| \\| | /_\\ | ||_   _| __| _ \\ \\ / / __|_  / _ \\ \n");
    printf("    | |_| | | |  \\ V / (_) | .` |/ _ \\| |__| | | _||   /\\ V /| _| / / (_) |\n");
    printf("     \\___/  |_|   \\_/ \\___/|_|\\_/_/ \\_\\____|_| |___|_|_\\ \\_/ |___/___\\___/ \n");
    printf("\n");
    printf(ANSI_RESET "\n");
}