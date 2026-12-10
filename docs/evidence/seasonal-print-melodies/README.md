# Seasonal print melody verification

The Windows build from [27b0605f6](https://github.com/Ding-Ding-Projects/BambuStudio/commit/27b0605f692819cce4384db73042c88c7af4016c) sliced a cube for the Bambu Lab H2C with each of the four seasonal sets. The test used isolated profiles and inspected the exported 3MF files offline.

| Season | Filament | Lubrication, twice | Bed heating, once |
| --- | --- | --- | --- |
| Spring | Bambu PLA Basic | Rainwheel | Sunlit greenhouse |
| Summer | Bambu PLA Basic | Pedal boat | Sunbaked tile |
| Autumn | Bambu PLA Basic | Cider press | Ember quilt |
| Winter | Bambu ASA | Sled runners | Fireside kettle |

Each archive contained the expected 14 assignments. The check matched complete buzzer note sequences in the plate G-code, including note lengths and rests. The PLA jobs did not request chamber heat. In the Winter ASA job, the 65 °C chamber command was followed by one Cabin glow sequence. The H2C profile also emitted the filament cue at both the load announcement and the tool selection during its first material load. Physical playback and firmware timing have not been verified.

[Per-stage G-code positions, build identifiers and archive hashes](h2c-exports.json) · [How to browse the catalog and apply a season](../../features/windows/lubricate-mode.md#melody-catalog-by-stage)

## Print setup

The expanded picker was checked separately in the Windows build from `c8de99a396b3732093f7659ebde39c33019ab832`, workflow run `48426456626`. In an isolated H2C cube profile, searching for **Mary Had a Little Lamb** returned one tune. Selecting it and choosing **Use for First layer begins** staged that assignment. After one reslice and reopening, the same tune remained selected for that stage, the lubrication and bed-heating defaults remained separate, and the Reslice bar was absent. This checked the individual selection path without sending a printer command.

In the native Melodies tab, filtering Spring by Lubricate mode showed Rainwheel. Filtering by Bed heating showed Sunlit greenhouse. Applying the season staged 14 changes. After one reslice, the dialog reopened with the same 14 assignments and the pending-change bar cleared. The check ran in English at 150% display scaling. [Observed selections before reslicing and after reopening](print-setup.json).

## 廣東話

四季配樂各自用 H2C 設定切好同一個測試方塊。每份 3MF 都儲存咗 14 個階段嘅選擇。兩次潤滑循環各播一段潤滑旋律，熱床加熱就用另一首。冬季 ASA 測試亦喺 65 °C 腔體加熱指令後輸出一次獨立旋律。以上數據來自匯出嘅 G-code，實機聲音同時間仍待試聽。
