mod main

import types
import merkle
import prom_parser
import engine
import pql
import server

pub fn print_usage() uses [IO] {
    print("Pulse v0.2.0 — Lightweight Telemetry & Tamper-Evident Audit Collector (Pure NC)")
    print("Commands: init | exec --q <PulseQL> | stats | verify | metrics | serve --dir <path> [--port 7436] [--auth-token <tok>]")
}

pub fn main() -> i64
    uses [IO, FS.Read, FS.Write, Clock, CLI, Net.Listen]
{
    if args_len() < 2 { print_usage() return 0 }
    let cmd: str = args_get(1).unwrap_or("")
    let dir: str = cli_flag("--dir").unwrap_or("./pulse_data")
    let auth: str = cli_flag("--auth-token").unwrap_or("")
    let port: i64 = parse_i64(cli_flag("--port").unwrap_or("7436"))

    let opened: res[PulseCollector, str] = pulse_open(dir)
    match opened {
        Err(e) => { print(str_concat("error: ", e)) return 1 }
        Ok(c) => {
            if str_eq(cmd, "exec") {
                let pr: PqlResult = pulse_exec_pql(c, cli_flag("--q").unwrap_or("VERIFY"))
                print(pr.body_json)
                if pr.ok { return 0 }
                return 1
            }
            if str_eq(cmd, "init") || str_eq(cmd, "stats") {
                let st: PulseStats = pulse_stats(c)
                print(str_concat("{\"ok\":true,\"metrics\":", str_concat(i64_to_str(st.metrics_ingested), str_concat(",\"audits\":", str_concat(i64_to_str(st.audits_ingested), "}")))))
                return 0
            }
            if str_eq(cmd, "verify") {
                let vr: VerifyResult = pulse_verify_on_disk(c)
                print(str_concat("{\"ok\":", str_concat(json_encode_bool(vr.ok), str_concat(",\"frames\":", str_concat(i64_to_str(vr.checked_frames), "}")))))
                if vr.ok { return 0 }
                return 1
            }
            if str_eq(cmd, "metrics") { print(pulse_metrics_prom(c)) return 0 }
            if str_eq(cmd, "serve") {
                let sr: res[i64, str] = pulse_serve(c, "127.0.0.1", port, 0, 5000, auth)
                match sr { Ok(_) => return 0, Err(e) => { print(e) return 1 }, }
            }
        }
    }
    print_usage()
    return 0
}

pub fn test_pulse_linear_batch_prom_and_alerts() uses [FS.Read, FS.Write, Clock] {
    let dir: str = str_concat("/tmp/pulse2_t1_", i64_to_str(clock_now_ns()))
    let mut c: PulseCollector = pulse_open(dir).unwrap_or(pulse_empty(dir))
    let lease: IngestBatchLease = pulse_batch_begin("b1")
    c = pulse_batch_commit(c, lease, "# TYPE err_rate counter\nerr_rate{svc=\"strata\"} 42\n").unwrap_or(c)
    c = pulse_add_alert_rule(c, "high_err", "err_rate", ">", 10)
    assert(str_contains(pulse_eval_alerts_json(c), "high_err"))
    let lease2: IngestBatchLease = pulse_batch_begin("b2")
    c = pulse_batch_abort(c, lease2)
    assert(pulse_verify_on_disk(c).ok)
}

pub fn test_pulse_pql_and_http_logs_audit() uses [FS.Read, FS.Write, Clock] {
    let dir: str = str_concat("/tmp/pulse2_t2_", i64_to_str(clock_now_ns()))
    let mut c: PulseCollector = pulse_open(dir).unwrap_or(pulse_empty(dir))
    let r1: HttpDispatchResult = pulse_http_dispatch(c, "POST /cmd HTTP/1.1\r\nAuthorization: Bearer ptok\r\n\r\nALERT ADD high_waf aegis_waf_blocked_total >= 1", "ptok")
    c = r1.col
    assert(str_contains(r1.response, "200 OK"))
    let r2: HttpDispatchResult = pulse_http_dispatch(c, "POST /ingest/metrics HTTP/1.1\r\nAuthorization: Bearer ptok\r\n\r\naegis_waf_blocked_total 5\n", "ptok")
    c = r2.col
    let r3: HttpDispatchResult = pulse_http_dispatch(c, "GET /alerts HTTP/1.1\r\nAuthorization: Bearer ptok\r\n\r\n", "ptok")
    assert(str_contains(r3.response, "high_waf"))
    let r4: HttpDispatchResult = pulse_http_dispatch(c, "POST /ingest/logs HTTP/1.1\r\nAuthorization: Bearer ptok\r\n\r\nservice_started", "ptok")
    c = r4.col
    assert(c.logs_ingested == 1)
    assert(pulse_verify_on_disk(c).ok)
}

pub fn test_pulse_nc_reflex_anomaly_and_drift() uses [FS.Read, FS.Write, Clock] {
    let dir: str = str_concat("/tmp/pulse_reflex_", i64_to_str(clock_now_ns()))
    let c: PulseCollector = pulse_open(dir).unwrap_or(pulse_empty(dir))
    let r_ok: HttpDispatchResult = pulse_http_dispatch(c, "POST /reflex/analyze HTTP/1.1\r\nAuthorization: Bearer ptok\r\n\r\n10\n11\n10\n11\n10\n", "ptok")
    assert(str_contains(r_ok.response, "200 OK"))
    assert(str_contains(r_ok.response, "\"anomaly\":false"))
    let r_spike: HttpDispatchResult = pulse_http_dispatch(c, "POST /reflex/analyze HTTP/1.1\r\nAuthorization: Bearer ptok\r\n\r\n10\n12\n11\n9\n40\n", "ptok")
    assert(str_contains(r_spike.response, "200 OK"))
    assert(str_contains(r_spike.response, "\"anomaly\":true"))
    assert(str_contains(r_spike.response, "\"cusum_alarm\":true"))
}
