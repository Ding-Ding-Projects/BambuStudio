---
translation-of: lan-model-drop-site.md
source-sha256: 95c094f67951a51e4994bbe9b8ffdf37fd13d6d47b354aeb56a689acdb44613e
review-status: agent-drafted
---

版本兼容：protocol-1 狀態包含 directSend:true，同埋畀舊接收程式用嘅固定 dropCode 值 not-required。舊版已驗證嘅更新端點會回傳 410 retired，唔會聲稱成功更新或者撤銷連結。舊桌面程式嘗試更新後可能會暫時顯示連接錯誤，之後讀取狀態可能恢復收取，但舊版本嘅狀態讀取同更新操作仍可能互相競爭，顯示誤導字句；更新桌面程式先可以移除過時控制。固定狀態值唔係傳送憑證。新版接收程式仍然可以收取舊伺服器嘅模型，但會暫時隱藏直接邀請連結，顯示更新指示，直到伺服器確認支援。舊版桌面程式要更新先會移除舊投遞碼標籤。

## 直接傳送更新（1.0.1）

邀請連結只包含地址，唔包含金鑰或查詢參數。已移除更新投遞碼嘅控制。舊版 DROP_CODE 設定同資料卷內嘅 drop-code 檔案會保留但唔再使用。升級保留同一個資料卷同等候中模型。檔案格式、大小、佇列同到期限制維持不變。

任何連得到服務嘅人都可以傳送，而且接收站唔需要金鑰：同一個網絡入面嘅人都可以讀取收件箱、下載同移除，不過用緊 Bambu Studio 嗰部電腦會睇到每個模型，再問你開啟定棄置。舊版 Bambu Studio 傳嚟嘅 Authorization 標頭會被忽略。每個來源地址一分鐘最多嘗試傳送 60 次，之後要等五分鐘。只限可信任嘅區域網絡使用，切勿公開到互聯網。容器 1.0.1 已由 run 42418444721 成功發佈，來源為 `601003f9b97d8945732d5a166f8dbe2b061d040f`。映像摘要為 `sha256:9382599181a32a5d78730c82b315612fcadc51beacea0ad3b831500e122ce51a`，建置內容 SHA-256 為 `4fb31a53d02699892ba4669a012900b13b7549040bba6e9d1f8cbf3a4424a389`。已拉取指定摘要，隔離 Compose 專案通過 `up --wait`、本機健康同第二部 LAN 主機健康檢查。真實瀏覽器已成功傳送測試 STL，回應 HTTP 201，冇附加投遞碼標頭。桌面同手機尺寸配合英文、粵語及雙語六個組合，通過無投遞碼欄位、無障礙名稱、鍵盤焦點及水平溢出檢查。Edge 喺 HTTP LAN 來源忽略 Cross-Origin-Opener-Policy 標頭，因此零主控台錯誤條件仍未達成。之後已透過 host.bat --detached 更新現有服務；原有接收站金鑰仍然有效，資料卷同等候模型完整保留，本機同第二部 LAN 主機健康檢查通過。原生桌面驗證仍須獨立完成。

> 英文原文：[LAN model drop site](lan-model-drop-site.md)

# LAN 模型投遞網站

LAN 模型投遞網站係一個喺你本地網絡上面、喺 Docker 容器入面運行嘅細網頁。其他人
用手機、平板或者手提電腦打開佢，就可以傳 3D 模型去你部電腦嘅 Bambu Studio MD3。
Bambu Studio 會攞走每個模型，顯示係邊個傳嘅，再問你要開啟定棄置。唔會自動開啟、
切片或者打印任何嘢。

呢篇文講容器本身：點樣啟動、其他裝置點樣連到、設定、更新同保安。
Bambu Studio 入面接收嗰邊喺 **偏好設定 > LAN 模型投遞** 同 **檔案 > LAN 模型投遞...**，
嗰度亦會整你交俾對方嘅邀請連結同 QR 碼。

## 你需要

- 呢部電腦上面嘅 Docker Desktop for Windows，或者同一個網絡入面任何一部 Docker
  主機（家用伺服器、可以行容器嘅 NAS、迷你電腦）。映像可以喺 64 位元嘅 Intel、
  AMD 同 ARM 機器上面運行。
- 呢部電腦上面嘅 Bambu Studio MD3。
- 對方要同容器喺同一個網絡：同一個 Wi-Fi 或者有線網絡。訪客 Wi-Fi 通常會將裝置
  分隔開，所以用訪客網絡嘅手機可能打唔開個網頁。

## 喺呢部電腦用 Docker Desktop 啟動

Windows 安裝會喺應用程式旁邊放一個 `lan-model-drop` 資料夾，位置係
`%LOCALAPPDATA%\BambuStudioMD3\app-<version>\lan-model-drop`。

1. 開啟 Docker Desktop，等到佢顯示引擎運行緊。
2. 喺呢個資料夾開 PowerShell：

   ```powershell
   cd "$env:LOCALAPPDATA\BambuStudioMD3"
   cd (Get-ChildItem -Directory app-* | Sort-Object LastWriteTime | Select-Object -Last 1).FullName
   cd lan-model-drop
   ```

3. 啟動容器：

   ```powershell
   ../host.bat --detached
   ```

   啟動器會拉取已發佈版本，毋須重新建置，然後檢查健康狀態同區域網絡位址。
   今次候選版本仍待映像發佈同已安裝主機驗證；拉取失敗會如實退出，唔會報成功。
   執行 `../host.bat --logs` 可以開啟互動狀態同日誌畫面。
4. 檢查佢係咪健康：

   ```powershell
   docker compose ps
   ```

   大約半分鐘之內，狀態會變成 `healthy`。喺呢部電腦用瀏覽器打開
   `http://localhost:8833` 就會睇到個網頁。

Docker Desktop 啟動嗰陣，容器會自己再啟動，直到你停止佢（睇[停止](#停止)）。

### 喺 Windows 防火牆開放呢個埠

其他裝置會經呢部電腦嘅 8833 埠連到個網頁。你未允許之前，Windows 防火牆會擋住
呢個埠。用 **以系統管理員身份執行** 開 PowerShell，執行一次：

```powershell
New-NetFirewallRule -DisplayName "Bambu Studio LAN model drop" -Direction Inbound -Protocol TCP -LocalPort 8833 -Action Allow -Profile Private
```

呢條規則只會用喺 Windows 當係私人網絡嘅網絡。請喺 **設定 > 網絡和網際網絡 >
Wi-Fi**（或者 **乙太網路**）**> 網絡內容** 確認屋企或者辦公室嘅網絡設定咗做
**私人網絡**。千祈唔好喺公用網絡開放呢個埠。之後要移除條規則：

```powershell
Remove-NetFirewallRule -DisplayName "Bambu Studio LAN model drop"
```

如果 Windows 為 Docker Desktop 彈出自己嘅防火牆提示，只允許私人網絡。

### 搵呢部電腦嘅 LAN 地址

Bambu Studio 連接好之後，會用連結同 QR 碼顯示人哋要打開嘅地址，所以通常唔使自己
搵。如果要自己搵：

```powershell
Get-NetIPAddress -AddressFamily IPv4 | Where-Object { $_.PrefixOrigin -in 'Dhcp','Manual' } | Select-Object InterfaceAlias, IPAddress
```

用連住共用網絡嗰張網卡（Wi-Fi 或者乙太網路）嘅地址，唔好用虛擬網卡（例如
`vEthernet (WSL)`）嘅地址。屋企網絡通常派 192.168 或者 10 開頭嘅私人地址。人哋
就打開 `http://<嗰個地址>:8833`。

## 連接 Bambu Studio

1. 喺 Bambu Studio 打開 **偏好設定 > LAN 模型投遞**，
   網站地址保持 `http://localhost:8833`，再揀 **測試連線**。狀態會顯示 **已連接**。

## 喺網絡上面另一部 Docker 主機運行

容器唔一定要喺裝咗 Bambu Studio 嗰部電腦運行。

1. 將 `lan-model-drop` 資料夾複製去另一部主機。
2. 喺嗰部主機嘅資料夾執行 `docker compose up -d`；如果佢有防火牆，開放 8833 埠。
3. 喺 Bambu Studio 將網站地址設做 `http://<主機嘅地址>:8833`。之後
   邀請連結就會用呢個地址。

如果個網頁放咗喺反向代理後面，或者想人哋用固定名稱，就設定 `DROP_PUBLIC_URL`
（睇[設定](#設定)）；Bambu Studio 會用呢個地址整邀請連結同 QR 碼。

## 唔需要接收站金鑰

接收站唔需要金鑰。Bambu Studio 只用網站地址就可以列出、下載同移除等緊嘅模型，所以任何連得到
個埠嘅人都可以讀取同移除等緊嘅模型。用緊 Bambu Studio 嗰部電腦會喺開啟之前睇到每個模型，
所以投遞網站唔會要求金鑰。請將個埠留喺你信任嘅網絡。

今次改動之前嘅容器會喺 `/data/station-key` 產生金鑰，而且拒絕冇金鑰嘅請求。更新容器之後，
嗰個檔案唔會再被讀取，可以留喺資料卷或者移除。舊 `.env` 檔入面嘅 `DROP_STATION_KEY` 會被忽略。
如果舊版容器仍然要求金鑰，Bambu Studio 會顯示 **投遞箱需要更新**：用 `host.bat --detached` 更新容器。

## 設定

喺 `lan-model-drop` 資料夾執行 `../host.bat --setup`。可以揀欄位修改，或者確認畫面顯示嘅預設值。想重新設定就再執行同一指令，想逐行輸入就用 `--setup-lines`。自動化可以用 `--setup-unattended` 同程序環境變數。

| 設定 | 預設 | 意思 |
| --- | --- | --- |
| `DROP_PORT` | 8833 | 人哋打開嘅呢部電腦嘅埠 |
| `DROP_STATION_NAME` | Bambu Studio | 網頁上面顯示嘅名稱（「傳送去 ...」） |
| `DROP_MAX_BYTES` | 268435456（256 MB） | 接受嘅最大模型，最多 2147483648（2 GB），即係 Bambu Studio 收得嘅最大模型 |
| `DROP_TTL_HOURS` | 24 | 模型等 Bambu Studio 攞走嘅鐘數，過咗就移除（最多 720） |
| `DROP_QUEUE_MAX_FILES` | 50 | 同一時間最多等緊嘅模型數目，最多 1000 個，即係 Bambu Studio 一次列得出嘅最多數目 |
| `DROP_QUEUE_MAX_BYTES` | 2147483648（2 GB） | 同一時間最多等緊嘅位元組 |
| `DROP_PUBLIC_URL` | 冇 | 反向代理後面用嚟整邀請連結嘅地址，例如 `https://drop.example.org` |

數值唔啱嘅話，容器會停止，並喺 `docker compose logs` 留低訊息，唔會估你想點。
`DROP_PUBLIC_URL` 一定要係 `http://` 或者 `https://` 地址，唔可以有用戶名、密碼、
查詢或者片段。主機一定要係由英文字母、數字同連字號組成嘅名稱、IPv4 地址，或者用方括號
包住嘅 IPv6 地址；埠係 1 至 65535；路徑只可以用普通地址字元，唔可以有空白嘅一段；成個
地址最多 1024 個字元。呢個正正係 Bambu Studio 放入邀請連結嘅寫法，所以佢用唔到嘅地址會
令容器停止，而唔係一聲不響噉喺邀請入面漏咗。

### 改埠

重新執行設定，揀 **Published port**，輸入 9000 或者其他冇用緊嘅埠，再揀 **Apply and start**。然後：

- 將防火牆規則改做新埠（移除再用 `-LocalPort 9000` 加返）；
- 將 Bambu Studio 嘅網站地址改做 `http://localhost:9000`。

容器入面嘅服務永遠用 8080；改嘅只係對外公開嘅埠。

## 更新

安裝咗嘅資料夾屬於某一個應用程式版本：Bambu Studio MD3 每次更新都會裝一個新嘅
`app-<version>` 資料夾，之後再移除舊嗰個。運行緊嘅容器唔靠呢個資料夾，所以會繼續
運作。要轉用新版本嘅網頁，喺新版本嘅 `lan-model-drop` 資料夾執行：

```powershell
../host.bat --detached
```

## 停止

| 你想 | 指令 |
| --- | --- |
| 暫停，直到你再啟動 | `docker compose stop` |
| 再啟動 | `docker compose start` |
| 移除容器，保留等緊嘅模型 | `docker compose down` |
| 全部移除，包括等緊嘅模型 | `docker compose down -v` |

容器停咗嘅時候，Bambu Studio 會顯示 **連唔到**，並會慢慢咁繼續檢查。

## 私隱同保安

歷史版本驗證（唔代表 1.0.1 已完成執行驗證）：
- **會保留乜嘢。** 每個等緊嘅模型會連同整理過嘅檔名、可以唔填嘅寄件人名、大小、
  SHA-256 同收到嘅時間一齊存起。Bambu Studio 攞走之後，或者過咗
  `DROP_TTL_HOURS`，就會移除。
- **乜嘢都唔會離開你嘅網絡。** 個網頁唔會由互聯網載入任何嘢：字型同圖示都係內置嘅，
  亦冇分析追蹤。映像建立好之後，容器唔需要連互聯網。
- **冇接收站金鑰。** 任何連得到個埠嘅人都可以列出、下載同移除等緊嘅模型，所以請將佢留喺
  信任嘅網絡，亦唔好分享你嘅 `.env`。
- **你嘅用語只留喺你嘅瀏覽器。** 個人用語檔（`.json`，同 Bambu Studio 用嘅第 1 版
  檔案一樣）可以拖落網頁任何地方，或者喺 **你嘅用語** 卡度揀。佢會先整個檢查一次；
  唔啱格式嘅檔案乜都唔會改。之後網頁會用你嘅講法顯示，啲條目留喺呢個瀏覽器嘅儲存，
  個檔同入面嘅條目都唔會傳去投遞箱。揀 **用返原本嘅字眼** 就會清走。其他人用呢頁
  見到嘅仍然係原本嘅字眼。
- **接受乜嘢。** 只接受 3MF、STL、STEP、OBJ 同 AMF，按檔名同內容檢查，而且唔可以
  超過大小上限。檔名會整理過（移除控制字元、會調轉或者收埋文字嘅字元，同埋
  `<>:"/\|?*`），只用嚟顯示；模型用隨機名稱儲存。整理之後乜都唔剩嘅檔名，會喺寄件人
  仲喺網頁度嘅時候就拒絕。Bambu Studio 下載
  之後會再檢查大小、SHA-256 同類型，只會喺你揀 **開啟** 先開啟模型。
- **鎖緊咗嘅容器。** 服務用冇特權嘅用戶、喺唯讀檔案系統運行，冇任何 Linux 權能，
  唔可以攞到更多權限，有記憶體、CPU 同程序數目上限，只會寫入佢嘅資料卷。佢嘅回應
  帶住嚴格嘅 Content-Security-Policy 同其他保安標頭。

## 有嘢唔得嘅時候

| 你見到 | 要檢查 |
| --- | --- |
| 手機打唔開個網頁 | 手機喺同一個網絡，唔係訪客網絡；防火牆規則存在；`docker compose ps` 顯示 `healthy` |
| 傳送太頻密 | 等五分鐘再試 |
| 「投遞箱滿咗」 | 喺 Bambu Studio 開啟或者棄置等緊嘅模型 |
| Bambu Studio 顯示 **投遞箱需要更新** | 容器比 Bambu Studio 舊，仍然要求金鑰。執行 `host.bat --detached` 更新 |
| Bambu Studio 顯示 **連唔到** | Docker Desktop 運行緊，而且容器已經啟動 |

## 已經檢查咗乜嘢

服務、網頁同容器設定由 `tests/lan_model_drop/` 入面嘅自動測試覆蓋：每種接受嘅類型
同拒絕、接收站 API、喺真嘅無頭 Chromium 入面處理邀請連結、容器定義同 Windows
安裝規則。容器已經喺 Linux 嘅 Docker Engine 建立同運行，以寄件人同接收站身份試過，
並報告健康。兩邊亦都一齊行過：`tests/lan_model_drop/container_capture.py` 用 Docker
Compose 建立容器，經無頭 Chromium 入面真正嘅網頁傳送每個樣本模型，再用網頁自己嘅標頭
經 curl 傳多一次，照 Bambu Studio 嘅做法行接收站 API，並將每個回覆保存喺
`tests/lan_model_drop/container_fixtures/`。`container_fixtures.test.mjs` 用 Bambu Studio
自己嘅接收站程式碼同網頁自己嘅回覆處理去讀呢啲回覆，所以任何一邊改咗而另一邊睇唔明，
測試就會失敗。喺 Windows 用 Docker Desktop 運行、防火牆規則，同埋喺真網絡用真手機
傳送，仲要喺 Windows 電腦上面觀察。


分享連結之前，先開啟「接收 LAN 投遞網站傳嚟嘅模型」，再將顯示嘅 LAN 連結或者 QR 碼交俾對方。升級保留 lan-model-drop 嘅資料卷；請保留原有私密 .env 設定，切勿分享。普通 HTTP 流量可以被同一網絡嘅人睇到，只限可信任嘅 LAN 使用。
