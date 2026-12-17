#include "digimonTemplate.h"

void freeDigimon(digimon * partner){
    if(!partner){
        fprintf(stderr, "Null digimon pointer handed to 'freeDigimon'.\n");
        return;
    }
    freeWagString(&partner->name);
    if(partner->specialAttacks){
        for (unsigned short i = 0; i < partner->numSpecialAttacks; i++){
            freeWagString(&partner->specialAttacks[i].name);
            freeWagString(&partner->specialAttacks[i].description);
            freeWagString(&partner->specialAttacks[i].bonuses);
            freeWagString(&partner->specialAttacks[i].drawbacks);
        }
        free(partner->specialAttacks);
        partner->specialAttacks = NULL;
    }
    if(partner->abilities){
        for (unsigned short i = 0; i < partner->numAbilities; i++){
            freeWagString(&partner->abilities[i].name);
            freeWagString(&partner->abilities[i].description);
        }
        free(partner->abilities);
        partner->abilities = NULL;
    }
    if(partner->gear){
        for (unsigned short i = 0; i < partner->numGear; i++){
            freeWagString(&partner->gear[i].name);
            freeWagString(&partner->gear[i].description);
        }
        free(partner->gear);
        partner->gear = NULL;
    }
    if(partner->skills){
        for (unsigned short i = 0; i < partner->numSkills; i++){
            freeWagString(&partner->skills[i].name);
        }
        free(partner->skills);
        partner->skills = NULL;
    }
}

void freeWagString(wagString * string){
    if (!string){
        fprintf(stderr, "Null wagString pointer handed to 'freeWagString'.\n");
        return;
    }

    if (string->text){
        free(string->text);
        string->text = NULL;
        string->currentLength = 0;
        string->allocated = 0;
    }
}