#include "isurus_shared.h"
#include "merkle.h"

#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused-function"
#pragma clang diagnostic ignored "-Wparentheses-equality"
#endif
isurus_str isurus_fn_pulse_blake2b_hex(isurus_str data) {
    isurus_frame_push("pulse_blake2b_hex", "main.nc", 7);
    isurus_bytes_32 __isurus_b2b_1; isurus_blake2b_256(__isurus_b2b_1.data, (const uint8_t*)(data ? data : ""), strlen(data ? data : ""), NULL, 0U);
    {
        isurus_str __isurus_ret = isurus_str_own((char*)isurus_bytes_to_hex((__isurus_b2b_1).data, 32U));
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_frame_pop();
}

int64_t isurus_fn_find_char(isurus_str s, isurus_str ch, int64_t start) {
    isurus_frame_push("find_char", "main.nc", 11);
    int64_t n = isurus_str_len(s);
    int64_t i = start;
    while ((i < n)) {
        isurus_str __isurus_stmp_2 = isurus_str_slice(s, i, (i + ((int64_t)1LL)));
        bool __isurus_cond_3 = isurus_str_eq(__isurus_stmp_2, ch);
        isurus_str_dec(__isurus_stmp_2);
        if (__isurus_cond_3) {
            {
                int64_t __isurus_ret = i;
                isurus_frame_pop();
                return __isurus_ret;
            }
        }
        i = (i + ((int64_t)1LL));
    }
    {
        int64_t __isurus_ret = (-(((int64_t)1LL)));
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_frame_pop();
}

int64_t isurus_fn_parse_i64(isurus_str s) {
    isurus_frame_push("parse_i64", "main.nc", 21);
    isurus_str trimmed = isurus_str_trim(s);
    int64_t n = isurus_str_len(trimmed);
    if ((n == ((int64_t)0LL))) {
        {
            int64_t __isurus_ret = ((int64_t)0LL);
            isurus_str_dec(trimmed);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    int64_t i = ((int64_t)0LL);
    bool neg = false;
    isurus_str __isurus_stmp_4 = isurus_str_slice(trimmed, ((int64_t)0LL), ((int64_t)1LL));
    bool __isurus_cond_5 = isurus_str_eq(__isurus_stmp_4, "-");
    isurus_str_dec(__isurus_stmp_4);
    if (__isurus_cond_5) {
        neg = true;
        i = ((int64_t)1LL);
    }
    int64_t acc = ((int64_t)0LL);
    while ((i < n)) {
        isurus_str ch = isurus_str_slice(trimmed, i, (i + ((int64_t)1LL)));
        int64_t d = (-(((int64_t)1LL)));
        if (isurus_str_eq(ch, "0")) {
            d = ((int64_t)0LL);
        }
        if (isurus_str_eq(ch, "1")) {
            d = ((int64_t)1LL);
        }
        if (isurus_str_eq(ch, "2")) {
            d = ((int64_t)2LL);
        }
        if (isurus_str_eq(ch, "3")) {
            d = ((int64_t)3LL);
        }
        if (isurus_str_eq(ch, "4")) {
            d = ((int64_t)4LL);
        }
        if (isurus_str_eq(ch, "5")) {
            d = ((int64_t)5LL);
        }
        if (isurus_str_eq(ch, "6")) {
            d = ((int64_t)6LL);
        }
        if (isurus_str_eq(ch, "7")) {
            d = ((int64_t)7LL);
        }
        if (isurus_str_eq(ch, "8")) {
            d = ((int64_t)8LL);
        }
        if (isurus_str_eq(ch, "9")) {
            d = ((int64_t)9LL);
        }
        if ((d < ((int64_t)0LL))) {
            if (neg) {
                {
                    int64_t __isurus_ret = isurus_i64_neg(acc);
                    isurus_str_dec(ch);
                    isurus_str_dec(trimmed);
                    isurus_frame_pop();
                    return __isurus_ret;
                }
            }
            {
                int64_t __isurus_ret = acc;
                isurus_str_dec(ch);
                isurus_str_dec(trimmed);
                isurus_frame_pop();
                return __isurus_ret;
            }
        }
        acc = isurus_i64_add(isurus_i64_mul(acc, ((int64_t)10LL)), d);
        i = (i + ((int64_t)1LL));
        isurus_str_dec(ch);
    }
    if (neg) {
        {
            int64_t __isurus_ret = isurus_i64_neg(acc);
            isurus_str_dec(trimmed);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    {
        int64_t __isurus_ret = acc;
        isurus_str_dec(trimmed);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_str_dec(trimmed);
    isurus_frame_pop();
}

isurus_str isurus_fn_pulse_frame_hash(int64_t seq, int64_t ts_ms, isurus_str kind, isurus_str key, isurus_str val, isurus_str prev) {
    isurus_frame_push("pulse_frame_hash", "main.nc", 53);
    isurus_str m = "PULSE1|";
    isurus_str __isurus_stmp_6 = isurus_i64_to_str(seq);
    m = isurus_str_concat_take(m, __isurus_stmp_6);
    isurus_str_dec(__isurus_stmp_6);
    m = isurus_str_concat_take(m, "|");
    isurus_str __isurus_stmp_7 = isurus_i64_to_str(ts_ms);
    m = isurus_str_concat_take(m, __isurus_stmp_7);
    isurus_str_dec(__isurus_stmp_7);
    m = isurus_str_concat_take(m, "|");
    m = isurus_str_concat_take(m, kind);
    m = isurus_str_concat_take(m, "|");
    m = isurus_str_concat_take(m, key);
    m = isurus_str_concat_take(m, "|");
    m = isurus_str_concat_take(m, val);
    m = isurus_str_concat_take(m, "|");
    m = isurus_str_concat_take(m, prev);
    {
        isurus_str __isurus_ret = isurus_fn_pulse_blake2b_hex(m);
        isurus_str_dec(m);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_str_dec(m);
    isurus_frame_pop();
}

isurus_str isurus_fn_pulse_encode_wal_line(int64_t seq, int64_t ts_ms, isurus_str kind, isurus_str key, isurus_str val, isurus_str prev) {
    isurus_frame_push("pulse_encode_wal_line", "main.nc", 69);
    isurus_str h = isurus_fn_pulse_frame_hash(seq, ts_ms, kind, key, val, prev);
    isurus_str l = isurus_i64_to_str(seq);
    l = isurus_str_concat_take(l, "|");
    isurus_str __isurus_stmp_8 = isurus_i64_to_str(ts_ms);
    l = isurus_str_concat_take(l, __isurus_stmp_8);
    isurus_str_dec(__isurus_stmp_8);
    l = isurus_str_concat_take(l, "|");
    l = isurus_str_concat_take(l, kind);
    l = isurus_str_concat_take(l, "|");
    l = isurus_str_concat_take(l, key);
    l = isurus_str_concat_take(l, "|");
    l = isurus_str_concat_take(l, prev);
    l = isurus_str_concat_take(l, "|");
    l = isurus_str_concat_take(l, h);
    l = isurus_str_concat_take(l, "|");
    l = isurus_str_concat_take(l, val);
    {
        isurus_str __isurus_ret = isurus_str_concat(l, "\n");
        isurus_str_dec(l);
        isurus_str_dec(h);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_str_dec(l);
    isurus_str_dec(h);
    isurus_frame_pop();
}

#if defined(__clang__)
#pragma clang diagnostic pop
#endif

