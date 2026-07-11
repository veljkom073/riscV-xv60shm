#include "kernel/types.h"
#include "user/user.h"

int main(int argc, char* argv[]){
    if(argc <= 1){
        printf("testshm <int>\n");
        exit(0);
    }
    int key = atoi(argv[1]);

    printf("\nIspis tebele shm na pocetku:\n");
    shminfo();

    int id = shmget(key);
    char* mem1 = shmat(id);

    strcpy(mem1, "poruka roditelj");

    printf("\nRoditelj se prikacio:\n");
    shminfo();

    int pid = fork();

    if(pid < 0){
        exit(-1);
    }
    else if(pid == 0){
        printf("\nDete se prikacilo:\n");
        int idd = shmget(key);
        char* mem2 = shmat(idd);
        
        printf("DETE:\n");
        char bafer[20];
        strcpy(bafer, mem2);
        printf("dete procitalo: %s", bafer);

        strcpy(mem2, "poruka dete\n");
        shminfo();

        if(shmdt(mem2) != 0){
        printf("neuspesno otkacivanje deteta\n");
        }
        exit(0);
    }
    wait(0);
    printf("RODITELJ:\n");

    char bafer[20];
    strcpy(bafer, mem1);
    printf("roditelj procitalo: %s", bafer);

    printf("\nNa kraju programa:\n");
    shminfo();

    if(shmdt(mem1) != 0){
        printf("neuspesno otkacivanje\n");
    }

    shminfo();

    exit(0);
}