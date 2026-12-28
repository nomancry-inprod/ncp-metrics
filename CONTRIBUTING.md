# Contributing

Contributions follow the Apache License, Version 2.0 (`LICENSE`).

## Local verification

```sh
nc check --manifest nc.toml
nc test src/main.nc
nc build --release src/main.nc
```

## Code rules

- Respect the capability policy in `nc.toml`.
- Keep `src/prom_parser.nc` pure (`uses []`).
- Consume every `IngestBatchLease` through `pulse_batch_commit` or `pulse_batch_abort`.
