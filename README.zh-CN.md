# ohpcd-action-runner-test

OHPCD CI 控制面与 Runner 的工作流测试样例。

这里的每个文件都是普通的 GitHub Actions 工作流。同一份文件既能在 GitHub Actions 上运行，也能在 OHPCD 上运行：两边都读取 `.github/workflows`、调度作业、给出结论。区别只在入口：GitHub 跑的是自己托管的仓库，OHPCD 通过 webhook 接收来自任意代码托管平台的仓库事件。

这份仓库放在 GitHub 上，自己不会触发任何东西：所有工作流都只能手动触发。

## 工作流

| 工作流 | 标签 | 触发 | 覆盖 |
|---|---|---|---|
| [`ci.yml`](.github/workflows/ci.yml) | `ubuntu-latest` | 手动 | 矩阵、`sh` 与 `bash`、环境变量、跳过与容错步骤、`working-directory`、`needs`、作业级 `if` |
| [`edge.yml`](.github/workflows/edge.yml) | `[self-hosted, linux, edge]` | 手动 | 只提供工作目录的工位 |
| [`harmonyos.yml`](.github/workflows/harmonyos.yml) | `[self-hosted, harmonyos]` | 手动 | 鸿蒙设备工位，只有 `sh` |
| [`failure.yml`](.github/workflows/failure.yml) | `ubuntu-latest` | 手动 | 作业的各种结束方式：步骤失败、容错作业、超时、依赖被跳过、`failure()` 与 `always()` |

前三个在一切正常时为绿色。`failure.yml` 按设计是红色的，只在需要比对结论时手动触发。

## 作业可以用的写法

现在就能跑、行为与 GitHub 一致的：

- `run` 步骤，`shell` 为 `sh`、`bash` 或不写；缺省是 `bash -e`，没有 `bash` 时退回 `sh -e`
- 工作流、作业、步骤三级 `env`
- `strategy.matrix`；`${{ matrix.* }}` 在作业开始前展开
- `needs`、`timeout-minutes`、`continue-on-error`、`working-directory`
- 作业级 `if`

暂不支持：

- 步骤 `uses`：没有检出源码，工作目录是空的
- 步骤内的表达式：`run` 与 `env` 里的 `${{ }}`、写成字符串的 `if` 与 `continue-on-error`
- 作业级 `uses`、`services`、`container`、`environment`

用到步骤级写法的作业不会运行：结论为 `failure`，结果里写明是哪一行。用到作业级写法的工作流在编译时被拒绝：run 以 `startup_failure` 结束，并给出原因。

## 标签

`ubuntu-latest` 等 GitHub 托管机型标签按操作系统选择工位，不会启动虚拟机。`self-hosted` 只是标记，会被忽略。作业会一直排队，直到有满足全部标签的工位能接下它。

## 结果

每个作业写一份 `.ohpcd-ci/job-result.json`：每个步骤一条，含结论、退出码和输出的末尾几行，最后是作业结论。控制面把它和 run 存在一起。

## 许可证

Apache-2.0，见 [LICENSE](LICENSE) 与 [NOTICE](NOTICE)。
