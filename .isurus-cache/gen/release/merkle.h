#ifndef ISURUS_MOD_MERKLE_H
#define ISURUS_MOD_MERKLE_H
#include "isurus_shared.h"

static inline isurus_str isurus_fn_pulse_zero_hash(void) {
    {
        isurus_str __isurus_ret = "0000000000000000000000000000000000000000000000000000000000000000";
        return __isurus_ret;
    }
}

isurus_str isurus_fn_pulse_blake2b_hex(isurus_str data);
int64_t isurus_fn_find_char(isurus_str s, isurus_str ch, int64_t start);
int64_t isurus_fn_parse_i64(isurus_str s);
isurus_str isurus_fn_pulse_frame_hash(int64_t seq, int64_t ts_ms, isurus_str kind, isurus_str key, isurus_str val, isurus_str prev);
isurus_str isurus_fn_pulse_encode_wal_line(int64_t seq, int64_t ts_ms, isurus_str kind, isurus_str key, isurus_str val, isurus_str prev);

#endif /* ISURUS_MOD_MERKLE_H */
