#include "kernel/types.h"
#include "user/user.h"

int main(int argc, char* argv[]){
    if(argc <= 1){
        printf("testshmget <uint64>\n");
        exit(1);
    }

    int k = atoi(argv[1]);
    
    k = shmget(k);
    printf("shmid: %d\n",k);
    exit(0);
}