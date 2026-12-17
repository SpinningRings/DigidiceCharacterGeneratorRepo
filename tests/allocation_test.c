#include "test_header.h"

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
        freeDigimon(&mon[stage]);

            for(stage = 1; stage < 5; stage++){
                assert(allocateDigimonMemory(&mon[stage], ABILITY, sizeof(abilityOrGear)));
                assert(allocateDigimonMemory(&mon[stage], GEAR, sizeof(abilityOrGear)));
                assert(allocateDigimonMemory(&mon[stage], SKILL, sizeof(skill)));
                assert(allocateDigimonMemory(&mon[stage], SPECIAL, sizeof(specialAttack)));
                assert(mon[stage].abilities != NULL);
                assert(mon[stage].gear != NULL);
                assert(mon[stage].skills != NULL);
                assert(mon[stage].specialAttacks != NULL);
                freeDigimon(&mon[stage]);
            }
        printf("%s", "allocateDigimonMemory_Test passed successfully.\n");
    }

    void wagStringAllocation_Test(){

        FILE *input = tmpfile();
        assert(input != NULL);
        fputs("\nHello\n", input);
        rewind(input);

        wagString emptyTestString = {0};
        wagString nonEmptyTestString = {0};

        wagStringAllocationFrom(input, &emptyTestString);
        assert(emptyTestString.text != NULL);
        assert(emptyTestString.currentLength == 0);
        assert(emptyTestString.allocated > 0);
        freeWagString(&emptyTestString);
        assert(emptyTestString.text == NULL);
        assert(emptyTestString.currentLength == 0);
        assert(emptyTestString.allocated == 0);
        wagStringAllocationFrom(input, &nonEmptyTestString);
        assert(nonEmptyTestString.text != NULL);
        assert(nonEmptyTestString.currentLength == 5);
        assert(nonEmptyTestString.allocated > 0);
        assert(strcmp(nonEmptyTestString.text, "Hello") == 0);
        freeWagString(&nonEmptyTestString);
        assert(nonEmptyTestString.text == NULL);
        assert(nonEmptyTestString.currentLength == 0);
        assert(nonEmptyTestString.allocated == 0);
        fclose(input);
        printf("%s", "wagStringAllocation_Test passed successfully.\n");
    }

    void fileExists_Test(){
        const char *path = "notARealFileOhMyGodCanYouImagine.tmp";//Forgive the levity, but for obvious reason it is important that this file not actually exist on the user's device.
        //Not that the user is likely to be saving critical files to the folder containing these tests, but I digress.
        FILE *tempFile = fopen(path, "w");
        assert(tempFile != NULL);
        fclose(tempFile);

        bool found = fileExists(path);
        int removed = remove(path);

        assert(removed == 0);
        assert(found);
        assert(!fileExists(path));

        printf("%s", "fileExists_Test passed successfully.\n");
    }