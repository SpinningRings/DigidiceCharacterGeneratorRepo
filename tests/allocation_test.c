#include "../digimonTemplate.h"
#include "../allocation.c"
#include <stdio.h>
#include <assert.h>

    digimon mon[5];

    void allocateDigimonMemory_Test(){
        mon[0].numAbilities = 0;
        mon[0].numGear = 0;
        mon[0].numSkills = 0;
        mon[0].numSpecialAttacks = 0;
        mon[1].numAbilities = 1;
        mon[1].numGear = 1;
        mon[1].numSkills = 1;
        mon[1].numSpecialAttacks = 1;
        mon[2].numAbilities = 2;
        mon[2].numGear = 2;
        mon[2].numSkills = 2;
        mon[2].numSpecialAttacks = 2;
        mon[3].numAbilities = 3;
        mon[3].numGear = 3;
        mon[3].numSkills = 3;
        mon[3].numSpecialAttacks = 3;
        mon[4].numAbilities = 4;
        mon[4].numGear = 4;
        mon[4].numSkills = 4;
        mon[4].numSpecialAttacks = 4;

        int stage = 0;

        assert(allocateDigimonMemory(&mon[stage], ABILITY, sizeof(abilityOrGear)));
        assert(allocateDigimonMemory(&mon[stage], GEAR, sizeof(abilityOrGear)));
        assert(allocateDigimonMemory(&mon[stage], SKILL, sizeof(skill)));
        assert(allocateDigimonMemory(&mon[stage], SPECIAL, sizeof(specialAttack)));
        assert(mon[stage].abilities == NULL);
        assert(mon[stage].gear == NULL);
        assert(mon[stage].skills == NULL);
        assert(mon[stage].specialAttacks == NULL);

            for(stage = 1; stage < 5; stage++){
                assert(allocateDigimonMemory(&mon[stage], ABILITY, sizeof(abilityOrGear)));
                assert(allocateDigimonMemory(&mon[stage], GEAR, sizeof(abilityOrGear)));
                assert(allocateDigimonMemory(&mon[stage], SKILL, sizeof(skill)));
                assert(allocateDigimonMemory(&mon[stage], SPECIAL, sizeof(specialAttack)));
                assert(mon[stage].abilities != NULL);
                assert(mon[stage].gear != NULL);
                assert(mon[stage].skills != NULL);
                assert(mon[stage].specialAttacks != NULL);
            }
        printf("%s", "allocateDigimonMemory_Test passed successfully.\n");
    }



