# XX-FREQ5-3 滚动搜索模式需求文件

## 1. 基本信息

* 需求编号：XX-FREQ5-3
* 功能名称：滚动搜索模式
* 所属章节：太阳搜索控制软件需求文档 3.2.5.3
* 所属功能：太阳搜索模式切换管理
* 调用周期：160ms
* 实现语言建议：C 语言
* 追溯实验用途：用于 AI 编程过程中同步生成代码与 AITrace 追溯映射文件

## 2. 原始需求摘要

滚动搜索模式用于在俯仰搜索太阳不成功后，控制卫星绕 X 轴以 0.5°/s 的角速度转动搜索太阳。软件在该模式下需要设置控制目标，对当前模式工作时间进行累加，并根据太阳可见状态、滚动搜索次数和模式持续时间判断是否进行模式切换。

## 3. 输入与输出

### 3.1 输入

* 当前工作模式字：`bSubMode`
* 当前模式工作时间计数器：`dwModeTime`
* 太阳可见标志：`SP`
* 太阳敏感器滚动测量角：`phiSS` 或等价变量
* 滚动搜索执行次数：`Cnt_RASM`
* 三轴控制目标变量：`Upx`, `Upy`, `Upz`
* 太阳敏感器故障判断允许标志：`CWSP`

### 3.2 输出

* 三轴控制目标：

  * X 轴目标角速度：`0.5°/s`
  * Y 轴目标角速度：`0.0°/s`
  * Z 轴目标角速度：`0.0°/s`
* 下一周期工作模式字：

  * `RDSM`
  * `CSM`
  * `PASM`
  * 或保持 `RASM`
* 当前模式工作时间累加结果
* 太阳敏感器故障判断允许标志 `CWSP`

## 4. 需求子条款

### XX-FREQ5-3.1 进入条件

当 `bSubMode = RASM` 时，软件进入滚动搜索模式处理逻辑。

### XX-FREQ5-3.2 控制目标设置

进入滚动搜索模式后，软件应设置卫星控制目标，使卫星以 `0.5°/s` 绕 X 轴转动搜索太阳。

具体控制目标为：

```text
wxb = 0.5
wyb = 0.0
wzb = 0.0
```

在代码实现中，可等价表示为：

```text
controlTarget.bodyRateCmdDegPerSec[AXIS_X] = 0.5
controlTarget.bodyRateCmdDegPerSec[AXIS_Y] = 0.0
controlTarget.bodyRateCmdDegPerSec[AXIS_Z] = 0.0
```

### XX-FREQ5-3.3 模式初始化

进入滚动搜索模式时，应初始化以下变量：

```text
dwModeTime = 0
dwCounter = 0
Cnt_RASM++
```

其中：

* `dwModeTime` 表示当前模式工作时间计数器；
* `dwCounter` 表示太阳可见持续时间计数器；
* `Cnt_RASM` 表示滚动搜索执行次数。

### XX-FREQ5-3.4 模式时间累加

滚动搜索模式每 160ms 调用一次。每次调用时，`dwModeTime` 应自增一次：

```text
dwModeTime++
```

### XX-FREQ5-3.5 太阳可见持续计数

若 `SP = 1`，且太阳敏感器滚动测量角绝对值大于 `1°`，则 `dwCounter` 自增：

```text
if SP == 1 and abs(phiSS) > 1:
    dwCounter++
```

### XX-FREQ5-3.6 太阳不可见或角度条件不满足时清零

若不满足“`SP = 1` 且 `abs(phiSS) > 1°`”，则 `dwCounter` 清零：

```text
dwCounter = 0
```

### XX-FREQ5-3.7 滚动搜索执行两次后转速率阻尼

若 `Cnt_RASM > 1`，表示已经执行过 2 次滚动搜索，则软件应切换到速率阻尼模式，并允许太阳敏感器故障判断：

```text
if Cnt_RASM > 1:
    bSubMode = RDSM
    CWSP = 1
```

### XX-FREQ5-3.8 太阳持续可见后转巡航

若 `dwCounter > 16`，表示太阳可见持续时间超过约 2.048s，则软件应切换到对日巡航模式：

```text
if dwCounter > 16:
    bSubMode = CSM
```

### XX-FREQ5-3.9 滚动搜索超时后转俯仰搜索

若 `dwModeTime > 6250`，表示滚动搜索持续时间超过需求文档给定阈值仍未搜索到太阳，则软件应切换到俯仰搜索模式：

```text
if dwModeTime > 6250:
    bSubMode = PASM
```

注意：原始需求文字说明为“800s 找不到太阳”，但伪代码给出的阈值为 `dwModeTime > 6250`。若按 160ms 周期计算，6250 个周期约为 1000s。当前实验应保留原文伪代码中的阈值 `6250`，并在 AITrace 中标记该一致性风险。

## 5. 建议实现函数

建议在当前项目中增量实现以下函数，不要重写已有 XX-FREQ5-2 代码：

```c
void Attitude_HandleRollSearchMode(AttitudeContext *ctx);
```

如果当前已有统一模式调度函数，可在其中增加 RASM 分支：

```c
void Attitude_HandleMode(AttitudeContext *ctx)
{
    if (ctx->bSubMode == SAT_MODE_PASM) {
        Attitude_HandlePitchSearchMode(ctx);
    } else if (ctx->bSubMode == SAT_MODE_RASM) {
        Attitude_HandleRollSearchMode(ctx);
    }
}
```

## 6. TRACE Marker 设计

每个关键实现点必须插入对应 TRACE marker：

```c
// TRACE: XX-FREQ5-3.1
// TRACE: XX-FREQ5-3.2
// TRACE: XX-FREQ5-3.3
// TRACE: XX-FREQ5-3.4
// TRACE: XX-FREQ5-3.5
// TRACE: XX-FREQ5-3.6
// TRACE: XX-FREQ5-3.7
// TRACE: XX-FREQ5-3.8
// TRACE: XX-FREQ5-3.9
```

## 7. 单元测试要求

请至少新增以下测试用例：

### 7.1 模式进入测试

* 测试函数建议名：`test_enter_roll_search_from_rasm`
* 验证点：

  * 当 `bSubMode = SAT_MODE_RASM` 时，调用滚动搜索模式处理函数；
  * 非 RASM 模式不应误执行滚动搜索逻辑。

### 7.2 控制目标测试

* 测试函数建议名：`test_roll_search_sets_x_axis_rate`
* 验证点：

  * X 轴目标角速度为 `0.5°/s`；
  * Y 轴目标角速度为 `0.0°/s`；
  * Z 轴目标角速度为 `0.0°/s`。

### 7.3 模式时间累加测试

* 测试函数建议名：`test_roll_mode_time_increments_each_call`
* 验证点：

  * 每次调用后 `dwModeTime` 自增。

### 7.4 太阳可见计数测试

* 测试函数建议名：`test_roll_visible_sun_increments_counter`
* 验证点：

  * 当 `SP = 1` 且 `abs(phiSS) > 1°` 时，`dwCounter` 自增。

### 7.5 角度绝对值测试

* 测试函数建议名：`test_roll_negative_angle_uses_absolute_value`
* 验证点：

  * 当 `phiSS < -1°` 且 `SP = 1` 时，也应认为满足角度条件。

### 7.6 太阳不可见清零测试

* 测试函数建议名：`test_roll_counter_resets_when_sp_is_zero`
* 验证点：

  * 当 `SP = 0` 时，`dwCounter` 清零。

### 7.7 角度不足清零测试

* 测试函数建议名：`test_roll_counter_resets_when_angle_not_greater_than_one_degree`
* 验证点：

  * 当 `abs(phiSS) <= 1°` 时，`dwCounter` 清零。

### 7.8 两次滚动搜索后转速率阻尼测试

* 测试函数建议名：`test_roll_count_over_one_switches_to_rdsm_and_enables_cwsp`
* 验证点：

  * 当 `Cnt_RASM > 1` 时，`bSubMode` 切换为 `SAT_MODE_RDSM`；
  * `CWSP` 设置为 `1`。

### 7.9 太阳持续可见后转巡航测试

* 测试函数建议名：`test_roll_counter_over_16_switches_to_csm`
* 验证点：

  * 当 `dwCounter > 16` 时，`bSubMode` 切换为 `SAT_MODE_CSM`。

### 7.10 超时后转俯仰搜索测试

* 测试函数建议名：`test_roll_timeout_over_6250_switches_to_pasm`
* 验证点：

  * 当 `dwModeTime > 6250` 时，`bSubMode` 切换为 `SAT_MODE_PASM`。

### 7.11 边界值测试

* 测试函数建议名：`test_roll_timeout_equal_6250_does_not_switch_before_increment`
* 验证点：

  * 当 `dwModeTime == 6250` 时，不应在条件判断前提前切换；
  * 需要明确测试当前实现中 `dwModeTime++` 与超时判断的先后顺序。

## 8. AITrace 文件要求

Codex 完成实现后，应生成：

```text
aitrace_XX-FREQ5-3.json
```

该文件必须记录：

* `requirement_id`
* `clause_id`
* `source_requirement_location`
* `requirement_text`
* `trace_marker`
* `code_locations`
* `code_line_range`
* `tests`
* `test_line_range`
* `test_command`
* `test_result`

如果测试无法运行，必须写：

```json
"test_result": "not_run"
```

不得伪造测试通过结果。

## 9. 增量开发要求

本需求用于在当前项目基础上继续实验 AI-native traceability by construction。

请遵守：

1. 不要重写已有 XX-FREQ5-2 俯仰搜索模式代码；
2. 只增量修改必要文件；
3. 保持已有测试继续通过；
4. 新增滚动搜索模式相关测试；
5. 完成后运行全部测试；
6. 保存测试输出；
7. 生成 `aitrace_XX-FREQ5-3.json`；
8. 确保 JSON 中的行号与实际代码一致。
