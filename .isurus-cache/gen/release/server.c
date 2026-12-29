#include "isurus_shared.h"
#include "types.h"
#include "merkle.h"
#include "prom_parser.h"
#include "engine.h"
#include "pql.h"
#include "nc_reflex.h"
#include "server.h"

#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused-function"
#pragma clang diagnostic ignored "-Wparentheses-equality"
#endif
isurus_str isurus_fn_http_extract_body(isurus_str raw_req) {
    isurus_frame_push("http_extract_body", "main.nc", 15);
    int64_t n = isurus_str_len(raw_req);
    int64_t i = ((int64_t)0LL);
    while ((isurus_i64_add(i, ((int64_t)3LL)) < n)) {
        isurus_str __isurus_stmp_110 = isurus_str_slice(raw_req, i, isurus_i64_add(i, ((int64_t)4LL)));
        bool __isurus_cond_111 = isurus_str_eq(__isurus_stmp_110, "\r\n\r\n");
        isurus_str_dec(__isurus_stmp_110);
        if (__isurus_cond_111) {
            {
                isurus_str __isurus_ret = isurus_str_slice(raw_req, isurus_i64_add(i, ((int64_t)4LL)), n);
                isurus_frame_pop();
                return __isurus_ret;
            }
        }
        i = isurus_i64_add(i, ((int64_t)1LL));
    }
    {
        isurus_str __isurus_ret = "";
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_frame_pop();
}

isurus_str isurus_fn_http_resp(int64_t status, isurus_str content_type, isurus_str body) {
    isurus_frame_push("http_resp", "main.nc", 25);
    isurus_str reason = isurus_http_status_reason(status);
    isurus_str r = "HTTP/1.1 ";
    isurus_str __isurus_stmp_112 = isurus_i64_to_str(status);
    r = isurus_str_concat_take(r, __isurus_stmp_112);
    isurus_str_dec(__isurus_stmp_112);
    r = isurus_str_concat_take(r, " ");
    r = isurus_str_concat_take(r, reason);
    r = isurus_str_concat_take(r, "\r\nContent-Type: ");
    r = isurus_str_concat_take(r, content_type);
    r = isurus_str_concat_take(r, "\r\nContent-Length: ");
    isurus_str __isurus_stmp_113 = isurus_i64_to_str(isurus_str_len(body));
    r = isurus_str_concat_take(r, __isurus_stmp_113);
    isurus_str_dec(__isurus_stmp_113);
    r = isurus_str_concat_take(r, "\r\nConnection: close\r\n\r\n");
    {
        isurus_str __isurus_ret = isurus_str_concat(r, body);
        isurus_str_dec(r);
        isurus_str_dec(reason);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_str_dec(r);
    isurus_str_dec(reason);
    isurus_frame_pop();
}

isurus_str isurus_fn_http_extract_header(isurus_str raw_req, isurus_str header_name) {
    isurus_frame_push("http_extract_header", "main.nc", 39);
    isurus_str prefix = isurus_str_concat(header_name, ":");
    int64_t plen = isurus_str_len(prefix);
    int64_t n = isurus_str_len(raw_req);
    int64_t pos = ((int64_t)0LL);
    while ((pos < n)) {
        int64_t eol = isurus_fn_find_char(raw_req, "\n", pos);
        int64_t end = n;
        if ((eol >= ((int64_t)0LL))) {
            end = eol;
        }
        isurus_str __isurus_stmp_114 = isurus_str_slice(raw_req, pos, end);
        isurus_str line = isurus_str_trim(__isurus_stmp_114);
        isurus_str_dec(__isurus_stmp_114);
        if ((isurus_str_len(line) == ((int64_t)0LL))) {
            {
                isurus_str __isurus_ret = "";
                isurus_str_dec(line);
                isurus_str_dec(prefix);
                isurus_frame_pop();
                return __isurus_ret;
            }
        }
        bool __isurus_sc_116 = (isurus_str_len(line) >= plen);
        if (__isurus_sc_116) {
            isurus_str __isurus_stmp_115 = isurus_str_slice(line, ((int64_t)0LL), plen);
            __isurus_sc_116 = isurus_str_eq(__isurus_stmp_115, prefix);
            isurus_str_dec(__isurus_stmp_115);
        }
        if (__isurus_sc_116) {
            isurus_str __isurus_stmp_117 = isurus_str_slice(line, plen, isurus_str_len(line));
            {
                isurus_str __isurus_ret = isurus_str_trim(__isurus_stmp_117);
                isurus_str_dec(__isurus_stmp_117);
                isurus_str_dec(line);
                isurus_str_dec(prefix);
                isurus_frame_pop();
                return __isurus_ret;
            }
        }
        if ((eol < ((int64_t)0LL))) {
            {
                isurus_str __isurus_ret = "";
                isurus_str_dec(line);
                isurus_str_dec(prefix);
                isurus_frame_pop();
                return __isurus_ret;
            }
        }
        pos = isurus_i64_add(eol, ((int64_t)1LL));
        isurus_str_dec(line);
    }
    {
        isurus_str __isurus_ret = "";
        isurus_str_dec(prefix);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_str_dec(prefix);
    isurus_frame_pop();
}

bool isurus_fn_http_verify_bearer(isurus_str raw_req, isurus_str expected_token) {
    isurus_frame_push("http_verify_bearer", "main.nc", 59);
    if ((isurus_str_len(expected_token) == ((int64_t)0LL))) {
        {
            bool __isurus_ret = true;
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    isurus_str auth = isurus_fn_http_extract_header(raw_req, "Authorization");
    if ((!isurus_str_starts_with(auth, "Bearer "))) {
        {
            bool __isurus_ret = false;
            isurus_str_dec(auth);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    isurus_str __isurus_stmp_118 = isurus_str_slice(auth, ((int64_t)7LL), isurus_str_len(auth));
    {
        bool __isurus_ret = isurus_ct_eq_str(__isurus_stmp_118, expected_token);
        isurus_str_dec(__isurus_stmp_118);
        isurus_str_dec(auth);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_str_dec(auth);
    isurus_frame_pop();
}

isurus_struct_HttpDispatchResult isurus_fn_pulse_http_dispatch(isurus_struct_PulseCollector c_in, isurus_str raw_req, isurus_str auth_token) {
    isurus_frame_push("pulse_http_dispatch", "main.nc", 66);
    isurus_str method = isurus_http_parse_method(raw_req);
    isurus_str path = isurus_http_parse_path(raw_req);
    isurus_str body = isurus_fn_http_extract_body(raw_req);
    if (isurus_str_eq(path, "/health")) {
        {
            isurus_struct_HttpDispatchResult __isurus_ret = ((isurus_struct_HttpDispatchResult){ .col = isurus_struct_PulseCollector_inc(c_in), .response = isurus_fn_http_resp(((int64_t)200LL), "application/json", "{\"ok\":true,\"engine\":\"pulse\",\"version\":\"0.2.0\"}") });
            isurus_str_dec(body);
            isurus_str_dec(path);
            isurus_str_dec(method);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    if ((!isurus_fn_http_verify_bearer(raw_req, auth_token))) {
        {
            isurus_struct_HttpDispatchResult __isurus_ret = ((isurus_struct_HttpDispatchResult){ .col = isurus_struct_PulseCollector_inc(c_in), .response = isurus_fn_http_resp(((int64_t)401LL), "application/json", "{\"ok\":false,\"error\":\"unauthorized\"}") });
            isurus_str_dec(body);
            isurus_str_dec(path);
            isurus_str_dec(method);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    if (isurus_str_eq(path, "/metrics")) {
        isurus_str __isurus_stmp_119 = isurus_fn_pulse_metrics_prom(c_in);
        {
            isurus_struct_HttpDispatchResult __isurus_ret = ((isurus_struct_HttpDispatchResult){ .col = isurus_struct_PulseCollector_inc(c_in), .response = isurus_fn_http_resp(((int64_t)200LL), "text/plain; version=0.0.4", __isurus_stmp_119) });
            isurus_str_dec(__isurus_stmp_119);
            isurus_str_dec(body);
            isurus_str_dec(path);
            isurus_str_dec(method);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    if ((isurus_str_eq(path, "/cmd") && isurus_str_eq(method, "POST"))) {
        isurus_struct_PqlResult pr = isurus_fn_pulse_exec_pql(c_in, body);
        {
            isurus_struct_HttpDispatchResult __isurus_ret = ((isurus_struct_HttpDispatchResult){ .col = isurus_struct_PulseCollector_inc((pr).col), .response = isurus_fn_http_resp((pr).status, "application/json", (pr).body_json) });
            isurus_struct_PqlResult_dec(pr);
            isurus_str_dec(body);
            isurus_str_dec(path);
            isurus_str_dec(method);
            isurus_frame_pop();
            return __isurus_ret;
        }
        isurus_struct_PqlResult_dec(pr);
    }
    if ((isurus_str_eq(path, "/ingest/metrics") && isurus_str_eq(method, "POST"))) {
        isurus_str __isurus_stmp_120 = isurus_i64_to_str(isurus_clock_now_ms());
        isurus_struct_IngestBatchLease lease = isurus_fn_pulse_batch_begin(__isurus_stmp_120);
        isurus_str_dec(__isurus_stmp_120);
        isurus_res_PulseCollector_str cr = isurus_fn_pulse_batch_commit(c_in, lease, body);
        {
            isurus_res_PulseCollector_str __isurus_match_121 = isurus_res_PulseCollector_str_inc(cr);
            if (__isurus_match_121.is_ok) {
                isurus_struct_PulseCollector nc = __isurus_match_121.data.ok;
                isurus_str __isurus_stmp_122 = isurus_i64_to_str((nc).metrics_ingested);
                isurus_str __isurus_stmp_123 = isurus_str_concat(__isurus_stmp_122, "}");
                isurus_str __isurus_stmp_124 = isurus_str_concat("{\"ok\":true,\"metrics\":", __isurus_stmp_123);
                {
                    isurus_struct_HttpDispatchResult __isurus_ret = ((isurus_struct_HttpDispatchResult){ .col = isurus_struct_PulseCollector_inc(nc), .response = isurus_fn_http_resp(((int64_t)200LL), "application/json", __isurus_stmp_124) });
                    isurus_str_dec(__isurus_stmp_124);
                    isurus_str_dec(__isurus_stmp_123);
                    isurus_str_dec(__isurus_stmp_122);
                    isurus_res_PulseCollector_str_dec(__isurus_match_121);
                    isurus_res_PulseCollector_str_dec(cr);
                    isurus_struct_IngestBatchLease_dec(lease);
                    isurus_str_dec(body);
                    isurus_str_dec(path);
                    isurus_str_dec(method);
                    isurus_frame_pop();
                    return __isurus_ret;
                }
            }
            else if (!__isurus_match_121.is_ok) {
                isurus_str e = __isurus_match_121.data.err;
                isurus_str __isurus_stmp_125 = isurus_raw_json_quote(e);
                isurus_str __isurus_stmp_126 = isurus_str_concat(__isurus_stmp_125, "}");
                isurus_str __isurus_stmp_127 = isurus_str_concat("{\"ok\":false,\"error\":", __isurus_stmp_126);
                {
                    isurus_struct_HttpDispatchResult __isurus_ret = ((isurus_struct_HttpDispatchResult){ .col = isurus_struct_PulseCollector_inc(c_in), .response = isurus_fn_http_resp(((int64_t)400LL), "application/json", __isurus_stmp_127) });
                    isurus_str_dec(__isurus_stmp_127);
                    isurus_str_dec(__isurus_stmp_126);
                    isurus_str_dec(__isurus_stmp_125);
                    isurus_res_PulseCollector_str_dec(__isurus_match_121);
                    isurus_res_PulseCollector_str_dec(cr);
                    isurus_struct_IngestBatchLease_dec(lease);
                    isurus_str_dec(body);
                    isurus_str_dec(path);
                    isurus_str_dec(method);
                    isurus_frame_pop();
                    return __isurus_ret;
                }
            }
            else { abort(); }
            isurus_res_PulseCollector_str_dec(__isurus_match_121);
        }
        isurus_res_PulseCollector_str_dec(cr);
        isurus_struct_IngestBatchLease_dec(lease);
    }
    if ((isurus_str_eq(path, "/ingest/logs") && isurus_str_eq(method, "POST"))) {
        isurus_res_PulseCollector_str lr = isurus_fn_pulse_append(c_in, "LOG", "info", body);
        {
            isurus_res_PulseCollector_str __isurus_match_128 = isurus_res_PulseCollector_str_inc(lr);
            if (__isurus_match_128.is_ok) {
                isurus_struct_PulseCollector nc = __isurus_match_128.data.ok;
                isurus_str __isurus_stmp_129 = isurus_i64_to_str((nc).logs_ingested);
                isurus_str __isurus_stmp_130 = isurus_str_concat(__isurus_stmp_129, "}");
                isurus_str __isurus_stmp_131 = isurus_str_concat("{\"ok\":true,\"logs\":", __isurus_stmp_130);
                {
                    isurus_struct_HttpDispatchResult __isurus_ret = ((isurus_struct_HttpDispatchResult){ .col = isurus_struct_PulseCollector_inc(nc), .response = isurus_fn_http_resp(((int64_t)200LL), "application/json", __isurus_stmp_131) });
                    isurus_str_dec(__isurus_stmp_131);
                    isurus_str_dec(__isurus_stmp_130);
                    isurus_str_dec(__isurus_stmp_129);
                    isurus_res_PulseCollector_str_dec(__isurus_match_128);
                    isurus_res_PulseCollector_str_dec(lr);
                    isurus_str_dec(body);
                    isurus_str_dec(path);
                    isurus_str_dec(method);
                    isurus_frame_pop();
                    return __isurus_ret;
                }
            }
            else if (!__isurus_match_128.is_ok) {
                isurus_str e = __isurus_match_128.data.err;
                isurus_str __isurus_stmp_132 = isurus_raw_json_quote(e);
                isurus_str __isurus_stmp_133 = isurus_str_concat(__isurus_stmp_132, "}");
                isurus_str __isurus_stmp_134 = isurus_str_concat("{\"ok\":false,\"error\":", __isurus_stmp_133);
                {
                    isurus_struct_HttpDispatchResult __isurus_ret = ((isurus_struct_HttpDispatchResult){ .col = isurus_struct_PulseCollector_inc(c_in), .response = isurus_fn_http_resp(((int64_t)400LL), "application/json", __isurus_stmp_134) });
                    isurus_str_dec(__isurus_stmp_134);
                    isurus_str_dec(__isurus_stmp_133);
                    isurus_str_dec(__isurus_stmp_132);
                    isurus_res_PulseCollector_str_dec(__isurus_match_128);
                    isurus_res_PulseCollector_str_dec(lr);
                    isurus_str_dec(body);
                    isurus_str_dec(path);
                    isurus_str_dec(method);
                    isurus_frame_pop();
                    return __isurus_ret;
                }
            }
            else { abort(); }
            isurus_res_PulseCollector_str_dec(__isurus_match_128);
        }
        isurus_res_PulseCollector_str_dec(lr);
    }
    if ((isurus_str_eq(path, "/ingest/audit") && isurus_str_eq(method, "POST"))) {
        isurus_res_PulseCollector_str ar = isurus_fn_pulse_ingest_audit(c_in, "http", "event", body);
        {
            isurus_res_PulseCollector_str __isurus_match_135 = isurus_res_PulseCollector_str_inc(ar);
            if (__isurus_match_135.is_ok) {
                isurus_struct_PulseCollector nc = __isurus_match_135.data.ok;
                isurus_str __isurus_stmp_136 = isurus_raw_json_quote((nc).last_hash);
                isurus_str __isurus_stmp_137 = isurus_str_concat(__isurus_stmp_136, "}");
                isurus_str __isurus_stmp_138 = isurus_str_concat("{\"ok\":true,\"merkle_root\":", __isurus_stmp_137);
                {
                    isurus_struct_HttpDispatchResult __isurus_ret = ((isurus_struct_HttpDispatchResult){ .col = isurus_struct_PulseCollector_inc(nc), .response = isurus_fn_http_resp(((int64_t)200LL), "application/json", __isurus_stmp_138) });
                    isurus_str_dec(__isurus_stmp_138);
                    isurus_str_dec(__isurus_stmp_137);
                    isurus_str_dec(__isurus_stmp_136);
                    isurus_res_PulseCollector_str_dec(__isurus_match_135);
                    isurus_res_PulseCollector_str_dec(ar);
                    isurus_str_dec(body);
                    isurus_str_dec(path);
                    isurus_str_dec(method);
                    isurus_frame_pop();
                    return __isurus_ret;
                }
            }
            else if (!__isurus_match_135.is_ok) {
                isurus_str e = __isurus_match_135.data.err;
                isurus_str __isurus_stmp_139 = isurus_raw_json_quote(e);
                isurus_str __isurus_stmp_140 = isurus_str_concat(__isurus_stmp_139, "}");
                isurus_str __isurus_stmp_141 = isurus_str_concat("{\"ok\":false,\"error\":", __isurus_stmp_140);
                {
                    isurus_struct_HttpDispatchResult __isurus_ret = ((isurus_struct_HttpDispatchResult){ .col = isurus_struct_PulseCollector_inc(c_in), .response = isurus_fn_http_resp(((int64_t)400LL), "application/json", __isurus_stmp_141) });
                    isurus_str_dec(__isurus_stmp_141);
                    isurus_str_dec(__isurus_stmp_140);
                    isurus_str_dec(__isurus_stmp_139);
                    isurus_res_PulseCollector_str_dec(__isurus_match_135);
                    isurus_res_PulseCollector_str_dec(ar);
                    isurus_str_dec(body);
                    isurus_str_dec(path);
                    isurus_str_dec(method);
                    isurus_frame_pop();
                    return __isurus_ret;
                }
            }
            else { abort(); }
            isurus_res_PulseCollector_str_dec(__isurus_match_135);
        }
        isurus_res_PulseCollector_str_dec(ar);
    }
    if (isurus_str_eq(path, "/alerts")) {
        isurus_str __isurus_stmp_142 = isurus_fn_pulse_eval_alerts_json(c_in);
        {
            isurus_struct_HttpDispatchResult __isurus_ret = ((isurus_struct_HttpDispatchResult){ .col = isurus_struct_PulseCollector_inc(c_in), .response = isurus_fn_http_resp(((int64_t)200LL), "application/json", __isurus_stmp_142) });
            isurus_str_dec(__isurus_stmp_142);
            isurus_str_dec(body);
            isurus_str_dec(path);
            isurus_str_dec(method);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    if ((isurus_str_eq(path, "/reflex/analyze") && isurus_str_eq(method, "POST"))) {
        isurus_str __isurus_stmp_143 = isurus_fn_pulse_reflex_analyze_json(body);
        {
            isurus_struct_HttpDispatchResult __isurus_ret = ((isurus_struct_HttpDispatchResult){ .col = isurus_struct_PulseCollector_inc(c_in), .response = isurus_fn_http_resp(((int64_t)200LL), "application/json", __isurus_stmp_143) });
            isurus_str_dec(__isurus_stmp_143);
            isurus_str_dec(body);
            isurus_str_dec(path);
            isurus_str_dec(method);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    if (isurus_str_eq(path, "/verify")) {
        isurus_struct_VerifyResult vr = isurus_fn_pulse_verify_on_disk(c_in);
        isurus_str __isurus_stmp_144 = isurus_raw_json_encode_bool((vr).ok);
        isurus_str __isurus_stmp_145 = isurus_i64_to_str((vr).checked_frames);
        isurus_str __isurus_stmp_146 = isurus_str_concat(__isurus_stmp_145, "}");
        isurus_str __isurus_stmp_147 = isurus_str_concat(",\"frames\":", __isurus_stmp_146);
        isurus_str __isurus_stmp_148 = isurus_str_concat(__isurus_stmp_144, __isurus_stmp_147);
        isurus_str __isurus_stmp_149 = isurus_str_concat("{\"ok\":", __isurus_stmp_148);
        {
            isurus_struct_HttpDispatchResult __isurus_ret = ((isurus_struct_HttpDispatchResult){ .col = isurus_struct_PulseCollector_inc(c_in), .response = isurus_fn_http_resp(((int64_t)200LL), "application/json", __isurus_stmp_149) });
            isurus_str_dec(__isurus_stmp_149);
            isurus_str_dec(__isurus_stmp_148);
            isurus_str_dec(__isurus_stmp_147);
            isurus_str_dec(__isurus_stmp_146);
            isurus_str_dec(__isurus_stmp_145);
            isurus_str_dec(__isurus_stmp_144);
            isurus_struct_VerifyResult_dec(vr);
            isurus_str_dec(body);
            isurus_str_dec(path);
            isurus_str_dec(method);
            isurus_frame_pop();
            return __isurus_ret;
        }
        isurus_struct_VerifyResult_dec(vr);
    }
    {
        isurus_struct_HttpDispatchResult __isurus_ret = ((isurus_struct_HttpDispatchResult){ .col = isurus_struct_PulseCollector_inc(c_in), .response = isurus_fn_http_resp(((int64_t)404LL), "application/json", "{\"ok\":false,\"error\":\"route not found\"}") });
        isurus_str_dec(body);
        isurus_str_dec(path);
        isurus_str_dec(method);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_str_dec(body);
    isurus_str_dec(path);
    isurus_str_dec(method);
    isurus_frame_pop();
}

isurus_str isurus_fn_pulse_reflex_analyze_json(isurus_str body) {
    isurus_frame_push("pulse_reflex_analyze_json", "main.nc", 122);
    isurus_str __isurus_stmp_150 = isurus_str_trim(body);
    isurus_vec_str lines = isurus_stdlib_str_split(__isurus_stmp_150, "\n");
    isurus_str_dec(__isurus_stmp_150);
    isurus_struct_WelfordState w = isurus_fn_welford_new();
    isurus_struct_EwmaState ew = isurus_fn_ewma_new(((double)0.4));
    isurus_struct_CusumState cu = isurus_fn_cusum_new(((double)0.0), ((double)0.5), ((double)5.0));
    double last_val = ((double)0.0);
    int64_t seen = ((int64_t)0LL);
    int64_t i = ((int64_t)0LL);
    while ((i < isurus_vec_str_len(lines))) {
        isurus_str tok = isurus_str_trim(isurus_vec_str_at_unchecked(lines, i));
        if ((isurus_str_len(tok) > ((int64_t)0LL))) {
            double v = isurus_i64_to_f64(isurus_fn_parse_i64(tok));
            if ((seen == ((int64_t)0LL))) {
                cu = isurus_fn_cusum_new(v, ((double)1.0), ((double)8.0));
            }
            if (((i + ((int64_t)1LL)) < isurus_vec_str_len(lines))) {
                w = isurus_fn_welford_update(w, v);
            }
            ew = isurus_fn_ewma_update(ew, v);
            cu = isurus_fn_cusum_update(cu, v);
            last_val = v;
            seen = isurus_i64_add(seen, ((int64_t)1LL));
        }
        i = (i + ((int64_t)1LL));
        isurus_str_dec(tok);
    }
    double z = isurus_fn_welford_z_score(w, last_val);
    bool is_anom = ((isurus_fn_math_abs_f64(z) >= ((double)3.0)) || isurus_fn_cusum_is_alarm(cu));
    isurus_str __isurus_stmp_151 = isurus_i64_to_str(seen);
    isurus_str s1 = isurus_str_concat("{\"ok\":true,\"count\":", __isurus_stmp_151);
    isurus_str_dec(__isurus_stmp_151);
    isurus_str __isurus_stmp_152 = isurus_f64_to_str(isurus_fn_welford_mean(w));
    isurus_str __isurus_stmp_153 = isurus_str_concat(",\"mean\":", __isurus_stmp_152);
    isurus_str s2 = isurus_str_concat(s1, __isurus_stmp_153);
    isurus_str_dec(__isurus_stmp_153);
    isurus_str_dec(__isurus_stmp_152);
    isurus_str __isurus_stmp_154 = isurus_f64_to_str(isurus_fn_welford_std(w));
    isurus_str __isurus_stmp_155 = isurus_str_concat(",\"std\":", __isurus_stmp_154);
    isurus_str s3 = isurus_str_concat(s2, __isurus_stmp_155);
    isurus_str_dec(__isurus_stmp_155);
    isurus_str_dec(__isurus_stmp_154);
    isurus_str __isurus_stmp_156 = isurus_f64_to_str(z);
    isurus_str __isurus_stmp_157 = isurus_str_concat(",\"z_score\":", __isurus_stmp_156);
    isurus_str s4 = isurus_str_concat(s3, __isurus_stmp_157);
    isurus_str_dec(__isurus_stmp_157);
    isurus_str_dec(__isurus_stmp_156);
    isurus_str __isurus_stmp_158 = isurus_f64_to_str((ew).value);
    isurus_str __isurus_stmp_159 = isurus_str_concat(",\"ewma\":", __isurus_stmp_158);
    isurus_str s5 = isurus_str_concat(s4, __isurus_stmp_159);
    isurus_str_dec(__isurus_stmp_159);
    isurus_str_dec(__isurus_stmp_158);
    isurus_str __isurus_stmp_160 = isurus_raw_json_encode_bool(isurus_fn_cusum_is_alarm(cu));
    isurus_str __isurus_stmp_161 = isurus_str_concat(",\"cusum_alarm\":", __isurus_stmp_160);
    isurus_str s6 = isurus_str_concat(s5, __isurus_stmp_161);
    isurus_str_dec(__isurus_stmp_161);
    isurus_str_dec(__isurus_stmp_160);
    isurus_str __isurus_stmp_162 = isurus_raw_json_encode_bool(is_anom);
    isurus_str __isurus_stmp_163 = isurus_str_concat(__isurus_stmp_162, "}");
    isurus_str __isurus_stmp_164 = isurus_str_concat(",\"anomaly\":", __isurus_stmp_163);
    {
        isurus_str __isurus_ret = isurus_str_concat(s6, __isurus_stmp_164);
        isurus_str_dec(__isurus_stmp_164);
        isurus_str_dec(__isurus_stmp_163);
        isurus_str_dec(__isurus_stmp_162);
        isurus_str_dec(s6);
        isurus_str_dec(s5);
        isurus_str_dec(s4);
        isurus_str_dec(s3);
        isurus_str_dec(s2);
        isurus_str_dec(s1);
        isurus_vec_str_dec(lines);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_str_dec(s6);
    isurus_str_dec(s5);
    isurus_str_dec(s4);
    isurus_str_dec(s3);
    isurus_str_dec(s2);
    isurus_str_dec(s1);
    isurus_vec_str_dec(lines);
    isurus_frame_pop();
}

isurus_res_i64_str isurus_fn_pulse_serve(isurus_struct_PulseCollector c_in, isurus_str host, int64_t port, int64_t max_reqs, int64_t timeout_ms, isurus_str auth_token) {
    isurus_frame_push("pulse_serve", "main.nc", 158);
    isurus_struct_PulseCollector c = isurus_struct_PulseCollector_inc(c_in);
    int64_t listen_fd = isurus_tcp_listen_addr(host, port);
    if ((listen_fd < ((int64_t)0LL))) {
        {
            isurus_res_i64_str __isurus_ret = isurus_res_i64_str_err("failed to bind TCP listener");
            isurus_struct_PulseCollector_dec(c);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    int64_t bound = isurus_tcp_listen_port(listen_fd);
    isurus_str __isurus_stmp_165 = isurus_str_concat("Pulse Telemetry v0.2.0 listening on http://", host);
    isurus_str __isurus_stmp_166 = isurus_i64_to_str(bound);
    isurus_str __isurus_stmp_167 = isurus_str_concat(":", __isurus_stmp_166);
    { isurus_str __isurus_ptmp_168 = isurus_str_concat(__isurus_stmp_165, __isurus_stmp_167); isurus_print(__isurus_ptmp_168); isurus_str_dec(__isurus_ptmp_168); }
    isurus_str_dec(__isurus_stmp_167);
    isurus_str_dec(__isurus_stmp_166);
    isurus_str_dec(__isurus_stmp_165);
    int64_t served = ((int64_t)0LL);
    bool running = true;
    while (running) {
        int64_t cli_fd = isurus_tcp_accept_timeout(listen_fd, timeout_ms);
        if ((cli_fd >= ((int64_t)0LL))) {
            int64_t _rc = isurus_http_set_sock_timeouts(cli_fd, timeout_ms, timeout_ms);
            isurus_str raw_req = isurus_reactor_recv_nb(cli_fd, ((int64_t)65536LL));
            if ((isurus_str_len(raw_req) > ((int64_t)0LL))) {
                isurus_struct_HttpDispatchResult disp = isurus_fn_pulse_http_dispatch(c, raw_req, auth_token);
                { isurus_struct_PulseCollector __isurus_next_rc_169 = isurus_struct_PulseCollector_inc((disp).col); isurus_struct_PulseCollector_dec(c); c = __isurus_next_rc_169; }
                int64_t __isurus_tcp_w_170 = isurus_raw_tcp_write_all_timeout(cli_fd, (disp).response, timeout_ms);
                isurus_res_i64_str _wr = (__isurus_tcp_w_170 >= 0 ? isurus_res_i64_str_ok(__isurus_tcp_w_170) : isurus_res_i64_str_err("tcp_write_all_timeout failed"));
                served = isurus_i64_add(served, ((int64_t)1LL));
                isurus_res_i64_str_dec(_wr);
                isurus_struct_HttpDispatchResult_dec(disp);
            }
            isurus_tcp_close(cli_fd);
            isurus_str_dec(raw_req);
        }
        if (((max_reqs > ((int64_t)0LL)) && (served >= max_reqs))) {
            running = false;
        }
    }
    isurus_tcp_close(listen_fd);
    {
        isurus_res_i64_str __isurus_ret = isurus_res_i64_str_ok(served);
        isurus_struct_PulseCollector_dec(c);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_struct_PulseCollector_dec(c);
    isurus_frame_pop();
}

#if defined(__clang__)
#pragma clang diagnostic pop
#endif

