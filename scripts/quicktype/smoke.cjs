const assert = require("node:assert/strict");
const path = require("node:path");
const {pathToFileURL} = require("node:url");
const puppeteer = require(require.resolve("puppeteer-core", { paths: [process.argv[2]] }));
(async () => {
  const browser = await puppeteer.launch({ executablePath: process.argv[3], headless: true });
  try {
    const page = await browser.newPage();
    const errors = [], requests = [];
    page.on("pageerror", error => errors.push(error.message));
    page.on("request", req => { if (/^https?:/.test(req.url())) requests.push(req.url()); });
    const html = path.resolve(__dirname, "../../resources/web/quicktype/index.html");
    await page.goto(pathToFileURL(html).href);
    await page.waitForSelector("textarea");
    await page.$eval("textarea", input => {
      input.value = '{"zebraEvidence": 42}';
      input.dispatchEvent(new Event("input", {bubbles: true}));
    });
    await page.waitForFunction(() => [...document.querySelectorAll(".code-grid")].some(el =>
      /zebraEvidence:\s+number/.test(el.innerText)));
    await page.click("nav button:nth-child(2)");
    assert.match(await page.$eval("main", el => el.innerText), /Tree[\s\S]*Code[\s\S]*Split[\s\S]*Table/);
    assert.deepEqual(errors, []);
    assert.deepEqual(requests, []);
    console.log("Worker inferred a changed sample, editor opened, zero outbound requests and no page errors.");
  } finally { await browser.close(); }
})().catch(error => { console.error(error); process.exitCode = 1; });
