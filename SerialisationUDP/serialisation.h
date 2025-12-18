#ifndef SERIALISATION_H
#define SERIALISATION_H

#include <stdint.h> // uint8_t et uint16_t

void printTab(uint8_t *tab, int tabLen);
uint16_t bytesToUint16(uint8_t tab[2]);
void uint16ToBytes(uint16_t entier, uint8_t *tab);
void tabUint16ToBytes(uint16_t *tabEntiers, int lTabEntiers, uint8_t *tabOctets);
void bytesToTabuint16(uint8_t *tabOctets, uint16_t *tabEntiers, int lTabEntiers);
void serialiseOctets(uint8_t *tab, uint8_t *tabInput, int nbOctets);
void serialiseText(uint8_t *tab, char *text);

#endif
