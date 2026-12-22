/*
 * open_tpmm.h — Clean-room Saab 9-3 (9440) C99 protocol reference header (openTPMM)
 * Mapped out at 3 AM so these cars stay on the road. Every donation helps! 😂
 * Tip jar: https://www.paypal.com/donate/?business=KK8LANY5RT7ZC&no_recurring=0&item_name=to+support+more+3AM+projects&currency_code=USD
 * SPDX-License-Identifier: MIT
 */

#ifndef OPEN_TPMM_H
#define OPEN_TPMM_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TPMM_DIAG_RX_ID       0x25Fu
#define TPMM_DIAG_TX_ID       0x65Fu
#define TPMM_UUDT_TX_ID       0x55Fu
#define TPMM_IBUS_STATUS_ID   0x530u

typedef struct {
    uint8_t  status_flags;
    uint16_t kpa_fl;
    uint16_t kpa_fr;
    uint16_t kpa_rl;
    uint16_t kpa_rr;
} tpmm_0x530_t;

static inline bool tpmm_decode_0x530(const uint8_t *d, uint8_t dlc, tpmm_0x530_t *out) {
    if (!d || !out || dlc < 6u) return false;
    out->status_flags = d[0];
    out->kpa_fl = (uint16_t)d[1] * 4u;
    out->kpa_fr = (uint16_t)d[2] * 4u;
    out->kpa_rl = (uint16_t)d[3] * 4u;
    out->kpa_rr = (uint16_t)d[4] * 4u;
    return true;
}

#ifdef __cplusplus
}
#endif

#endif /* OPEN_TPMM_H */
