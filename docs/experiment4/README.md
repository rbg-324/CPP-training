# 实验四：综合实战

最终版本：`exp4-final`，基于实验三 `8c3b3f1`。

## 阶段版本

| 分支 | 代码提交 | 内容 | 验证 |
| --- | --- | --- | --- |
| exp4-interface | 773d120 | Singleton、CmderFactory、类型别名 | 30项通过 |
| exp4-actions | 39e398c | 八种原子操作与ActionGroup编排 | 33项通过 |
| exp4-tr-tests | 917dd22 | 先编写TR测试 | 新增8项均未通过 |
| exp4-tr | 7088ad7 | TR解析和普通/F/B状态编排 | 41项通过 |
| exp4-structure | 214be82 | 模块目录及CMake调整 | 41项通过 |
| exp4-vehicles | be89d05 | Bus与跑车策略、数据驱动测试 | 117项通过 |
| exp4-final | 分支最新提交 | 最终兼容性调整、报告和全部证据 | CTest通过 |

`main`及实验一至三分支未改写。运行旧阶段前应先保存个人修改，检出分支后重新配置和构建。

## 构建与运行

在项目根目录的PowerShell中执行：

```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build -j 4
.\build\tests\training_main.exe --gtest_brief=1
ctest --test-dir build --output-on-failure
```

只运行TR：

```powershell
.\build\tests\training_main.exe --gtest_filter=TurnRoundTest.*
```

只运行车型数据：

```powershell
.\build\tests\training_main.exe --gtest_filter=AllVehicles/VehicleTest.*
```

GoogleTest共117项：原有27项+工厂3项+动作组3项+TR 8项+车型参数数据75项+执行器隔离1项。CTest注册1个测试程序，内部运行这117项。最终版本另在全新临时目录配置、编译和CTest验证，见`07-clean-ctest.log`。

## 规则与课件差异

- TR：以课件41、42页且经确认的规则为准，B开启时忽略TR；普通状态左转、前进一格、左转，F状态在开头额外前进一格。完整TR先替换成内部键Z，连续和混合输入按原顺序执行。异常输入不在TR课件范围内。
- 普通车：M一格；L/R原地转向。默认车型保留原有调用方式。
- Bus：车长两格，Query返回车头坐标；M一格，L/R先移动一格再转向。不额外模拟课件未要求的车体碰撞。
- 跑车：M两格，L/R先转向再移动一格。
- 第55页未定义多车型F/B/TR组合，补充约定为：F使一次M重复车型基本步长，转弯前额外走一格；B反转移动与转向；TR使用一格原子动作并在B状态忽略。跑车FM四格。
- 每条指令在执行时读取最新状态生成动作组，F/B互相独立且可重复切换，执行器之间状态隔离。

## 目录

`include`为公开接口；`src/common`为模板单例，`command`为工厂与编排，`action`为原子操作，`pose`为状态，`executor`为执行器实现，`vehicle`为车型策略。`tests`保存单元与数据驱动测试。

CMake递归收集源文件，公开include路径、私有src路径。增加cpp文件后需重新执行配置命令。

## 报告及证据

`实验4报告_标准模板版.docx`沿用桌面标准模板，正文四号宋体，个人信息留空；原始测试日志和截图保存在本目录。运行截图为VS Code打开的真实日志，代码和目录截图也在VS Code采集，GitHub更新截图来自Edge。

截图01展示完成后的统一工厂；其余过程图及日志记录相应阶段。截图10显示已推送的exp4-vehicles代码提交；最终报告集中在exp4-final。原始截图保持完整，未伪造测试输出。09-ctest为额外核验素材，正文图号共9张。
