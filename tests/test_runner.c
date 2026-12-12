#include "allocation_test.c"
#include "consoleInput_test.c"
#include "releaseResources_test.c"
#include "output_test.c"
#include "gameRules_test.c"

int main(){
    allocateDigimonMemory_Test();
    for (int stage = 0; stage < 5; stage++) {
        freeDigimon(&mon[stage]);
    }
    wagStringAllocation_Test();
    fileExists_Test();
    return 0;
}