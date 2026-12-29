#include "isurus_shared.h"
#include "types.h"
#include "merkle.h"
#include "prom_parser.h"
#include "engine.h"
#include "pql.h"
#include "server.h"
#include "main.h"

#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused-function"
#pragma clang diagnostic ignored "-Wparentheses-equality"
#endif
void isurus_fn_print_usage(void) {
    isurus_frame_push("print_usage", "main.nc", 10);
    isurus_print("Pulse v0.2.0 — Lightweight Telemetry & Tamper-Evident Audit Collector (Pure NC)");
    isurus_print("Commands: init | exec --q <PulseQL> | stats | verify | metrics | serve --dir <path> [--port 7436] [--auth-token <tok>]");
    isurus_frame_pop();
}

int main(int argc, char** argv) {
  isurus_init_args(argc, argv);
  isurus_frame_push("main", "main.nc", 15);
    if ((isurus_args_len() < ((int64_t)2LL))) {
        isurus_fn_print_usage();
        {
            int __isurus_ret = ((int64_t)0LL);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    isurus_opt_str __isurus_opt_uwo_171 = isurus_stdlib_args_get(((int64_t)1LL));
    isurus_str __isurus_opt_val_172;
    if (__isurus_opt_uwo_171.is_some) {
        __isurus_opt_val_172 = isurus_str_inc(__isurus_opt_uwo_171.value);
    } else {
        __isurus_opt_val_172 = "";
    }
    isurus_opt_str_dec(__isurus_opt_uwo_171);
    isurus_str cmd = __isurus_opt_val_172;
    isurus_opt_str __isurus_opt_uwo_173 = isurus_stdlib_cli_flag("--dir");
    isurus_str __isurus_opt_val_174;
    if (__isurus_opt_uwo_173.is_some) {
        __isurus_opt_val_174 = isurus_str_inc(__isurus_opt_uwo_173.value);
    } else {
        __isurus_opt_val_174 = "./pulse_data";
    }
    isurus_opt_str_dec(__isurus_opt_uwo_173);
    isurus_str dir = __isurus_opt_val_174;
    isurus_opt_str __isurus_opt_uwo_175 = isurus_stdlib_cli_flag("--auth-token");
    isurus_str __isurus_opt_val_176;
    if (__isurus_opt_uwo_175.is_some) {
        __isurus_opt_val_176 = isurus_str_inc(__isurus_opt_uwo_175.value);
    } else {
        __isurus_opt_val_176 = "";
    }
    isurus_opt_str_dec(__isurus_opt_uwo_175);
    isurus_str auth = __isurus_opt_val_176;
    isurus_opt_str __isurus_opt_uwo_177 = isurus_stdlib_cli_flag("--port");
    isurus_str __isurus_opt_val_178;
    if (__isurus_opt_uwo_177.is_some) {
        __isurus_opt_val_178 = isurus_str_inc(__isurus_opt_uwo_177.value);
    } else {
        __isurus_opt_val_178 = "7436";
    }
    isurus_opt_str_dec(__isurus_opt_uwo_177);
    isurus_str __isurus_stmp_179 = __isurus_opt_val_178;
    int64_t port = isurus_fn_parse_i64(__isurus_stmp_179);
    isurus_str_dec(__isurus_stmp_179);
    isurus_res_PulseCollector_str opened = isurus_fn_pulse_open(dir);
    {
        isurus_res_PulseCollector_str __isurus_match_180 = isurus_res_PulseCollector_str_inc(opened);
        if (!__isurus_match_180.is_ok) {
            isurus_str e = __isurus_match_180.data.err;
            { isurus_str __isurus_ptmp_181 = isurus_str_concat("error: ", e); isurus_print(__isurus_ptmp_181); isurus_str_dec(__isurus_ptmp_181); }
            {
                int __isurus_ret = ((int64_t)1LL);
                isurus_res_PulseCollector_str_dec(__isurus_match_180);
                isurus_res_PulseCollector_str_dec(opened);
                isurus_str_dec(auth);
                isurus_str_dec(dir);
                isurus_str_dec(cmd);
                isurus_frame_pop();
                return __isurus_ret;
            }
        }
        else if (__isurus_match_180.is_ok) {
            isurus_struct_PulseCollector c = __isurus_match_180.data.ok;
            if (isurus_str_eq(cmd, "exec")) {
                isurus_opt_str __isurus_opt_uwo_182 = isurus_stdlib_cli_flag("--q");
                isurus_str __isurus_opt_val_183;
                if (__isurus_opt_uwo_182.is_some) {
                    __isurus_opt_val_183 = isurus_str_inc(__isurus_opt_uwo_182.value);
                } else {
                    __isurus_opt_val_183 = "VERIFY";
                }
                isurus_opt_str_dec(__isurus_opt_uwo_182);
                isurus_str __isurus_stmp_184 = __isurus_opt_val_183;
                isurus_struct_PqlResult pr = isurus_fn_pulse_exec_pql(c, __isurus_stmp_184);
                isurus_str_dec(__isurus_stmp_184);
                isurus_print((pr).body_json);
                if ((pr).ok) {
                    {
                        int __isurus_ret = ((int64_t)0LL);
                        isurus_struct_PqlResult_dec(pr);
                        isurus_res_PulseCollector_str_dec(__isurus_match_180);
                        isurus_res_PulseCollector_str_dec(opened);
                        isurus_str_dec(auth);
                        isurus_str_dec(dir);
                        isurus_str_dec(cmd);
                        isurus_frame_pop();
                        return __isurus_ret;
                    }
                }
                {
                    int __isurus_ret = ((int64_t)1LL);
                    isurus_struct_PqlResult_dec(pr);
                    isurus_res_PulseCollector_str_dec(__isurus_match_180);
                    isurus_res_PulseCollector_str_dec(opened);
                    isurus_str_dec(auth);
                    isurus_str_dec(dir);
                    isurus_str_dec(cmd);
                    isurus_frame_pop();
                    return __isurus_ret;
                }
                isurus_struct_PqlResult_dec(pr);
            }
            if ((isurus_str_eq(cmd, "init") || isurus_str_eq(cmd, "stats"))) {
                isurus_struct_PulseStats st = isurus_fn_pulse_stats(c);
                isurus_str __isurus_stmp_185 = isurus_i64_to_str((st).metrics_ingested);
                isurus_str __isurus_stmp_186 = isurus_i64_to_str((st).audits_ingested);
                isurus_str __isurus_stmp_187 = isurus_str_concat(__isurus_stmp_186, "}");
                isurus_str __isurus_stmp_188 = isurus_str_concat(",\"audits\":", __isurus_stmp_187);
                isurus_str __isurus_stmp_189 = isurus_str_concat(__isurus_stmp_185, __isurus_stmp_188);
                { isurus_str __isurus_ptmp_190 = isurus_str_concat("{\"ok\":true,\"metrics\":", __isurus_stmp_189); isurus_print(__isurus_ptmp_190); isurus_str_dec(__isurus_ptmp_190); }
                isurus_str_dec(__isurus_stmp_189);
                isurus_str_dec(__isurus_stmp_188);
                isurus_str_dec(__isurus_stmp_187);
                isurus_str_dec(__isurus_stmp_186);
                isurus_str_dec(__isurus_stmp_185);
                {
                    int __isurus_ret = ((int64_t)0LL);
                    isurus_struct_PulseStats_dec(st);
                    isurus_res_PulseCollector_str_dec(__isurus_match_180);
                    isurus_res_PulseCollector_str_dec(opened);
                    isurus_str_dec(auth);
                    isurus_str_dec(dir);
                    isurus_str_dec(cmd);
                    isurus_frame_pop();
                    return __isurus_ret;
                }
                isurus_struct_PulseStats_dec(st);
            }
            if (isurus_str_eq(cmd, "verify")) {
                isurus_struct_VerifyResult vr = isurus_fn_pulse_verify_on_disk(c);
                isurus_str __isurus_stmp_191 = isurus_raw_json_encode_bool((vr).ok);
                isurus_str __isurus_stmp_192 = isurus_i64_to_str((vr).checked_frames);
                isurus_str __isurus_stmp_193 = isurus_str_concat(__isurus_stmp_192, "}");
                isurus_str __isurus_stmp_194 = isurus_str_concat(",\"frames\":", __isurus_stmp_193);
                isurus_str __isurus_stmp_195 = isurus_str_concat(__isurus_stmp_191, __isurus_stmp_194);
                { isurus_str __isurus_ptmp_196 = isurus_str_concat("{\"ok\":", __isurus_stmp_195); isurus_print(__isurus_ptmp_196); isurus_str_dec(__isurus_ptmp_196); }
                isurus_str_dec(__isurus_stmp_195);
                isurus_str_dec(__isurus_stmp_194);
                isurus_str_dec(__isurus_stmp_193);
                isurus_str_dec(__isurus_stmp_192);
                isurus_str_dec(__isurus_stmp_191);
                if ((vr).ok) {
                    {
                        int __isurus_ret = ((int64_t)0LL);
                        isurus_struct_VerifyResult_dec(vr);
                        isurus_res_PulseCollector_str_dec(__isurus_match_180);
                        isurus_res_PulseCollector_str_dec(opened);
                        isurus_str_dec(auth);
                        isurus_str_dec(dir);
                        isurus_str_dec(cmd);
                        isurus_frame_pop();
                        return __isurus_ret;
                    }
                }
                {
                    int __isurus_ret = ((int64_t)1LL);
                    isurus_struct_VerifyResult_dec(vr);
                    isurus_res_PulseCollector_str_dec(__isurus_match_180);
                    isurus_res_PulseCollector_str_dec(opened);
                    isurus_str_dec(auth);
                    isurus_str_dec(dir);
                    isurus_str_dec(cmd);
                    isurus_frame_pop();
                    return __isurus_ret;
                }
                isurus_struct_VerifyResult_dec(vr);
            }
            if (isurus_str_eq(cmd, "metrics")) {
                { isurus_str __isurus_ptmp_197 = isurus_fn_pulse_metrics_prom(c); isurus_print(__isurus_ptmp_197); isurus_str_dec(__isurus_ptmp_197); }
                {
                    int __isurus_ret = ((int64_t)0LL);
                    isurus_res_PulseCollector_str_dec(__isurus_match_180);
                    isurus_res_PulseCollector_str_dec(opened);
                    isurus_str_dec(auth);
                    isurus_str_dec(dir);
                    isurus_str_dec(cmd);
                    isurus_frame_pop();
                    return __isurus_ret;
                }
            }
            if (isurus_str_eq(cmd, "serve")) {
                isurus_res_i64_str sr = isurus_fn_pulse_serve(c, "127.0.0.1", port, ((int64_t)0LL), ((int64_t)5000LL), auth);
                {
                    isurus_res_i64_str __isurus_match_198 = isurus_res_i64_str_inc(sr);
                    if (__isurus_match_198.is_ok) {
                        {
                            int __isurus_ret = ((int64_t)0LL);
                            isurus_res_i64_str_dec(__isurus_match_198);
                            isurus_res_i64_str_dec(sr);
                            isurus_res_PulseCollector_str_dec(__isurus_match_180);
                            isurus_res_PulseCollector_str_dec(opened);
                            isurus_str_dec(auth);
                            isurus_str_dec(dir);
                            isurus_str_dec(cmd);
                            isurus_frame_pop();
                            return __isurus_ret;
                        }
                    }
                    else if (!__isurus_match_198.is_ok) {
                        isurus_str e = __isurus_match_198.data.err;
                        isurus_print(e);
                        {
                            int __isurus_ret = ((int64_t)1LL);
                            isurus_res_i64_str_dec(__isurus_match_198);
                            isurus_res_i64_str_dec(sr);
                            isurus_res_PulseCollector_str_dec(__isurus_match_180);
                            isurus_res_PulseCollector_str_dec(opened);
                            isurus_str_dec(auth);
                            isurus_str_dec(dir);
                            isurus_str_dec(cmd);
                            isurus_frame_pop();
                            return __isurus_ret;
                        }
                    }
                    else { abort(); }
                    isurus_res_i64_str_dec(__isurus_match_198);
                }
                isurus_res_i64_str_dec(sr);
            }
        }
        else { abort(); }
        isurus_res_PulseCollector_str_dec(__isurus_match_180);
    }
    isurus_fn_print_usage();
    {
        int __isurus_ret = ((int64_t)0LL);
        isurus_res_PulseCollector_str_dec(opened);
        isurus_str_dec(auth);
        isurus_str_dec(dir);
        isurus_str_dec(cmd);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_res_PulseCollector_str_dec(opened);
    isurus_str_dec(auth);
    isurus_str_dec(dir);
    isurus_str_dec(cmd);
    isurus_frame_pop();
}

void isurus_fn_test_pulse_linear_batch_prom_and_alerts(void) {
    isurus_frame_push("test_pulse_linear_batch_prom_and_alerts", "main.nc", 56);
    isurus_str __isurus_stmp_199 = isurus_i64_to_str(isurus_clock_now_ns());
    isurus_str dir = isurus_str_concat("/tmp/pulse2_t1_", __isurus_stmp_199);
    isurus_str_dec(__isurus_stmp_199);
    isurus_res_PulseCollector_str __isurus_res_uwo_200 = isurus_fn_pulse_open(dir);
    isurus_struct_PulseCollector __isurus_res_val_201;
    if (__isurus_res_uwo_200.is_ok) {
        __isurus_res_val_201 = isurus_struct_PulseCollector_inc(__isurus_res_uwo_200.data.ok);
    } else {
        __isurus_res_val_201 = isurus_fn_pulse_empty(dir);
    }
    isurus_res_PulseCollector_str_dec(__isurus_res_uwo_200);
    isurus_struct_PulseCollector c = __isurus_res_val_201;
    isurus_struct_IngestBatchLease lease = isurus_fn_pulse_batch_begin("b1");
    isurus_res_PulseCollector_str __isurus_res_uwo_202 = isurus_fn_pulse_batch_commit(c, lease, "# TYPE err_rate counter\nerr_rate{svc=\"strata\"} 42\n");
    isurus_struct_PulseCollector __isurus_res_val_203;
    if (__isurus_res_uwo_202.is_ok) {
        __isurus_res_val_203 = isurus_struct_PulseCollector_inc(__isurus_res_uwo_202.data.ok);
    } else {
        __isurus_res_val_203 = isurus_struct_PulseCollector_inc(c);
    }
    isurus_res_PulseCollector_str_dec(__isurus_res_uwo_202);
    { isurus_struct_PulseCollector __isurus_next_rc_204 = __isurus_res_val_203; isurus_struct_PulseCollector_dec(c); c = __isurus_next_rc_204; }
    { isurus_struct_PulseCollector __isurus_next_rc_205 = isurus_fn_pulse_add_alert_rule(c, "high_err", "err_rate", ">", ((int64_t)10LL)); isurus_struct_PulseCollector_dec(c); c = __isurus_next_rc_205; }
    isurus_str __isurus_stmp_206 = isurus_fn_pulse_eval_alerts_json(c);
    isurus_assert(isurus_str_contains(__isurus_stmp_206, "high_err"));
    isurus_str_dec(__isurus_stmp_206);
    isurus_struct_IngestBatchLease lease2 = isurus_fn_pulse_batch_begin("b2");
    { isurus_struct_PulseCollector __isurus_next_rc_207 = isurus_fn_pulse_batch_abort(c, lease2); isurus_struct_PulseCollector_dec(c); c = __isurus_next_rc_207; }
    isurus_struct_VerifyResult __isurus_stmp_208 = isurus_fn_pulse_verify_on_disk(c);
    isurus_assert((__isurus_stmp_208).ok);
    isurus_struct_VerifyResult_dec(__isurus_stmp_208);
    isurus_struct_IngestBatchLease_dec(lease2);
    isurus_struct_IngestBatchLease_dec(lease);
    isurus_struct_PulseCollector_dec(c);
    isurus_str_dec(dir);
    isurus_frame_pop();
}

void isurus_fn_test_pulse_pql_and_http_logs_audit(void) {
    isurus_frame_push("test_pulse_pql_and_http_logs_audit", "main.nc", 68);
    isurus_str __isurus_stmp_209 = isurus_i64_to_str(isurus_clock_now_ns());
    isurus_str dir = isurus_str_concat("/tmp/pulse2_t2_", __isurus_stmp_209);
    isurus_str_dec(__isurus_stmp_209);
    isurus_res_PulseCollector_str __isurus_res_uwo_210 = isurus_fn_pulse_open(dir);
    isurus_struct_PulseCollector __isurus_res_val_211;
    if (__isurus_res_uwo_210.is_ok) {
        __isurus_res_val_211 = isurus_struct_PulseCollector_inc(__isurus_res_uwo_210.data.ok);
    } else {
        __isurus_res_val_211 = isurus_fn_pulse_empty(dir);
    }
    isurus_res_PulseCollector_str_dec(__isurus_res_uwo_210);
    isurus_struct_PulseCollector c = __isurus_res_val_211;
    isurus_struct_HttpDispatchResult r1 = isurus_fn_pulse_http_dispatch(c, "POST /cmd HTTP/1.1\r\nAuthorization: Bearer ptok\r\n\r\nALERT ADD high_waf aegis_waf_blocked_total >= 1", "ptok");
    { isurus_struct_PulseCollector __isurus_next_rc_212 = isurus_struct_PulseCollector_inc((r1).col); isurus_struct_PulseCollector_dec(c); c = __isurus_next_rc_212; }
    isurus_assert(isurus_str_contains((r1).response, "200 OK"));
    isurus_struct_HttpDispatchResult r2 = isurus_fn_pulse_http_dispatch(c, "POST /ingest/metrics HTTP/1.1\r\nAuthorization: Bearer ptok\r\n\r\naegis_waf_blocked_total 5\n", "ptok");
    { isurus_struct_PulseCollector __isurus_next_rc_213 = isurus_struct_PulseCollector_inc((r2).col); isurus_struct_PulseCollector_dec(c); c = __isurus_next_rc_213; }
    isurus_struct_HttpDispatchResult r3 = isurus_fn_pulse_http_dispatch(c, "GET /alerts HTTP/1.1\r\nAuthorization: Bearer ptok\r\n\r\n", "ptok");
    isurus_assert(isurus_str_contains((r3).response, "high_waf"));
    isurus_struct_HttpDispatchResult r4 = isurus_fn_pulse_http_dispatch(c, "POST /ingest/logs HTTP/1.1\r\nAuthorization: Bearer ptok\r\n\r\nservice_started", "ptok");
    { isurus_struct_PulseCollector __isurus_next_rc_214 = isurus_struct_PulseCollector_inc((r4).col); isurus_struct_PulseCollector_dec(c); c = __isurus_next_rc_214; }
    isurus_assert(((c).logs_ingested == ((int64_t)1LL)));
    isurus_struct_VerifyResult __isurus_stmp_215 = isurus_fn_pulse_verify_on_disk(c);
    isurus_assert((__isurus_stmp_215).ok);
    isurus_struct_VerifyResult_dec(__isurus_stmp_215);
    isurus_struct_HttpDispatchResult_dec(r4);
    isurus_struct_HttpDispatchResult_dec(r3);
    isurus_struct_HttpDispatchResult_dec(r2);
    isurus_struct_HttpDispatchResult_dec(r1);
    isurus_struct_PulseCollector_dec(c);
    isurus_str_dec(dir);
    isurus_frame_pop();
}

void isurus_fn_test_pulse_nc_reflex_anomaly_and_drift(void) {
    isurus_frame_push("test_pulse_nc_reflex_anomaly_and_drift", "main.nc", 84);
    isurus_str __isurus_stmp_216 = isurus_i64_to_str(isurus_clock_now_ns());
    isurus_str dir = isurus_str_concat("/tmp/pulse_reflex_", __isurus_stmp_216);
    isurus_str_dec(__isurus_stmp_216);
    isurus_res_PulseCollector_str __isurus_res_uwo_217 = isurus_fn_pulse_open(dir);
    isurus_struct_PulseCollector __isurus_res_val_218;
    if (__isurus_res_uwo_217.is_ok) {
        __isurus_res_val_218 = isurus_struct_PulseCollector_inc(__isurus_res_uwo_217.data.ok);
    } else {
        __isurus_res_val_218 = isurus_fn_pulse_empty(dir);
    }
    isurus_res_PulseCollector_str_dec(__isurus_res_uwo_217);
    isurus_struct_PulseCollector c = __isurus_res_val_218;
    isurus_struct_HttpDispatchResult r_ok = isurus_fn_pulse_http_dispatch(c, "POST /reflex/analyze HTTP/1.1\r\nAuthorization: Bearer ptok\r\n\r\n10\n11\n10\n11\n10\n", "ptok");
    isurus_assert(isurus_str_contains((r_ok).response, "200 OK"));
    isurus_assert(isurus_str_contains((r_ok).response, "\"anomaly\":false"));
    isurus_struct_HttpDispatchResult r_spike = isurus_fn_pulse_http_dispatch(c, "POST /reflex/analyze HTTP/1.1\r\nAuthorization: Bearer ptok\r\n\r\n10\n12\n11\n9\n40\n", "ptok");
    isurus_assert(isurus_str_contains((r_spike).response, "200 OK"));
    isurus_assert(isurus_str_contains((r_spike).response, "\"anomaly\":true"));
    isurus_assert(isurus_str_contains((r_spike).response, "\"cusum_alarm\":true"));
    isurus_struct_HttpDispatchResult_dec(r_spike);
    isurus_struct_HttpDispatchResult_dec(r_ok);
    isurus_struct_PulseCollector_dec(c);
    isurus_str_dec(dir);
    isurus_frame_pop();
}

#if defined(__clang__)
#pragma clang diagnostic pop
#endif

