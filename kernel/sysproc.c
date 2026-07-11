#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"
#include "vm.h"

uint64
sys_exit(void)
{
  int n;
  argint(0, &n);
  kexit(n);
  return 0;  // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_fork(void)
{
  return kfork();
}

uint64
sys_wait(void)
{
  uint64 p;
  argaddr(0, &p);
  return kwait(p);
}

uint64
sys_sbrk(void)
{
  uint64 addr;
  int t;
  int n;

  argint(0, &n);
  argint(1, &t);
  addr = myproc()->sz;

  if(t == SBRK_EAGER || n < 0) {
    if(growproc(n) < 0) {
      return -1;
    }
  } else {
    // Lazily allocate memory for this process: increase its memory
    // size but don't allocate memory. If the processes uses the
    // memory, vmfault() will allocate it.
    if(addr + n < addr)
      return -1;
    if(addr + n > TRAPFRAME)
      return -1;
    myproc()->sz += n;
  }
  return addr;
}

uint64
sys_pause(void)
{
  int n;
  uint ticks0;

  argint(0, &n);
  if(n < 0)
    n = 0;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(killed(myproc())){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

uint64
sys_kill(void)
{
  int pid;

  argint(0, &pid);
  return kkill(pid);
}

// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

uint64
sys_getppid(void)
{
  struct proc *p = myproc();

  if(p->parent != 0){
    return p->parent->pid;
  }
  return 1;
}

uint64
sys_getprocinfo(void){
  struct proc *p;
  int pid;
  char b = 0;

  extern struct proc proc[];

  argint(0, &pid);

  printf("\nProces sa pidom %d:\n", pid);
  printf("--------------------------------------------------------------\n");

  // Prolazimo kroz kompletan niz procesa (maksimalno NPROC, što je 64)
  for(p = proc; p < &proc[NPROC]; p++) {
    
    // Obavezno zaključavanje pre čitanja stanja procesa
    acquire(&p->lock); // mutex m.lock();
    
    if(p->state != UNUSED && p->pid==pid) {
      
      char *stanje;
      if(p->state == USED)         stanje = "USED";
      else if(p->state == SLEEPING) stanje = "SLEEPING";
      else if(p->state == RUNNABLE) stanje = "RUNNABLE";
      else if(p->state == RUNNING)  stanje = "RUNNING";
      else if(p->state == ZOMBIE)   stanje = "ZOMBIE";
      else                          stanje = "UNKNOWN";

      printf("pid: %d\tname: %s\tstate: %s\t\tstorage: %ld bajtova\n", p->pid, p->name, stanje, p->sz);
      b=1;
    }
    
    // Obavezno otključavanje na kraju svakog kruga petlje
    release(&p->lock);  // mutex m.unlock(); 
  }
  if(b == 0){
    printf("Nije pronadjen proces sa pidom: %d\n", pid);
  }
  
  printf("--------------------------------------------------------------\n\n");

  return 0;
}

uint64
sys_allprocinfo(void){
  struct proc* p;
  extern struct proc proc[];

  printf("-------------------------------------------------------------------\n\n");

  for(p = proc ; p < &proc[NPROC] ; p++){
    
    if(p->state != UNUSED){
      char *stanje;
      if(p->state == USED) stanje = "USED";
      else if(p->state == SLEEPING) stanje = "SLEEPING";
      else if(p->state == RUNNABLE) stanje = "RUNNABLE";
      else if(p->state == RUNNING)  stanje = "RUNNING";
      else if(p->state == ZOMBIE)   stanje = "ZOMBIE";
      else                          stanje = "UNKNOWN";

      printf("pid: %d\tname: %s\tstate: %s\t\tstorage: %ld bajtova\n", p->pid, p->name, stanje, p->sz);

    }
  }
  printf("\n-------------------------------------------------------------------\n\n");
  return 0;
}

uint64
sys_shminfo(void){
  struct shmpg *shm;
  extern struct shmpg shmpgs[];

  printf("\n-------------------------------------------------------------------\n\n");
  for(shm = shmpgs ; shm < &shmpgs[NSHM] ; shm++){
    if(shm->status == FREE){
      printf("key: %ld\tid: %d\tadresa:        %lx   broj prikacenih: %d\tstatus: FREE\n", shm->key, shm->shmid, shm->shmadr, shm->cbrp);
    }else if(shm->status == PICKED){
      printf("key: %ld\tid: %d\tadresa: %lx   broj prikacenih: %d\tstatus: PICKED\n", shm->key, shm->shmid, shm->shmadr, shm->cbrp);
    }
  }
  printf("\n-------------------------------------------------------------------\n");
  return 0;
}

uint64
sys_setmemlimit(void)
{
  struct proc *p = myproc();
  int limit = 0;

  argint(0, &limit);
  printf("Limit je postavljen na: %d bajta\n", limit);

  p->memory_limit = limit;

  return 0;
}

uint64
sys_prosiri_procmem(void){
  int ppidi = -1;
  int prosirenjei = -1;
  argint(0, &ppidi);
  argint(1, &prosirenjei);

  uint64 ppid = (uint64)ppidi;
  uint64 prosirenje = (uint64)prosirenjei;

  if(ppid == -1 || prosirenje == -1){  // nije lepo iscitao argumente
    return -1;
  }

  struct proc *p;
  extern struct proc proc[];
  extern uint64 uvmalloc(pagetable_t, uint64, uint64, int);

  for( p = proc ; p<&proc[NPROC] ; p++ ){
    acquire(&p->lock);

    if(p->pid == ppid && p->state != UNUSED){
      uint64 starav = p->sz;
      uint64 novav = starav + prosirenje;

      if(uvmalloc(p->pagetable, starav, novav, PTE_W | PTE_R | PTE_U) == 0){
        release(&p->lock);
        return -1;
      }

      p->sz = novav;

      release(&p->lock);
      return 0;
    }
    release(&p->lock);
  }  
  return -1; // mije naisao na zeljeni pid
}

uint64
sys_shmget(void) {
  int key = -1;

  argint(0, &key);
  
  extern struct spinlock shm_lock;
  acquire(&shm_lock);

  if(key == -1){
    release(&shm_lock);
    return -1;
  }

  struct shmpg *shm;
  extern struct shmpg shmpgs[];


  for(shm = shmpgs ; shm < &shmpgs[NSHM] ; shm++){
    if(shm->key == key && shm->status == PICKED){
      release(&shm_lock);
      return shm->shmid;
    }
  }
  for(shm = shmpgs ; shm < &shmpgs[NSHM] ; shm++){
      if(shm->status == FREE){
        void *adrptr = kalloc();
        if(adrptr == 0){
          release(&shm_lock);
          return -1;
        }
        memset(adrptr, 0, PGSIZE);
        shm->key = key;
        shm->status = PICKED;
        shm->shmadr = (uint64)adrptr;

        release(&shm_lock);
        return shm->shmid;
      }
    }
  release(&shm_lock);
  return -1;
}

uint64
sys_shmctl(void) {
  return 0;
}

uint64
sys_shmat(void)  {
  int shmid = -1;
  argint(0, &shmid);

  extern struct shmpg shmpgs[];
  extern struct spinlock shm_lock;

  acquire(&shm_lock);

  if(shmid == -1){
    printf("Greska kod uzimanja argumenta u shmat\n");
    release(&shm_lock);
    return -1;
  }
  struct proc *p;
  p = myproc();
  
  struct shmpg* shm = &shmpgs[shmid-1];

  if(shm->status == FREE){
    printf("Pokusavate da upisete nesto na nealociranu memoriju\n");
    return -1;
  }
  
  uint64 virtadr = SHMVA;   // virtualna adresa (SHMVA = 0x40000000 - 64MB) memoriska lokacija na koju ce da se namapira shm
  
  if(mappages(p->pagetable, virtadr, PGSIZE, (uint64)shm->shmadr, PTE_W | PTE_R | PTE_U) < 0){
    printf("neuspesno mapiranje stranica deljenje memorije\n");
    release(&shm_lock);
    return -1;
  }
  shm->cbrp++;

  release(&shm_lock);
  return virtadr;

  // --posto imamo shmid koji ogovaraju perfekto indeksima u tabeli delnjene memorije onda mozemo direktno pristupit bez linearnog pretrazivanja --
  // for(shm = shmpgs ; shm < &shmpgs[NSHM] ; shm++){
  //   if(shm->shmid == shmid && shm->status == PICKED){
  //       if(mappages(p->pagetable, virtadr, PGSIZE, shm->shmadr, PTE_W|PTE_R|PTE_U) < 0){
  //         printf("neuspesno mapiranje stranica deljenje memorije\n");
  //         release(&shm_lock);
  //         return -1;
  //      }
  //      p->sz += PGSIZE;
  //      shm->cbrp++;
  //
  //      release(&shm_lock);
  //      return virtadr;
  //   }
  // }

}

uint64
sys_shmdt(void)  {
  uint64 addr = 0;
  argaddr(0, &addr);

  extern struct spinlock shm_lock;
  acquire(&shm_lock);

  if(addr == 0){
    printf("Nije lepo iscitan argument shmdta\n");
    release(&shm_lock);
    return -1;
  }

  struct proc* p;
  p = myproc();

  struct shmpg* shm;
  extern struct shmpg shmpgs[];

  pte_t *pte = walk(p->pagetable, addr, 0);    //walk "seta kroz tabelu stranica" i trazi memorisku adresu namapiranu na SHMVA i flag 0 joj kaze da vrati samo pokazivac flag 1 govori da je alocira - kalloc()
  // pokazivac pte ima informacije o fizickoj adresi na kojoj je nasa deljena memorija i flagove dozvole
  // pte = ppn + flags
  // /64/  /54/  /10/     
  if (pte && (*pte & PTE_V)) {
    uint64 fizadr = PTE2PA(*pte);  //  odseca flagove zastite i daje nam cistu fizicku adresu u ramu
    uvmunmap(p->pagetable, addr, 1, 0);
          
    for(shm = shmpgs ; shm < &shmpgs[NSHM] ; shm++){
      if(shm->status == PICKED && shm->shmadr == fizadr){   // prodji kroz sve provese i pitaj da li je cbrp 0 i da li je PICKED ako jeste oslobodi memoriju
        if(shm->cbrp > 0){
          shm->cbrp--;
        }
        release(&shm_lock);
        return 0;
      }
    }
  }
  
  printf("Neuspesno trazenje date memorisk adrese u shmdt\n");
  release(&shm_lock);
  return -1;
}

uint64
sys_shmcls(void){
  int key = -1;

  extern struct spinlock shm_lock;
  extern struct shmpg shmpgs[];
  
  acquire(&shm_lock);

  argint(0, &key);
  if(key == -1){
    printf("pogresno citanje argumenta u shmcls\n");
    release(&shm_lock);
    return -1;
  }
  struct shmpg* shm;
  for(shm = shmpgs ; shm < &shmpgs[NSHM] ; shm++){
    if(shm->status == PICKED && shm->key == key && shm->cbrp == 0){
      shm->status = FREE;
      shm->key = 0;
      kfree((void*)shm->shmadr);
      shm->shmadr = 0;
      release(&shm_lock);
      return 0;
    }
  }
  printf("neuspesno trazenje i oslobadjanje stranice u shmpg\n");
  release(&shm_lock);
  return -1;
}

