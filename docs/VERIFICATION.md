# 灵魂熔炉 0.8.0 · 验证记录

测试环境为 Windows x64。发行程序由 MSYS2 UCRT64 的 GCC 静态链接，另用 Visual Studio 18 的 MSVC 和 CMake 构建 Release 版。

## 动画与输入

| 检查 | 核对方法与结果 |
| --- | --- |
| 开场与重逢 | 固定场景时间，仅推进镜头内时间。分别比较铸魂师和棠的脸部区域，确认两人的表情有变化。关闭屏幕震动后，同一刻的两张脸与之前一致 |
| 双界对话 | 8 个地点 × 2 界。13 个可回应的角色、3 件器物。比较开口、回应、台词结束和精简模式，排除背景动画造成的误判 |
| 厨房 | 核对三种回家细节、中英台词、两次茶滴的时机、转场和读档。回看不能改写首次选择 |
| 武器 | 14 种武器 × 两种朝向 × 两界 × 两档动态细节，共 112 组。检查手部、武器、面部可见度、换装，以及行走、跳跃、落地、施法和受伤后的恢复 |
| 画面 | 发行版分别运行两次 `--gallery` 和 `--bell-gallery`。每轮生成 1,738 和 1,510 张 960 × 540 图，按文件名合并后为 2,275 张。两次同一入口的所有 BMP 内容逐字节相同。首页 4 张 PNG 与对应画面的 RGB 像素一致 |
| 窗口和操作 | `--smoke-test` 与 `--platform-test` 都是 0 失败。覆盖消息重绘、失焦、按键重复、鼠标锁存、缩放和黑边。设置项的可见区域与点击区域共用行坐标 |

## 可玩流程和数据

- 两套构建均通过。MSVC 下 CTest 11 项通过，进度套件 37 组通过。MinGW 脚本还运行分离的战斗模拟。发行 EXE 的 Windows Defender 自定义扫描未报告威胁。便携包内的 `SHA256.txt` 只对应该包中的程序，重新编译后值可能变化。
- 中英文运行测试核对 778 条静态和动态短语，未翻译、缺字和英文误改均为 0。源码扫描核对 562 个精确键和 2,094 个内嵌字形。成对编写的剧情另有内容测试。
- 80 个种子共 9,600 份案件地图。检查 88,899 座下层回廊、6,141 组水闸、911,785 个有围合的水格、624,929 处出生点，以及各 28,800 处证人和线索位置。
- 21 处渡船机关、21 篇记录、9 个守卫阶段、7 处回程和 3 条实体捷径。水下 7 处潮汐区域分别从两界出发。另测 12 条牵索路线、7 次屋顶送信、3 座暴雨井、合击井与床边手势。
- 图鉴 49 个条目。测试覆盖 24 种首领印记的预警、打断、伤害与收招，8 组双生异兽的双向换界和单次奖励。8 处隐藏地点分别进行双界配合、搜证和直接战斗，共 24 次。隔离场地中，基础装备 9 场、流程装备 3 场全部获胜。控制器能读战斗状态，结果只能说明这些配置存在取胜路线。
- 120 张拓片、48 种器物、960 组印记对照，另测 120 盘双灯棋、960 个机关局面和 12,288 种信印状态。检查 12 个街区裁决前的窗页、24 种裁决结果及 16 种两地合并的尾声。
- 4 个种子 × 2 种速度 × 2 种取证方式。16 种组合分别跑完 120 案，重复运行时 16 份日志一致。完整取证的存档在新游戏实例中读回，核对 120 张拓片、12 份签署记录与结局。详见[计时方法及每个种子的结果](ROADMAP_10H.md)。
- 测试入口自动设置临时存档目录，退出只回收本次已知文件。嵌套测试还检查原目录恢复和无关文件保留。另以 8 份历史测试存档副本验证版本 2、5、6、7 的读取、运行、重存和重载，核对种子、魂屑和首领记录。

## 复现

在项目根目录运行。第一个命令会构建并执行常规测试，后续可单独复查专项。两套完整图库会生成数 GB 的文件。

```powershell
.\build.ps1 -Test
.\build\SoulforgeMotion.exe
.\build\SoulforgeField.exe 80
.\build\SoulforgeBell.exe
.\build\SoulforgeSeven.exe
.\build\SoulforgePilot.exe 3468 120 1 0 1
.\build\SoulforgeCombatProbe.exe
.\build\SoulforgeCombatProbe.exe --campaign-build
.\build\SoulforgeScore.exe --preview build\duet.wav
python -X utf8 tools/check_i18n.py --inventory
Start-Process -FilePath .\build\Soulforge.exe -ArgumentList '--gallery','build\gallery' -WindowStyle Hidden -Wait
Start-Process -FilePath .\build\Soulforge.exe -ArgumentList '--bell-gallery','build\bell-gallery' -WindowStyle Hidden -Wait
Start-Process -FilePath .\build\Soulforge.exe -ArgumentList '--benchmark','build\benchmark.txt' -WindowStyle Hidden -Wait
```

## 测量边界

24 个场景各取 180 帧，共 4,320 帧。当前机器上模拟加软件绘制平均每帧 7.440 毫秒，未计入显示提交、音频和真实操作延迟。截图来自固定的游戏状态，无法验证每台机器的显示效果。自动输入测量不包含玩家的阅读、试错和疲劳，尚未完成多名玩家的十小时盲玩。

版本 7 存档可读取早期格式。旧档从未保存的逐敌记录无法还原。正常游戏使用 `%LOCALAPPDATA%\Soulforge`，回退版本前请保留升级前的副本。
