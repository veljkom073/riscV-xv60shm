#include "kernel/types.h"
#include "user/user.h"

// Rucno govorimo kompajleru da sleep postoji i da prima jedan ceo broj
int sleep(int); 

int
main(void)
{
    int pid = fork();

    if(pid < 0){
        printf("greska prilikom forkovanja");
        exit(1);
    }
    if(pid > 0){
        exit(0);
    }

    printf("Stalni proces (PID: %d) je pokrenut i spava (demonizovan)\n", getpid());

  while(1) {
    pause(100);
  }

  exit(0);
}