mod prom_parser

import merkle

// Pure Prometheus exposition parser & alert evaluator (uses []).

pub struct PromSample {
    valid: bool,
    name: str,
    value: i64,
}

pub fn parse_prom_line(raw: str) -> PromSample {
    let line: str = str_trim(raw)
    if str_len(line) == 0 || str_starts_with(line, "#") {
        return PromSample { valid: false, name: "", value: 0 }
    }
    let sp: i64 = find_char(line, " ", 0)
    if sp <= 0 {
        return PromSample { valid: false, name: "", value: 0 }
    }
    let mut name: str = str_slice(line, 0, sp)
    let brace: i64 = find_char(name, "{", 0)
    if brace > 0 { name = str_slice(name, 0, brace) }
    let val_str: str = str_trim(str_slice(line, sp + 1, str_len(line)))
    return PromSample { valid: true, name: name, value: parse_i64(val_str) }
}

pub fn eval_threshold(val: i64, op: str, threshold: i64) -> bool
    pre str_eq(op, ">") || str_eq(op, ">=") || str_eq(op, "<") || str_eq(op, "==")
{
    if str_eq(op, ">") { return val > threshold }
    if str_eq(op, ">=") { return val >= threshold }
    if str_eq(op, "<") { return val < threshold }
    if str_eq(op, "==") { return val == threshold }
    return false
}

pub fn conduit_alert_envelope(rule: str, metric: str, val: i64, threshold: i64) -> str {
    let mut j: str = "{\"source\":\"pulse\",\"queue\":\"alerts\",\"rule\":"
    j = str_concat(j, json_quote(rule))
    j = str_concat(j, ",\"metric\":")
    j = str_concat(j, json_quote(metric))
    j = str_concat(j, ",\"value\":")
    j = str_concat(j, i64_to_str(val))
    j = str_concat(j, ",\"threshold\":")
    j = str_concat(j, i64_to_str(threshold))
    return str_concat(j, "}")
}
