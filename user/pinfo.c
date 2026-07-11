#include "kernel/types.h"
#include "user/user.h"
#include <stddef.h>


int main(int argc, char* argv[]){
    if (argc < 2)
    {
        allprocinfo();
        exit(0);
    }
    int ret_pid = atoi(argv[1]);

    getprocinfo(ret_pid);
    exit(0);
}