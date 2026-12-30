mod types

// Compile-time linear telemetry ingest batch lease: every opened batch MUST
// be committed or aborted via `pulse_batch_commit` / `pulse_batch_abort`.
// Compile-time Validated Type (Nomancry v4.1+) for TCP listen ports (0 = ephemeral, 1..=65535 = explicit).
pub type ListenPort = i64 where self >= 0 && self <= 65535

pub fn parse_listen_port(raw: str) -> res[ListenPort, str] {
    return ListenPort.parse(untrusted(raw))
}

pub linear struct IngestBatchLease {
    token: str,
}

pub struct PulseStats {
    seq: i64,
    metrics_ingested: i64,
    logs_ingested: i64,
    audits_ingested: i64,
    alerts_fired: i64,
    merkle_root: str,
}

pub struct VerifyResult {
    ok: bool,
    checked_frames: i64,
    merkle_root: str,
    err: str,
}

pub struct PulseCollector {
    dir: str,
    wal_path: str,
    seq: i64,
    last_hash: str,
    latest_metrics: map[str, i64],
    alert_metric: map[str, str],
    alert_op: map[str, str],
    alert_threshold: map[str, i64],
    alert_names_nl: str,
    metrics_ingested: i64,
    logs_ingested: i64,
    audits_ingested: i64,
    alerts_fired: i64,
}
