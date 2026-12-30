mod engine

import types
import merkle
import prom_parser

pub fn pulse_empty(dir: str) -> PulseCollector {
    let m: map[str, i64] = map[str, i64]()
    let am: map[str, str] = map[str, str]()
    let ao: map[str, str] = map[str, str]()
    let at: map[str, i64] = map[str, i64]()
    return PulseCollector {
        dir: dir,
        wal_path: str_concat(dir, "/wal.pulse"),
        seq: 0,
        last_hash: pulse_zero_hash(),
        latest_metrics: m,
        alert_metric: am,
        alert_op: ao,
        alert_threshold: at,
        alert_names_nl: "",
        metrics_ingested: 0,
        logs_ingested: 0,
        audits_ingested: 0,
        alerts_fired: 0,
    }
}

pub fn pulse_apply_wal(c_in: PulseCollector, line: str) -> res[PulseCollector, str] {
    let t: str = str_trim(line)
    if str_len(t) == 0 { return Ok(c_in) }
    let p1: i64 = find_char(t, "|", 0)
    let p2: i64 = find_char(t, "|", p1 + 1)
    let p3: i64 = find_char(t, "|", p2 + 1)
    let p4: i64 = find_char(t, "|", p3 + 1)
    let p5: i64 = find_char(t, "|", p4 + 1)
    let p6: i64 = find_char(t, "|", p5 + 1)
    if p1 < 0 || p2 < 0 || p3 < 0 || p4 < 0 || p5 < 0 || p6 < 0 { return Err("corrupt pulse WAL") }
    let seq: i64 = parse_i64(str_slice(t, 0, p1))
    let ts_ms: i64 = parse_i64(str_slice(t, p1 + 1, p2))
    let kind: str = str_slice(t, p2 + 1, p3)
    let key: str = str_slice(t, p3 + 1, p4)
    let prev: str = str_slice(t, p4 + 1, p5)
    let h: str = str_slice(t, p5 + 1, p6)
    let val: str = str_slice(t, p6 + 1, str_len(t))

    if seq != c_in.seq + 1 { return Err("pulse WAL seq mismatch") }
    if !ct_eq(prev, c_in.last_hash) { return Err("pulse WAL prev_hash mismatch") }
    if !ct_eq(h, pulse_frame_hash(seq, ts_ms, kind, key, val, prev)) { return Err("pulse WAL tamper detected") }

    let mut c: PulseCollector = c_in
    c.seq = seq
    c.last_hash = h
    if str_eq(kind, "METRIC") {
        c.latest_metrics.set(key, parse_i64(val))
        c.metrics_ingested = c.metrics_ingested + 1
    }
    if str_eq(kind, "LOG") { c.logs_ingested = c.logs_ingested + 1 }
    if str_eq(kind, "AUDIT") { c.audits_ingested = c.audits_ingested + 1 }
    return Ok(c)
}

pub fn pulse_open(dir: str) -> res[PulseCollector, str]
    uses [FS.Read, FS.Write]
{
    if !fs_exists(dir) {
        let mk: res[i64, str] = fs_mkdir(dir)
        match mk { Ok(_) => {} Err(e) => return Err(e), }
    }
    let mut c: PulseCollector = pulse_empty(dir)
    if fs_exists(c.wal_path) {
        let raw_r: res[str, str] = fs_read(c.wal_path)
        match raw_r {
            Err(e) => return Err(e),
            Ok(buf) => {
                let mut pos: i64 = 0
                let total: i64 = str_len(buf)
                while pos < total {
                    let nl: i64 = find_char(buf, "\n", pos)
                    let mut end: i64 = total
                    if nl >= 0 { end = nl }
                    let ar: res[PulseCollector, str] = pulse_apply_wal(c, str_slice(buf, pos, end))
                    match ar { Ok(nc) => { c = nc } Err(e) => return Err(e), }
                    if nl < 0 { pos = total } else { pos = nl + 1 }
                }
            }
        }
    }
    return Ok(c)
}

pub fn pulse_wal_field_ok(s: str) -> bool {
    return !str_contains(s, "|") && !str_contains(s, "\n") && !str_contains(s, "\r")
}

pub fn pulse_append(c_in: PulseCollector, kind: str, key: str, val: str) -> res[PulseCollector, str]
    uses [FS.Write, Clock]
{
    if str_len(kind) == 0 || str_len(key) == 0 { return Err("empty WAL kind or key") }
    if !pulse_wal_field_ok(kind) || !pulse_wal_field_ok(key) || !pulse_wal_field_ok(val) {
        return Err("invalid WAL field: '|' and line breaks are not allowed")
    }
    let line: str = pulse_encode_wal_line(c_in.seq + 1, clock_now_ms(), kind, key, val, c_in.last_hash)
    let ap: res[i64, str] = fs_append(c_in.wal_path, line)
    match ap {
        Err(e) => return Err(e),
        Ok(_) => return pulse_apply_wal(c_in, line),
    }
}

pub fn pulse_batch_begin(batch_id: str) -> IngestBatchLease {
    return IngestBatchLease { token: batch_id }
}

pub fn pulse_batch_commit(c_in: PulseCollector, lease: IngestBatchLease, prom_text: str) -> res[PulseCollector, str]
    uses [FS.Write, Clock]
{
    let _tok: str = lease.token
    let mut c: PulseCollector = c_in
    let total: i64 = str_len(prom_text)
    let mut pos: i64 = 0
    while pos < total {
        let nl: i64 = find_char(prom_text, "\n", pos)
        let mut end: i64 = total
        if nl >= 0 { end = nl }
        let s: PromSample = parse_prom_line(str_slice(prom_text, pos, end))
        if s.valid {
            let ar: res[PulseCollector, str] = pulse_append(c, "METRIC", s.name, i64_to_str(s.value))
            match ar { Ok(nc) => { c = nc } Err(e) => return Err(e), }
        }
        if nl < 0 { pos = total } else { pos = nl + 1 }
    }
    return Ok(c)
}

pub fn pulse_batch_abort(c_in: PulseCollector, lease: IngestBatchLease) -> PulseCollector {
    let _tok: str = lease.token
    return c_in
}

pub fn pulse_ingest_audit(c_in: PulseCollector, actor: str, action: str, resource: str) -> res[PulseCollector, str]
    uses [FS.Write, Clock]
{
    let payload: str = str_concat(actor, str_concat(":", str_concat(action, str_concat(":", resource))))
    return pulse_append(c_in, "AUDIT", resource, payload)
}

pub fn pulse_add_alert_rule(c_in: PulseCollector, rule: str, metric: str, op: str, threshold: i64) -> PulseCollector
    pre str_len(rule) > 0 && str_len(metric) > 0
{
    let mut c: PulseCollector = c_in
    if c.alert_metric.get(rule).is_none() {
        if str_len(c.alert_names_nl) == 0 { c.alert_names_nl = rule }
        else { c.alert_names_nl = str_concat(c.alert_names_nl, str_concat("\n", rule)) }
    }
    c.alert_metric.set(rule, metric)
    c.alert_op.set(rule, op)
    c.alert_threshold.set(rule, threshold)
    return c
}

pub struct AlertEvalResult {
    col: PulseCollector,
    body_json: str,
}

pub fn pulse_eval_alerts(c_in: PulseCollector) -> AlertEvalResult {
    let mut c: PulseCollector = c_in
    let mut out: str = "["
    let mut first: bool = true
    let total: i64 = str_len(c.alert_names_nl)
    let mut pos: i64 = 0
    while pos < total {
        let nl: i64 = find_char(c.alert_names_nl, "\n", pos)
        let mut end: i64 = total
        if nl >= 0 { end = nl }
        let rule: str = str_slice(c.alert_names_nl, pos, end)
        let metric: str = c.alert_metric.get(rule).unwrap_or("")
        let op: str = c.alert_op.get(rule).unwrap_or(">")
        let thr: i64 = c.alert_threshold.get(rule).unwrap_or(0)
        if !c.latest_metrics.get(metric).is_none() {
            let val: i64 = c.latest_metrics.get(metric).unwrap_or(0)
            if eval_threshold(val, op, thr) {
                if !first { out = str_concat(out, ",") }
                out = str_concat(out, conduit_alert_envelope(rule, metric, val, thr))
                c.alerts_fired = c.alerts_fired + 1
                first = false
            }
        }
        if nl < 0 { pos = total } else { pos = nl + 1 }
    }
    return AlertEvalResult { col: c, body_json: str_concat(out, "]") }
}

pub fn pulse_eval_alerts_json(c_in: PulseCollector) -> str {
    return pulse_eval_alerts(c_in).body_json
}

pub fn pulse_stats(c: PulseCollector) -> PulseStats {
    return PulseStats {
        seq: c.seq,
        metrics_ingested: c.metrics_ingested,
        logs_ingested: c.logs_ingested,
        audits_ingested: c.audits_ingested,
        alerts_fired: c.alerts_fired,
        merkle_root: c.last_hash,
    }
}

pub fn pulse_verify_on_disk(c: PulseCollector) -> VerifyResult
    uses [FS.Read, FS.Write]
{
    let re: res[PulseCollector, str] = pulse_open(c.dir)
    match re {
        Err(e) => return VerifyResult { ok: false, checked_frames: 0, merkle_root: "", err: e },
        Ok(rc) => return VerifyResult { ok: true, checked_frames: rc.seq, merkle_root: rc.last_hash, err: "" },
    }
}

pub fn pulse_metrics_prom(c: PulseCollector) -> str {
    let mut out: str = "# TYPE pulse_metrics_ingested_total counter\npulse_metrics_ingested_total "
    out = str_concat(out, i64_to_str(c.metrics_ingested))
    out = str_concat(out, "\n# TYPE pulse_logs_ingested_total counter\npulse_logs_ingested_total ")
    out = str_concat(out, i64_to_str(c.logs_ingested))
    out = str_concat(out, "\n# TYPE pulse_audits_ingested_total counter\npulse_audits_ingested_total ")
    out = str_concat(out, i64_to_str(c.audits_ingested))
    out = str_concat(out, "\n# TYPE pulse_alerts_fired_total counter\npulse_alerts_fired_total ")
    out = str_concat(out, i64_to_str(c.alerts_fired))
    return str_concat(out, "\n")
}
