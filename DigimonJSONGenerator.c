//Digidice digimon maker

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include "cJSON/cJSON.h"
#include "cJSON/cJSON.c"

#define NAME_SIZE 2000
#define TEMP_ARRAY_SIZE 2000
#define FILE_NAME_SIZE (NAME_SIZE + 50)
#define WAG_STRING_INIT_SIZE 16
#define MAX_DIE_TYPE 12
#define MIN_SPECIAL_DIE_TYPE 4
#define MIN_ATTRIBUTE 2
#define AUGMENT_POINTS 2
#define STAT_AVG_DIVISOR 2


typedef struct wagString{
    char * text;
    size_t currentLength;
    size_t allocated;
} wagString;

typedef struct attributes{
    unsigned short brawn;
    unsigned short brawnBonus;
    unsigned short grace;
    unsigned short graceBonus;
    unsigned short wits;
    unsigned short witsBonus;
    unsigned short heart;
    unsigned short heartBonus;
} attributes;
typedef struct specialAttack{
    wagString name;
    wagString description;
    wagString bonuses;
    wagString drawbacks;
    unsigned short accuracy;
    unsigned short accuracyBonus;
    unsigned short power;
    unsigned short powerBonus;
} specialAttack;
typedef struct ability{
    wagString name;
    wagString description;
} ability;
typedef struct gear{
    wagString name;
    wagString description;
} gear;
typedef struct skill{
    wagString name;
    unsigned short bonus;
} skill;

typedef struct digimon{
    unsigned short stage;
    unsigned short attributePoints;
    unsigned short bonusPoints;
    unsigned short specialAttackPoints;
    unsigned short numSpecialAttacks;
    unsigned short numAbilities;
    unsigned short numGear;
    unsigned short numSkills;
    wagString name;
    attributes dgmnAttributes;
    specialAttack * specialAttacks;
    ability * abilities;
    gear * dgmnGear;
    skill * skills;
} digimon;

char defaultName[] = "unnamed"; 

void nameCharacter(digimon * partner);
void determinePoints(digimon * partner);
void incrementAttributes(digimon * partner);
void spendBonusPoints(digimon * partner);
void buildSpecial(digimon * partner);
void assignAbilities(digimon * partner);
void assignGear(digimon * partner);
void assignSkills(digimon * partner);
void wagStringAllocation(wagString * string);
void printCharacterSheet(FILE * fPtr, digimon * partner);
void freeDigimon(digimon * partner);
void freeWagString(wagString * string);
void nameFile(char * fileName, wagString * name);
bool fileExists(const char *filename);

int main(){

    cJSON *json = cJSON_CreateObject();
    cJSON_Delete(json);

    digimon partner = {0};
    partner.dgmnAttributes = (attributes) {MIN_ATTRIBUTE, 0, MIN_ATTRIBUTE, 0, MIN_ATTRIBUTE, 0, MIN_ATTRIBUTE, 0};
    partner.numSpecialAttacks = 1;
    int c = 0;
    printf("%s", "Input digimon evolutionary stage as an integer (1, 2, 3, 4, 5, or 6):\t");
    while(scanf("%hu", &partner.stage) != 1 || partner.stage < 1 || partner.stage > 6){
        while((c = getchar()) != '\n' && c != EOF);
        printf("Invalid input.  Please input a number between 1 (for fresh / baby 1) and 6 (for mega / ultimate):\t");
    }
    while((c = getchar()) != '\n' && c != EOF);
    determinePoints(&partner);
    nameCharacter(&partner);
    incrementAttributes(&partner);
    if(partner.bonusPoints > 0){
        spendBonusPoints(&partner);
    }
    buildSpecial(&partner);
    assignAbilities(&partner);
    assignGear(&partner);
    assignSkills(&partner);
    printCharacterSheet(stdout, &partner);
    FILE * fPtr;
    char fileName[FILE_NAME_SIZE] = {0};
    nameFile(fileName, &partner.name);
    while (fileExists(fileName)) {
        printf("File %s already exists. Overwrite Y or N?\n", fileName);
        char choice;
        choice = (char) getchar();
        while((c = getchar()) != '\n' && c != EOF);
        if(toupper(choice) != 'Y') {
            printf("%s", "Enter a new name for the digimon:\n");
            wagStringAllocation(&partner.name);
            nameFile(fileName, &partner.name);
        }
        else {
            break;
        }
    }
    fPtr = fopen(fileName, "w");
    if(!fPtr){
        fprintf(stderr, "Error opening file %s for writing.\n", fileName);
        exit(1);
    }
    printCharacterSheet(fPtr, &partner);
    fclose(fPtr);
    freeDigimon(&partner);
    return 0;
}

void determinePoints(digimon * partner){
    switch (partner->stage)
    {
    case 1:
        break;
    case 2:
        partner->attributePoints = 4;
        break;
    case 3:
        partner->attributePoints = 8;
        partner->bonusPoints = 1;
        partner->specialAttackPoints = 2;
        break;
    case 4:
        partner->attributePoints = 12;
        partner->bonusPoints = 2;
        partner->specialAttackPoints = 4;
        break;
    case 5:
        partner->attributePoints = 16;
        partner->bonusPoints = 3;
        partner->specialAttackPoints = 6;
        break;
    case 6:
        partner->attributePoints = 20;
        partner->bonusPoints = 5;
        partner->specialAttackPoints = 8;
        break;
    default:
        break;
    }
}

void nameCharacter(digimon * partner){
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
            exit(EXIT_FAILURE);
        }
        if (strlen(tempSentinel) > 0){
            sentinel = (char) toupper((unsigned char)tempSentinel[0]);
        }
        else{
            exit(EXIT_FAILURE);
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
}

void incrementAttributes(digimon * partner){
    char attribute[TEMP_ARRAY_SIZE];
    while (partner->attributePoints > 0){
        printf("%s", "Increment attribute?  Heart, Brawn, Grace, Wits or Print:\t");
        if (fgets(attribute, TEMP_ARRAY_SIZE, stdin) == NULL) {
            fprintf(stderr, "Error reading input on line %d.\n", __LINE__);
            exit(EXIT_FAILURE);
        }
        if(*attribute){
            attribute[0] = (char) toupper((unsigned char)attribute[0]);
        }
        else{
            fprintf(stderr, "Error reading input on line %d.\n", __LINE__);
            exit(EXIT_FAILURE);
        }
        switch (attribute[0])
        {
        case 'H':
            partner->dgmnAttributes.heart += 2;
            partner->attributePoints--;
            if(partner->dgmnAttributes.heart > MAX_DIE_TYPE){
                partner->dgmnAttributes.heart = MAX_DIE_TYPE;
                partner->dgmnAttributes.heartBonus++;
            }
            break;
        case 'B':
            partner->dgmnAttributes.brawn += 2;
            partner->attributePoints--;
            if(partner->dgmnAttributes.brawn > MAX_DIE_TYPE){
                partner->dgmnAttributes.brawn = MAX_DIE_TYPE;
                partner->dgmnAttributes.brawnBonus++;
            }
            break;
        case 'G':
            partner->dgmnAttributes.grace += 2;
            partner->attributePoints--;
            if(partner->dgmnAttributes.grace > MAX_DIE_TYPE){
                partner->dgmnAttributes.grace = MAX_DIE_TYPE;
                partner->dgmnAttributes.graceBonus++;
            }
            break;
        case 'W':
            partner->dgmnAttributes.wits += 2;
            partner->attributePoints--;
            if(partner->dgmnAttributes.wits > MAX_DIE_TYPE){
                partner->dgmnAttributes.wits = MAX_DIE_TYPE;
                partner->dgmnAttributes.witsBonus++;
            }
            break;
        case 'P':
            printCharacterSheet(stdout, partner);
            break;
        default:
            break;
        }
    }
}

void spendBonusPoints(digimon * partner){
    char buffer[TEMP_ARRAY_SIZE];
    while (partner->bonusPoints > 0){
        printf("%s", "Spend bonus points: Special, Ability, Skill or Gear?\t");
        if (fgets(buffer, TEMP_ARRAY_SIZE, stdin) == NULL) {
            fprintf(stderr, "Error reading input on line %d.\n", __LINE__);
            exit(EXIT_FAILURE);
        }
        while(strlen(buffer) < 2){
            printf("%s", "Invalid input.  Please input Special, Ability, Skill or Gear:\t");
            if (fgets(buffer, TEMP_ARRAY_SIZE, stdin) == NULL) {
                fprintf(stderr, "Error reading input on line %d.\n", __LINE__);
                exit(EXIT_FAILURE);
            }
        }
        if (*buffer){
            buffer[0] = (char) toupper((unsigned char)buffer[0]);
            buffer[1] = (char) toupper((unsigned char)buffer[1]);
        }
        else{
            exit(EXIT_FAILURE);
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
    if(partner->numAbilities > 0){
        partner->abilities = (ability *) calloc(partner->numAbilities, sizeof(ability));
        if(!partner->abilities){
            exit(1);
        }
    }
    else {
        partner->abilities = NULL;
    }
    if(partner->numGear > 0){
        partner->dgmnGear = (gear *) calloc(partner->numGear, sizeof(gear));
        if(!partner->dgmnGear){
            exit(1);
        }
    }
    else {
        partner->dgmnGear = NULL;
    }
    if(partner->numSkills > 0){
        partner->skills = (skill *) calloc(partner->numSkills, sizeof(skill));
        if(!partner->skills){
            exit(1);
        }
    }
    else {
        partner->skills = NULL;
    }
}

void buildSpecial(digimon * partner){
    if(partner->numSpecialAttacks > 0){
        partner->specialAttacks = (specialAttack *) calloc(partner->numSpecialAttacks, sizeof(specialAttack));
        if(!partner->specialAttacks){
            exit(1);
        }
    }
    else {
        partner->specialAttacks = NULL;
    }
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
                exit(EXIT_FAILURE);
            }
            if (*attackStat){
                attackStat[0] = (char) toupper((unsigned char)attackStat[0]);
            }
            else{
                fprintf(stderr, "Error reading attackStat[0] on line %d.\n", __LINE__);
                exit(EXIT_FAILURE);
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
        wagStringAllocation(&partner->dgmnGear[i].name);
        printf("Describe gear #%hu:\t", i + 1);
        wagStringAllocation(&partner->dgmnGear[i].description);
    }
}

void assignSkills(digimon * partner){
    for (unsigned short i = 0; i < partner->numSkills; i++){
        printf("Name Skill #%hu:\t", i + 1);
        wagStringAllocation(&partner->skills[i].name);
        partner->skills[i].bonus = 2;
    }
}

void printCharacterSheet(FILE * fPtr, digimon * partner){

    unsigned short evasion = (unsigned short) (((partner->dgmnAttributes.wits + partner->dgmnAttributes.grace) / STAT_AVG_DIVISOR ) + partner->dgmnAttributes.witsBonus + partner->dgmnAttributes.graceBonus);
    unsigned short toughness = (unsigned short) (((partner->dgmnAttributes.brawn + partner->dgmnAttributes.heart) / STAT_AVG_DIVISOR ) + partner->dgmnAttributes.brawnBonus + partner->dgmnAttributes.heartBonus);

    const char * nameToPrint = partner->name.text ? partner->name.text : defaultName;
    fprintf(fPtr, "Name:\t%s\n", nameToPrint);
    fprintf(fPtr, "\n----------Attributes----------\nHeart: 2d%hu + %hu\nBrawn: 2d%hu + %hu\nWits: 2d%hu + %hu\nGrace: 2d%hu + %hu\n\n----------Defenses----------\n\nEvasion:\t%hu\nToughness:\t%hu\n", 
        partner->dgmnAttributes.heart, partner->dgmnAttributes.heartBonus, partner->dgmnAttributes.brawn, partner->dgmnAttributes.brawnBonus, partner->dgmnAttributes.wits, partner->dgmnAttributes.witsBonus, partner->dgmnAttributes.grace, partner->dgmnAttributes.graceBonus, evasion, toughness);
    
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
    if(partner->dgmnGear){
        fprintf(fPtr, "\n----------Gear----------\n\n");
        for (unsigned short i = 0; i < partner->numGear; i++){
            const char * gearName = partner->dgmnGear[i].name.text ? partner->dgmnGear[i].name.text : defaultName;
            const char * gearDescription = partner->dgmnGear[i].description.text ? partner->dgmnGear[i].description.text : "None";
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

void wagStringAllocation(wagString * string){
    if (string->text){
        freeWagString(string);
    }
    string->allocated = WAG_STRING_INIT_SIZE;
    string->currentLength = 0;
    string->text = (char *) calloc(string->allocated, sizeof(char));
    if (!string->text){
        fprintf(stderr, "Not enough memory for dynamic string allocation.");
        exit(EXIT_FAILURE);
    }
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF){
        size_t oldCapacity = string->allocated;
        if (string->currentLength + 1 >= string->allocated){
            string->allocated *= 2;
            char * temp = realloc(string->text, string->allocated);
            if (!temp){
                fprintf(stderr, "Not enough memory for dynamic string allocation.");
                exit(EXIT_FAILURE);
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
        exit(EXIT_FAILURE);
    }
    string->text = temp;
}

void freeDigimon(digimon * partner){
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
    if(partner->dgmnGear){
        for (unsigned short i = 0; i < partner->numGear; i++){
            freeWagString(&partner->dgmnGear[i].name);
            freeWagString(&partner->dgmnGear[i].description);
        }
        free(partner->dgmnGear);
        partner->dgmnGear = NULL;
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
    if (string->text){
        free(string->text);
        string->text = NULL;
        string->currentLength = 0;
        string->allocated = 0;
    }
}

bool fileExists(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (f) {
        fclose(f);
        return true;
    }
    return false;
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