# 自习室计费单 · 第六章扩展项目

C++17 控制台程序。在第四章 `Time` 与 `StudySession` 的基础上，把单条记录扩展为对象数组，加入姓名、指针查找、指针结算、批量统计，并完成拓展 B（二维座位数组）。

## 实现功能

- `Time`：校验 24 小时制时间，`toMinutes()` 换算分钟，`show()` 按 `HH:MM` 显示。
- `StudySession`：保存编号、姓名、座位类型、开始时间、结束时间和结束标记；提供 `getId()`、`getName()`、`setName()`，保留第四章的 `finish()`、`isFinished()`、`durationMinutes()`、`feeYuan()`、`show()`。
- 计费：标准座 2 元/30 分钟，安静座 3 元/30 分钟；不足 30 分钟按一段计费。
- 对象数组：`StudySession records[3]` 保存 101、202、303 三条记录。
- 指针查找：`findById()` 返回匹配数组元素的地址，找不到返回 `nullptr`；调用后先判空，再用 `p->finish(...)` 结算。
- 批量统计：`countFinished()` 统计已结束数量，`totalFee()` 累加费用，函数只读且使用 `i < n`。
- 拓展 B：`extension_seats.cpp` 使用 `int seats[2][3]` 显示两行三列座位图，并统计空闲座位数。

## 文件说明

| 文件 | 说明 |
| --- | --- |
| `main.cpp` | 核心类、`findById`、`countFinished`、`totalFee`，以及 11 项规定测试 |
| `extension_seats.cpp` | 拓展 B：二维座位数组、座位图显示与空位统计 |
| `results.txt` | `main.cpp` 和 `extension_seats.cpp` 的实际运行输出 |
| `README.md` | 功能、编译运行方法、测试记录和提交记录 |
| `design.pdf` | 单页 A4 设计说明：对象数组、指针、`backup` 关系图及四个必答问题 |

提交前把压缩包改名为：

```text
学号_姓名_第六章项目.zip
```

## 编译与运行

### g++ / MinGW

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o study_room.exe
.\study_room.exe

g++ -std=c++17 -Wall -Wextra -pedantic extension_seats.cpp -o extension_seats.exe
.\extension_seats.exe
```

### clang++

```powershell
clang++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o study_room.exe
.\study_room.exe
```

### Visual Studio 开发者 PowerShell

```powershell
cl /std:c++17 /EHsc main.cpp /Fe:study_room.exe
.\study_room.exe
```

两个程序都不需要键盘输入，直接构造规定数据并输出结果，退出码为 0。

## 11 项规定测试

| 编号 | 测试场景 | 实际结果 |
| --- | --- | --- |
| 1 | 默认 `Time`；`Time(8, 10)` | `00:00 / 0`；`08:10 / 490` |
| 2 | 新建记录尚未结束 | `isFinished = false`；时长 0；费用 0 |
| 3 | 标准座 55 分钟；安静座 91 分钟 | 4 元；12 元 |
| 4 | 标准座 30 分钟；31 分钟 | 2 元；4 元 |
| 5 | 结束时间等于或早于开始时间，再给合法时间 | 前两次 `false`；合法结束 `true` |
| 6 | 再次结束已经完成的记录 | `false`；仍为 14:30、30 分钟、3 元 |
| 7 | 查找数组首、尾和不存在的编号 | 101 返回 `&records[0]`；303 返回 `&records[2]`；999 返回 `nullptr` |
| 8 | 通过 101 号记录的指针结算 | `records[0]` 已结束；`records[1]`、`records[2]` 仍未结束 |
| 9 | 按第 2 页数据汇总；`n = 0` | 已结束 2 条、总费用 16 元；`n = 0` 时两项均为 0 |
| 10 | 复制未结束的 101 号记录为 `backup`，再分别结算 | 原记录 55 分钟 / 4 元；`backup` 30 分钟 / 2 元；`backup` 不加入原数组汇总 |
| 11 | 姓名设为 `Chen Ming`，读取并显示 | `[Chen Ming]`，长度 9，空格保留 |

规定演示数据汇总为：已结束 2 条，使用中 1 条，总费用 16 元。

## 拓展 B 运行结果

`int seats[2][3] = {{1, 0, 1}, {0, 1, 0}}`，座位图为：

```text
        列1  列2  列3
行1       1    0    1
行2       0    1    0
```

空闲座位 3 个，占用座位 3 个。完整输出见 `results.txt`。

## 设计说明

`design.pdf` 为 1 页 A4，图中画出了 `records[0]`、`records[1]`、`records[2]` 与指针 `p` 的关系，以及独立副本 `backup`，并回答了四个问题：

1. `findById()` 返回匹配数组元素 `a[j]` 的地址 `&a[j]`，不是新对象。
2. `p->finish()` 通过 `records[0]` 的地址修改同一个对象的成员，因此数组元素状态改变。
3. `backup` 复制全部对象成员，是独立对象；`p` 只复制地址，是 `records[0]` 的别名。
4. 姓名用 `std::string` 整体保存，赋值不裁剪；从控制台读取时用 `getline`，避免 `>>` 在空格处截断。

## 提交记录

| 项目 | 内容 |
| --- | --- |
| 提交日期 | 2026-12-16 |
| 完成内容 | 对象数组、姓名、指针查找与结算、批量统计、11 项测试、拓展 B、设计说明 |
| 自测结果 | 编译无警告，退出码 0，11 项测试及拓展 B 输出与题目预期一致 |
| 提交文件 | `main.cpp`、`extension_seats.cpp`、`README.md`、`design.pdf`（另附 `results.txt`） |
