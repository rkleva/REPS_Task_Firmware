#ifndef CAN_FRAME_H
#define CAN_FRAME_H
 
#include <stdint.h>
#include <string.h>
 
/* =========================================================================
 * CAN 2.0A Standard Frame Builder
 * Fields: SOF | Arbitration | Control | Data[8] | CRC-15 | ACK | EOF
 *
 * NOTE on CRC-15:
 *   Per ISO 11898-1, the CRC shift register is fed the raw (pre-stuff)
 *   bit stream.  Bit stuffing occurs on the physical layer for wire
 *   encoding, but the CRC is derived from the unstuffed bits.
 * ========================================================================= */
 
#define CAN_MAX_DLC     8u
#define CAN_ID_MAX      0x7FFu
#define CAN_CRC_POLY    0x4599u   /* x^15+x^14+x^10+x^8+x^7+x^4+x^3+1 */
#define _CAN_MAX_RAW_BITS   100u   /* 83 bits max + headroom                */
#define _CAN_MAX_STUFF_BITS 140u   /* worst-case after stuffing             */
/* -------------------------------------------------------------------------
 * Arbitration field  (11-bit Standard ID + RTR)
 * ------------------------------------------------------------------------- */
typedef union {
    uint16_t raw;
    struct {
        uint16_t rtr : 1;         /* Remote Transmission Request            */
        uint16_t id  : 11;        /* Standard identifier (11 bits)          */
        uint16_t     : 4;         /* padding                                */
    } field;
} CAN_Arbitration;
 
/* -------------------------------------------------------------------------
 * Control field  (IDE + r0 + DLC)
 * ------------------------------------------------------------------------- */
typedef union {
    uint8_t raw;
    struct {
        uint8_t dlc  : 4;         /* Data Length Code (0-8)                 */
        uint8_t r0   : 1;         /* Reserved bit (always 0)                */
        uint8_t ide  : 1;         /* ID Extension (0 = standard frame)      */
        uint8_t      : 2;         /* padding                                */
    } field;
} CAN_Control;
 
/* -------------------------------------------------------------------------
 * Stuffed Bit Struct 
 * ------------------------------------------------------------------------- */
typedef struct {
    uint8_t bit;       /* bit value: 0 or 1                                 */
    uint8_t stuffed;   /* 1 = inserted stuff bit, 0 = real frame bit        */
} _CAN_SBit;
 

/* -------------------------------------------------------------------------
 * Full CAN 2.0A Standard Frame
 * ------------------------------------------------------------------------- */
typedef struct {
    uint8_t         sof;                /* Start of Frame  (always 0)        */
    CAN_Arbitration arbitration;        /* 11-bit ID + RTR                   */
    CAN_Control     control;            /* IDE + r0 + DLC                    */
    uint8_t         data[CAN_MAX_DLC]; /* Data bytes (0-8 valid per DLC)     */
    uint16_t        crc;               /* CRC-15 (computed, stored in LSBs)  */
} CAN_Frame;
 
/* -------------------------------------------------------------------------
 * Result codes
 * ------------------------------------------------------------------------- */
typedef enum {
    CAN_OK       =  0,
    CAN_ERR_ID   = -1,
    CAN_ERR_DLC  = -2,
    CAN_ERR_NULL = -3,
} CAN_Status;
 

uint16_t crc_can15(/*const _CAN_SBit* */uint8_t *data, size_t length);
uint16_t can_frame_stuff_print(const CAN_Frame *f, _CAN_SBit *out, uint8_t *raw, bool apply_stuffing);
#endif /* CAN_FRAME_H */

