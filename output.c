#include "digimonTemplate.h"

void printCharacterSheet(FILE * fPtr, const digimon * partner){

    unsigned short evasion = (unsigned short) (((partner->dgmnAttributes.die_type[WITS] + partner->dgmnAttributes.die_type[GRACE]) / STAT_AVG_DIVISOR ) + partner->dgmnAttributes.bonus[WITS] + partner->dgmnAttributes.bonus[GRACE]);
    unsigned short toughness = (unsigned short) (((partner->dgmnAttributes.die_type[BRAWN] + partner->dgmnAttributes.die_type[HEART]) / STAT_AVG_DIVISOR ) + partner->dgmnAttributes.bonus[BRAWN] + partner->dgmnAttributes.bonus[HEART]);

    const char * nameToPrint = partner->name.text ? partner->name.text : defaultName;
    fprintf(fPtr, "Name:\t%s\n", nameToPrint);
    fprintf(fPtr, "\n----------Attributes----------\nHeart: 2d%hu + %hu\nBrawn: 2d%hu + %hu\nWits: 2d%hu + %hu\nGrace: 2d%hu + %hu\n\n----------Defenses----------\n\nEvasion:\t%hu\nToughness:\t%hu\n", 
        partner->dgmnAttributes.die_type[HEART], partner->dgmnAttributes.bonus[HEART], partner->dgmnAttributes.die_type[BRAWN], partner->dgmnAttributes.bonus[BRAWN], partner->dgmnAttributes.die_type[WITS], partner->dgmnAttributes.bonus[WITS], partner->dgmnAttributes.die_type[GRACE], partner->dgmnAttributes.bonus[GRACE], evasion, toughness);
    
    if(partner->specialAttacks){
        fprintf(fPtr, "\n----------Special Attack(s)----------\n\n");
        for (unsigned short i = 0; i < partner->numSpecialAttacks; i++){
            const char * attackName = partner->specialAttacks[i].name.text ? partner->specialAttacks[i].name.text : defaultName;
            fprintf(fPtr, "Name: %s\t", attackName);
            fprintf(fPtr, "Accuracy: 2d%hu + %hu\tPower: 2d%hu + %hu\n", partner->specialAttacks[i].accuracy, partner->specialAttacks[i].accuracyBonus, partner->specialAttacks[i].power, partner->specialAttacks[i].powerBonus);
            const char * bonuses = partner->specialAttacks[i].bonuses.text ? partner->specialAttacks[i].bonuses.text : "None";
            fprintf(fPtr, "Bonus(es):\t%s\n", bonuses);
            const char * drawbacks = partner->specialAttacks[i].drawbacks.text ? partner->specialAttacks[i].drawbacks.text : "None";
            fprintf(fPtr, "Drawback(s):\t%s\n", drawbacks);
            const char * description = partner->specialAttacks[i].description.text ? partner->specialAttacks[i].description.text : "None";
            fprintf(fPtr, "Description:\t%s\n", description);
        }
    }
        fprintf(fPtr, "\n");

        if(partner->abilities){
        fprintf(fPtr, "----------Abilities----------\n\n");
        for (unsigned short i = 0; i < partner->numAbilities; i++){
            const char * abilityName = partner->abilities[i].name.text ? partner->abilities[i].name.text : defaultName;
            const char * abilityDescription = partner->abilities[i].description.text ? partner->abilities[i].description.text : "None";
            fprintf(fPtr, "%s:\t%s\n", abilityName, abilityDescription);
        }
    }
    if(partner->gear){
        fprintf(fPtr, "\n----------Gear----------\n\n");
        for (unsigned short i = 0; i < partner->numGear; i++){
            const char * gearName = partner->gear[i].name.text ? partner->gear[i].name.text : defaultName;
            const char * gearDescription = partner->gear[i].description.text ? partner->gear[i].description.text : "None";
            fprintf(fPtr, "%s:\t%s\n", gearName, gearDescription);
        }
    }

    if(partner->skills){
        fprintf(fPtr, "\n----------Skills----------\n\n");
        for (unsigned short i = 0; i < partner->numSkills; i++){
            const char * skillName = partner->skills[i].name.text ? partner->skills[i].name.text : defaultName;
            fprintf(fPtr, "%s:\t%hu\n", skillName, partner->skills[i].bonus);
        }
    }
}

void nameFile(char * fileName, wagString * name){
    memset(fileName, 0, FILE_NAME_SIZE);
    size_t j = 0;
    if (name->text != NULL) {
        size_t nameLength = strlen(name->text);
        for (size_t i = 0; i < nameLength && j < (FILE_NAME_SIZE - 5); i++) {
            if (isalnum((unsigned char)name->text[i])) {
                fileName[j++] = name->text[i];
            }
        }
    }
    fileName[j] = '\0';
    if(j == 0){
        strcpy(fileName, defaultName);
    }
    strncat(fileName, ".txt", FILE_NAME_SIZE - strlen(fileName) - 1);
}