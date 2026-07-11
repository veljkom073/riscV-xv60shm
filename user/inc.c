#include "kernel/types.h"
#include "user/user.h"

int main(int argc, char *argv[]){
    char bafer[32];
    int i=0;

    while (i < sizeof(bafer) -1){
        char c;
        if(read(0, &c, 1) <= 0){
            break;
        }
        if(c == '\n' || c == '\r'){
            break;
        }
        bafer[i++] = c;
    }
    bafer[i] = '\0';

    int br = atoi(bafer);
    printf("%d\n",br+1);

    exit(0);
}