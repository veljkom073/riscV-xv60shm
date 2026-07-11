#include "kernel/types.h"
#include "user/user.h"

int main(int argc, char* argv[]){
    if(argc <= 1){
        printf("shmcitaj <int key>\n");
        exit(-1);
    }
    int key = -1;
    key = atoi(argv[1]);

    if(key == -1){
        printf("greska prilikom preuzimanja kljuca\n");
        exit(-1);
    }
    if(shmcls(key) == 0){
        printf("\nUspesno oslobadjanje u tabeli shmpgs na kljucu %d\n", key);
    }
    else{
        printf("\nNeuspesno oslobadjanje u tabeli shmpgs na kljucu %d\n", key);
    }

    exit(0);
}