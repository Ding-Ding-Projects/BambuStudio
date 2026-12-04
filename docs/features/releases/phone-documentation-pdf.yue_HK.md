---
translation-of: phone-documentation-pdf.md
source-sha256: cfbf91d1c427f0e7d1a2032f9834e253254f3a3b8819d9169d1452d7df898fd1
review-status: agent-drafted
---

# 手機版文件 PDF

喺 Windows 版本嘅 Assets 清單下載 `BambuStudio-Documentation.pdf`。頁面尺寸係 4 × 7.11 吋，收錄網站嘅文件文章、已有嘅粵語版本，同 PDF 所列修訂嘅完整 Wiki。撳目錄嘅項目就可以打開文章，或者撳 **返回目錄** 揀另一個主題。離線都可以用 PDF 內已收錄嘅文章連結同支援嘅章節連結。外部參考資料同外部寄存圖片嘅來源連結需要網絡。

## 手動發佈前重建

先準備好 Python、Node.js 同 Microsoft Edge，再喺準備發佈嗰個修訂嘅原始碼目錄執行：

```powershell
git clone --depth 1 https://github.com/Ding-Ding-Projects/BambuStudio.wiki.git ../BambuStudio-wiki
python -m pip install -r ui-md3/scripts/phone-pdf-requirements.txt
python ui-md3/scripts/build-phone-pdf.py --wiki ../BambuStudio-wiki --output release/BambuStudio-Documentation.pdf
```

正式發佈之前，將 PDF 同其他發佈檔案一齊附上。構建程式需要 Wiki 嘅本地副本，會用網站嘅文件資料，並檢查 PDF 每頁尺寸同目錄連結。首頁列明兩個來源修訂。Windows 自動發佈流程亦會核對 PDF 嘅檔案清單同摘要。
