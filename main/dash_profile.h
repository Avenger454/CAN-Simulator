#pragma once
#include "dash_can.h"
#include "drive_profile.h"
/* Four dynamics, trip, odo opportunities per cycle. Rate 30 => target
 * 20 dynamics and 5 each distance/s. Dropout cycles 12 seconds. */
#define DASH_PROFILE_SLOTS 6u
static inline bool dashboard_fixture(drive_scenario_t scenario,unsigned slot,uint64_t ms,
 uint8_t seq,uint32_t *id,uint8_t data[8]){
 if(slot>=DASH_PROFILE_SLOTS)return false;
 dash_kind_t kind=slot<4?DASH_DYNAMICS:slot==4?DASH_TRIP_A:DASH_ODOMETER;
 unsigned phase=(unsigned)(ms%12000u);
 if(scenario==DRIVE_DROPOUT&&kind==DASH_DYNAMICS&&phase>=6000&&phase<9000)return false;
 dash_values_t v={.kind=kind,.flags=DASH_FLAG_BENCH|DASH_VALID_FIRST,.seq=seq};
 if(kind==DASH_DYNAMICS){
  drive_sample_t s=drive_sample(scenario,ms);
  v.flags|=DASH_VALID_SECOND;
  v.speed=(uint16_t)(((uint32_t)s.vss*223694u+50000u)/100000u);
  int32_t p=(s.map-s.baro)*145038;
  v.pressure=(p+(p<0?-50000:50000))/100000;
  if(scenario==DRIVE_DROPOUT&&phase>=3000&&phase<6000){v.flags&=(uint8_t)~DASH_VALID_FIRST;v.speed=0;}
 }else v.distance=kind==DASH_TRIP_A?1234u:45320u;
 return dash_encode(&v,id,data);
}
