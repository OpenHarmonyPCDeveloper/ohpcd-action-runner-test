# ohpcd-action-runner-test

Workflow fixtures for the OHPCD CI control plane and runner.

Every workflow here is a plain GitHub Actions file. The same file runs on GitHub Actions and on OHPCD: both read `.github/workflows`, schedule jobs and report a conclusion. They differ only in the entry point. GitHub runs the repositories it hosts; OHPCD takes repositories from any forge over a webhook.

This copy lives on GitHub and starts nothing on its own: every workflow here is manual-dispatch only.

## Workflows

| Workflow | Labels | Trigger | Covers |
|---|---|---|---|
| [`ci.yml`](.github/workflows/ci.yml) | `ubuntu-latest` | manual | matrix, `sh` and `bash`, environment variables, skipped and tolerated steps, `working-directory`, `needs`, job-level `if` |
| [`edge.yml`](.github/workflows/edge.yml) | `[self-hosted, linux, edge]` | manual | a worker that offers a working directory |
| [`harmonyos.yml`](.github/workflows/harmonyos.yml) | `[self-hosted, harmonyos]` | manual | a HarmonyOS device worker, `sh` only |
| [`failure.yml`](.github/workflows/failure.yml) | `ubuntu-latest` | manual | the ways a job can end: failed step, tolerated job, timeout, skipped dependency, `failure()` and `always()` |

The first three are green when everything works. `failure.yml` is red by design; dispatch it only to compare conclusions.

## What a job can use

Runs today, with the same behaviour as on GitHub:

- `run` steps with `sh`, `bash` or no `shell`; the default is `bash -e`, or `sh -e` where `bash` is missing
- `env` at workflow, job and step level
- `strategy.matrix`; `${{ matrix.* }}` is expanded before the job starts
- `needs`, `timeout-minutes`, `continue-on-error`, `working-directory`
- `if` on a job

Not yet:

- `uses` steps: there is no checkout, so the working directory is empty
- expressions inside steps: `${{ }}` in `run` and `env`, string conditions in `if` and `continue-on-error`
- job-level `uses`, `services`, `container`, `environment`

A job that uses one of the step constructs does not run: it ends as `failure` and its result names the line. A workflow that uses one of the job-level constructs is rejected when it is compiled: the run ends as `startup_failure` with the reason.

## Labels

`ubuntu-latest` and the other hosted labels select a worker by operating system; no virtual machine is started. `self-hosted` is a marker and is ignored. A job stays queued until a worker with every requested label can take it.

## Results

Each job writes `.ohpcd-ci/job-result.json`: one entry per step with its conclusion, exit code and the last lines of output, then the job conclusion. The control plane stores the file with the run.

## License

Apache-2.0. See [LICENSE](LICENSE) and [NOTICE](NOTICE).
