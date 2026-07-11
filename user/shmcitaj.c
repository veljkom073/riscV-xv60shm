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
    int id = shmget(key);
    char *mem = shmat(id);

    char str[100];
    strcpy(str,mem);
    
    printf("\nPROCITANO:\n\tid: %d\n\tadresa: %lx\n\tsadrzaj: %s\n", id, (uint64)mem, str);

    if(shmdt(mem) == 0){
        printf("Uspesno otkacen proces citac\n");
    }

    exit(0);
}