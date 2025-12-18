#include <stdio.h>
#include "serialisation.h"

int main() {
    uint8_t tab[10] = {0x01, 0xA4, 0xFF, 0x00, 0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC};

    printf("contenu du tableau :\n");
    printTab(tab, 10);


    uint8_t tab1[2] = {0x12, 0x34};
    uint16_t result;

    result = bytesToUint16(tab1);

    printf("resultat de bytesToUint16 : 0x%04X (%d)\n", result, result);

    uint16_t value = 0x1234;
    uint8_t tab2[2];

    uint16ToBytes(value, tab2);

    printf("resultat de uint16ToBytes : %02X %02X\n", tab2[0], tab2[1]);

    uint16_t tabEntiers[2] = {0x1234, 0xABCD};
    uint8_t tabOctets[4];

    tabUint16ToBytes(tabEntiers, 2, tabOctets);

    printf("resultat de tabUint16ToBytes :\n");
    printTab(tabOctets, 4);

    uint8_t tabOctets1[4] = {0x12, 0x34, 0xAB, 0xCD};
    uint16_t tabEntiers1[2];

    bytesToTabuint16(tabOctets, tabEntiers, 2);

    printf("resultat de bytesToTabuint16 :\n");
    printf("entier 1 : 0x%04X\n", tabEntiers1[0]);
    printf("entier 2 : 0x%04X\n", tabEntiers1[1]);




    uint8_t tabInput6[3] = {0x11, 0x22, 0x33};
    uint8_t tab6[10] = {0}; 

    serialiseOctets(tab6, tabInput6, 3);

    printf("resultat de serialiseOctets :\n");
    printTab(tab6, 10);






    char texte[] = "ok";
    uint8_t tab7[10] = {0}; 
    serialiseText(tab7, texte);

    printf("resultat de serialiseText :\n");
    printTab(tab7, 10);


    return 0;
}
