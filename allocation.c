#include "digimonTemplate.h"
#include <stdlib.h>
#include <string.h>

bool allocateDigimonMemory(digimon * partner, unsigned short type, size_t size){
    if(!partner){
        fprintf(stderr, "Null digimon pointer handed to 'allocateDigimonMemory'.\n");
        return false;
    }
    switch (type)
    {
    case ABILITY:
        if(partner->numAbilities > 0){
            partner->abilities = calloc(partner->numAbilities, size);
            if(!partner->abilities){
                fprintf(stderr, "Not enough memory for allocating abilities for digimon '%s'.\n", partner->name.text ? partner->name.text : "<unnamed>");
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
                fprintf(stderr, "Not enough memory for allocating gear for digimon '%s'.\n", partner->name.text ? partner->name.text : "<unnamed>");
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
                fprintf(stderr, "Not enough memory for allocating skills for digimon '%s'.\n", partner->name.text ? partner->name.text : "<unnamed>");
                return false;
            }
        }
        else{
            partner->skills = NULL;
        }
        break;
    case SPECIAL:
        if(partner->numSpecialAttacks > 0){
            partner->specialAttacks = calloc(partner->numSpecialAttacks, size);
            if(!partner->specialAttacks){
                fprintf(stderr, "Not enough memory for allocating special attacks for digimon '%s'.\n", partner->name.text ? partner->name.text : "<unnamed>");
                return false;
            }
        }
        else{
            partner->specialAttacks = NULL;
        }
        break;
    default:
        fprintf(stderr, "Invalid digimon type for memory allocation.\n");
        return false;
    }
    return true;
}

void wagStringAllocationFrom(FILE *input, wagString *string) {
    if (!input || !string){
        fprintf(stderr, "Invalid input or string pointer for wagStringAllocationFrom.\n");
        freeWagString(string);
        return;
    }
    if (string->text){
        freeWagString(string);
    }
    string->allocated = WAG_STRING_INIT_SIZE;
    string->currentLength = 0;
    string->text = calloc(string->allocated, sizeof(char));
    if (!string->text){
        fprintf(stderr, "Not enough memory for dynamic string allocation.\n");
        return;
    }
    int ch;
    while ((ch = fgetc(input)) != '\n' && ch != EOF){
        size_t oldCapacity = string->allocated;
        if (string->currentLength + 1 >= string->allocated){
            string->allocated *= 2;
            char * temp = realloc(string->text, string->allocated);
            if (!temp){
                fprintf(stderr, "Not enough memory for dynamic string allocation.\n");
                string->allocated = oldCapacity;
                freeWagString(string);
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
        fprintf(stderr, "Not enough memory for trimming dynamic string allocation.\n");
        return;
    }
    string->allocated = string->currentLength + 1;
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