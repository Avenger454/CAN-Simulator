/* Compile the real command/scheduling code against an explicit fake driver. */
#include "../main/main.c"
int main(void){
 assert(!running&&!pending&&profile==0);ready=setup(500)==ESP_OK;assert(installs==1);
 command("profile ms3");command("rate 150");command("count 3");assert(running&&remaining==3);
 command("profile tunes-raw");assert(profile==1); /* must reject while running */
 for(unsigned i=0;i<3;i++){
 clock_us+=10000;service_can();assert(last_tx.identifier==(i==0?1536u:i==1?1538u:1539u));assert(!last_tx.extd&&!last_tx.rtr&&pending);
 test_alert=TWAI_ALERT_TX_SUCCESS;
 }
 assert(!running&&pending);command("profile bench");assert(profile==1);
 service_can();assert(!pending&&success==3);command("profile tunes-raw");assert(profile==2);
 command("reset");command("rate 200");command("count 4");
 for(unsigned i=0;i<4;i++){clock_us+=10000;service_can();test_alert=TWAI_ALERT_TX_SUCCESS;}
 assert(last_tx.identifier==1600);service_can();assert(!running&&!pending);
 command("profile bench");command("mode mixed");command("reset");command("count 2");
 clock_us+=10000;service_can();assert(last_tx.identifier==0x321&&!last_tx.extd&&last_tx.data[4]==0xA5);
 test_alert=TWAI_ALERT_TX_SUCCESS;clock_us+=200000;service_can();assert(last_tx.identifier==0x18FF0321&&last_tx.extd&&last_tx.data[0]==1);
 command("stop");test_alert=TWAI_ALERT_TX_SUCCESS;service_can();assert(!running&&!pending);
 command("profile invalid");assert(profile==0);command("count 0");assert(!running);
 command("scenario accel");assert(scenario==DRIVE_IDLE);
 command("profile drive");command("scenario dropout");assert(profile==3&&scenario==DRIVE_DROPOUT);
 command("reset");command("rate 180");command("count 40");
 command("scenario fault");assert(scenario==DRIVE_DROPOUT);
 unsigned guard=0,afr_count=0;uint32_t previous=0;
 while(running||pending){
  assert(++guard<100);clock_us+=200000;
  service_can();
  if(pending){assert(!last_tx.extd&&!last_tx.rtr&&last_tx.identifier!=1600);
   if(last_tx.identifier==1567)afr_count++;
   test_alert=TWAI_ALERT_TX_SUCCESS;
  }
  assert(seq>=previous);previous=seq;
 }
 assert(attempts==40&&submitted==40&&success==40&&seq==40&&suppressed>0&&afr_count>0);
 command("scenario ignition");command("count 1");clock_us+=10000;service_can();
 assert(last_tx.identifier==1536&&tune_u16(last_tx.data+6)==0);
 command("scenario idle");assert(scenario==DRIVE_IGNITION);
 test_alert=TWAI_ALERT_TX_SUCCESS;service_can();assert(!pending);
 command("profile bench");assert(profile==0&&seq==0);
 command("profile dash");command("scenario cruise");command("bitrate 250");command("count 1");assert(!running);
 command("bitrate 500");command("rate 30");command("reset");command("count 6");
 for(unsigned i=0;i<6;i++){
  clock_us+=100000;service_can();assert(last_tx.identifier==(i<4?0x500u:i==4?0x501u:0x502u));
  assert(last_tx.data[0]==1&&last_tx.data[6]==(i<4?i:0)&&!last_tx.extd&&!last_tx.rtr);
  test_alert=TWAI_ALERT_TX_SUCCESS;
 }
 service_can();assert(!running&&!pending&&success==6);
 puts("simulator command/scheduling tests passed (fake driver)");return 0;
}
