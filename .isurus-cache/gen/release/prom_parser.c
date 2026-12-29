#include "isurus_shared.h"
#include "merkle.h"
#include "prom_parser.h"

#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused-function"
#pragma clang diagnostic ignored "-Wparentheses-equality"
#endif
isurus_struct_PromSample isurus_fn_parse_prom_line(isurus_str raw) {
    isurus_frame_push("parse_prom_line", "main.nc", 13);
    isurus_str line = isurus_str_trim(raw);
    if (((isurus_str_len(line) == ((int64_t)0LL)) || isurus_str_starts_with(line, "#"))) {
        {
            isurus_struct_PromSample __isurus_ret = ((isurus_struct_PromSample){ .valid = false, .name = "", .value = ((int64_t)0LL) });
            isurus_str_dec(line);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    int64_t sp = isurus_fn_find_char(line, " ", ((int64_t)0LL));
    if ((sp <= ((int64_t)0LL))) {
        {
            isurus_struct_PromSample __isurus_ret = ((isurus_struct_PromSample){ .valid = false, .name = "", .value = ((int64_t)0LL) });
            isurus_str_dec(line);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    isurus_str name = isurus_str_slice(line, ((int64_t)0LL), sp);
    int64_t brace = isurus_fn_find_char(name, "{", ((int64_t)0LL));
    if ((brace > ((int64_t)0LL))) {
        { isurus_str __isurus_next_rc_9 = isurus_str_slice(name, ((int64_t)0LL), brace); isurus_str_dec(name); name = __isurus_next_rc_9; }
    }
    isurus_str __isurus_stmp_10 = isurus_str_slice(line, isurus_i64_add(sp, ((int64_t)1LL)), isurus_str_len(line));
    isurus_str val_str = isurus_str_trim(__isurus_stmp_10);
    isurus_str_dec(__isurus_stmp_10);
    {
        isurus_struct_PromSample __isurus_ret = ((isurus_struct_PromSample){ .valid = true, .name = isurus_str_inc(name), .value = isurus_fn_parse_i64(val_str) });
        isurus_str_dec(val_str);
        isurus_str_dec(name);
        isurus_str_dec(line);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_str_dec(val_str);
    isurus_str_dec(name);
    isurus_str_dec(line);
    isurus_frame_pop();
}

bool isurus_fn_eval_threshold(int64_t val, isurus_str op, int64_t threshold) {
    isurus_frame_push("eval_threshold", "main.nc", 29);
    if (isurus_str_eq(op, ">")) {
        {
            bool __isurus_ret = (val > threshold);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    if (isurus_str_eq(op, ">=")) {
        {
            bool __isurus_ret = (val >= threshold);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    if (isurus_str_eq(op, "<")) {
        {
            bool __isurus_ret = (val < threshold);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    if (isurus_str_eq(op, "==")) {
        {
            bool __isurus_ret = (val == threshold);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    {
        bool __isurus_ret = false;
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_frame_pop();
}

isurus_str isurus_fn_conduit_alert_envelope(isurus_str rule, isurus_str metric, int64_t val, int64_t threshold) {
    isurus_frame_push("conduit_alert_envelope", "main.nc", 37);
    isurus_str j = "{\"source\":\"pulse\",\"queue\":\"alerts\",\"rule\":";
    isurus_str __isurus_stmp_11 = isurus_raw_json_quote(rule);
    j = isurus_str_concat_take(j, __isurus_stmp_11);
    isurus_str_dec(__isurus_stmp_11);
    j = isurus_str_concat_take(j, ",\"metric\":");
    isurus_str __isurus_stmp_12 = isurus_raw_json_quote(metric);
    j = isurus_str_concat_take(j, __isurus_stmp_12);
    isurus_str_dec(__isurus_stmp_12);
    j = isurus_str_concat_take(j, ",\"value\":");
    isurus_str __isurus_stmp_13 = isurus_i64_to_str(val);
    j = isurus_str_concat_take(j, __isurus_stmp_13);
    isurus_str_dec(__isurus_stmp_13);
    j = isurus_str_concat_take(j, ",\"threshold\":");
    isurus_str __isurus_stmp_14 = isurus_i64_to_str(threshold);
    j = isurus_str_concat_take(j, __isurus_stmp_14);
    isurus_str_dec(__isurus_stmp_14);
    {
        isurus_str __isurus_ret = isurus_str_concat(j, "}");
        isurus_str_dec(j);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_str_dec(j);
    isurus_frame_pop();
}

#if defined(__clang__)
#pragma clang diagnostic pop
#endif

