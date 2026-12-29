mod pql

import types
import merkle
import prom_parser
import engine

pub struct PqlResult {
    col: PulseCollector,
    ok: bool,
    status: i64,
    body_json: str,
}

pub fn pql_tok(s: str, idx: i64) -> str {
    let trimmed: str = str_trim(s)
    let n: i64 = str_len(trimmed)
    let mut cur: i64 = 0
    let mut pos: i64 = 0
    while pos < n {
        while pos < n && str_eq(str_slice(trimmed, pos, pos + 1), " ") { pos = pos + 1 }
        if pos >= n { return "" }
        let start: i64 = pos
        while pos < n && !str_eq(str_slice(trimmed, pos, pos + 1), " ") { pos = pos + 1 }
        if cur == idx { return str_slice(trimmed, start, pos) }
        cur = cur + 1
    }
    return ""
}

pub fn pulse_exec_pql(c_in: PulseCollector, query: str) -> PqlResult
    uses [FS.Read, FS.Write, Clock]
{
    let op: str = pql_tok(query, 0)
    if str_eq(op, "METRIC") {
        let sub: str = pql_tok(query, 1)
        let name: str = pql_tok(query, 2)
        if str_eq(sub, "SET") {
            let val: str = pql_tok(query, 3)
            let ar: res[PulseCollector, str] = pulse_append(c_in, "METRIC", name, val)
            match ar {
                Ok(nc) => return PqlResult { col: nc, ok: true, status: 200, body_json: str_concat("{\"ok\":true,\"metric\":", str_concat(json_quote(name), "}")) },
                Err(e) => return PqlResult { col: c_in, ok: false, status: 400, body_json: str_concat("{\"ok\":false,\"error\":", str_concat(json_quote(e), "}")) },
            }
        }
        if str_eq(sub, "GET") {
            let v: i64 = c_in.latest_metrics.get(name).unwrap_or(0)
            return PqlResult { col: c_in, ok: true, status: 200, body_json: str_concat("{\"ok\":true,\"metric\":", str_concat(json_quote(name), str_concat(",\"value\":", str_concat(i64_to_str(v), "}")))) }
        }
    }
    if str_eq(op, "ALERT") {
        let sub: str = pql_tok(query, 1)
        if str_eq(sub, "ADD") {
            let rule: str = pql_tok(query, 2)
            let metric: str = pql_tok(query, 3)
            let cmp: str = pql_tok(query, 4)
            let thr: i64 = parse_i64(pql_tok(query, 5))
            let nc: PulseCollector = pulse_add_alert_rule(c_in, rule, metric, cmp, thr)
            return PqlResult { col: nc, ok: true, status: 200, body_json: str_concat("{\"ok\":true,\"rule\":", str_concat(json_quote(rule), "}")) }
        }
        if str_eq(sub, "EVAL") {
            let ev: AlertEvalResult = pulse_eval_alerts(c_in)
            return PqlResult { col: ev.col, ok: true, status: 200, body_json: ev.body_json }
        }
    }
    if str_eq(op, "LOG") {
        let level: str = pql_tok(query, 1)
        let msg: str = pql_tok(query, 2)
        let ar: res[PulseCollector, str] = pulse_append(c_in, "LOG", level, msg)
        match ar {
            Ok(nc) => return PqlResult { col: nc, ok: true, status: 200, body_json: "{\"ok\":true,\"logged\":true}" },
            Err(e) => return PqlResult { col: c_in, ok: false, status: 400, body_json: str_concat("{\"ok\":false,\"error\":", str_concat(json_quote(e), "}")) },
        }
    }
    if str_eq(op, "VERIFY") {
        let vr: VerifyResult = pulse_verify_on_disk(c_in)
        return PqlResult { col: c_in, ok: vr.ok, status: 200, body_json: str_concat("{\"ok\":", str_concat(json_encode_bool(vr.ok), str_concat(",\"frames\":", str_concat(i64_to_str(vr.checked_frames), "}")))) }
    }
    return PqlResult { col: c_in, ok: false, status: 400, body_json: "{\"ok\":false,\"error\":\"unknown PulseQL command\"}" }
}
