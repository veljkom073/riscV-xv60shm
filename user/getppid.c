#include "kernel/types.h"
#include "user/user.h"

int main(void){
    int ppid = getppid();
    printf("Pid trenutnog procesa je: %d\n", getpid());
    printf("Pid roditeljskog procesa je %d\n", ppid);

    exit(0);
}