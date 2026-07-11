#include "kernel/types.h"
#include "user/user.h"

int main(int argc, char* argv[]){
    if(argc <= 2){
       printf("error: testmem <int,int>\n");
       exit(1);
    }

    int prosirenje = 0;
    int ppid = 0;
    if(argc > 2){
        prosirenje = atoi(argv[2]);
        ppid = atoi(argv[1]);
    }
    printf("Trazi se prosirenje procesa %d od: %d\n", ppid, prosirenje);

    //setmemlimit(0);
    //setmemlimit(24576); // 24 kB

    int t = prosiri_procmem(ppid, prosirenje);
    

    if(t == -1){
        printf("error: Ne mozete da prosirite izvan limita\n");
    } else{
        printf("success: uspesno prosirena memorija procesa\n");
    }

    exit(0);
}