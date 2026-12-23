#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <assert.h>
#include <stddef.h>
typedef int esp_err_t;
#define ESP_OK 0
#define ESP_ERR_INVALID_ARG 1
#define ESP_ERROR_CHECK(x) assert((x)==ESP_OK)
static inline const char *esp_err_to_name(esp_err_t e){(void)e;return "stub";}
typedef struct {int tx_queue_len,rx_queue_len;uint32_t alerts_enabled;} twai_general_config_t;
typedef struct {int unused;} twai_timing_config_t;
typedef struct {int unused;} twai_filter_config_t;
typedef struct {unsigned extd,rtr,ss;uint32_t identifier;uint8_t data_length_code,data[8];} twai_message_t;
typedef struct {int state;uint32_t tx_error_counter,rx_error_counter,bus_error_count;} twai_status_info_t;
#define TWAI_MODE_NO_ACK 1
#define TWAI_GENERAL_CONFIG_DEFAULT(a,b,c) ((twai_general_config_t){0})
#define TWAI_TIMING_CONFIG_125KBITS() {0}
#define TWAI_TIMING_CONFIG_250KBITS() {0}
#define TWAI_TIMING_CONFIG_500KBITS() {0}
#define TWAI_TIMING_CONFIG_1MBITS() {0}
#define TWAI_FILTER_CONFIG_ACCEPT_ALL() {0}
#define TWAI_ALERT_TX_SUCCESS 1
#define TWAI_ALERT_TX_FAILED 2
#define TWAI_ALERT_BUS_ERROR 4
#define TWAI_ALERT_BUS_OFF 8
static twai_message_t last_tx;
static int64_t clock_us;
static uint32_t test_alert;
static unsigned installs;
static inline int twai_driver_install(const twai_general_config_t *g,const twai_timing_config_t *t,const twai_filter_config_t *f){(void)t;(void)f;assert(g->tx_queue_len==0);installs++;return 0;}
static inline int twai_start(void){return 0;}
static inline int twai_stop(void){return 0;}
static inline int twai_driver_uninstall(void){return 0;}
static inline int twai_get_status_info(twai_status_info_t *s){*s=(twai_status_info_t){0};return 0;}
static inline int twai_read_alerts(uint32_t *a,int wait){(void)wait;*a=test_alert;test_alert=0;return 0;}
static inline int twai_receive(twai_message_t *m,int wait){(void)m;(void)wait;return 1;}
static inline int twai_transmit(const twai_message_t *m,int wait){(void)wait;last_tx=*m;assert(m->ss);return 0;}
static inline int64_t esp_timer_get_time(void){return clock_us;}
typedef struct {int tx_buffer_size,rx_buffer_size;} usb_serial_jtag_driver_config_t;
static inline int usb_serial_jtag_read_bytes(void *b,int n,int wait){(void)b;(void)n;(void)wait;return 0;}
static inline int usb_serial_jtag_driver_install(const usb_serial_jtag_driver_config_t *c){(void)c;return 0;}
static inline void usb_serial_jtag_vfs_use_driver(void){}
static inline void vTaskDelay(int n){(void)n;}
typedef struct {const char *version;} esp_app_desc_t;
static inline const esp_app_desc_t *esp_app_get_description(void){static const esp_app_desc_t d={"0.8.1"};return &d;}
