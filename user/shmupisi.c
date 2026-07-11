#include "kernel/types.h"
#include "user/user.h"

int main(int argc, char* argv[]){
    if(argc <= 1){
        printf("shmupisi <int key>\n");
        exit(-1);
    }
    int key = atoi(argv[1]);

    char bafer[255];
    int i=0;

    // if(gets(bafer, sizeof(bafer)) != 0){
    //  printf("procitana linija: %s", bafer);
    // }

    while (i < sizeof(bafer) -1){
        char c;
        if(read(0, &c, 1) <= 0){  // read(0 - stdin , smestamo u &c , citamo 1 bajt)
            break;
        }
        if(c == '\n'){
            break;
        }
        bafer[i++] = c;
    }
    bafer[i] = '\0';

    int id = shmget(key);
    char* mem = shmat(id);

    strcpy(mem, bafer);

    printf("\nUPISANO:\n\tid: %d\n\tadresa: %lx\n\tsadrzaj: %s\n", id, (uint64)mem, bafer);


    if(shmdt(mem) == 0){
        printf("Uspesno otkacen proces pisac\n");
    }
    exit(0);
}