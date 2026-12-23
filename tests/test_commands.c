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
 puts("simulator command/scheduling tests passed (fake driver)");return 0;
}
