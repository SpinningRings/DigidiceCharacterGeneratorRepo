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

#endif 