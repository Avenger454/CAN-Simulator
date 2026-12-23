#pragma once
#include "tune_can.h"
/* Synthetic MS3-only fixtures, not engine or transmission physics. Integer
 * wire units keep the encoder deterministic and avoid floating-point timing. */
typedef enum { DRIVE_IGNITION,DRIVE_COLD_START,DRIVE_IDLE,DRIVE_CRUISE,
 DRIVE_ACCEL,DRIVE_SHIFT,DRIVE_FAULT,DRIVE_DROPOUT,DRIVE_SCENARIO_COUNT } drive_scenario_t;
static const char *const drive_names[]={"ignition","cold-start","idle","cruise","accel","shift","fault","dropout"};
typedef struct {
 uint16_t seconds,pw,rpm,vss;
 int16_t baro,map,mat,clt,tps,batt,advance,generic1,fuel,deadtime;
 uint8_t afr,target,squirt,engine;
} drive_sample_t;
static inline drive_sample_t drive_sample(drive_scenario_t scenario,uint64_t ms){
 drive_sample_t s={.seconds=(uint16_t)(ms/1000u),.pw=1800,.rpm=850,.vss=0,
 .baro=1013,.map=400,.mat=850,.clt=1850,.tps=30,.batt=142,
 .advance=140,.generic1=435,.fuel=3000,.deadtime=900,.afr=147,.target=147,
 .squirt=0,.engine=1};
 switch(scenario){
 case DRIVE_IGNITION:s.rpm=0;s.pw=0;s.map=s.baro;s.batt=125;s.afr=0;s.advance=0;s.engine=0;break;
 case DRIVE_COLD_START:{
  unsigned t=ms>60000u?60000u:(unsigned)ms;
  s.clt=(int16_t)(400+1450*t/60000u);s.rpm=(uint16_t)(1400-550*t/60000u);
  s.pw=(uint16_t)(4200-2400*t/60000u);s.afr=(uint8_t)(125+22*t/60000u);s.target=s.afr;
  break;
 }
 case DRIVE_CRUISE:case DRIVE_DROPOUT:s.rpm=2200;s.vss=291;s.pw=3500;s.map=700;s.tps=250;s.advance=320;break;
 case DRIVE_ACCEL:{
  unsigned t=ms>12000u?12000u:(unsigned)ms;
  s.rpm=(uint16_t)(2000+3800*t/12000u);s.vss=(uint16_t)(130+290*t/12000u);
  s.pw=(uint16_t)(3000+7000*t/12000u);s.map=(int16_t)(700+1200*t/12000u);
  s.tps=(int16_t)(250+750*t/12000u);s.advance=(int16_t)(300-120*t/12000u);s.afr=118;s.target=118;break;
 }
 case DRIVE_SHIFT:{
  unsigned t=(unsigned)(ms%3000u);s.vss=(uint16_t)(180+120*(ms>12000u?12000u:(unsigned)ms)/12000u);
  s.rpm=(uint16_t)(t<2600u?3000+2000*t/2600u:3000);s.pw=t<2600u?6500:2400;
  s.map=t<2600u?1600:650;s.tps=700;s.advance=t<2600u?220:100;s.afr=120;s.target=120;break;
 }
 case DRIVE_FAULT:s.clt=2450;s.fuel=1200;s.generic1=174;s.batt=110;s.afr=165;break;
 default:break;
 }
 return s;
}
static inline bool drive_frame(drive_scenario_t scenario,unsigned slot,uint64_t ms,
 const drive_sample_t *s,uint32_t *id,uint8_t d[8]){
 static const unsigned groups[TUNE_DRIVE_SLOTS]={0,1,2,3,13,31,42,53,59};
 if(slot>=TUNE_DRIVE_SLOTS)return false;
 unsigned g=groups[slot];
 if(scenario==DRIVE_DROPOUT&&g==31&&ms>=3000u)return false;
 memset(d,0,8);*id=TUNE_MS3_ID(g);
 switch(g){
 case 0:tune_put16(d,s->seconds);tune_put16(d+2,s->pw);tune_put16(d+4,s->pw);tune_put16(d+6,s->rpm);break;
 case 1:tune_put16(d,(uint16_t)s->advance);d[2]=s->squirt;d[3]=s->engine;d[4]=s->target;d[5]=s->target;break;
 case 2:tune_put16(d,(uint16_t)s->baro);tune_put16(d+2,(uint16_t)s->map);tune_put16(d+4,(uint16_t)s->mat);tune_put16(d+6,(uint16_t)s->clt);break;
 case 3:tune_put16(d,(uint16_t)s->tps);tune_put16(d+2,(uint16_t)s->batt);/* deprecated AFR deliberately zero */break;
 case 13:tune_put16(d,(uint16_t)s->generic1);break;
 case 31:d[0]=s->afr;break;
 case 42:tune_put16(d,s->vss);break;
 case 53:tune_put16(d,(uint16_t)s->fuel);break;
 case 59:tune_put16(d+6,(uint16_t)s->deadtime);break;
 }
 return true;
}
