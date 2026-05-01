#include "ivt-sensor.h"
#include "can_frame.h"
#include "driver/twai.h"
#include "Arduino.h"
twai_message_t command_STOP = {
    .identifier       = HOST_CAN_ID,
    .data_length_code = 8,
    .data             = {CMD_STOP, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00},
};

twai_message_t command_SET_CONFIG = {
    .identifier       = HOST_CAN_ID,
    .data_length_code = 8,
    .data             = {RESULT_Wh, 0x02, 0x00, 0x00, 0x3C, 0x00, 0x00, 0x00},
};

twai_message_t command_STORE = {
    .identifier       = HOST_CAN_ID,
    .data_length_code = 8,
    .data             = {CMD_STORE, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
};

twai_message_t command_START = {
    .identifier       = HOST_CAN_ID,
    .data_length_code = 8,
    .data             = {CMD_START, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00},
};


// CAN_Frame command_STOP = {
//     .sof = 0,
//     .arbitration = {.field = {.rtr = 0, .id = HOST_CAN_ID}},
//     .control = {.field = {.dlc = 8, .r0 = 0, .ide = 0}},
//     .data = {CMD_STOP, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00} // STOP command with sub-byte (superscript 2 in table)
// };

// CAN_Frame command_SET_CONFIG = {
//     .sof = 0,
//     .arbitration = {.field = {.rtr = 0, .id = HOST_CAN_ID}},
//     .control = {.field = {.dlc = 8, .r0 = 0, .ide = 0}},
//     .data = {CMD_SET_CONFIG, RESULT_Wh, 0x03, 0x00, 0x3C, 0x00, 0x00, 0x00} // SET_CONFIG command with sub-byte (superscript 2 in table)
// };

// CAN_Frame command_STORE = {
//     .sof = 0,
//     .arbitration = {.field = {.rtr = 0, .id = HOST_CAN_ID}},
//     .control = {.field = {.dlc = 8, .r0 = 0, .ide = 0}},
//     .data = {CMD_STORE, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00} // STORE command
// };

// CAN_Frame command_START = {
//     .sof = 0,
//     .arbitration = {.field = {.rtr = 0, .id = HOST_CAN_ID}},
//     .control = {.field = {.dlc = 8, .r0 = 0, .ide = 0}},
//     .data = {CMD_START, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00} // START command with sub-bytes (superscript 2 in table)
// };

void initialize_IVT_Sensor() {
    //After power up wait for startup time
    delay(500); // 500 ms startup time

    //Send STOP command
    twai_transmit(&command_STOP, pdMS_TO_TICKS(100));
    
    //Receive STOP response
    twai_message_t rx_msg;
    if (twai_receive(&rx_msg, pdMS_TO_TICKS(500)) == ESP_OK) {
        if (rx_msg.identifier == DEVICE_CAN_ID) {
            //Print message identifier and data bytes in hex format
            Serial.printf("Received STOP response from device %03X:\n", rx_msg.identifier);
            Serial.printf("Data: %02X %02X %02X %02X %02X %02X %02X %02X\n",
                rx_msg.data[0], rx_msg.data[1], rx_msg.data[2], rx_msg.data[3],
                rx_msg.data[4], rx_msg.data[5], rx_msg.data[6], rx_msg.data[7]);
        }
    }

    //Send SET_CONFIG command
    twai_transmit(&command_SET_CONFIG, pdMS_TO_TICKS(100));
    
    //Receive SET_CONFIG response
    if (twai_receive(&rx_msg, pdMS_TO_TICKS(500)) == ESP_OK) {
        if (rx_msg.identifier == DEVICE_CAN_ID) {
            Serial.printf("Received SET_CONFIG response from device %03X:\n", rx_msg.identifier);
            Serial.printf("Data: %02X %02X %02X %02X %02X %02X %02X %02X\n",
                rx_msg.data[0], rx_msg.data[1], rx_msg.data[2], rx_msg.data[3],
                rx_msg.data[4], rx_msg.data[5], rx_msg.data[6], rx_msg.data[7]);
        }
    }


    //Send STORE command
    twai_transmit(&command_STORE, pdMS_TO_TICKS(100));
    
    //Receive STORE response
    if (twai_receive(&rx_msg, pdMS_TO_TICKS(500)) == ESP_OK) {
        if (rx_msg.identifier == DEVICE_CAN_ID) {
            Serial.printf("Received STORE response from device %03X:\n", rx_msg.identifier);
            Serial.printf("Data: %02X %02X %02X %02X %02X %02X %02X %02X\n",
                rx_msg.data[0], rx_msg.data[1], rx_msg.data[2], rx_msg.data[3],
                rx_msg.data[4], rx_msg.data[5], rx_msg.data[6], rx_msg.data[7]);
        }
    }

    //Send START command
    twai_transmit(&command_START, pdMS_TO_TICKS(100));
    
    //Receive START response
    if (twai_receive(&rx_msg, pdMS_TO_TICKS(500)) == ESP_OK) {
        if (rx_msg.identifier == DEVICE_CAN_ID) {
            Serial.printf("Received START response from device %03X:\n", rx_msg.identifier);
            Serial.printf("Data: %02X %02X %02X %02X %02X %02X %02X %02X\n",
                rx_msg.data[0], rx_msg.data[1], rx_msg.data[2], rx_msg.data[3],
                rx_msg.data[4], rx_msg.data[5], rx_msg.data[6], rx_msg.data[7]);
        }
    }


}


uint64_t convert_data_to_Wh(twai_message_t *msg) {

    if (msg->data_length_code < 6) {
        Serial.println("Error: Not enough data bytes to convert to Wh");
        return 0;
    }

    if (msg->identifier != 0x528) {
        Serial.println("Error: Invalid message identifier");
        return 0;
    }
    

    // Extract the 6 bytes for Wh
    uint64_t wh = 0;
    // Data[0] is the least significant byte and Data[5] is the most significant byte
    for (int i = 0; i < 6; i++) {
        wh |= ((uint64_t)msg->data[i]) << (8 * i);
    }

    return wh;

}