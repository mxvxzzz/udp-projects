#include "serialisation.h"
#include <stdio.h>

void printTab(uint8_t *tab, int tabLen) {
    for (int i = 0; i < tabLen; i++) {
        printf("%02X ", tab[i]); 
    }
    printf("\n"); 
}

uint16_t bytesToUint16(uint8_t tab[2]) {
    uint16_t value = 0;
    value = (tab[0] << 8) | tab[1];
    return value;
}
void uint16ToBytes(uint16_t entier, uint8_t *tab) {
    tab[0] = (entier >> 8) & 0xFF; 
    tab[1] = entier & 0xFF;       
}

void tabUint16ToBytes(uint16_t *tabEntiers, int lTabEntiers, uint8_t *tabOctets) {
    for (int i = 0; i < lTabEntiers; i++) {
        tabOctets[2*i] = (tabEntiers[i] >> 8) & 0xFF;     
        tabOctets[2*i + 1] = tabEntiers[i] & 0xFF;   
    }
}


void bytesToTabuint16(uint8_t *tabOctets, uint16_t *tabEntiers, int lTabEntiers) {
    for (int i = 0; i < lTabEntiers; i++) {
        tabEntiers[i] = (tabOctets[2*i] << 8) | tabOctets[2*i + 1];
    }
}


void serialiseOctets(uint8_t *tab, uint8_t *tabInput, int nbOctets) {
    for (int i = 0; i < nbOctets; i++) {
        tab[i] = tabInput[i];  
    }
}



void serialiseText(uint8_t *tab, char *text) {
    int i = 0;
    while (text[i] != '\0') {
        tab[i] = (uint8_t)text[i];
        i++;
    }
    tab[i] = 0x00; 
}
