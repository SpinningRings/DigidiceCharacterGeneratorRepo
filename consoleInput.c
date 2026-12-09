#include "digimonTemplate.h"
#include <ctype.h>

bool nameCharacter(digimon * partner){
    partner->name = (wagString) {0};
    printf("%s", "Input digimon name:\t");
    wagStringAllocation(&partner->name);
    char sentinel = 'n';
    do{
        char tempSentinel[NAME_SIZE];
        if (partner->name.text){
            printf("You typed: %s.\nIs that correct? Y for yes:\t", partner->name.text);
        }
        else{
            printf("You typed nothing.\nIs that correct? Y for yes:\t");
        }
        if (fgets(tempSentinel, NAME_SIZE, stdin) == NULL) {
            fprintf(stderr, "Error reading input on line %d.\n", __LINE__);
            return false;
        }
        if (strlen(tempSentinel) > 0){
            sentinel = (char) toupper((unsigned char)tempSentinel[0]);
        }
        else{
            return false;
        }
        if (strchr(tempSentinel, '\n') == NULL) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
        }
        if(sentinel != 'Y'){
            printf("%s", "Input digimon name:\t");
            wagStringAllocation(&partner->name);
        }
    } while(sentinel != 'Y');
    return true;
}

bool incrementAttributes(digimon * partner){
    char attribute[TEMP_ARRAY_SIZE];
    while (partner->attributePoints > 0){
        printf("%s", "Increment attribute?  Heart, Brawn, Grace, Wits or Print:\t");
        if (fgets(attribute, TEMP_ARRAY_SIZE, stdin) == NULL) {
            fprintf(stderr, "Error reading input on line %d.\n", __LINE__);
            return false;
        }
        if(*attribute){
            attribute[0] = (char) toupper((unsigned char)attribute[0]);
        }
        else{
            fprintf(stderr, "Error reading input on line %d.\n", __LINE__);
            return false;
        }
        switch (attribute[0])
        {
        case 'H':
            partner->dgmnAttributes.die_type[HEART] += 2;
            partner->attributePoints--;
            if(partner->dgmnAttributes.die_type[HEART] > MAX_DIE_TYPE){
                partner->dgmnAttributes.die_type[HEART] = MAX_DIE_TYPE;
                partner->dgmnAttributes.bonus[HEART]++;
            }
            break;
        case 'B':
            partner->dgmnAttributes.die_type[BRAWN] += 2;
            partner->attributePoints--;
            if(partner->dgmnAttributes.die_type[BRAWN] > MAX_DIE_TYPE){
                partner->dgmnAttributes.die_type[BRAWN] = MAX_DIE_TYPE;
                partner->dgmnAttributes.bonus[BRAWN]++;
            }
            break;
        case 'G':
            partner->dgmnAttributes.die_type[GRACE] += 2;
            partner->attributePoints--;
            if(partner->dgmnAttributes.die_type[GRACE] > MAX_DIE_TYPE){
                partner->dgmnAttributes.die_type[GRACE] = MAX_DIE_TYPE;
                partner->dgmnAttributes.bonus[GRACE]++;
            }
            break;
        case 'W':
            partner->dgmnAttributes.die_type[WITS] += 2;
            partner->attributePoints--;
            if(partner->dgmnAttributes.die_type[WITS] > MAX_DIE_TYPE){
                partner->dgmnAttributes.die_type[WITS] = MAX_DIE_TYPE;
                partner->dgmnAttributes.bonus[WITS]++;
            }
            break;
        case 'P':
            printCharacterSheet(stdout, partner);
            break;
        default:
            break;
        }
    }
    return true;
}

bool spendBonusPoints(digimon * partner){
    char buffer[TEMP_ARRAY_SIZE];
    while (partner->bonusPoints > 0){
        printf("%s", "Spend bonus points: Special, Ability, Skill or Gear?\t");
        if (fgets(buffer, TEMP_ARRAY_SIZE, stdin) == NULL) {
            fprintf(stderr, "Error reading input on line %d.\n", __LINE__);
            return false;
        }
        while(strlen(buffer) < 2){
            printf("%s", "Invalid input.  Please input Special, Ability, Skill or Gear:\t");
            if (fgets(buffer, TEMP_ARRAY_SIZE, stdin) == NULL) {
                fprintf(stderr, "Error reading input on line %d.\n", __LINE__);
                return false;
            }
        }
        if (*buffer){
            buffer[0] = (char) toupper((unsigned char)buffer[0]);
            buffer[1] = (char) toupper((unsigned char)buffer[1]);
        }
        else{
            return false;
        }
        switch (buffer[0])
        {
        case 'S':
            if(buffer[1] == 'P'){
                partner->numSpecialAttacks++;
                partner->bonusPoints--;
            }
            else if(buffer[1] == 'K'){
                partner->numSkills++;
                partner->bonusPoints--;
            }
            break;
        case 'A':
            partner->numAbilities++;
            partner->bonusPoints--;
            break;
        case 'G':
            partner->numGear++;
            partner->bonusPoints--;
            break;
        default:
            break;
        }
    }
    return true;
}

bool buildSpecial(digimon * partner){
    char attackStat[TEMP_ARRAY_SIZE];
    for(unsigned short i = 0; i < partner->numSpecialAttacks; i++){
        printf("Name special attack number %hu:\t", i + 1);
        wagStringAllocation(&partner->specialAttacks[i].name);
        printf("Describe special attack number %hu:\t", i + 1);
        wagStringAllocation(&partner->specialAttacks[i].description);
        printf("List special attack number %hu bonus(es):\t", i + 1);
        wagStringAllocation(&partner->specialAttacks[i].bonuses);
        printf("List special attack number %hu drawback(s) if applicable:\t", i + 1);
        wagStringAllocation(&partner->specialAttacks[i].drawbacks);
        partner->specialAttacks[i].accuracy = MIN_SPECIAL_DIE_TYPE;
        partner->specialAttacks[i].power = MIN_SPECIAL_DIE_TYPE;
        for(unsigned short j = 0; j < partner->specialAttackPoints; j++){
            printf("%s", "Augment Accuracy or Power?\t");
            if (fgets(attackStat, TEMP_ARRAY_SIZE, stdin) == NULL) {
                fprintf(stderr, "Error reading input on line %d.\n", __LINE__);
                return false;
            }
            if (*attackStat){
                attackStat[0] = (char) toupper((unsigned char)attackStat[0]);
            }
            else{
                fprintf(stderr, "Error reading attackStat[0] on line %d.\n", __LINE__);
                return false;
            }
            switch (attackStat[0])
            {
            case 'A':
                partner->specialAttacks[i].accuracy += 2;
                if (partner->specialAttacks[i].accuracy > MAX_DIE_TYPE){
                    partner->specialAttacks[i].accuracy = MAX_DIE_TYPE;
                    partner->specialAttacks[i].accuracyBonus++;
                }
                break;
            case 'P':
                partner->specialAttacks[i].power += 2;
                if (partner->specialAttacks[i].power > MAX_DIE_TYPE){
                    partner->specialAttacks[i].power = MAX_DIE_TYPE;
                    partner->specialAttacks[i].powerBonus++;
                }
                break;
            default:
                j--; // Decrement j to allow the user to re-enter a valid choice
                continue;
            }
        }
    }
    return true;
}

void assignAbilities(digimon * partner){
    for (unsigned short i = 0; i < partner->numAbilities; i++){
        printf("Name ability #%hu:\t", i + 1);
        wagStringAllocation(&partner->abilities[i].name);
        printf("Describe ability #%hu:\t", i + 1);
        wagStringAllocation(&partner->abilities[i].description);
    }
}

void assignGear(digimon * partner){
    for (unsigned short i = 0; i < partner->numGear; i++){
        printf("Name gear #%hu:\t", i + 1);
        wagStringAllocation(&partner->gear[i].name);
        printf("Describe gear #%hu:\t", i + 1);
        wagStringAllocation(&partner->gear[i].description);
    }
}

void assignSkills(digimon * partner){
    for (unsigned short i = 0; i < partner->numSkills; i++){
        printf("Name Skill #%hu:\t", i + 1);
        wagStringAllocation(&partner->skills[i].name);
        partner->skills[i].bonus = 2;
    }
}