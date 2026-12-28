# Agents guide

`pulse` (`0.2.0`) is a telemetry, logs, and BLAKE2b-256 Merkle-chained audit collector written in pure NC (`.nc`).

## Repository layout

- `nc.toml`: package manifest (`version = "0.2.0"`, `entry = "src/main.nc"`) and capability policy.
- `src/main.nc`: CLI entry point and 2 unit tests.
- `src/types.nc`: `linear struct IngestBatchLease`, `PulseStats`, `VerifyResult`, `PulseCollector`.
- `src/merkle.nc`: BLAKE2b-256 frame hashing (`PULSE1|...`) and WAL codec.
- `src/prom_parser.nc`: pure (`uses []`) Prometheus line parser, threshold evaluation, and alert envelope formatting.
- `src/engine.nc`: WAL replay/verification (`<dir>/wal.pulse`), linear batch commit/abort, alert rules, and Prometheus metrics output.
- `src/pql.nc`: PulseQL dispatcher.
- `src/server.nc`: HTTP dispatcher and TCP listener (`127.0.0.1:7436`).

## Commands

```sh
nc check --manifest nc.toml
nc test src/main.nc
nc build --release src/main.nc
./pulse serve --dir ./pulse_data --port 7436 --auth-token "$PULSE_TOKEN"
```

## Constraints

- Keep `nc.toml` policy intact: do not add `Proc`, `Net.Http`, `Net.Https`, or `FFI`.
- Keep `src/prom_parser.nc` pure (`uses []`).
- Consume every `IngestBatchLease` through `pulse_batch_commit` or `pulse_batch_abort`.
