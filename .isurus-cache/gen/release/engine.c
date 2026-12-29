#include "isurus_shared.h"
#include "types.h"
#include "merkle.h"
#include "prom_parser.h"
#include "engine.h"

#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused-function"
#pragma clang diagnostic ignored "-Wparentheses-equality"
#endif
isurus_struct_PulseCollector isurus_fn_pulse_empty(isurus_str dir) {
    isurus_frame_push("pulse_empty", "main.nc", 7);
    isurus_map_str_i64 m = isurus_map_str_i64_new();
    isurus_map_str_str am = isurus_map_str_str_new();
    isurus_map_str_str ao = isurus_map_str_str_new();
    isurus_map_str_i64 at = isurus_map_str_i64_new();
    {
        isurus_struct_PulseCollector __isurus_ret = ((isurus_struct_PulseCollector){ .dir = isurus_str_inc(dir), .wal_path = isurus_str_concat(dir, "/wal.pulse"), .seq = ((int64_t)0LL), .last_hash = isurus_fn_pulse_zero_hash(), .latest_metrics = isurus_map_str_i64_inc(m), .alert_metric = isurus_map_str_str_inc(am), .alert_op = isurus_map_str_str_inc(ao), .alert_threshold = isurus_map_str_i64_inc(at), .alert_names_nl = "", .metrics_ingested = ((int64_t)0LL), .logs_ingested = ((int64_t)0LL), .audits_ingested = ((int64_t)0LL), .alerts_fired = ((int64_t)0LL) });
        isurus_map_str_i64_dec(at);
        isurus_map_str_str_dec(ao);
        isurus_map_str_str_dec(am);
        isurus_map_str_i64_dec(m);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_map_str_i64_dec(at);
    isurus_map_str_str_dec(ao);
    isurus_map_str_str_dec(am);
    isurus_map_str_i64_dec(m);
    isurus_frame_pop();
}

isurus_res_PulseCollector_str isurus_fn_pulse_apply_wal(isurus_struct_PulseCollector c_in, isurus_str line) {
    isurus_frame_push("pulse_apply_wal", "main.nc", 29);
    isurus_str t = isurus_str_trim(line);
    if ((isurus_str_len(t) == ((int64_t)0LL))) {
        {
            isurus_res_PulseCollector_str __isurus_ret = isurus_res_PulseCollector_str_ok(isurus_struct_PulseCollector_inc(c_in));
            isurus_str_dec(t);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    int64_t p1 = isurus_fn_find_char(t, "|", ((int64_t)0LL));
    int64_t p2 = isurus_fn_find_char(t, "|", isurus_i64_add(p1, ((int64_t)1LL)));
    int64_t p3 = isurus_fn_find_char(t, "|", isurus_i64_add(p2, ((int64_t)1LL)));
    int64_t p4 = isurus_fn_find_char(t, "|", isurus_i64_add(p3, ((int64_t)1LL)));
    int64_t p5 = isurus_fn_find_char(t, "|", isurus_i64_add(p4, ((int64_t)1LL)));
    int64_t p6 = isurus_fn_find_char(t, "|", isurus_i64_add(p5, ((int64_t)1LL)));
    if (((((((p1 < ((int64_t)0LL)) || (p2 < ((int64_t)0LL))) || (p3 < ((int64_t)0LL))) || (p4 < ((int64_t)0LL))) || (p5 < ((int64_t)0LL))) || (p6 < ((int64_t)0LL)))) {
        {
            isurus_res_PulseCollector_str __isurus_ret = isurus_res_PulseCollector_str_err("corrupt pulse WAL");
            isurus_str_dec(t);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    isurus_str __isurus_stmp_15 = isurus_str_slice(t, ((int64_t)0LL), p1);
    int64_t seq = isurus_fn_parse_i64(__isurus_stmp_15);
    isurus_str_dec(__isurus_stmp_15);
    isurus_str __isurus_stmp_16 = isurus_str_slice(t, isurus_i64_add(p1, ((int64_t)1LL)), p2);
    int64_t ts_ms = isurus_fn_parse_i64(__isurus_stmp_16);
    isurus_str_dec(__isurus_stmp_16);
    isurus_str kind = isurus_str_slice(t, isurus_i64_add(p2, ((int64_t)1LL)), p3);
    isurus_str key = isurus_str_slice(t, isurus_i64_add(p3, ((int64_t)1LL)), p4);
    isurus_str prev = isurus_str_slice(t, isurus_i64_add(p4, ((int64_t)1LL)), p5);
    isurus_str h = isurus_str_slice(t, isurus_i64_add(p5, ((int64_t)1LL)), p6);
    isurus_str val = isurus_str_slice(t, isurus_i64_add(p6, ((int64_t)1LL)), isurus_str_len(t));
    if ((seq != isurus_i64_add((c_in).seq, ((int64_t)1LL)))) {
        {
            isurus_res_PulseCollector_str __isurus_ret = isurus_res_PulseCollector_str_err("pulse WAL seq mismatch");
            isurus_str_dec(val);
            isurus_str_dec(h);
            isurus_str_dec(prev);
            isurus_str_dec(key);
            isurus_str_dec(kind);
            isurus_str_dec(t);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    if ((!isurus_ct_eq_str(prev, (c_in).last_hash))) {
        {
            isurus_res_PulseCollector_str __isurus_ret = isurus_res_PulseCollector_str_err("pulse WAL prev_hash mismatch");
            isurus_str_dec(val);
            isurus_str_dec(h);
            isurus_str_dec(prev);
            isurus_str_dec(key);
            isurus_str_dec(kind);
            isurus_str_dec(t);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    isurus_str __isurus_stmp_17 = isurus_fn_pulse_frame_hash(seq, ts_ms, kind, key, val, prev);
    bool __isurus_cond_18 = (!isurus_ct_eq_str(h, __isurus_stmp_17));
    isurus_str_dec(__isurus_stmp_17);
    if (__isurus_cond_18) {
        {
            isurus_res_PulseCollector_str __isurus_ret = isurus_res_PulseCollector_str_err("pulse WAL tamper detected");
            isurus_str_dec(val);
            isurus_str_dec(h);
            isurus_str_dec(prev);
            isurus_str_dec(key);
            isurus_str_dec(kind);
            isurus_str_dec(t);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    isurus_struct_PulseCollector c = isurus_struct_PulseCollector_inc(c_in);
    c.seq = seq;
    { isurus_str _isurus_next_s = isurus_str_inc(h); isurus_str_dec(c.last_hash); c.last_hash = _isurus_next_s; }
    if (isurus_str_eq(kind, "METRIC")) {
        (c).latest_metrics = isurus_map_str_i64_set((c).latest_metrics, key, isurus_fn_parse_i64(val));
        c.metrics_ingested = isurus_i64_add((c).metrics_ingested, ((int64_t)1LL));
    }
    if (isurus_str_eq(kind, "LOG")) {
        c.logs_ingested = isurus_i64_add((c).logs_ingested, ((int64_t)1LL));
    }
    if (isurus_str_eq(kind, "AUDIT")) {
        c.audits_ingested = isurus_i64_add((c).audits_ingested, ((int64_t)1LL));
    }
    {
        isurus_res_PulseCollector_str __isurus_ret = isurus_res_PulseCollector_str_ok(c);
        isurus_str_dec(val);
        isurus_str_dec(h);
        isurus_str_dec(prev);
        isurus_str_dec(key);
        isurus_str_dec(kind);
        isurus_str_dec(t);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_struct_PulseCollector_dec(c);
    isurus_str_dec(val);
    isurus_str_dec(h);
    isurus_str_dec(prev);
    isurus_str_dec(key);
    isurus_str_dec(kind);
    isurus_str_dec(t);
    isurus_frame_pop();
}

isurus_res_PulseCollector_str isurus_fn_pulse_open(isurus_str dir) {
    isurus_frame_push("pulse_open", "main.nc", 63);
    if ((!isurus_fs_exists(dir))) {
        isurus_res_i64_str mk = isurus_stdlib_fs_mkdir(dir);
        {
            isurus_res_i64_str __isurus_match_19 = isurus_res_i64_str_inc(mk);
            if (__isurus_match_19.is_ok) {
            }
            else if (!__isurus_match_19.is_ok) {
                isurus_str e = __isurus_match_19.data.err;
                {
                    isurus_res_PulseCollector_str __isurus_ret = isurus_res_PulseCollector_str_err(isurus_str_inc(e));
                    isurus_res_i64_str_dec(__isurus_match_19);
                    isurus_res_i64_str_dec(mk);
                    isurus_frame_pop();
                    return __isurus_ret;
                }
            }
            else { abort(); }
            isurus_res_i64_str_dec(__isurus_match_19);
        }
        isurus_res_i64_str_dec(mk);
    }
    isurus_struct_PulseCollector c = isurus_fn_pulse_empty(dir);
    if (isurus_fs_exists((c).wal_path)) {
        isurus_res_str_str raw_r = isurus_stdlib_fs_read((c).wal_path);
        {
            isurus_res_str_str __isurus_match_20 = isurus_res_str_str_inc(raw_r);
            if (!__isurus_match_20.is_ok) {
                isurus_str e = __isurus_match_20.data.err;
                {
                    isurus_res_PulseCollector_str __isurus_ret = isurus_res_PulseCollector_str_err(isurus_str_inc(e));
                    isurus_res_str_str_dec(__isurus_match_20);
                    isurus_res_str_str_dec(raw_r);
                    isurus_struct_PulseCollector_dec(c);
                    isurus_frame_pop();
                    return __isurus_ret;
                }
            }
            else if (__isurus_match_20.is_ok) {
                isurus_str buf = __isurus_match_20.data.ok;
                int64_t pos = ((int64_t)0LL);
                int64_t total = isurus_str_len(buf);
                while ((pos < total)) {
                    int64_t nl = isurus_fn_find_char(buf, "\n", pos);
                    int64_t end = total;
                    if ((nl >= ((int64_t)0LL))) {
                        end = nl;
                    }
                    isurus_str __isurus_stmp_21 = isurus_str_slice(buf, pos, end);
                    isurus_res_PulseCollector_str ar = isurus_fn_pulse_apply_wal(c, __isurus_stmp_21);
                    isurus_str_dec(__isurus_stmp_21);
                    {
                        isurus_res_PulseCollector_str __isurus_match_22 = isurus_res_PulseCollector_str_inc(ar);
                        if (__isurus_match_22.is_ok) {
                            isurus_struct_PulseCollector nc = __isurus_match_22.data.ok;
                            { isurus_struct_PulseCollector __isurus_next_rc_23 = isurus_struct_PulseCollector_inc(nc); isurus_struct_PulseCollector_dec(c); c = __isurus_next_rc_23; }
                        }
                        else if (!__isurus_match_22.is_ok) {
                            isurus_str e = __isurus_match_22.data.err;
                            {
                                isurus_res_PulseCollector_str __isurus_ret = isurus_res_PulseCollector_str_err(isurus_str_inc(e));
                                isurus_res_PulseCollector_str_dec(__isurus_match_22);
                                isurus_res_PulseCollector_str_dec(ar);
                                isurus_res_str_str_dec(__isurus_match_20);
                                isurus_res_str_str_dec(raw_r);
                                isurus_struct_PulseCollector_dec(c);
                                isurus_frame_pop();
                                return __isurus_ret;
                            }
                        }
                        else { abort(); }
                        isurus_res_PulseCollector_str_dec(__isurus_match_22);
                    }
                    if ((nl < ((int64_t)0LL))) {
                        pos = total;
                    } else {
                        pos = isurus_i64_add(nl, ((int64_t)1LL));
                    }
                    isurus_res_PulseCollector_str_dec(ar);
                }
            }
            else { abort(); }
            isurus_res_str_str_dec(__isurus_match_20);
        }
        isurus_res_str_str_dec(raw_r);
    }
    {
        isurus_res_PulseCollector_str __isurus_ret = isurus_res_PulseCollector_str_ok(c);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_struct_PulseCollector_dec(c);
    isurus_frame_pop();
}

isurus_res_PulseCollector_str isurus_fn_pulse_append(isurus_struct_PulseCollector c_in, isurus_str kind, isurus_str key, isurus_str val) {
    isurus_frame_push("pulse_append", "main.nc", 92);
    isurus_str line = isurus_fn_pulse_encode_wal_line(isurus_i64_add((c_in).seq, ((int64_t)1LL)), isurus_clock_now_ms(), kind, key, val, (c_in).last_hash);
    isurus_res_i64_str ap = isurus_stdlib_fs_append((c_in).wal_path, line);
    {
        isurus_res_i64_str __isurus_match_24 = isurus_res_i64_str_inc(ap);
        if (!__isurus_match_24.is_ok) {
            isurus_str e = __isurus_match_24.data.err;
            {
                isurus_res_PulseCollector_str __isurus_ret = isurus_res_PulseCollector_str_err(isurus_str_inc(e));
                isurus_res_i64_str_dec(__isurus_match_24);
                isurus_res_i64_str_dec(ap);
                isurus_str_dec(line);
                isurus_frame_pop();
                return __isurus_ret;
            }
        }
        else if (__isurus_match_24.is_ok) {
            {
                isurus_res_PulseCollector_str __isurus_ret = isurus_fn_pulse_apply_wal(c_in, line);
                isurus_res_i64_str_dec(__isurus_match_24);
                isurus_res_i64_str_dec(ap);
                isurus_str_dec(line);
                isurus_frame_pop();
                return __isurus_ret;
            }
        }
        else { abort(); }
        isurus_res_i64_str_dec(__isurus_match_24);
    }
    isurus_res_i64_str_dec(ap);
    isurus_str_dec(line);
    isurus_frame_pop();
}

isurus_struct_IngestBatchLease isurus_fn_pulse_batch_begin(isurus_str batch_id) {
    {
        isurus_struct_IngestBatchLease __isurus_ret = ((isurus_struct_IngestBatchLease){ .token = isurus_str_inc(batch_id) });
        return __isurus_ret;
    }
}

isurus_res_PulseCollector_str isurus_fn_pulse_batch_commit(isurus_struct_PulseCollector c_in, isurus_struct_IngestBatchLease lease, isurus_str prom_text) {
    isurus_frame_push("pulse_batch_commit", "main.nc", 107);
    isurus_str _tok = isurus_str_inc((lease).token);
    isurus_struct_PulseCollector c = isurus_struct_PulseCollector_inc(c_in);
    int64_t total = isurus_str_len(prom_text);
    int64_t pos = ((int64_t)0LL);
    while ((pos < total)) {
        int64_t nl = isurus_fn_find_char(prom_text, "\n", pos);
        int64_t end = total;
        if ((nl >= ((int64_t)0LL))) {
            end = nl;
        }
        isurus_str __isurus_stmp_25 = isurus_str_slice(prom_text, pos, end);
        isurus_struct_PromSample s = isurus_fn_parse_prom_line(__isurus_stmp_25);
        isurus_str_dec(__isurus_stmp_25);
        if ((s).valid) {
            isurus_str __isurus_stmp_26 = isurus_i64_to_str((s).value);
            isurus_res_PulseCollector_str ar = isurus_fn_pulse_append(c, "METRIC", (s).name, __isurus_stmp_26);
            isurus_str_dec(__isurus_stmp_26);
            {
                isurus_res_PulseCollector_str __isurus_match_27 = isurus_res_PulseCollector_str_inc(ar);
                if (__isurus_match_27.is_ok) {
                    isurus_struct_PulseCollector nc = __isurus_match_27.data.ok;
                    { isurus_struct_PulseCollector __isurus_next_rc_28 = isurus_struct_PulseCollector_inc(nc); isurus_struct_PulseCollector_dec(c); c = __isurus_next_rc_28; }
                }
                else if (!__isurus_match_27.is_ok) {
                    isurus_str e = __isurus_match_27.data.err;
                    {
                        isurus_res_PulseCollector_str __isurus_ret = isurus_res_PulseCollector_str_err(isurus_str_inc(e));
                        isurus_res_PulseCollector_str_dec(__isurus_match_27);
                        isurus_res_PulseCollector_str_dec(ar);
                        isurus_struct_PromSample_dec(s);
                        isurus_struct_PulseCollector_dec(c);
                        isurus_str_dec(_tok);
                        isurus_frame_pop();
                        return __isurus_ret;
                    }
                }
                else { abort(); }
                isurus_res_PulseCollector_str_dec(__isurus_match_27);
            }
            isurus_res_PulseCollector_str_dec(ar);
        }
        if ((nl < ((int64_t)0LL))) {
            pos = total;
        } else {
            pos = isurus_i64_add(nl, ((int64_t)1LL));
        }
        isurus_struct_PromSample_dec(s);
    }
    {
        isurus_res_PulseCollector_str __isurus_ret = isurus_res_PulseCollector_str_ok(c);
        isurus_str_dec(_tok);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_struct_PulseCollector_dec(c);
    isurus_str_dec(_tok);
    isurus_frame_pop();
}

isurus_res_PulseCollector_str isurus_fn_pulse_ingest_audit(isurus_struct_PulseCollector c_in, isurus_str actor, isurus_str action, isurus_str resource) {
    isurus_frame_push("pulse_ingest_audit", "main.nc", 133);
    isurus_str __isurus_stmp_29 = isurus_str_concat(":", resource);
    isurus_str __isurus_stmp_30 = isurus_str_concat(action, __isurus_stmp_29);
    isurus_str __isurus_stmp_31 = isurus_str_concat(":", __isurus_stmp_30);
    isurus_str payload = isurus_str_concat(actor, __isurus_stmp_31);
    isurus_str_dec(__isurus_stmp_31);
    isurus_str_dec(__isurus_stmp_30);
    isurus_str_dec(__isurus_stmp_29);
    {
        isurus_res_PulseCollector_str __isurus_ret = isurus_fn_pulse_append(c_in, "AUDIT", resource, payload);
        isurus_str_dec(payload);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_str_dec(payload);
    isurus_frame_pop();
}

isurus_struct_PulseCollector isurus_fn_pulse_add_alert_rule(isurus_struct_PulseCollector c_in, isurus_str rule, isurus_str metric, isurus_str op, int64_t threshold) {
    isurus_frame_push("pulse_add_alert_rule", "main.nc", 140);
    isurus_struct_PulseCollector c = isurus_struct_PulseCollector_inc(c_in);
    if ((!(isurus_map_str_str_get((c).alert_metric, rule)).is_some)) {
        if ((isurus_str_len((c).alert_names_nl) == ((int64_t)0LL))) {
            { isurus_str _isurus_next_s = isurus_str_inc(rule); isurus_str_dec(c.alert_names_nl); c.alert_names_nl = _isurus_next_s; }
        } else {
            isurus_str __isurus_stmp_32 = isurus_str_concat("\n", rule);
            { isurus_str _isurus_next_s = isurus_str_concat((c).alert_names_nl, __isurus_stmp_32); isurus_str_dec(c.alert_names_nl); c.alert_names_nl = _isurus_next_s; }
            isurus_str_dec(__isurus_stmp_32);
        }
    }
    (c).alert_metric = isurus_map_str_str_set((c).alert_metric, rule, metric);
    (c).alert_op = isurus_map_str_str_set((c).alert_op, rule, op);
    (c).alert_threshold = isurus_map_str_i64_set((c).alert_threshold, rule, threshold);
    {
        isurus_struct_PulseCollector __isurus_ret = c;
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_struct_PulseCollector_dec(c);
    isurus_frame_pop();
}

isurus_str isurus_fn_pulse_eval_alerts_json(isurus_struct_PulseCollector c_in) {
    isurus_frame_push("pulse_eval_alerts_json", "main.nc", 152);
    isurus_str out = "[";
    bool first = true;
    int64_t total = isurus_str_len((c_in).alert_names_nl);
    int64_t pos = ((int64_t)0LL);
    while ((pos < total)) {
        int64_t nl = isurus_fn_find_char((c_in).alert_names_nl, "\n", pos);
        int64_t end = total;
        if ((nl >= ((int64_t)0LL))) {
            end = nl;
        }
        isurus_str rule = isurus_str_slice((c_in).alert_names_nl, pos, end);
        isurus_opt_str __isurus_opt_uwo_33 = isurus_map_str_str_get((c_in).alert_metric, rule);
        isurus_str __isurus_opt_val_34;
        if (__isurus_opt_uwo_33.is_some) {
            __isurus_opt_val_34 = isurus_str_inc(__isurus_opt_uwo_33.value);
        } else {
            __isurus_opt_val_34 = "";
        }
        isurus_str metric = __isurus_opt_val_34;
        isurus_opt_str __isurus_opt_uwo_35 = isurus_map_str_str_get((c_in).alert_op, rule);
        isurus_str __isurus_opt_val_36;
        if (__isurus_opt_uwo_35.is_some) {
            __isurus_opt_val_36 = isurus_str_inc(__isurus_opt_uwo_35.value);
        } else {
            __isurus_opt_val_36 = ">";
        }
        isurus_str op = __isurus_opt_val_36;
        isurus_opt_i64 __isurus_opt_uwo_37 = isurus_map_str_i64_get((c_in).alert_threshold, rule);
        int64_t __isurus_opt_val_38;
        if (__isurus_opt_uwo_37.is_some) {
            __isurus_opt_val_38 = __isurus_opt_uwo_37.value;
        } else {
            __isurus_opt_val_38 = ((int64_t)0LL);
        }
        int64_t thr = __isurus_opt_val_38;
        if ((!(!(isurus_map_str_i64_get((c_in).latest_metrics, metric)).is_some))) {
            isurus_opt_i64 __isurus_opt_uwo_39 = isurus_map_str_i64_get((c_in).latest_metrics, metric);
            int64_t __isurus_opt_val_40;
            if (__isurus_opt_uwo_39.is_some) {
                __isurus_opt_val_40 = __isurus_opt_uwo_39.value;
            } else {
                __isurus_opt_val_40 = ((int64_t)0LL);
            }
            int64_t val = __isurus_opt_val_40;
            if (isurus_fn_eval_threshold(val, op, thr)) {
                if ((!first)) {
                    out = isurus_str_concat_take(out, ",");
                }
                isurus_str __isurus_stmp_41 = isurus_fn_conduit_alert_envelope(rule, metric, val, thr);
                out = isurus_str_concat_take(out, __isurus_stmp_41);
                isurus_str_dec(__isurus_stmp_41);
                first = false;
            }
        }
        if ((nl < ((int64_t)0LL))) {
            pos = total;
        } else {
            pos = isurus_i64_add(nl, ((int64_t)1LL));
        }
        isurus_str_dec(op);
        isurus_str_dec(metric);
        isurus_str_dec(rule);
    }
    {
        isurus_str __isurus_ret = isurus_str_concat(out, "]");
        isurus_str_dec(out);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_str_dec(out);
    isurus_frame_pop();
}

isurus_struct_PulseStats isurus_fn_pulse_stats(isurus_struct_PulseCollector c) {
    {
        isurus_struct_PulseStats __isurus_ret = ((isurus_struct_PulseStats){ .seq = (c).seq, .metrics_ingested = (c).metrics_ingested, .logs_ingested = (c).logs_ingested, .audits_ingested = (c).audits_ingested, .alerts_fired = (c).alerts_fired, .merkle_root = isurus_str_inc((c).last_hash) });
        return __isurus_ret;
    }
}

isurus_struct_VerifyResult isurus_fn_pulse_verify_on_disk(isurus_struct_PulseCollector c) {
    isurus_frame_push("pulse_verify_on_disk", "main.nc", 189);
    isurus_res_PulseCollector_str re = isurus_fn_pulse_open((c).dir);
    {
        isurus_res_PulseCollector_str __isurus_match_42 = isurus_res_PulseCollector_str_inc(re);
        if (!__isurus_match_42.is_ok) {
            isurus_str e = __isurus_match_42.data.err;
            {
                isurus_struct_VerifyResult __isurus_ret = ((isurus_struct_VerifyResult){ .ok = false, .checked_frames = ((int64_t)0LL), .merkle_root = "", .err = isurus_str_inc(e) });
                isurus_res_PulseCollector_str_dec(__isurus_match_42);
                isurus_res_PulseCollector_str_dec(re);
                isurus_frame_pop();
                return __isurus_ret;
            }
        }
        else if (__isurus_match_42.is_ok) {
            isurus_struct_PulseCollector rc = __isurus_match_42.data.ok;
            {
                isurus_struct_VerifyResult __isurus_ret = ((isurus_struct_VerifyResult){ .ok = true, .checked_frames = (rc).seq, .merkle_root = isurus_str_inc((rc).last_hash), .err = "" });
                isurus_res_PulseCollector_str_dec(__isurus_match_42);
                isurus_res_PulseCollector_str_dec(re);
                isurus_frame_pop();
                return __isurus_ret;
            }
        }
        else { abort(); }
        isurus_res_PulseCollector_str_dec(__isurus_match_42);
    }
    isurus_res_PulseCollector_str_dec(re);
    isurus_frame_pop();
}

isurus_str isurus_fn_pulse_metrics_prom(isurus_struct_PulseCollector c) {
    isurus_frame_push("pulse_metrics_prom", "main.nc", 199);
    isurus_str out = "# TYPE pulse_metrics_ingested_total counter\npulse_metrics_ingested_total ";
    isurus_str __isurus_stmp_43 = isurus_i64_to_str((c).metrics_ingested);
    out = isurus_str_concat_take(out, __isurus_stmp_43);
    isurus_str_dec(__isurus_stmp_43);
    out = isurus_str_concat_take(out, "\n# TYPE pulse_logs_ingested_total counter\npulse_logs_ingested_total ");
    isurus_str __isurus_stmp_44 = isurus_i64_to_str((c).logs_ingested);
    out = isurus_str_concat_take(out, __isurus_stmp_44);
    isurus_str_dec(__isurus_stmp_44);
    out = isurus_str_concat_take(out, "\n# TYPE pulse_audits_ingested_total counter\npulse_audits_ingested_total ");
    isurus_str __isurus_stmp_45 = isurus_i64_to_str((c).audits_ingested);
    out = isurus_str_concat_take(out, __isurus_stmp_45);
    isurus_str_dec(__isurus_stmp_45);
    {
        isurus_str __isurus_ret = isurus_str_concat(out, "\n");
        isurus_str_dec(out);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_str_dec(out);
    isurus_frame_pop();
}

#if defined(__clang__)
#pragma clang diagnostic pop
#endif

