#include "tune_can.h"
#include <assert.h>
#include <stdio.h>
int main(void){uint8_t d[8];unsigned count[4]={0};
 for(unsigned i=0;i<200;i++){uint32_t id=tune_fixture(i,true,d);
 if(id==1536){count[0]++;assert(d[2]==0x0d&&d[3]==0xac&&d[6]==8&&d[7]==0x98);}
 else if(id==1538){count[1]++;assert(d[2]==5&&d[3]==0xdc);}
 else if(id==1539){count[2]++;assert(d[0]==0&&d[1]==250&&d[3]==142);}
 else {assert(id==1600);count[3]++;assert(d[0]==3&&d[1]==82&&d[3]==40&&d[4]==25);}}
 for(unsigned i=0;i<4;i++)assert(count[i]==50);
 for(unsigned i=0;i<150;i++)assert(tune_fixture(i,false,d)!=1600);
 assert(tune_fixture(UINT32_MAX,true,d)==1600);
 puts("profile tests passed");return 0;}
