---
translation-of: file-associations.md
source-sha256: 877ec551d668356475be2b869c5e65fcca4d4a58444767c79bc7038ae180c7dc
review-status: agent-drafted
---

> 英文原文：[Opening model files with Bambu Studio](file-associations.md)

# 用 Bambu Studio 開模型檔案

喺 Windows，安裝版嘅 Bambu Studio 預設會登記處理 `.3mf`、`.stl`、`.step` 同 `.stp` 檔案，
雙擊就會喺 Bambu Studio 打開。

## 設定

Preferences 嘅 **Associate Files To Bambu Studio** 有三個開關：`.3mf`、`.stl`，同埋一個管晒
`.step` 同 `.stp` 嘅開關。三個預設都係開。閂咗就會移除嗰類檔案嘅登記，而且會記住你嘅選擇。

舊版本喺冇人揀過嘅情況下將三個都存做「閂」。新版本第一次讀到咁嘅設定檔，會套用一次新預設，
並用 `model_file_associations_default` 記低；之後你閂咗就一直閂。

## 幾時登記

- 安裝版喺啟動同閂 Preferences 嗰陣登記已開啟嘅檔案類型。
- 開發版或者解壓版唔會自己做，只有用佢嘅開關先會改登記檔。
- 登記嘅程式係安裝資料夾入面嘅啟動器，佢會開最新安裝版本，所以更新後照用得。
- 解除安裝會移除仍然指向嗰個安裝位置嘅關聯；其他版本（例如官方程式）嘅登記唔會郁。

## Windows 可能仍然要你揀

Bambu Studio 只寫入目前使用者嘅檔案關聯鍵。如果你喺 Windows 已經為某類檔案揀咗預設程式，
Windows 會保留你嘅選擇，任何程式都唔可以幫你改。要轉嘅話，去 **設定 > 應用程式 > 預設應用程式**，
搵嗰個副檔名（例如 `.3mf`），揀 Bambu Studio；或者右掣個檔案，揀 **開啟檔案 > 選擇其他應用程式**，
揀 Bambu Studio 再確認 **一律**。

## 安全

只寫 `HKEY_CURRENT_USER\Software\Classes` 下面嘅鍵，唔需要系統管理員權限，亦唔影響其他使用者。

## 驗證

`tests/model_file_associations.test.mjs` 喺原始碼檢查預設值、一次性遷移、安裝版限制、啟動器路徑、
兩個 STEP 副檔名同解除安裝清理，亦證明每項檢查遇到壞版本會失敗。改過嘅檔案編譯得到。
用安裝版喺檔案總管開檔仲未驗證。
