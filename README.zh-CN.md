# ohpcd-action-runner-test

OHPCD CI 服务的工作流测试样例。`.github/workflows` 下的每个文件都是普通的 GitHub Actions 工作流：同一份文件既能在 GitHub Actions 上运行，也能在 OHPCD 上运行，两边都读取 `.github/workflows`、调度作业，并为每次运行和每个作业给出结论。OHPCD 不托管仓库，它通过 webhook 接收托管平台上的仓库事件，在自己管理的工位上运行作业，鸿蒙设备也在这些工位之列。

这份副本放在 GitHub 上，自己不会启动任何构建：每个工作流都只在手动触发时运行。

## 工作流

| 工作流 | 标签 | 触发 | 演示内容 |
|---|---|---|---|
| [`ci.yml`](.github/workflows/ci.yml) | `ubuntu-latest` | 手动 | `sh` 与 `bash` 两种 shell 的矩阵；三个层级的环境变量；`env` 与 `run` 里的表达式；步骤级与作业级条件；被跳过和容错的步骤；`working-directory`；作业输出与 `needs` |
| [`edge.yml`](.github/workflows/edge.yml) | `[self-hosted, linux, edge]` | 手动 | 有可写目录的 Linux 工位；用 `GITHUB_ENV` 与 `GITHUB_OUTPUT` 在步骤之间传值；步骤摘要 |
| [`harmonyos.yml`](.github/workflows/harmonyos.yml) | `[self-hosted, harmonyos]` | 手动 | 只用 `sh` 的鸿蒙工位；`runner` 上下文 |
| [`hello.yml`](.github/workflows/hello.yml) | 工位组 `device-1897`，`[self-hosted, harmonyos]` | 手动 | 在工位上编译 `hello.cpp`，并运行编译出的程序 |
| [`hello-github.yml`](.github/workflows/hello-github.yml) | `[self-hosted, ohpcd]` | 手动 | 直接向 GitHub 登记的 runner 上运行同一个程序：在 runner 上编译 `hello.cpp` 与 `hello_test.cpp` 里的测试用例，并运行 |
| [`hello-c.yml`](.github/workflows/hello-c.yml) | 工位组 `device-1897`，`[self-hosted, harmonyos]` | 手动 | 最小的 C 程序：在工位上编译 `greet.c` 与 `hello.c` 并运行程序，再编译 `hello_c_test.c` 里的测试用例并运行 |
| [`hello-c-github.yml`](.github/workflows/hello-c-github.yml) | `[self-hosted, ohpcd]` | 手动 | 同一个 C 程序与测试用例，在直接向 GitHub 登记的 runner 上编译并运行 |
| [`failure.yml`](.github/workflows/failure.yml) | `ubuntu-latest` | 手动 | 作业的各种结束方式：步骤失败、容错作业、作业超时、步骤超时、依赖被跳过，以及之后仍会运行的条件 |
| [`matrix.yml`](.github/workflows/matrix.yml) | `ubuntu-latest` | 手动 | 带 `exclude` 与 `include` 的矩阵；`fail-fast` 与 `max-parallel`；`strategy` 上下文；并发组；取消后仍会运行的步骤 |
| [`features.yml`](.github/workflows/features.yml) | `ubuntu-latest` | 手动 | `actions/checkout`；本地复合动作，其中一个接收密钥；`hashFiles()`；四种类型的手动触发输入；工作流命令；问题匹配器；密钥与变量；环境 |

一切正常时，`ci.yml`、`edge.yml`、`harmonyos.yml`、两个 `hello` 工作流和两个 `hello-c` 工作流以成功结束。`hello` 与 `hello-c` 四个工作流在 runner 没有对应的编译器（C++ 或 C）时失败，并说明原因。`failure.yml` 按设计是红色的，只在需要比对结论时手动触发。`matrix.yml` 只在打开 `break_one_row` 时是红色的。

`features.yml` 会读取名为 `EXAMPLE_TOKEN` 的仓库密钥和名为 `EXAMPLE_TEXT` 的仓库变量（如果已定义）。它的 `preview` 作业使用名为 `preview` 的环境。

## 接入仓库

1. 登录 OHPCD 站点，申请接入仓库：填写托管平台、`owner/name` 形式的仓库名、用途和期限，由管理员审批。
2. 在服务中仓库的页面上生成一把 webhook 密钥。服务会显示一个推送地址和密钥，密钥只显示这一次。
3. 在托管平台上添加 webhook：目标地址填推送地址，内容类型选 JSON，密钥填到签名密钥一栏，事件勾选推送、Pull Request（合并请求）和评论。
4. 启动一次运行，例如手动触发一个工作流。运行记录会出现在服务的构建记录里。
5. 在服务中仓库的页面上定义工作流要读取的密钥与变量。密钥保存后不能读回。

只有用仓库的密钥签名过的投递才会被接收。两把密钥可以同时存在，因此更换密钥不会中断投递。私有仓库还需要一枚访问令牌，由站点的运维者配置。

## 启动运行

| 目的 | 做法 |
|---|---|
| 有变更就运行 | 给工作流加上 `push` 或 `pull_request` 触发。这样写的仓库在每次推送、以及每个新建或更新的 Pull Request 上都会启动运行。来自 fork 的 Pull Request、首次贡献者的 Pull Request，或来自没有仓库写权限账号的 Pull Request，要先经过放行，作业才会开始。这里的仓库没有使用这两种触发。 |
| 手动运行 | 在服务中打开工作流，填写输入后触发。输入项就是 `workflow_dispatch` 下声明的那些。 |
| 重跑一个工作流 | 对已结束的运行选择重新运行：全部作业、失败的作业或指定的作业。重新运行是同一次运行多出的一次尝试，之前的尝试仍可查看。 |
| 按同一事件再跑一次 | 选择重新触发，这会新建一次运行。在 Pull Request 下，有写权限的账号发表内容为 `/rebuild` 的评论，效果相同。 |
| 替换正在运行的运行 | 用较长的 `hold_seconds`（例如 180）触发 `matrix.yml`，趁它的 `Hold` 作业还在等待时再次触发，并打开 `cancel_older`。前一次运行被取消，它的 `Hold` 作业里标有 `cancelled()` 和 `always()` 的步骤仍会运行。 |
| 让后来的运行排队 | 第二次触发时关闭 `cancel_older`。它会等到前一次运行离开并发组再开始。 |
| 停止运行 | 取消它。带有 `if: always()` 或 `if: cancelled()` 的步骤仍会运行。 |
| 定时运行 | 添加 `on.schedule` 和一组 `cron`。这里的仓库没有使用定时触发，因此本仓库里只有手动操作才会启动运行。 |

单个工作流可以在仓库页面上停用。停用后，任何事件和手动操作都不能启动它，重新启用后恢复。

## 查看结果

- 服务的构建记录列出仓库的运行。运行页面按工作流文件里的顺序显示作业，以及每个作业的结论、使用的环境和步骤日志。
- 步骤日志显示步骤的输出，分组会被折叠。工作流命令和问题匹配器产生的提示行按作业列出。日志不重复显示步骤的脚本正文。
- 在托管平台上，每个 Pull Request 对应一条评论，随运行的进展更新。
- 每个作业写一份 `.ohpcd-ci/job-result.json`：每个步骤一条，含结论、退出码和输出的末尾几行，另有提示行和作业结论。服务把它和运行存在一起。

## 支持的写法

- 触发：`push`、`pull_request`、`workflow_dispatch` 和 `schedule`，以及各自的分支、标签和路径过滤。
- 作业：`needs`、`runs-on`、`if`、`steps`、`timeout-minutes`、`continue-on-error`、`env`、`defaults.run`、含 `matrix`、`fail-fast` 和 `max-parallel` 的 `strategy`、`outputs`、`permissions`、`environment`，以及调用另一个工作流的 `uses`。
- 步骤：`run` 或 `uses`，以及 `name`、`id`、`if`、`shell`、`env`、`with`、`working-directory`、`continue-on-error` 和 `timeout-minutes`。
- 表达式：在 GitHub 允许的位置都可以使用，语义与 GitHub Actions 一致，包括比较、逻辑运算、`contains`、`startsWith`、`endsWith`、`format`、`join`、`toJSON`、`fromJSON`，`if` 里的状态函数，以及步骤里的 `hashFiles()`。
- 上下文：`github`、`needs`、`inputs`、`vars`、`secrets`、`strategy`、`matrix`、`env`、`job`、`runner` 和 `steps`，各自在 GitHub 允许的位置可用。
- `uses` 步骤：`actions/checkout`，`./` 或 `$/` 下的本地复合动作，以及写成 `owner/repo/path@ref` 的远端复合动作或 JavaScript 动作。
- 手动触发的输入，类型为 `string`、`boolean`、`choice`、`number` 和 `environment`。
- 工作流命令：`::group::`、`::add-mask::`、`::set-output::`、`::warning::`、`::error::`、`::notice::`、`::stop-commands::`、`::add-matcher::` 和 `::remove-matcher::`。`##[command]` 写法以及 `GITHUB_ENV`、`GITHUB_OUTPUT`、`GITHUB_PATH`、`GITHUB_STEP_SUMMARY` 文件同样可用。
- 写在工作流级的并发组，含 `group` 和 `cancel-in-progress`。
- 带 `name` 和 `url` 的环境。环境的保护规则（必需的审查者、等待计时器、允许的分支等）在作业开始前生效。尚不存在的环境会被建立，不带规则。

## 与 GitHub Actions 的差别

- 工位：`ubuntu-*`、`windows-*` 和 `macos-*` 标签按操作系统选择工位，不启动虚拟机，也不安装工位上没有的工具。`self-hosted` 会被忽略。其他标签是工位必须具备的能力；本仓库的 `edge` 和 `harmonyos` 是示例，需要分配到你自己的工位上。
- 鸿蒙工位上的工具：作业在工位的查找路径里找工具。命令行工具的编译器不在这个路径上，工作流要先把它所在的目录用 `GITHUB_PATH` 加进去，再编译。`hello.yml` 是做法。
- 检出：`actions/checkout` 取仓库的压缩包，由工位直接向托管平台取，或者经服务转发，取决于服务的配置。工作目录里没有 `.git`，`git log`、`git describe` 这样的命令不可用。子模块、LFS 文件、标签、稀疏检出和深于一个提交的历史都不可用。`hashFiles()` 对检出的文件有效。
- 动作：复合动作的运行方式与 GitHub 相同。JavaScript 动作使用工位上安装的 `node`，不执行 `pre` 和 `post` 钩子。不支持 Docker 动作和本地的 JavaScript 动作。
- 容器：`container` 和 `services` 会被接受，但用到它们的作业在 `Set up job` 步骤失败。
- 表达式没有算术运算，`1 + 2` 是语法错误。输入的值在运行时是字符串，与 GitHub 相同，需要数字时用 `fromJSON()` 转换。
- 不支持 `shell: cmd`，自定义 shell 必须包含 `{0}`。
- 作业的 `timeout-minutes`、`fail-fast` 和 `max-parallel` 只接受字面量。在 `if` 之外使用 `${{ matrix.key }}` 时，`key` 必须是矩阵的每一行都有的键；只有部分行通过 `include` 得到的键，会在编译工作流时被拒绝。
- `concurrency` 只能写在工作流级。它另有一个 GitHub 没有的键 `queue`：`single`（默认）在组里只保留一个等待中的运行，新来的会替换它；`max` 最多排队 100 个。
- 问题匹配器：定义文件必须在工作目录内，正则采用 Go 的 RE2，不支持前后查找和反向引用。`save-state` 会被接受，但没有效果。没有调试模式，`::debug::` 行从不显示。
- 密钥：密钥的值在作业开始时读取，而不是在运行排队时。密钥以及用 `::add-mask::` 登记的值，在日志、摘要和作业输出中会被打码；作业自己由密钥推导出的值不会自动打码。
- 取消：带 `always()` 或 `cancelled()` 的步骤默认有五分钟时间。并发组取消一次运行时，组里的下一次运行可能在被取消的那次还在运行这些步骤时就开始。
- Pull Request：运行结果以评论的形式写回托管平台，而不是检查（check）。

## 许可证

Apache-2.0，见 [LICENSE](LICENSE) 与 [NOTICE](NOTICE)。
