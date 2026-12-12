#include "../digimonTemplate.h"
#include "../allocation.c"
#include <stdio.h>
#include <assert.h>

    digimon partner[4];

    void allocateDigimonMemory_Test(){
        partner[0].numAbilities = 1;
        partner[0].numGear = 1;
        partner[0].numSkills = 1;
        partner[0].numSpecialAttacks = 1;
        partner[1].numAbilities = 2;
        partner[1].numGear = 2;
        partner[1].numSkills = 2;
        partner[1].numSpecialAttacks = 2;
        partner[2].numAbilities = 3;
        partner[2].numGear = 3;
        partner[2].numSkills = 3;
        partner[2].numSpecialAttacks = 3;
        partner[3].numAbilities = 4;
        partner[3].numGear = 4;
        partner[3].numSkills = 4;
        partner[3].numSpecialAttacks = 4;

            for(int stage = 0; stage < 4; stage++){
                assert(allocateDigimonMemory(&partner[stage], ABILITY, sizeof(abilityOrGear)));
                assert(allocateDigimonMemory(&partner[stage], GEAR, sizeof(abilityOrGear)));
                assert(allocateDigimonMemory(&partner[stage], SKILL, sizeof(skill)));
                assert(allocateDigimonMemory(&partner[stage], SPECIAL, sizeof(specialAttack)));
                assert(partner[stage].abilities != NULL);
                assert(partner[stage].gear != NULL);
                assert(partner[stage].skills != NULL);
                assert(partner[stage].specialAttacks != NULL);
            }
        printf("%s", "allocateDigimonMemory_Test passed successfully.\n");
    }



