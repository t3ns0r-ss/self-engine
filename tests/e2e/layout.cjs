// Browser test of the resizable side panels (src/lib/layout.ts). Run via tests/e2e.sh.
const { chromium } = require(process.env.PLAYWRIGHT_PATH || 'playwright');
const BASE = process.env.BASE || 'http://localhost:4321';
let failures = 0;
const check = (cond, msg) => { console.log(`${cond ? 'ok  ' : 'FAIL'} ${msg}`); if (!cond) failures++; };
const near = (a, b) => Math.abs(a - b) <= 2;

(async () => {
  const b = await chromium.launch(process.env.CHROMIUM ? { executablePath: process.env.CHROMIUM } : {});
  const ctx = await b.newContext({ viewport: { width: 1400, height: 900 } });
  const p = await ctx.newPage();
  const errs = [];
  p.on('pageerror', (e) => errs.push(e.message));
  p.on('console', (m) => m.type() === 'error' && errs.push(m.text()));
  const lesson = `${BASE}/phase-1/1-3-two-pointers/`;
  await p.goto(lesson);

  const box = (sel) => p.locator(sel).first().boundingBox();
  const nav = async () => (await box('#starlight__sidebar')).width;
  const toc = async () => (await box('.right-sidebar-container')).width;
  const content = () => box('.main-pane');
  const overflow = () => p.evaluate(() => document.documentElement.scrollWidth - document.documentElement.clientWidth);
  const drag = async (sel, toX) => {
    const h = await box(sel);
    await p.mouse.move(h.x + h.width / 2, 400);
    await p.mouse.down();
    await p.mouse.move(toX, 400, { steps: 8 });
    await p.mouse.up();
  };

  check(near(await nav(), 300), 'default content tree width');
  const defaultToc = await toc();
  await p.locator('.cp-resize-toc').click();
  check(near(await toc(), defaultToc), 'a click alone keeps the default layout');

  await drag('.cp-resize-nav', 420);
  check(near(await nav(), 420), 'drag widens the content tree');
  check((await content()).x >= 420, 'content starts after the content tree');
  check(await p.evaluate(() => !document.documentElement.hasAttribute('data-cp-toc')), 'right panel is not changed by it');

  const right = await p.evaluate(() => document.documentElement.clientWidth);
  await drag('.cp-resize-toc', right - 400);
  check(near(await toc(), 400), 'drag widens the On this page panel');
  check(near(await nav(), 420), 'content tree is not changed by it');
  const c = await content();
  check(near(c.x + c.width, right - 400), 'content ends where the right panel starts');
  check((await overflow()) <= 0, 'no horizontal overflow');

  await p.reload();
  check(near(await nav(), 420) && near(await toc(), 400), 'widths survive a reload');
  await p.goto(`${BASE}/problems/`);
  check(near(await nav(), 420), 'widths apply on other pages');
  await p.goto(lesson);

  await drag('.cp-resize-nav', 20);
  check(near(await nav(), 192), 'minimum width holds');
  await drag('.cp-resize-nav', 1300);
  check(near(await nav(), 490), 'maximum width is 35% of the window');
  await p.setViewportSize({ width: 1200, height: 900 });
  check(near(await nav(), 420) && (await overflow()) <= 0, 'a smaller window shrinks a wide panel');
  await p.setViewportSize({ width: 1400, height: 900 });

  await p.locator('.cp-resize-toc').focus();
  const before = await toc();
  await p.keyboard.press('ArrowRight');
  check(near(await toc(), before - 16), 'arrow keys resize');
  await p.locator('.cp-resize-toc').dblclick();
  await p.locator('.cp-resize-nav').dblclick();
  check(near(await nav(), 300) && near(await toc(), defaultToc), 'double-click restores the default');
  await p.reload();
  check(near(await nav(), 300) && near(await toc(), defaultToc), 'the default stays after a reload');

  await p.setViewportSize({ width: 390, height: 800 });
  check(!(await p.locator('.cp-resize-nav').isVisible()) && !(await p.locator('.cp-resize-toc').isVisible()), 'no handles on a phone');
  check(errs.length === 0, `no page errors ${errs.join(' | ')}`);

  await b.close();
  if (failures) process.exit(1);
})();
