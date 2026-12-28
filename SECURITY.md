# Security policy

## Supported versions

| Version | Status |
| --- | --- |
| `0.2.0` | Current (`nc.toml`) |

## Reporting a vulnerability

Report vulnerabilities privately to the `nomancry-inprod` maintainers through GitHub private vulnerability reporting. Do not publish exploit details or tokens in public issues.

## Security properties and limits

- Capability policy (`nc.toml`): permits `IO`, `FS.Read`, `FS.Write`, `Clock`, `CLI`, and `Net.Listen` on `127.0.0.1` and `localhost`; denies `Proc`, `Net.Http`, `Net.Https`, and `FFI`.
- Always set `--auth-token` when serving; an empty token disables Bearer auth.
- `pulse_serve` binds plain HTTP on `127.0.0.1` with no built-in TLS and reads at most `65536` bytes per connection.
- Alert rules live in memory only and do not persist across restarts.
