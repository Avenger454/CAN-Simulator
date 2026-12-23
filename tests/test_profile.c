#include "tune_can.h"
#include "drive_profile.h"
#include "dash_profile.h"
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
 const uint32_t ids[]={1536,1537,1538,1539,1549,1567,1578,1589,1595};
 for(unsigned sc=0;sc<DRIVE_SCENARIO_COUNT;sc++){
  for(unsigned time=0;time<=60000;time+=1000){
   drive_sample_t sample=drive_sample((drive_scenario_t)sc,time);
   for(unsigned slot=0;slot<TUNE_DRIVE_SLOTS;slot++){
    uint32_t id=0;bool emit=drive_frame((drive_scenario_t)sc,slot,time,&sample,&id,d);
    if(sc==DRIVE_DROPOUT&&slot==5&&time>=3000){assert(!emit);continue;}
    assert(emit&&id==ids[slot]&&id!=1600);
    if(sc==DRIVE_IGNITION&&slot==0)assert(tune_u16(d+2)==0&&tune_u16(d+6)==0);
    if(sc==DRIVE_CRUISE&&slot==6)assert(d[0]==1&&d[1]==0x23);
    if(sc==DRIVE_FAULT&&slot==7)assert(tune_i16(d)==1200);
    if(slot==3)assert(tune_u16(d+4)==0&&tune_u16(d+6)==0);
    if(slot==8)assert(d[6]==3&&d[7]==0x84);
   }
  }
 }
 assert(drive_sample(DRIVE_ACCEL,0).rpm==2000&&drive_sample(DRIVE_ACCEL,12000).rpm==5800);
 assert(drive_sample(DRIVE_ACCEL,12001).rpm==5800);
 assert(drive_sample(DRIVE_COLD_START,0).clt==400&&drive_sample(DRIVE_COLD_START,60000).clt==1850);
 assert(drive_sample(DRIVE_SHIFT,2600).rpm<drive_sample(DRIVE_SHIFT,2599).rpm);
 assert(drive_sample(DRIVE_IDLE,65536000).seconds==0);
 uint32_t id;dash_values_t v;
 assert(dashboard_fixture(DRIVE_CRUISE,0,0,0,&id,d)&&id==0x500&&dash_decode(id,false,false,8,d,&v));
 assert(v.speed==651&&v.pressure==-454&&v.flags==0x83);
 assert(dashboard_fixture(DRIVE_CRUISE,4,0,0,&id,d)&&id==0x501&&dash_decode(id,false,false,8,d,&v)&&v.distance==1234);
 assert(dashboard_fixture(DRIVE_CRUISE,5,0,0,&id,d)&&id==0x502&&dash_decode(id,false,false,8,d,&v)&&v.distance==45320);
 assert(dashboard_fixture(DRIVE_DROPOUT,0,3000,1,&id,d)&&dash_decode(id,false,false,8,d,&v)&&v.flags==0x82&&v.speed==0);
 assert(!dashboard_fixture(DRIVE_DROPOUT,0,6000,2,&id,d));
 assert(dashboard_fixture(DRIVE_DROPOUT,0,9000,2,&id,d)&&dash_decode(id,false,false,8,d,&v)&&v.flags==0x83);
 for(unsigned n=0;n<DRIVE_SCENARIO_COUNT;n++)for(unsigned slot=0;slot<DASH_PROFILE_SLOTS;slot++)
  assert(dashboard_fixture((drive_scenario_t)n,slot,0,0,&id,d)&&id>=0x500&&id<=0x502);
 puts("profile tests passed");return 0;}
