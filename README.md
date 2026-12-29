<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/brand/orbit-dark.png">
    <source media="(prefers-color-scheme: light)" srcset="assets/brand/orbit-light.png">
    <img src="assets/brand/orbit-light.png" width="280" alt="ncp-metrics logo">
  </picture>
</p>

# nomancry-inprod/ncp-metrics

Lightweight Telemetry, Metrics, Logs & Tamper-Evident Audit Collector in pure **NC (`.nc`)**. Default port `:7436`.

![Architecture](assets/architecture.svg)

## Key Capabilities

| Feature | Implementation |
|---|---|
| Compile-time Ingest Safety | `linear struct IngestBatchLease`: guarantees every batch is committed or aborted |
| Pure Parser & Alerting (`uses []`) | Zero-dependency Prometheus text exposition parser + threshold alert evaluator |
| Tamper-Evident Audit | BLAKE2b-256 Merkle-chained WAL (`wal.pulse`) with `verify` |
| Conduit Alert Relay | Formats threshold alert payloads for `nomancry-inprod/conduit` queues |

## Quickstart

```sh
nc check --manifest nc.toml
nc test src/main.nc
nc build --release src/main.nc
./pulse serve --dir ./pulse_data --port 7436 --auth-token "$PULSE_TOKEN"
```
