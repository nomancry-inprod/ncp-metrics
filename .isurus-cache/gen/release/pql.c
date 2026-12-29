#include "isurus_shared.h"
#include "types.h"
#include "merkle.h"
#include "prom_parser.h"
#include "engine.h"
#include "pql.h"

#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused-function"
#pragma clang diagnostic ignored "-Wparentheses-equality"
#endif
isurus_str isurus_fn_pql_tok(isurus_str s, int64_t idx) {
    isurus_frame_push("pql_tok", "main.nc", 15);
    isurus_str trimmed = isurus_str_trim(s);
    int64_t n = isurus_str_len(trimmed);
    int64_t cur = ((int64_t)0LL);
    int64_t pos = ((int64_t)0LL);
    while ((pos < n)) {
        while (1) {
            bool __isurus_sc_47 = (pos < n);
            if (__isurus_sc_47) {
                isurus_str __isurus_stmp_46 = isurus_str_slice(trimmed, pos, isurus_i64_add(pos, ((int64_t)1LL)));
                __isurus_sc_47 = isurus_str_eq(__isurus_stmp_46, " ");
                isurus_str_dec(__isurus_stmp_46);
            }
            bool __isurus_wcond_48 = __isurus_sc_47;
            if (!__isurus_wcond_48) { break; }
            pos = (pos + ((int64_t)1LL));
        }
        if ((pos >= n)) {
            {
                isurus_str __isurus_ret = "";
                isurus_str_dec(trimmed);
                isurus_frame_pop();
                return __isurus_ret;
            }
        }
        int64_t start = pos;
        while (1) {
            bool __isurus_sc_50 = (pos < n);
            if (__isurus_sc_50) {
                isurus_str __isurus_stmp_49 = isurus_str_slice(trimmed, pos, isurus_i64_add(pos, ((int64_t)1LL)));
                __isurus_sc_50 = (!isurus_str_eq(__isurus_stmp_49, " "));
                isurus_str_dec(__isurus_stmp_49);
            }
            bool __isurus_wcond_51 = __isurus_sc_50;
            if (!__isurus_wcond_51) { break; }
            pos = isurus_i64_add(pos, ((int64_t)1LL));
        }
        if ((cur == idx)) {
            {
                isurus_str __isurus_ret = isurus_str_slice(trimmed, start, pos);
                isurus_str_dec(trimmed);
                isurus_frame_pop();
                return __isurus_ret;
            }
        }
        cur = isurus_i64_add(cur, ((int64_t)1LL));
    }
    {
        isurus_str __isurus_ret = "";
        isurus_str_dec(trimmed);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_str_dec(trimmed);
    isurus_frame_pop();
}

isurus_struct_PqlResult isurus_fn_pulse_exec_pql(isurus_struct_PulseCollector c_in, isurus_str query) {
    isurus_frame_push("pulse_exec_pql", "main.nc", 31);
    isurus_str op = isurus_fn_pql_tok(query, ((int64_t)0LL));
    if (isurus_str_eq(op, "METRIC")) {
        isurus_str sub = isurus_fn_pql_tok(query, ((int64_t)1LL));
        isurus_str name = isurus_fn_pql_tok(query, ((int64_t)2LL));
        if (isurus_str_eq(sub, "SET")) {
            isurus_str val = isurus_fn_pql_tok(query, ((int64_t)3LL));
            isurus_res_PulseCollector_str ar = isurus_fn_pulse_append(c_in, "METRIC", name, val);
            {
                isurus_res_PulseCollector_str __isurus_match_52 = isurus_res_PulseCollector_str_inc(ar);
                if (__isurus_match_52.is_ok) {
                    isurus_struct_PulseCollector nc = __isurus_match_52.data.ok;
                    isurus_str __isurus_stmp_53 = isurus_raw_json_quote(name);
                    isurus_str __isurus_stmp_54 = isurus_str_concat(__isurus_stmp_53, "}");
                    {
                        isurus_struct_PqlResult __isurus_ret = ((isurus_struct_PqlResult){ .col = isurus_struct_PulseCollector_inc(nc), .ok = true, .status = ((int64_t)200LL), .body_json = isurus_str_concat("{\"ok\":true,\"metric\":", __isurus_stmp_54) });
                        isurus_str_dec(__isurus_stmp_54);
                        isurus_str_dec(__isurus_stmp_53);
                        isurus_res_PulseCollector_str_dec(__isurus_match_52);
                        isurus_res_PulseCollector_str_dec(ar);
                        isurus_str_dec(val);
                        isurus_str_dec(name);
                        isurus_str_dec(sub);
                        isurus_str_dec(op);
                        isurus_frame_pop();
                        return __isurus_ret;
                    }
                }
                else if (!__isurus_match_52.is_ok) {
                    isurus_str e = __isurus_match_52.data.err;
                    isurus_str __isurus_stmp_55 = isurus_raw_json_quote(e);
                    isurus_str __isurus_stmp_56 = isurus_str_concat(__isurus_stmp_55, "}");
                    {
                        isurus_struct_PqlResult __isurus_ret = ((isurus_struct_PqlResult){ .col = isurus_struct_PulseCollector_inc(c_in), .ok = false, .status = ((int64_t)400LL), .body_json = isurus_str_concat("{\"ok\":false,\"error\":", __isurus_stmp_56) });
                        isurus_str_dec(__isurus_stmp_56);
                        isurus_str_dec(__isurus_stmp_55);
                        isurus_res_PulseCollector_str_dec(__isurus_match_52);
                        isurus_res_PulseCollector_str_dec(ar);
                        isurus_str_dec(val);
                        isurus_str_dec(name);
                        isurus_str_dec(sub);
                        isurus_str_dec(op);
                        isurus_frame_pop();
                        return __isurus_ret;
                    }
                }
                else { abort(); }
                isurus_res_PulseCollector_str_dec(__isurus_match_52);
            }
            isurus_res_PulseCollector_str_dec(ar);
            isurus_str_dec(val);
        }
        if (isurus_str_eq(sub, "GET")) {
            isurus_opt_i64 __isurus_opt_uwo_57 = isurus_map_str_i64_get((c_in).latest_metrics, name);
            int64_t __isurus_opt_val_58;
            if (__isurus_opt_uwo_57.is_some) {
                __isurus_opt_val_58 = __isurus_opt_uwo_57.value;
            } else {
                __isurus_opt_val_58 = ((int64_t)0LL);
            }
            int64_t v = __isurus_opt_val_58;
            isurus_str __isurus_stmp_59 = isurus_raw_json_quote(name);
            isurus_str __isurus_stmp_60 = isurus_i64_to_str(v);
            isurus_str __isurus_stmp_61 = isurus_str_concat(__isurus_stmp_60, "}");
            isurus_str __isurus_stmp_62 = isurus_str_concat(",\"value\":", __isurus_stmp_61);
            isurus_str __isurus_stmp_63 = isurus_str_concat(__isurus_stmp_59, __isurus_stmp_62);
            {
                isurus_struct_PqlResult __isurus_ret = ((isurus_struct_PqlResult){ .col = isurus_struct_PulseCollector_inc(c_in), .ok = true, .status = ((int64_t)200LL), .body_json = isurus_str_concat("{\"ok\":true,\"metric\":", __isurus_stmp_63) });
                isurus_str_dec(__isurus_stmp_63);
                isurus_str_dec(__isurus_stmp_62);
                isurus_str_dec(__isurus_stmp_61);
                isurus_str_dec(__isurus_stmp_60);
                isurus_str_dec(__isurus_stmp_59);
                isurus_str_dec(name);
                isurus_str_dec(sub);
                isurus_str_dec(op);
                isurus_frame_pop();
                return __isurus_ret;
            }
        }
        isurus_str_dec(name);
        isurus_str_dec(sub);
    }
    if (isurus_str_eq(op, "ALERT")) {
        isurus_str sub = isurus_fn_pql_tok(query, ((int64_t)1LL));
        if (isurus_str_eq(sub, "ADD")) {
            isurus_str rule = isurus_fn_pql_tok(query, ((int64_t)2LL));
            isurus_str metric = isurus_fn_pql_tok(query, ((int64_t)3LL));
            isurus_str cmp = isurus_fn_pql_tok(query, ((int64_t)4LL));
            isurus_str __isurus_stmp_64 = isurus_fn_pql_tok(query, ((int64_t)5LL));
            int64_t thr = isurus_fn_parse_i64(__isurus_stmp_64);
            isurus_str_dec(__isurus_stmp_64);
            isurus_struct_PulseCollector nc = isurus_fn_pulse_add_alert_rule(c_in, rule, metric, cmp, thr);
            isurus_str __isurus_stmp_65 = isurus_raw_json_quote(rule);
            isurus_str __isurus_stmp_66 = isurus_str_concat(__isurus_stmp_65, "}");
            {
                isurus_struct_PqlResult __isurus_ret = ((isurus_struct_PqlResult){ .col = isurus_struct_PulseCollector_inc(nc), .ok = true, .status = ((int64_t)200LL), .body_json = isurus_str_concat("{\"ok\":true,\"rule\":", __isurus_stmp_66) });
                isurus_str_dec(__isurus_stmp_66);
                isurus_str_dec(__isurus_stmp_65);
                isurus_struct_PulseCollector_dec(nc);
                isurus_str_dec(cmp);
                isurus_str_dec(metric);
                isurus_str_dec(rule);
                isurus_str_dec(sub);
                isurus_str_dec(op);
                isurus_frame_pop();
                return __isurus_ret;
            }
            isurus_struct_PulseCollector_dec(nc);
            isurus_str_dec(cmp);
            isurus_str_dec(metric);
            isurus_str_dec(rule);
        }
        if (isurus_str_eq(sub, "EVAL")) {
            {
                isurus_struct_PqlResult __isurus_ret = ((isurus_struct_PqlResult){ .col = isurus_struct_PulseCollector_inc(c_in), .ok = true, .status = ((int64_t)200LL), .body_json = isurus_fn_pulse_eval_alerts_json(c_in) });
                isurus_str_dec(sub);
                isurus_str_dec(op);
                isurus_frame_pop();
                return __isurus_ret;
            }
        }
        isurus_str_dec(sub);
    }
    if (isurus_str_eq(op, "LOG")) {
        isurus_str level = isurus_fn_pql_tok(query, ((int64_t)1LL));
        isurus_str msg = isurus_fn_pql_tok(query, ((int64_t)2LL));
        isurus_res_PulseCollector_str ar = isurus_fn_pulse_append(c_in, "LOG", level, msg);
        {
            isurus_res_PulseCollector_str __isurus_match_67 = isurus_res_PulseCollector_str_inc(ar);
            if (__isurus_match_67.is_ok) {
                isurus_struct_PulseCollector nc = __isurus_match_67.data.ok;
                {
                    isurus_struct_PqlResult __isurus_ret = ((isurus_struct_PqlResult){ .col = isurus_struct_PulseCollector_inc(nc), .ok = true, .status = ((int64_t)200LL), .body_json = "{\"ok\":true,\"logged\":true}" });
                    isurus_res_PulseCollector_str_dec(__isurus_match_67);
                    isurus_res_PulseCollector_str_dec(ar);
                    isurus_str_dec(msg);
                    isurus_str_dec(level);
                    isurus_str_dec(op);
                    isurus_frame_pop();
                    return __isurus_ret;
                }
            }
            else if (!__isurus_match_67.is_ok) {
                isurus_str e = __isurus_match_67.data.err;
                isurus_str __isurus_stmp_68 = isurus_raw_json_quote(e);
                isurus_str __isurus_stmp_69 = isurus_str_concat(__isurus_stmp_68, "}");
                {
                    isurus_struct_PqlResult __isurus_ret = ((isurus_struct_PqlResult){ .col = isurus_struct_PulseCollector_inc(c_in), .ok = false, .status = ((int64_t)400LL), .body_json = isurus_str_concat("{\"ok\":false,\"error\":", __isurus_stmp_69) });
                    isurus_str_dec(__isurus_stmp_69);
                    isurus_str_dec(__isurus_stmp_68);
                    isurus_res_PulseCollector_str_dec(__isurus_match_67);
                    isurus_res_PulseCollector_str_dec(ar);
                    isurus_str_dec(msg);
                    isurus_str_dec(level);
                    isurus_str_dec(op);
                    isurus_frame_pop();
                    return __isurus_ret;
                }
            }
            else { abort(); }
            isurus_res_PulseCollector_str_dec(__isurus_match_67);
        }
        isurus_res_PulseCollector_str_dec(ar);
        isurus_str_dec(msg);
        isurus_str_dec(level);
    }
    if (isurus_str_eq(op, "VERIFY")) {
        isurus_struct_VerifyResult vr = isurus_fn_pulse_verify_on_disk(c_in);
        isurus_str __isurus_stmp_70 = isurus_raw_json_encode_bool((vr).ok);
        isurus_str __isurus_stmp_71 = isurus_i64_to_str((vr).checked_frames);
        isurus_str __isurus_stmp_72 = isurus_str_concat(__isurus_stmp_71, "}");
        isurus_str __isurus_stmp_73 = isurus_str_concat(",\"frames\":", __isurus_stmp_72);
        isurus_str __isurus_stmp_74 = isurus_str_concat(__isurus_stmp_70, __isurus_stmp_73);
        {
            isurus_struct_PqlResult __isurus_ret = ((isurus_struct_PqlResult){ .col = isurus_struct_PulseCollector_inc(c_in), .ok = (vr).ok, .status = ((int64_t)200LL), .body_json = isurus_str_concat("{\"ok\":", __isurus_stmp_74) });
            isurus_str_dec(__isurus_stmp_74);
            isurus_str_dec(__isurus_stmp_73);
            isurus_str_dec(__isurus_stmp_72);
            isurus_str_dec(__isurus_stmp_71);
            isurus_str_dec(__isurus_stmp_70);
            isurus_struct_VerifyResult_dec(vr);
            isurus_str_dec(op);
            isurus_frame_pop();
            return __isurus_ret;
        }
        isurus_struct_VerifyResult_dec(vr);
    }
    {
        isurus_struct_PqlResult __isurus_ret = ((isurus_struct_PqlResult){ .col = isurus_struct_PulseCollector_inc(c_in), .ok = false, .status = ((int64_t)400LL), .body_json = "{\"ok\":false,\"error\":\"unknown PulseQL command\"}" });
        isurus_str_dec(op);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_str_dec(op);
    isurus_frame_pop();
}

#if defined(__clang__)
#pragma clang diagnostic pop
#endif

