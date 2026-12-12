#include "digimonTemplate.h"
#include <stdlib.h>
#include <string.h>

bool allocateDigimonMemory(digimon * partner, unsigned short type, unsigned int size){
    switch (type)
    {
    case ABILITY:
        if(partner->numAbilities > 0){
            partner->abilities = calloc(partner->numAbilities, size);
            if(!partner->abilities){
                return false;
            }
        }
        else{
            partner->abilities = NULL;
        }
        break;
    case GEAR:
        if(partner->numGear > 0){
            partner->gear = calloc(partner->numGear, size);
            if(!partner->gear){
                return false;
            }
        }
        else{
            partner->gear = NULL;
        }
        break;
    case SKILL:
        if(partner->numSkills > 0){
            partner->skills = calloc(partner->numSkills, size);
            if(!partner->skills){
                return false;
            }
        }
        else{
            partner->skills = NULL;
        }
        break;
    case SPECIAL:
        if(partner->numSpecialAttacks > 0){
            partner->specialAttacks = (specialAttack *) calloc(partner->numSpecialAttacks, sizeof(specialAttack));
            if(!partner->specialAttacks){
                return false;
            }
        }
        else{
            partner->specialAttacks = NULL;
        }
        break;
    default:
        return false;
    }
    return true;
}

void wagStringAllocationFrom(FILE *input, wagString *string) {
        if (string->text){
        freeWagString(string);
    }
    string->allocated = WAG_STRING_INIT_SIZE;
    string->currentLength = 0;
    string->text = (char *) calloc(string->allocated, sizeof(char));
    if (!string->text){
        fprintf(stderr, "Not enough memory for dynamic string allocation.");
        return;
    }
    int ch;
    while ((ch = fgetc(input)) != '\n' && ch != EOF){
        size_t oldCapacity = string->allocated;
        if (string->currentLength + 1 >= string->allocated){
            string->allocated *= 2;
            char * temp = realloc(string->text, string->allocated);
            if (!temp){
                fprintf(stderr, "Not enough memory for dynamic string allocation.");
                return;
            }
            memset(temp + oldCapacity, 0, string->allocated - oldCapacity);
            string->text = temp;
        }
        string->text[string->currentLength++] = (char) ch;
    }
    string->text[string->currentLength] = '\0';
    char * temp = realloc(string->text, string->currentLength + 1);
    if (!temp){
        fprintf(stderr, "Not enough memory for dynamic string allocation.");
        return;
    }
    string->text = temp;
}

void wagStringAllocation(wagString * string){
    wagStringAllocationFrom(stdin, string);
}

bool fileExists(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (f) {
        fclose(f);
        return true;
    }
    return false;
}