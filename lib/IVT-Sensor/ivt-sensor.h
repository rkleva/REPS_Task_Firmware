#ifndef IVT_SENSOR_H
#define IVT_SENSOR_H

#include <stdint.h>
#include <string.h>
#include "driver/twai.h"
#define HOST_CAN_ID    0x411
#define DEVICE_CAN_ID  0x511

/* --- Command byte definitions --- */
#define CMD_STOP         0x34
#define CMD_SET_CONFIG   0x22   // Note 1: actual value may be 0x22
#define CMD_STORE        0x32
#define CMD_START        0x34

/* --- Result index --- */
#define RESULT_I         0x20   // Result I
#define RESULT_U1         0x21   // Result U1   
#define RESULT_U2         0x22   // Result U2
#define RESULT_U3         0x23   // Result U3
#define RESULT_T         0x24   // Result T
#define RESULT_W         0x25   // Result W
#define RESULT_As         0x26   // Result As
#define RESULT_Wh         0x27   // Result Wh

/* --- Interval (60 ms = 0x3C) --- */
#define INTERVAL_60MS    0x3C

/* --- Startup time  --- */
#define STARTUP_TIME_MS   500






void initialize_IVT_Sensor();
uint64_t convert_data_to_Wh(twai_message_t *msg);
#endif // IVT_SENSOR_H