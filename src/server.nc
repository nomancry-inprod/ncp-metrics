mod server

import types
import merkle
import prom_parser
import engine
import nc_reflex
import pql

pub struct HttpDispatchResult {
    col: PulseCollector,
    response: str,
}

pub fn http_extract_body(raw_req: str) -> str {
    let n: i64 = str_len(raw_req)
    let mut i: i64 = 0
    while i + 3 < n {
        if str_eq(str_slice(raw_req, i, i + 4), "\r\n\r\n") { return str_slice(raw_req, i + 4, n) }
        i = i + 1
    }
    return ""
}

pub fn http_resp(status: i64, content_type: str, body: str) -> str {
    let reason: str = http_status_reason(status)
    let mut r: str = "HTTP/1.1 "
    r = str_concat(r, i64_to_str(status))
    r = str_concat(r, " ")
    r = str_concat(r, reason)
    r = str_concat(r, "\r\nContent-Type: ")
    r = str_concat(r, content_type)
    r = str_concat(r, "\r\nContent-Length: ")
    r = str_concat(r, i64_to_str(str_len(body)))
    r = str_concat(r, "\r\nConnection: close\r\n\r\n")
    return str_concat(r, body)
}

pub fn http_extract_header(raw_req: str, header_name: str) -> str {
    let prefix: str = str_concat(header_name, ":")
    let plen: i64 = str_len(prefix)
    let n: i64 = str_len(raw_req)
    let mut pos: i64 = 0
    while pos < n {
        let eol: i64 = find_char(raw_req, "\n", pos)
        let mut end: i64 = n
        if eol >= 0 { end = eol }
        let line: str = str_trim(str_slice(raw_req, pos, end))
        if str_len(line) == 0 { return "" }
        if str_len(line) >= plen && str_eq(str_slice(line, 0, plen), prefix) {
            return str_trim(str_slice(line, plen, str_len(line)))
        }
        if eol < 0 { return "" }
        pos = eol + 1
    }
    return ""
}

pub fn http_verify_bearer(raw_req: str, expected_token: str) -> bool {
    if str_len(expected_token) == 0 { return true }
    let auth: str = http_extract_header(raw_req, "Authorization")
    if !str_starts_with(auth, "Bearer ") { return false }
    return ct_eq(str_slice(auth, 7, str_len(auth)), expected_token)
}

pub fn pulse_http_dispatch(c_in: PulseCollector, raw_req: str, auth_token: str) -> HttpDispatchResult
    uses [FS.Read, FS.Write, Clock]
{
    let method: str = http_parse_method(raw_req)
    let path: str = http_parse_path(raw_req)
    let body: str = http_extract_body(raw_req)

    if str_eq(path, "/health") {
        return HttpDispatchResult { col: c_in, response: http_resp(200, "application/json", "{\"ok\":true,\"engine\":\"pulse\",\"version\":\"0.2.0\"}") }
    }
    if !http_verify_bearer(raw_req, auth_token) {
        return HttpDispatchResult { col: c_in, response: http_resp(401, "application/json", "{\"ok\":false,\"error\":\"unauthorized\"}") }
    }
    if str_eq(path, "/metrics") {
        return HttpDispatchResult { col: c_in, response: http_resp(200, "text/plain; version=0.0.4", pulse_metrics_prom(c_in)) }
    }
    if str_eq(path, "/cmd") && str_eq(method, "POST") {
        let pr: PqlResult = pulse_exec_pql(c_in, body)
        return HttpDispatchResult { col: pr.col, response: http_resp(pr.status, "application/json", pr.body_json) }
    }
    if str_eq(path, "/ingest/metrics") && str_eq(method, "POST") {
        let lease: IngestBatchLease = pulse_batch_begin(i64_to_str(clock_now_ms()))
        let cr: res[PulseCollector, str] = pulse_batch_commit(c_in, lease, body)
        match cr {
            Ok(nc) => return HttpDispatchResult { col: nc, response: http_resp(200, "application/json", str_concat("{\"ok\":true,\"metrics\":", str_concat(i64_to_str(nc.metrics_ingested), "}"))) },
            Err(e) => return HttpDispatchResult { col: c_in, response: http_resp(400, "application/json", str_concat("{\"ok\":false,\"error\":", str_concat(json_quote(e), "}"))) },
        }
    }
    if str_eq(path, "/ingest/logs") && str_eq(method, "POST") {
        let lr: res[PulseCollector, str] = pulse_append(c_in, "LOG", "info", body)
        match lr {
            Ok(nc) => return HttpDispatchResult { col: nc, response: http_resp(200, "application/json", str_concat("{\"ok\":true,\"logs\":", str_concat(i64_to_str(nc.logs_ingested), "}"))) },
            Err(e) => return HttpDispatchResult { col: c_in, response: http_resp(400, "application/json", str_concat("{\"ok\":false,\"error\":", str_concat(json_quote(e), "}"))) },
        }
    }
    if str_eq(path, "/ingest/audit") && str_eq(method, "POST") {
        let ar: res[PulseCollector, str] = pulse_ingest_audit(c_in, "http", "event", body)
        match ar {
            Ok(nc) => return HttpDispatchResult { col: nc, response: http_resp(200, "application/json", str_concat("{\"ok\":true,\"merkle_root\":", str_concat(json_quote(nc.last_hash), "}"))) },
            Err(e) => return HttpDispatchResult { col: c_in, response: http_resp(400, "application/json", str_concat("{\"ok\":false,\"error\":", str_concat(json_quote(e), "}"))) },
        }
    }
    if str_eq(path, "/alerts") {
        let ev: AlertEvalResult = pulse_eval_alerts(c_in)
        return HttpDispatchResult { col: ev.col, response: http_resp(200, "application/json", ev.body_json) }
    }
    if str_eq(path, "/reflex/analyze") && str_eq(method, "POST") {
        return HttpDispatchResult { col: c_in, response: http_resp(200, "application/json", pulse_reflex_analyze_json(body)) }
    }
    if str_eq(path, "/verify") {
        let vr: VerifyResult = pulse_verify_on_disk(c_in)
        return HttpDispatchResult { col: c_in, response: http_resp(200, "application/json", str_concat("{\"ok\":", str_concat(json_encode_bool(vr.ok), str_concat(",\"frames\":", str_concat(i64_to_str(vr.checked_frames), "}"))))) }
    }
    return HttpDispatchResult { col: c_in, response: http_resp(404, "application/json", "{\"ok\":false,\"error\":\"route not found\"}") }
}


pub fn pulse_reflex_analyze_json(body: str) -> str {
    let lines: vec[str] = str_split(str_trim(body), "\n")
    let mut w: WelfordState = welford_new()
    let mut ew: EwmaState = ewma_new(0.4)
    let mut cu: CusumState = cusum_new(0.0, 0.5, 5.0)
    let mut last_val: f64 = 0.0
    let mut seen: i64 = 0
    let mut i: i64 = 0
    while i < lines.len() {
        let tok: str = str_trim(lines[i])
        if str_len(tok) > 0 {
            let v: f64 = i64_to_f64(parse_i64(tok))
            if seen == 0 {
                cu = cusum_new(v, 1.0, 8.0)
            }
            if i + 1 < lines.len() {
                w = welford_update(w, v)
            }
            ew = ewma_update(ew, v)
            cu = cusum_update(cu, v)
            last_val = v
            seen = seen + 1
        }
        i = i + 1
    }
    let z: f64 = welford_z_score(w, last_val)
    let is_anom: bool = math_abs_f64(z) >= 3.0 || cusum_is_alarm(cu)
    let s1: str = str_concat("{\"ok\":true,\"count\":", i64_to_str(seen))
    let s2: str = str_concat(s1, str_concat(",\"mean\":", f64_to_str(welford_mean(w))))
    let s3: str = str_concat(s2, str_concat(",\"std\":", f64_to_str(welford_std(w))))
    let s4: str = str_concat(s3, str_concat(",\"z_score\":", f64_to_str(z)))
    let s5: str = str_concat(s4, str_concat(",\"ewma\":", f64_to_str(ew.value)))
    let s6: str = str_concat(s5, str_concat(",\"cusum_alarm\":", json_encode_bool(cusum_is_alarm(cu))))
    return str_concat(s6, str_concat(",\"anomaly\":", str_concat(json_encode_bool(is_anom), "}")))
}

pub fn pulse_serve(c_in: PulseCollector, host: str, port: i64, max_reqs: i64, timeout_ms: i64, auth_token: str) -> res[i64, str]
    uses [IO, FS.Read, FS.Write, Clock, Net.Listen]
{
    let mut c: PulseCollector = c_in
    let listen_fd: i64 = tcp_listen_addr(host, port)
    if listen_fd < 0 { return Err("failed to bind TCP listener") }
    let bound: i64 = tcp_listen_port(listen_fd)
    print(str_concat(str_concat("Pulse Telemetry v0.2.0 listening on http://", host), str_concat(":", i64_to_str(bound))))
    let mut served: i64 = 0
    let mut running: bool = true
    while running {
        let cli_fd: i64 = tcp_accept_timeout(listen_fd, timeout_ms)
        if cli_fd >= 0 {
            let _rc: i64 = http_set_sock_timeouts(cli_fd, timeout_ms, timeout_ms)
            let raw_req: str = reactor_recv_nb(cli_fd, 65536)
            if str_len(raw_req) > 0 {
                let disp: HttpDispatchResult = pulse_http_dispatch(c, raw_req, auth_token)
                c = disp.col
                let _wr: res[i64, str] = tcp_write_all_timeout(cli_fd, disp.response, timeout_ms)
                served = served + 1
            }
            tcp_close(cli_fd)
        }
        if max_reqs > 0 && served >= max_reqs { running = false }
    }
    tcp_close(listen_fd)
    return Ok(served)
}
