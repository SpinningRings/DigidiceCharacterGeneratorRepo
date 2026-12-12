#include "allocation_test.c"
#include "../releaseResources.c"



int main(){
    allocateDigimonMemory_Test();
    for (int stage = 0; stage < 4; stage++) {
        freeDigimon(&partner[stage]);
    }
    return 0;
}