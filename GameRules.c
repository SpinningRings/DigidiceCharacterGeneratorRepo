#include "digimonTemplate.h"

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
