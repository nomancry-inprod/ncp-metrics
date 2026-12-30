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
    let port_res: res[ListenPort, str] = parse_listen_port(cli_flag("--port").unwrap_or("7436"))
    let mut port: i64 = 7436
    match port_res {
        Ok(p) => { port = p.raw() }
        Err(e) => { print(str_concat("error: invalid --port: ", e)) return 1 }
    }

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
    c = pulse_batch_commit(c, lease, "# TYPE err_rate counter\nerr_rate{svc=\"ncp-db\"} 42\n").unwrap_or(c)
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

pub fn test_pulse_auth_rejects_missing_or_wrong_token() uses [FS.Read, FS.Write, Clock] {
    let dir: str = str_concat("/tmp/pulse_auth_", i64_to_str(clock_now_ns()))
    let c: PulseCollector = pulse_open(dir).unwrap_or(pulse_empty(dir))
    let r_no_tok: HttpDispatchResult = pulse_http_dispatch(c, "POST /ingest/metrics HTTP/1.1\r\n\r\ncpu_load 1\n", "secret123")
    assert(str_contains(r_no_tok.response, "401"))
    let r_bad_tok: HttpDispatchResult = pulse_http_dispatch(c, "POST /reflex/analyze HTTP/1.1\r\nAuthorization: Bearer wrong\r\n\r\n10\n11\n", "secret123")
    assert(str_contains(r_bad_tok.response, "401"))
    let r_health: HttpDispatchResult = pulse_http_dispatch(c, "GET /health HTTP/1.1\r\n\r\n", "secret123")
    assert(str_contains(r_health.response, "200 OK"))
}

pub fn test_pulse_audit_ingest_and_verify_endpoint() uses [FS.Read, FS.Write, Clock] {
    let dir: str = str_concat("/tmp/pulse_audit_", i64_to_str(clock_now_ns()))
    let mut c: PulseCollector = pulse_open(dir).unwrap_or(pulse_empty(dir))
    let r1: HttpDispatchResult = pulse_http_dispatch(c, "POST /ingest/audit HTTP/1.1\r\nAuthorization: Bearer tok\r\n\r\nactor=admin action=rotate_key", "tok")
    c = r1.col
    assert(str_contains(r1.response, "200 OK"))
    assert(c.audits_ingested == 1)
    let r_ver: HttpDispatchResult = pulse_http_dispatch(c, "GET /verify HTTP/1.1\r\nAuthorization: Bearer tok\r\n\r\n", "tok")
    assert(str_contains(r_ver.response, "200 OK"))
    assert(str_contains(r_ver.response, "\"ok\":true"))
}

pub fn test_pulse_tampered_wal_fails_verify() uses [FS.Read, FS.Write, Clock] {
    let dir: str = str_concat("/tmp/pulse_tamper_", i64_to_str(clock_now_ns()))
    let mut c: PulseCollector = pulse_open(dir).unwrap_or(pulse_empty(dir))
    let r1: HttpDispatchResult = pulse_http_dispatch(c, "POST /ingest/audit HTTP/1.1\r\nAuthorization: Bearer tok\r\n\r\nlegit_event", "tok")
    c = r1.col
    assert(pulse_verify_on_disk(c).ok)
    let wal_path: str = c.wal_path
    let raw: str = fs_read(wal_path).unwrap_or("")
    let tampered: str = str_replace(raw, "legit_event", "evil_event!")
    let _w = fs_write(wal_path, tampered)
    assert(!pulse_verify_on_disk(c).ok)
}

pub fn test_pulse_unknown_route_returns_404() uses [FS.Read, FS.Write, Clock] {
    let dir: str = str_concat("/tmp/pulse_404_", i64_to_str(clock_now_ns()))
    let c: PulseCollector = pulse_open(dir).unwrap_or(pulse_empty(dir))
    let r: HttpDispatchResult = pulse_http_dispatch(c, "GET /does-not-exist HTTP/1.1\r\nAuthorization: Bearer tok\r\n\r\n", "tok")
    assert(str_contains(r.response, "404"))
}

pub fn test_pulse_reopen_replays_persisted_state() uses [FS.Read, FS.Write, Clock] {
    let dir: str = str_concat("/tmp/pulse_reopen_", i64_to_str(clock_now_ns()))
    let mut c1: PulseCollector = pulse_open(dir).unwrap_or(pulse_empty(dir))
    let r1: HttpDispatchResult = pulse_http_dispatch(c1, "POST /ingest/metrics HTTP/1.1\r\nAuthorization: Bearer tok\r\n\r\nreq_total 7\n", "tok")
    c1 = r1.col
    assert(c1.metrics_ingested == 1)
    let c2: PulseCollector = pulse_open(dir).unwrap_or(pulse_empty(dir))
    assert(c2.metrics_ingested >= 1)
    assert(pulse_verify_on_disk(c2).ok)
}

pub fn test_pulse_validated_port_boundaries() {
    let fixed: ListenPort = ListenPort(7436)
    assert_eq(fixed.raw(), 7436)
    match parse_listen_port("0") {
        Ok(p) => assert_eq(p.raw(), 0),
        Err(_) => assert(false),
    }
    match parse_listen_port("65535") {
        Ok(p) => assert_eq(p.raw(), 65535),
        Err(_) => assert(false),
    }
    match parse_listen_port("-1") {
        Ok(_) => assert(false),
        Err(_) => assert(true),
    }
    match parse_listen_port("65536") {
        Ok(_) => assert(false),
        Err(_) => assert(true),
    }
    match parse_listen_port("+7436") {
        Ok(_) => assert(false),
        Err(_) => assert(true),
    }
    match parse_listen_port(" 7436") {
        Ok(_) => assert(false),
        Err(_) => assert(true),
    }
    match parse_listen_port("secret-bad-port-sentinel") {
        Ok(_) => assert(false),
        Err(msg) => assert(!str_contains(msg, "secret-bad-port-sentinel")),
    }
}

pub fn test_pulse_wal_delimiter_guard_and_case_insensitive_auth()
    uses [FS.Read, FS.Write, Clock]
{
    let dir: str = str_concat("/tmp/pulse_guard_", i64_to_str(clock_now_ns()))
    let mut c: PulseCollector = pulse_open(dir).unwrap_or(pulse_empty(dir))

    // Negative: pipe and newline in log/audit payloads must be rejected without corrupting WAL
    let b1: HttpDispatchResult = pulse_http_dispatch(c, "POST /ingest/logs HTTP/1.1\r\nAuthorization: Bearer ptok\r\n\r\nbad|pipe", "ptok")
    assert(str_contains(b1.response, "400 Bad Request"))
    let b2: HttpDispatchResult = pulse_http_dispatch(c, "POST /ingest/logs HTTP/1.1\r\nAuthorization: Bearer ptok\r\n\r\nbad\nline", "ptok")
    assert(str_contains(b2.response, "400 Bad Request"))
    let b3: HttpDispatchResult = pulse_http_dispatch(c, "POST /ingest/audit HTTP/1.1\r\nAuthorization: Bearer ptok\r\n\r\nbad|audit", "ptok")
    assert(str_contains(b3.response, "400 Bad Request"))

    // Positive: case-insensitive authorization header succeeds and WAL stays valid on reopen
    let ok_r: HttpDispatchResult = pulse_http_dispatch(c, "POST /ingest/logs HTTP/1.1\r\nauthorization: Bearer ptok\r\n\r\nclean-log-entry", "ptok")
    assert(str_contains(ok_r.response, "200 OK"))
    c = ok_r.col
    assert(pulse_verify_on_disk(c).ok)
    let reopened: res[PulseCollector, str] = pulse_open(dir)
    assert(reopened.is_ok())
    assert(reopened.unwrap_or(pulse_empty(dir)).logs_ingested == 1)
}

pub fn test_pulse_fake_clock_deterministic_ingest()
    uses [FS.Read, FS.Write, Clock]
{
    let dir: str = str_concat("/tmp/pulse_clk_", i64_to_str(clock_now_ns()))
    let c: PulseCollector = pulse_open(dir).unwrap_or(pulse_empty(dir))
    provide { FakeClock } {
        let now: i64 = clock_now_ms()
        assert_eq(now, 1700000000000)
        let r: res[PulseCollector, str] = pulse_append(c, "METRIC", "cpu", "42")
        assert(r.is_ok())
        let raw: str = fs_read(c.wal_path).unwrap_or("")
        assert(str_contains(raw, "1|1700000000000|METRIC|cpu|"))
    }
}
