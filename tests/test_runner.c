#include "allocation_test.c"
#include "../releaseResources.c"



int main(){
    allocateDigimonMemory_Test();
    for (int stage = 0; stage < 5; stage++) {
        freeDigimon(&mon[stage]);
    }
    return 0;
}