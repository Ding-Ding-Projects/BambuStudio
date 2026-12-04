# Phone-size documentation PDF

Download `BambuStudio-Documentation.pdf` from the Windows release's Assets list. The 4 × 7.11 inch edition contains the same documentation articles as the website, including available Cantonese editions, and the complete wiki snapshot recorded in the PDF. Tap an entry in the table of contents to open it, or tap **Back to contents** to browse another topic. Links between included articles and supported section anchors work offline. External references and externally hosted images open their source links when connectivity is available.

## Rebuild for a manual release

Run these commands from the exact release checkout, with Python, Node.js and Microsoft Edge installed:

```powershell
git clone --depth 1 https://github.com/Ding-Ding-Projects/BambuStudio.wiki.git ../BambuStudio-wiki
python -m pip install -r ui-md3/scripts/phone-pdf-requirements.txt
python ui-md3/scripts/build-phone-pdf.py --wiki ../BambuStudio-wiki --output release/BambuStudio-Documentation.pdf
```

Attach the generated PDF with the other release assets before publishing the release. The builder requires a wiki checkout, uses the website's documentation bundle and checks the generated page dimensions and contents destinations. Both source revisions appear on the first page. The automated Windows publisher additionally includes the PDF in the release asset inventory and digest readback.
