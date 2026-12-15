# ohpcd-action-runner-test

Workflow fixtures for the OHPCD CI service. Every file under `.github/workflows` is a plain GitHub Actions workflow. The same file runs on GitHub Actions and on OHPCD: both read `.github/workflows`, schedule the jobs and report a conclusion for each run and job. OHPCD does not host repositories. It takes a repository from its hosting platform over a webhook and runs the jobs on workers it manages, HarmonyOS devices among them.

This copy lives on GitHub and starts nothing on its own: every workflow in it begins only when it is dispatched by hand.

## Workflows

| Workflow | Labels | Trigger | Shows |
|---|---|---|---|
| [`ci.yml`](.github/workflows/ci.yml) | `ubuntu-latest` | manual | a matrix over `sh` and `bash`; environment variables at three levels; expressions in `env` and `run`; step and job conditions; skipped and tolerated steps; `working-directory`; job outputs and `needs` |
| [`edge.yml`](.github/workflows/edge.yml) | `[self-hosted, linux, edge]` | manual | a Linux worker with a writable directory; values passed between steps with `GITHUB_ENV` and `GITHUB_OUTPUT`; a step summary |
| [`harmonyos.yml`](.github/workflows/harmonyos.yml) | `[self-hosted, harmonyos]` | manual | a HarmonyOS worker with `sh` only; the `runner` context |
| [`hello.yml`](.github/workflows/hello.yml) | worker group `device-1897`, `[self-hosted, harmonyos]` | manual | `hello.cpp` is compiled on the worker and the program is run there |
| [`hello-github.yml`](.github/workflows/hello-github.yml) | `[self-hosted, ohpcd]` | manual | the same program on a runner that is registered with GitHub directly: `hello.cpp` and the test cases in `hello_test.cpp` are compiled on the runner and run there |
| [`hello-c.yml`](.github/workflows/hello-c.yml) | worker group `device-1897`, `[self-hosted, harmonyos]` | manual | a minimal C program: `greet.c` and `hello.c` are compiled on the worker and the program is run there, then the test cases in `hello_c_test.c` are compiled and run |
| [`hello-c-github.yml`](.github/workflows/hello-c-github.yml) | `[self-hosted, ohpcd]` | manual | the same C program and test cases, compiled and run on a runner that is registered with GitHub directly |
| [`failure.yml`](.github/workflows/failure.yml) | `ubuntu-latest` | manual | the ways a job can end: a failing step, a tolerated job, a job timeout, a step timeout, a skipped dependency, and the conditions that still run afterwards |
| [`matrix.yml`](.github/workflows/matrix.yml) | `ubuntu-latest` | manual | a matrix with `exclude` and `include`; `fail-fast` and `max-parallel`; the `strategy` context; a concurrency group; the steps that still run after a cancellation |
| [`features.yml`](.github/workflows/features.yml) | `ubuntu-latest` | manual | `actions/checkout`; local composite actions, one of them given a secret; `hashFiles()`; dispatch inputs of four types; workflow commands; a problem matcher; secrets and variables; an environment |

`ci.yml`, `edge.yml`, `harmonyos.yml`, the two `hello` workflows and the two `hello-c` workflows end in success when everything works. The four `hello` and `hello-c` workflows fail, and say why, when their runner has no compiler for their language (C++ or C). `failure.yml` is red by design; dispatch it only to compare conclusions. `matrix.yml` is red only when `break_one_row` is turned on.

`features.yml` reads a repository secret named `EXAMPLE_TOKEN` and a repository variable named `EXAMPLE_TEXT` when they exist. Its `preview` job uses an environment named `preview`.

## Connect a repository

1. Sign in to an OHPCD site and apply to connect the repository: its hosting platform, its name in the form `owner/name`, a purpose and a term. An administrator approves the request.
2. On the page of the repository in the service, generate a webhook key. The service shows a push URL and the secret once.
3. On the hosting platform, add a webhook. Its target is the push URL, its content type is JSON, and the secret goes into the field for the signing secret. Select the push, pull request (merge request) and comment events.
4. Start a run, for example by dispatching a workflow. It appears among the build records of the service.
5. On the page of the repository in the service, define the secrets and variables that the workflows read. A secret cannot be read back after it is saved.

Only deliveries signed with a key of the repository are accepted. Two keys can exist at the same time, so a key can be replaced without interrupting deliveries. A private repository also needs an access token, which the operator of the site configures.

## Start a run

| To | Do this |
|---|---|
| Run on every change | Give a workflow a `push` or `pull_request` trigger. A repository that uses them starts a run on every push and on every new or updated pull request. A pull request from a fork, from a first-time contributor, or from an account without write access to the repository waits for approval before its jobs start. No workflow here uses these triggers. |
| Run by hand | In the service, open the workflow, fill in its inputs and dispatch it. The inputs are those declared under `workflow_dispatch`. |
| Run a workflow again | Re-run a finished run with all jobs, the failed jobs or selected jobs. The re-run is one more attempt of the same run, and earlier attempts stay visible. |
| Run again from the same event | Trigger the run again. This creates a new run. On a pull request, a comment that contains `/rebuild` does the same when it comes from an account with write access. |
| Replace a waiting run | Dispatch `matrix.yml` with a long `hold_seconds`, for example 180. While its `Hold` job waits, dispatch it again with `cancel_older` turned on. The first run is cancelled, and the steps marked `cancelled()` and `always()` in its `Hold` job still run. |
| Keep a waiting run | Dispatch the second run with `cancel_older` turned off. It waits until the first run has left the concurrency group. |
| Stop a run | Cancel it. Steps with `if: always()` or `if: cancelled()` still run. |
| Run on a schedule | Add `on.schedule` with a list of `cron` entries. No workflow here uses it, so nothing starts a run in this repository without a hand. |

A workflow can be disabled on the repository's page. A disabled workflow is started by no event and by no manual run until it is enabled again.

## Where to look

- The build records of the service list the runs of a repository. A run page shows its jobs in the order of the workflow file, each with its conclusion, the environment it used and its step log.
- A step log shows the output of the step, with groups folded. Annotations from workflow commands and problem matchers are listed with the job. The script of a step is not repeated in the log.
- On the hosting platform, a pull request gets one comment per trigger, updated while the run progresses.
- Each job writes `.ohpcd-ci/job-result.json`: one entry per step with its conclusion, exit code and the last lines of output, the annotations, and the conclusion of the job. The service stores the file with the run.

## Supported syntax

- Triggers: `push`, `pull_request`, `workflow_dispatch` and `schedule`, with the branch, tag and path filters of each.
- Jobs: `needs`, `runs-on`, `if`, `steps`, `timeout-minutes`, `continue-on-error`, `env`, `defaults.run`, `strategy` with `matrix`, `fail-fast` and `max-parallel`, `outputs`, `permissions`, `environment`, and `uses` to call another workflow.
- Steps: `run` or `uses`, with `name`, `id`, `if`, `shell`, `env`, `with`, `working-directory`, `continue-on-error` and `timeout-minutes`.
- Expressions with the semantics of GitHub Actions wherever GitHub allows them: comparisons, logic, `contains`, `startsWith`, `endsWith`, `format`, `join`, `toJSON`, `fromJSON`, the status functions in `if`, and `hashFiles()` in steps.
- Contexts: `github`, `needs`, `inputs`, `vars`, `secrets`, `strategy`, `matrix`, `env`, `job`, `runner` and `steps`, each where GitHub makes it available.
- `uses` steps: `actions/checkout`, a local composite action under `./` or `$/`, and a remote composite or JavaScript action written as `owner/repo/path@ref`.
- Inputs of a manual trigger with the types `string`, `boolean`, `choice`, `number` and `environment`.
- Workflow commands: `::group::`, `::add-mask::`, `::set-output::`, `::warning::`, `::error::`, `::notice::`, `::stop-commands::`, `::add-matcher::` and `::remove-matcher::`. The `##[command]` form, and the `GITHUB_ENV`, `GITHUB_OUTPUT`, `GITHUB_PATH` and `GITHUB_STEP_SUMMARY` files, work as well.
- A concurrency group written at workflow level, with `group` and `cancel-in-progress`.
- An environment with `name` and `url`. The protection rules of the environment, such as required reviewers, a wait timer and allowed branches, are applied before the job starts. An environment that does not exist yet is created without rules.

## Differences from GitHub Actions

- Workers: the `ubuntu-*`, `windows-*` and `macos-*` labels select a worker by operating system. No virtual machine is started, and no tools beyond those on the worker are installed. `self-hosted` is ignored. Any other label is a capability that the worker must have; `edge` and `harmonyos` in this repository are examples, to be assigned to your own workers.
- Tools of a HarmonyOS worker: a job looks for tools on the path of the worker. The compiler of the command line tools is kept outside that path, so a workflow adds its directory with `GITHUB_PATH` before it compiles anything. `hello.yml` shows how.
- Checkout: `actions/checkout` fetches an archive of the repository, either directly from the hosting platform or through the service, depending on how the service is configured. The working directory has no `.git` directory, so commands such as `git log` and `git describe` do not work. Submodules, LFS files, tags, sparse checkout and a history deeper than one commit are not available. `hashFiles()` works on the checked-out files.
- Actions: a composite action runs as on GitHub. A JavaScript action uses the `node` installed on the worker, and its `pre` and `post` hooks are not run. Docker actions and local JavaScript actions are not supported.
- Containers: `container` and `services` are accepted, but a job that needs them fails at the `Set up job` step.
- Expressions have no arithmetic: `1 + 2` is a syntax error. The value of an input is a string at run time, as on GitHub, so convert it with `fromJSON()` where a number is required.
- `shell: cmd` is not supported, and a custom shell must contain `{0}`.
- The `timeout-minutes` of a job, `fail-fast` and `max-parallel` take literal values only. A `${{ matrix.key }}` used outside `if` must name a key that every row of the matrix has; a key that only some rows get from `include` is rejected when the workflow is compiled.
- `concurrency` is allowed at workflow level only. It also takes a key that GitHub does not have, `queue`: `single`, the default, keeps one waiting run in a group and a newer run replaces it; `max` queues up to 100 runs.
- Problem matchers: the definition file must be inside the working directory, and its regular expressions are Go RE2, without look-around and back-references. `save-state` is accepted and has no effect. There is no debug mode, so `::debug::` lines are never shown.
- Secrets: the value of a secret is read when the job starts, not when the run is queued. Secrets, and values registered with `::add-mask::`, are masked in logs, summaries and job outputs. A value that a job derives from a secret is not masked by itself.
- Cancellation: steps with `always()` or `cancelled()` get five minutes by default. When a concurrency group cancels a run, the next run of the group may start while the cancelled one is still running those steps.
- Pull requests: a run is reported on the hosting platform as a comment, not as a check.

## License

Apache-2.0. See [LICENSE](LICENSE) and [NOTICE](NOTICE).
