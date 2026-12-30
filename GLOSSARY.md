# GLOSSARY.md — Domain Vocabulary for `ncp-metrics`

Pure domain definitions for `ncp-metrics` (`:7436`, `v0.2.0`).

| Term | Domain Definition | Invariants & Edge Cases | Not to Be Confused With |
| :--- | :--- | :--- | :--- |
| **Audit WAL** | Append-only Merkle-chained record of metric ingestion and alert state transitions. | Protected by delimiter-injection validation before append. | Ephemeral in-memory counters. |
| **Alert Rule** | Threshold condition evaluated against collected series to trigger state transitions. | Validated via `pre` contracts at registration and evaluation time. | Ad-hoc external cron checks. |
| **PQL** | Metrics query interface for filtering and aggregating time-series samples. | Read-only over collected series. | Gateway AQL or Vault VeilQL. |
| **Delimiter Guard** | Input validation rejecting control characters or record separators before WAL serialization. | Prevents log-forging injection attacks. | Best-effort display escaping. |
