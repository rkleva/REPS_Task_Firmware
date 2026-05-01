#include "can_frame.h"

uint16_t crc_can15(/*const _CAN_SBit* */uint8_t *data, size_t length) {
    uint16_t crc_poly = 0x4599; // CAN15 polynomial
    uint16_t crc_rg = 0x0000; // Initial value
    uint16_t crc_nxt = 0x0000; // Next value
    uint16_t crc_rg_14 = 0x0000; // 14th bit of the current CRC value
    uint8_t nxt_bit = 0;        // Next bit from the data

    for (size_t i = 0; i < length; i++) {
        crc_nxt = data[i] ^ ((crc_rg >> 14) & 0x01); // XOR the next data bit with the 14th bit of the current CRC value
        crc_rg = (crc_rg << 1) & 0x7FFF; // Shift the current CRC value left by 1 and mask to 15 bits
        if (crc_nxt) {
            crc_rg ^= crc_poly; // If the result is 1, XOR with the polynomial
        }

        
    }
    
    return crc_rg;

}




uint16_t can_frame_stuff_print(const CAN_Frame *f, _CAN_SBit *out, uint8_t *raw, bool apply_stuffing)
{

    if (!f) return 0u; // error: null pointer

    /* -------------------------------------------------------------------- *
     * 1. Build raw (pre-stuff) bit stream, MSB first
     * -------------------------------------------------------------------- */
    //uint8_t  raw[_CAN_MAX_RAW_BITS];
    uint16_t raw_len = 0u;
 
    raw[raw_len++] = 0u;                                     /* SOF         */
 
    uint16_t id = f->arbitration.field.id;
    for (int8_t b = 10; b >= 0; b--)
        raw[raw_len++] = (uint8_t)((id >> b) & 1u);         /* ID[10:0]    */
 
    raw[raw_len++] = f->arbitration.field.rtr & 1u;          /* RTR         */
    raw[raw_len++] = f->control.field.ide     & 1u;          /* IDE         */
    raw[raw_len++] = f->control.field.r0      & 1u;          /* r0          */
 
    uint8_t dlc = f->control.field.dlc;
    for (int8_t b = 3; b >= 0; b--)
        raw[raw_len++] = (uint8_t)((dlc >> b) & 1u);        /* DLC[3:0]    */
 
    for (uint8_t i = 0u; i < dlc; i++)
        for (int8_t b = 7; b >= 0; b--)
            raw[raw_len++] = (uint8_t)((f->data[i] >> b) & 1u); /* DATA    */
 
    /* -------------------------------------------------------------------- *
     * 2. Apply bit stuffing
     *
     * ISO 11898-1: after 5 consecutive identical bits, insert one
     * complementary bit.  The real bit is emitted first; the stuff bit
     * is INSERTED immediately after it.  The run counter then resets.
     * -------------------------------------------------------------------- */
    if (!apply_stuffing) {
        // Caller can skip stuffing if they just want the raw bits for CRC calculation
        return raw_len;
    }
    //_CAN_SBit out[_CAN_MAX_STUFF_BITS];
    uint16_t  out_len = 0u;
    uint8_t   run     = 1u;
    uint8_t   prev    = raw[0];
 
    out[out_len++] = (_CAN_SBit){ raw[0], 0u };
 
    for (uint16_t i = 1u; i < raw_len; i++) {
        uint8_t b = raw[i];
 
        /* Emit the real bit first */
        out[out_len++] = (_CAN_SBit){ b, 0u };
 
        if (b == prev) { run++; } else { run = 1u; }
 
        if (run == 5u) {
            /* Insert complementary stuff bit AFTER the 5th consecutive bit */
            uint8_t stuff = (uint8_t)(b ^ 1u);
            out[out_len++] = (_CAN_SBit){ stuff, 1u };
            run  = 0u;      /* next real bit will bring run to 1            */
            prev = stuff;   /* stuff bit is now the last seen polarity      */
            continue;
        }
 
        prev = b;
    }
 
    uint16_t n_stuffed = out_len - raw_len;
 
    return out_len;
}