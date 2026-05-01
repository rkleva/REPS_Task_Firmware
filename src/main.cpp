#include "driver/twai.h"
#include "Arduino.h"
#include "can_frame.h"
#include "ivt-sensor.h"
#include "hub755.h"
#define TX_PIN GPIO_NUM_27
#define RX_PIN GPIO_NUM_26


uint8_t raw[_CAN_MAX_RAW_BITS];
//MatrixPanel_I2S_DMA dma_display;
MatrixPanel_I2S_DMA *dma_display = nullptr;
uint16_t myBLACK, myWHITE, myRED, myGREEN, myBLUE;

void setup()
{
    Serial.begin(115200);

    twai_general_config_t g_config = TWAI_GENERAL_CONFIG_DEFAULT(TX_PIN, RX_PIN, TWAI_MODE_NORMAL);
    twai_timing_config_t t_config = TWAI_TIMING_CONFIG_500KBITS();
    twai_filter_config_t f_config = TWAI_FILTER_CONFIG_ACCEPT_ALL();

    twai_driver_install(&g_config, &t_config, &f_config);
    twai_start();

    Serial.println("CAN ready");
    initialize_IVT_Sensor();

    // Initialize display
    // Module configuration
    HUB75_I2S_CFG mxconfig(
        PANEL_RES_X, // module width
        PANEL_RES_Y, // module height
        PANEL_CHAIN  // Chain length
    );
    dma_display = new MatrixPanel_I2S_DMA(mxconfig);
    dma_display->begin();
    myBLACK = dma_display->color565(0, 0, 0);
    myWHITE = dma_display->color565(255, 255, 255);
    myRED = dma_display->color565(255, 0, 0);
    myGREEN = dma_display->color565(0, 255, 0);
    myBLUE = dma_display->color565(0, 0, 255);

    dma_display->setTextSize(2); // scale factor (1 = 6x8px per char)
    dma_display->setTextColor(myWHITE);
    dma_display->setCursor(4, 12); // (x, y) — adjust to centre on your panel
 }

void loop() {


    // Wait for response from PC
    twai_message_t rx_msg;
    if (twai_receive(&rx_msg, pdMS_TO_TICKS(100)) == ESP_OK) {
        Serial.println("Received CAN message:");
        Serial.printf("ID: 0x%X\n", rx_msg.identifier);
        Serial.printf("DLC: %d\n", rx_msg.data_length_code);
        Serial.print("Data: ");
        for (int i = 0; i < rx_msg.data_length_code; i++) {
            Serial.printf("%02X ", rx_msg.data[i]);
        }
        Serial.println();
    } else {
        Serial.println("No CAN message received");
        return;
    }
    uint64_t wh = convert_data_to_Wh(&rx_msg);


    char buf[32];
    formatEnergy(buf, sizeof(buf), wh);
    dma_display->print(buf);
    Serial.printf("Energy: %s\n", buf);

    delay(1000);
}