#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include "driver/twai.h"
#include "driver/usb_serial_jtag.h"
#include "driver/usb_serial_jtag_vfs.h"
#include "esp_timer.h"
#include "esp_app_desc.h"
#include "tune_can.h"
#include "drive_profile.h"
#include "dash_profile.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

typedef enum { STD, EXT, MIXED, RTR } format_t;
static format_t format=STD;
static unsigned profile; /* 0 bench, 1 ms3, 2 tunes-raw, 3 drive, 4 dash */
static const char *profiles[]={"bench","ms3","tunes-raw","drive","dash"};
static const char *names[]={"std","ext","mixed","rtr"};
static unsigned bitrate=500,rate=10;
static bool ready,running,finite,pending;
static uint32_t remaining,seq;
static uint64_t attempts,submitted,success,failed,rejected;
static int64_t due,drive_start;
static drive_scenario_t scenario=DRIVE_IDLE;
static unsigned drive_slot;
static uint64_t drive_cycle_ms,suppressed;
static drive_sample_t drive_snapshot;
static uint8_t dash_sequences[DASH_KIND_COUNT];
static esp_err_t setup(unsigned b){
 twai_general_config_t g=TWAI_GENERAL_CONFIG_DEFAULT(4,5,TWAI_MODE_NO_ACK);
 g.tx_queue_len=0;g.rx_queue_len=16;
 g.alerts_enabled=TWAI_ALERT_TX_SUCCESS|TWAI_ALERT_TX_FAILED|TWAI_ALERT_BUS_ERROR|TWAI_ALERT_BUS_OFF;
 twai_timing_config_t t;
 switch(b){
 case 125:t=(twai_timing_config_t)TWAI_TIMING_CONFIG_125KBITS();break;
 case 250:t=(twai_timing_config_t)TWAI_TIMING_CONFIG_250KBITS();break;
 case 500:t=(twai_timing_config_t)TWAI_TIMING_CONFIG_500KBITS();break;
 case 1000:t=(twai_timing_config_t)TWAI_TIMING_CONFIG_1MBITS();break;
 default:return ESP_ERR_INVALID_ARG;
 }
 twai_filter_config_t f=TWAI_FILTER_CONFIG_ACCEPT_ALL();
 esp_err_t e=twai_driver_install(&g,&t,&f);
 if(e!=ESP_OK)return e;
 e=twai_start();
 if(e!=ESP_OK)twai_driver_uninstall();
 return e;
}
static void status(void){
 printf("V%s profile=%s ready=%d running=%d pending=%d bitrate=%u rate=%u mode=%s finite=%d remaining=%lu seq=%lu attempts=%llu submitted=%llu tx_ok=%llu tx_failed=%llu rejected=%llu\n",esp_app_get_description()->version,profiles[profile],ready,running,pending,bitrate,rate,profile?"std-data":names[format],finite,(unsigned long)remaining,(unsigned long)seq,(unsigned long long)attempts,(unsigned long long)submitted,(unsigned long long)success,(unsigned long long)failed,(unsigned long long)rejected);
 if(profile==3||profile==4)printf("scenario=%s slot=%u suppressed=%llu (rate=total slot opportunities/s)\n",drive_names[scenario],drive_slot,(unsigned long long)suppressed);
 twai_status_info_t s;
 if(ready&&twai_get_status_info(&s)==ESP_OK)printf("state=%d TEC=%lu REC=%lu bus_errors=%lu\n",(int)s.state,(unsigned long)s.tx_error_counter,(unsigned long)s.rx_error_counter,(unsigned long)s.bus_error_count);
}
static bool number(const char *p,unsigned long *v){
 if(!*p)return false;
 for(const char *q=p;*q;q++)if(*q<'0'||*q>'9')return false;
 errno=0;char *end;*v=strtoul(p,&end,10);return !errno&&!*end;
}
static void command(const char *s){
 unsigned long n;
 if(!strcmp(s,"help")){puts("help | version | status | start | stop | bitrate 125/250/500/1000 | rate 1..1000 | mode std/ext/mixed/rtr | count 1..1000000 | profile bench/ms3/tunes-raw/drive/dash | scenario ignition/cold-start/idle/cruise/accel/shift/fault/dropout | reset");return;}
 if(!strcmp(s,"version")){printf("V%s\n",esp_app_get_description()->version);return;}
 if(!strcmp(s,"status")){status();return;}
 if(!strcmp(s,"stop")){running=false;puts("OK stopped; pending frame may complete");return;}
 if(running||pending){puts("ERR stop and wait for pending TX first");return;}
 if(!strcmp(s,"start")||!strncmp(s,"count ",6)){
  if(!ready){puts("ERR CAN unavailable");return;}
  if(profile==4&&bitrate!=DASH_CAN_RATE){puts("ERR dash profile requires bitrate 500 and isolated bus");return;}
  finite=strcmp(s,"start")!=0;
  if(finite&&(!number(s+6,&n)||n<1||n>1000000)){puts("ERR count range");return;}
  remaining=finite?(uint32_t)n:0;due=esp_timer_get_time();drive_start=due;drive_slot=0;drive_cycle_ms=0;memset(dash_sequences,0,sizeof(dash_sequences));running=true;puts("OK started");return;
 }
 if(!strncmp(s,"bitrate ",8)){
  if(!number(s+8,&n)||(n!=125&&n!=250&&n!=500&&n!=1000)){puts("ERR bitrate");return;}
  if(ready){esp_err_t e=twai_stop();if(e!=ESP_OK){printf("ERR stop %s\n",esp_err_to_name(e));return;}e=twai_driver_uninstall();if(e!=ESP_OK){ready=false;printf("ERR uninstall %s; reboot\n",esp_err_to_name(e));return;}}
  ready=false;esp_err_t e=setup((unsigned)n);ready=e==ESP_OK;
  if(ready)bitrate=(unsigned)n;
  printf("bitrate setup: %s\n",esp_err_to_name(e));return;
 }
 if(!strncmp(s,"profile ",8)){for(unsigned i=0;i<sizeof(profiles)/sizeof(profiles[0]);i++)if(!strcmp(s+8,profiles[i])){profile=i;seq=0;puts("OK profile; sequence reset; rate is TOTAL slots/s; no hardware started");return;}puts("ERR profile bench/ms3/tunes-raw/drive/dash");return;}
 if(!strncmp(s,"scenario ",9)){
  if(profile!=3&&profile!=4){puts("ERR choose profile drive or dash first");return;}
  for(unsigned i=0;i<DRIVE_SCENARIO_COUNT;i++)if(!strcmp(s+9,drive_names[i])){
   scenario=(drive_scenario_t)i;puts("OK scenario; starts at t=0 on next run");return;
  }
  puts("ERR unknown scenario; type help");return;
 }
 if(!strncmp(s,"rate ",5)){if(!number(s+5,&n)||n<1||n>1000){puts("ERR rate range");return;}rate=(unsigned)n;puts("OK rate");return;}
 if(!strncmp(s,"mode ",5)){for(unsigned i=0;i<4;i++)if(!strcmp(s+5,names[i])){format=(format_t)i;puts("OK mode");return;}puts("ERR mode");return;}
 if(!strcmp(s,"reset")){attempts=submitted=success=failed=rejected=suppressed=0;seq=0;remaining=0;finite=false;puts("OK application counters reset");return;}
 puts("ERR unknown command");
}
static void console_poll(void){
 static char line[96];static unsigned len;static bool overflow;
 uint8_t c;
 for(unsigned i=0;i<64&&usb_serial_jtag_read_bytes(&c,1,0)>0;i++){
  if(c=='\r'||c=='\n'){if(overflow)puts("ERR line too long");else if(len){line[len]=0;command(line);}len=0;overflow=false;}
  else if(c==8||c==127){if(len&&!overflow)len--;}
  else if(c>=32&&c<127){if(len<sizeof(line)-1&&!overflow)line[len++]=(char)c;else overflow=true;}
 }
}
static void service_can(void){
 if(!ready)return;
 uint32_t a=0;
 if(twai_read_alerts(&a,0)==ESP_OK){
  if(a&TWAI_ALERT_TX_SUCCESS){success++;pending=false;}
  if(a&TWAI_ALERT_TX_FAILED){failed++;pending=false;}
  if(a&TWAI_ALERT_BUS_OFF){running=false;pending=false;puts("ERR bus off; reboot simulator");}
 }
 twai_message_t rx;
 for(unsigned i=0;i<16&&twai_receive(&rx,0)==ESP_OK;i++){}
 int64_t now=esp_timer_get_time();
 if(!running||pending||now<due)return;
 twai_message_t m={0};
 m.extd=format==EXT||(format==MIXED&&(seq&1));
 m.rtr=format==RTR;m.ss=1;m.identifier=m.extd?0x18FF0321:0x321;m.data_length_code=8;
 for(unsigned i=0;i<4;i++)m.data[i]=(uint8_t)(seq>>(8*i));
 m.data[4]=0xA5;m.data[5]=0x5A;m.data[6]=0xC3;m.data[7]=0x3C;
 if(profile==4){
  m.extd=0;m.rtr=0;
  dash_kind_t kind=drive_slot<4?DASH_DYNAMICS:drive_slot==4?DASH_TRIP_A:DASH_ODOMETER;
  uint32_t id=0;
  bool emit=dashboard_fixture(scenario,drive_slot,(uint64_t)(now-drive_start)/1000u,dash_sequences[kind],&id,m.data);
  drive_slot=(drive_slot+1u)%DASH_PROFILE_SLOTS;
  if(!emit){suppressed++;due=now+1000000/rate;return;}
  dash_sequences[kind]++;m.identifier=id;
 }else if(profile==3){
  m.extd=0;m.rtr=0;
  if(drive_slot==0){drive_cycle_ms=(uint64_t)(now-drive_start)/1000u;drive_snapshot=drive_sample(scenario,drive_cycle_ms);}
  uint32_t id=0;
  bool emit=drive_frame(scenario,drive_slot,drive_cycle_ms,&drive_snapshot,&id,m.data);
  drive_slot=(drive_slot+1u)%TUNE_DRIVE_SLOTS;
  if(!emit){suppressed++;due=now+1000000/rate;return;}
  m.identifier=id;
 }else if(profile){m.extd=0;m.rtr=0;m.identifier=tune_fixture(seq,profile==2,m.data);}
 attempts++;seq++;
 if(twai_transmit(&m,0)==ESP_OK){submitted++;pending=true;}else rejected++;
 due=now+1000000/rate;
 if(finite&&--remaining==0){running=false;puts("OK finite run submitted; check status after final TX");}
}
void app_main(void){
 usb_serial_jtag_driver_config_t usb={.tx_buffer_size=1024,.rx_buffer_size=1024};
 ESP_ERROR_CHECK(usb_serial_jtag_driver_install(&usb));
 usb_serial_jtag_vfs_use_driver();
 esp_err_t e=setup(bitrate);ready=e==ESP_OK;
 printf("CAN-Simulator V%s TX=4 RX=5 no-ack stopped: %s\n",esp_app_get_description()->version,esp_err_to_name(e));
 puts("Type help");
 while(1){console_poll();service_can();vTaskDelay(1);}
}
