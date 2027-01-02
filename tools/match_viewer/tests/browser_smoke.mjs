import assert from "node:assert/strict";
import { readFile } from "node:fs/promises";
import { chromium } from "playwright";

const browser = await chromium.launch({ headless: true });
try {
  const page = await browser.newPage({ viewport: { width: 1280, height: 900 } });
  const pageErrors = [];
  page.on("pageerror", (error) => pageErrors.push(error.message));

  await page.goto("http://127.0.0.1:8000/tools/match_viewer/index.html", {
    waitUntil: "load",
  });
  assert.match(await page.title(), /2D Match Snapshot Viewer/);

  const replayPath = "build/match_viewer_demo.json";
  const fileInput = page.locator("#file");
  await fileInput.setInputFiles(replayPath);
  await page.waitForFunction(() =>
    document.querySelector("#status")?.textContent?.includes("Loaded 31 frame(s)"),
  );

  assert.match(await page.locator("#status").textContent(), /Scenario:/);
  assert.equal((await page.locator("#frameLabel").textContent()).trim(), "1 / 31");
  assert.equal(await page.locator("#timeline").getAttribute("max"), "30");
  assert.equal(await page.locator("#play").isDisabled(), false);
  assert.equal((await page.locator("#players").textContent()).trim(), "22");

  await page.locator("#timeline").evaluate((input) => {
    input.value = "15";
    input.dispatchEvent(new Event("input", { bubbles: true }));
  });
  await page.screenshot({
    path: "build/match_viewer_full_roster.png",
    fullPage: true,
  });
  await page.locator("#timeline").evaluate((input) => {
    input.value = "0";
    input.dispatchEvent(new Event("input", { bubbles: true }));
  });

  const canvasState = await page.locator("#pitch").evaluate((canvas) => {
    const context = canvas.getContext("2d");
    return {
      width: canvas.width,
      height: canvas.height,
      clientWidth: canvas.clientWidth,
      alpha: context.getImageData(10, 10, 1, 1).data[3],
    };
  });
  assert.ok(canvasState.width > 0 && canvasState.height > 0);
  assert.ok(canvasState.clientWidth > 0);
  assert.equal(canvasState.alpha, 255, "canvas should paint the pitch background");

  await page.locator("#next").click();
  assert.equal((await page.locator("#frameLabel").textContent()).trim(), "2 / 31");
  await page.locator("#prev").click();
  assert.equal((await page.locator("#frameLabel").textContent()).trim(), "1 / 31");

  await page.locator("#timeline").evaluate((input) => {
    input.value = "10";
    input.dispatchEvent(new Event("input", { bubbles: true }));
  });
  assert.equal((await page.locator("#frameLabel").textContent()).trim(), "11 / 31");

  await page.locator("#play").click();
  await page.waitForTimeout(220);
  await page.locator("#pause").click();
  const playedFrame = (await page.locator("#frameLabel").textContent()).trim();
  assert.notEqual(playedFrame, "11 / 31", "Play should advance the replay");
  assert.equal(await page.locator("#play").isDisabled(), false);

  await page.setViewportSize({ width: 390, height: 844 });
  await page.waitForTimeout(100);
  const mobileLayout = await page.evaluate(() => ({
    viewportWidth: window.innerWidth,
    documentWidth: document.documentElement.scrollWidth,
    canvasWidth: document.querySelector("#pitch").clientWidth,
  }));
  assert.ok(mobileLayout.canvasWidth > 0);
  assert.ok(
    mobileLayout.documentWidth <= mobileLayout.viewportWidth + 1,
    "mobile layout should not overflow horizontally",
  );

  await fileInput.setInputFiles({
    name: "invalid.json",
    mimeType: "application/json",
    buffer: Buffer.from("{}"),
  });
  await page.waitForFunction(() =>
    document.querySelector("#status")?.textContent?.includes("Cannot load snapshot"),
  );
  assert.equal(await page.locator("#play").isDisabled(), true);
  assert.equal(await page.locator("#timeline").isDisabled(), true);
  assert.equal((await page.locator("#frameLabel").textContent()).trim(), "No data loaded");
  assert.equal((await page.locator("#players").textContent()).trim(), "—");
  assert.equal((await page.locator("#time").textContent()).trim(), "—");
  assert.equal((await page.locator("#owner").textContent()).trim(), "—");
  assert.equal((await page.locator("#speed").textContent()).trim(), "—");

  const duplicateIds = JSON.parse(await readFile(replayPath, "utf8"));
  duplicateIds.frames[0].players[1].playerId =
    duplicateIds.frames[0].players[0].playerId;
  await fileInput.setInputFiles({
    name: "duplicate-player-ids.json",
    mimeType: "application/json",
    buffer: Buffer.from(JSON.stringify(duplicateIds)),
  });
  await page.waitForFunction(() =>
    document.querySelector("#status")?.textContent?.includes(
      "Player IDs must be unique in each frame",
    ),
  );
  assert.equal(await page.locator("#play").isDisabled(), true);
  assert.equal(await page.locator("#timeline").isDisabled(), true);
  assert.equal((await page.locator("#frameLabel").textContent()).trim(), "No data loaded");
  assert.equal((await page.locator("#players").textContent()).trim(), "—");
  assert.equal((await page.locator("#time").textContent()).trim(), "—");
  assert.equal((await page.locator("#owner").textContent()).trim(), "—");
  assert.equal((await page.locator("#speed").textContent()).trim(), "—");

  await fileInput.setInputFiles(replayPath);
  await page.waitForFunction(() =>
    document.querySelector("#status")?.textContent?.includes("Loaded 31 frame(s)"),
  );
  assert.deepEqual(pageErrors, [], "viewer should not raise uncaught page errors");

  console.log("Browser smoke passed: JSON import, validation, canvas render, frame controls, playback and mobile layout.");
} finally {
  await browser.close();
}
