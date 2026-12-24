# reVita Extended 1.1 简体中文版

PS Vita 的按键映射插件 **reVita** 的简体中文版本，基于 [JSilva6/reVita-extended](https://github.com/JSilva6/reVita-extended) 的 **1.1** 版本汉化，上游为 [MERLev/reVita](https://github.com/MERLev/reVita)。

汉化、适配与打包：**嘉新**

## 这是什么

reVita 可以在 PS Vita 上改按键：手柄映射、摇杆、触摸板、连发、陀螺仪、热键，以及存档备份/还原。装好之后在游戏里按 `L + R + Select + Start` 打开菜单。

很多人的机器上装的是「工具箱 2」里的 1.0.8 版，界面全是英文。这个版本把界面完整翻成中文，并基于更新的 1.1 分支做了修复和小美化。

## 和工具箱 2 里的 1.0.8 有什么不同

| 项目 | 工具箱 2 的 1.0.8 | 本版本 |
| --- | --- | --- |
| 底层版本 | 原版 reVita 1.0.8（2021 年） | reVita Extended **1.1**（原版之后由社区继续维护的分支） |
| 界面语言 | 英文 | 简体中文（菜单、提示、弹窗、制作名单全部中文化） |
| 中文显示 | 无 | 自带中文字库，菜单与弹窗都能正常显示中文，不再乱码或重叠 |
| 确定/取消键 | 固定一种 | 「兼容性 → 确定/取消键」三项设置真实生效：圆圈确定、叉键确定、跟随系统 |
| 主界面名称 | 显示 `HOME` | 显示「主界面」，配置管理里副配置显示「主界面（副）」 |
| 存档相关提示 | 弹窗里直接显示 `HOME` 之类的内部名称 | 统一显示中文名称 |
| 弹窗外观 | 四个方角 | 圆角 |
| 制作名单 | 原样 | 增加了「汉化 by 嘉新」 |
| 必须的前置插件 | 不需要 | 需要搭配 `ioplus.skprx`（1.1 分支新增，见下） |

## 前置插件（重要）

1.1 分支必须和 `ioplus.skprx` 一起用，缺了它插件不会正常工作。

## 安装

需要的文件（`dist` 目录里都有）：

- `ioplus.skprx`
- `reVita.skprx`
- `reVitaMotion.suprx`

把三个文件复制到 `ur0:tai/`，然后在 `ur0:tai/config.txt` 里加：

```
*KERNEL
ur0:tai/ioplus.skprx
ur0:tai/reVita.skprx

*main
ur0:tai/reVitaMotion.suprx
```

注意三点：

- `ioplus.skprx` 要写在 `reVita.skprx` **前面**。
- 如果还装了 `ds34vita`（DS3/DS4 手柄插件）或 `ds4touch`，`reVita.skprx` 必须写在它们**前面**。
- 改完重启机器生效。升级前建议先备份 `ur0:tai/` 里的旧文件和 `config.txt`。

如果出问题开不了机，关机后按住 `L` 键开机可以跳过所有插件，进系统再把改动撤掉。

## 汉化与适配内容

- 界面全部简体中文：主菜单、摇杆、触摸、连发、陀螺仪、手柄、热键、设置、存档管理、配置管理、兼容性、制作名单。
- 自带 12×20 点阵中文字库，游戏里直接调用，不需要额外字体文件或系统语言支持。
- 修复中文与图标重叠（图标按两格宽度排版）。
- 修复菜单、弹窗两条绘制路径的中文乱码。
- 弹窗（保存成功、错误、警告、备份/还原/删除进度）全部中文化。
- 「确定/取消键」设置真实生效，默认跟随系统按键设置。
- `HOME`、`GLOBAL` 等内部名称统一显示为「主界面」「全局默认」。
- 弹窗改为圆角。
- 制作名单加入汉化署名。

功能上没有删改，全部沿用上游 1.1 的行为。

## 致谢

- [MERLev/reVita](https://github.com/MERLev/reVita)：最初的 reVita
- [JSilva6/reVita-extended](https://github.com/JSilva6/reVita-extended)：Extended 1.1
- 汉化、适配、打包：嘉新

## 许可

GPL-3.0，与上游一致，详见 [LICENSE.txt](LICENSE.txt)。二次修改请同样开源并保留原作者信息。