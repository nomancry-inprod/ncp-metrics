# ADR-001: Append-Only Audit WAL with Delimiter Injection Guard

- **Status:** Accepted
- **Date:** 2026-12-30
- **Scope:** `ncp-metrics` (`:7436`, `v0.2.0`)

## Context

Observability collectors ingest untrusted label and metric strings from external services. Malformed delimiters can forge audit WAL entries, and destructive compaction undermines alert-state auditability.

## Decision

Retain an **append-only, tamper-evident audit WAL** (no destructive `/compact`). Guard every WAL field against delimiter injection (`pulse_wal_field_ok`), parse headers case-insensitively per RFC 9110, attach `pre` contracts to alert rule registration and threshold evaluation, and enforce `defer tcp_close` in `src/server.nc`.

## Alternatives Considered

| Option | Pros | Cons | Reason Rejected |
| :--- | :--- | :--- | :--- |
| In-daemon destructive `/compact` | Reduces local storage | Destroys historical alert transition records | Undermines compliance and post-incident review. |
| Unescaped string concatenation into WAL | Slightly faster ingestion | Allows newline/delimiter injection to spoof entries | Security defect rejected via explicit guard. |

## Consequences

- **Positive:** Tamper-evident alert audit trail, hardened ingestion boundary, and deterministic `provide { FakeClock }` alert tests.
- **Negative / Trade-offs:** Long-term metric retention requires external archival or log-shipping rotation.
- **Follow-up / Verification:** Verified on `nc v0.0.44` via `nc check`, `nc test`, and `nc build --release`.
