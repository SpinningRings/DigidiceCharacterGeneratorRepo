#ifndef DigimonTemplate_H
#define DigimonTemplate_H

typedef struct wagString{
    char * text;
    size_t currentLength;
    size_t allocated;
} wagString;

typedef struct attributes{
    unsigned short die_type[4];
    unsigned short bonus[4];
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

typedef struct abilityOrGear{
    wagString name;
    wagString description;
} abilityOrGear;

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
    abilityOrGear * abilities;
    abilityOrGear * gear;
    skill * skills;
} digimon;

bool nameCharacter(digimon * partner);
void determinePoints(digimon * partner);
bool incrementAttributes(digimon * partner);
bool spendBonusPoints(digimon * partner);
bool allocateDigimonMemory(digimon * partner, unsigned short type, unsigned int size);
bool buildSpecial(digimon * partner);
void assignAbilities(digimon * partner);
void assignGear(digimon * partner);
void assignSkills(digimon * partner);
void wagStringAllocation(wagString * string);
void printCharacterSheet(FILE * fPtr, digimon * partner);
void freeDigimon(digimon * partner);
void freeWagString(wagString * string);
void nameFile(char * fileName, wagString * name);
bool fileExists(const char *filename);

#endif 