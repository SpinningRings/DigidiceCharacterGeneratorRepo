//Digidice digimon maker

#include "digimonTemplate.H"
#include "GameRules.c"
#include "allocation.c"
#include "consoleInput.c"
#include "releaseResources.c"
#include "output.c"
/*#include "cJSON/cJSON.h" //included for later implementation of JSON output
#include "cJSON/cJSON.c"*/

int main(){

    /*cJSON *json = cJSON_CreateObject();
    cJSON_Delete(json);*/

    digimon partner = {0};
    for(int i = HEART; i <= GRACE ; i++){
        partner.dgmnAttributes.die_type[i] = MIN_ATTRIBUTE;
        partner.dgmnAttributes.bonus[i] = 0;
    }
    partner.numSpecialAttacks = 1;
    int c = 0;
    printf("%s", "Input digimon evolutionary stage as an integer (1, 2, 3, 4, 5, or 6):\t");
    while(scanf("%hu", &partner.stage) != 1 || partner.stage < 1 || partner.stage > 6){
        while((c = getchar()) != '\n' && c != EOF);
        printf("Invalid input.  Please input a number between 1 (for fresh / baby 1) and 6 (for mega / ultimate):\t");
    }
    while((c = getchar()) != '\n' && c != EOF);
    determinePoints(&partner);
    if(!nameCharacter(&partner)){
        fprintf(stderr, "Error naming character.\n");
        return 0;
    }
    if(!incrementAttributes(&partner)){
        fprintf(stderr, "Error incrementing attributes.\n");
        return 0;
    }
    if(partner.bonusPoints > 0){
        if(!spendBonusPoints(&partner)){
            fprintf(stderr, "Error spending bonus points.\n");
            return 0;
        }
    }
    if(!allocateDigimonMemory(&partner, ABILITY, sizeof(abilityOrGear))){
        fprintf(stderr, "Error allocating abilities.\n");
        return 0;
    }
    if(!allocateDigimonMemory(&partner, GEAR, sizeof(abilityOrGear))){
        fprintf(stderr, "Error allocating gear.\n");
        return 0;
    }
    if(!allocateDigimonMemory(&partner, SKILL, sizeof(skill))){
        fprintf(stderr, "Error allocating skills.\n");
        return 0;
    }
    if(!allocateDigimonMemory(&partner, SPECIAL, sizeof(specialAttack))){
        fprintf(stderr, "Error allocating special attacks.\n");
        return 0;
    }
    if(!buildSpecial(&partner)){
        fprintf(stderr, "Error building special attacks.\n");
        return 0;
    }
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
        return 0;
    }
    printCharacterSheet(fPtr, &partner);
    fclose(fPtr);
    freeDigimon(&partner);
    return 0;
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