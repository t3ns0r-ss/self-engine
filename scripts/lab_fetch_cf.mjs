// Run this on a machine that can open codeforces.com (the lab server), not in the cloud session.
// It saves the plain text of Codeforces problem statements so an agent can re-check the bank notes
// (FEEDBACK.md, "problem bank, all topics", item 1).
//
//   node scripts/lab_fetch_cf.mjs --list > ids.txt          # ids to check, most important first
//   node scripts/lab_fetch_cf.mjs ids.txt [outdir]          # fetch them (default outdir: lab-statements)
//   node scripts/lab_fetch_cf.mjs cf-1234A cf-91B           # or give ids directly
//
// Needs `npm ci` once. Fetching uses Playwright's Chromium (Codeforces sits behind a browser check, so
// plain curl fails). If you see "Just a moment", run with HEADED=1 so you can pass the check once in the window.
// Output: one text file per problem, plus index.json. Skips ids already saved, waits 4 seconds between pages.
// The folder lab-statements/ is gitignored: statements are copyrighted and must never be committed (PLAN.md Section 0).
// Hand the folder to the agent as a zip or as pasted files; the agent reads them, then fixes summaries, hints and notes.
import fs from 'node:fs';
import path from 'node:path';
import YAML from 'yaml';

const args = process.argv.slice(2);

if (args[0] === '--list') {
  // Order: ladder, checkpoint, exam problems first, then review, then the rest.
  const cur = YAML.parse(fs.readFileSync('src/data/curriculum.yaml', 'utf8'));
  const rank = { ladder: 0, worked_example: 0, checkpoint: 0, exam: 0, review: 1, drill: 2, lookalike: 2 };
  const seen = new Map();
  for (const t of cur) {
    const d = t.id.replace('.', '-');
    const bank = YAML.parse(fs.readFileSync(`src/data/bank/${d}.yaml`, 'utf8'));
    const roles = new Map();
    try { for (const p of YAML.parse(fs.readFileSync(`src/data/topics/${d}.yaml`, 'utf8')).problems ?? []) roles.set(p.id, p.role); } catch { /* no topic file */ }
    for (const p of bank.problems) {
      if (p.source !== 'codeforces' || p.source_check !== 'api') continue;
      const r = roles.has(p.id) ? rank[roles.get(p.id)] ?? 3 : 3;
      if (!seen.has(p.id) || r < seen.get(p.id)) seen.set(p.id, r);
    }
  }
  const ids = [...seen].sort((a, b) => a[1] - b[1]).map(([id]) => id);
  console.log(ids.join('\n'));
  console.error(`${ids.length} Codeforces problems with an unverified statement`);
  process.exit(0);
}

let ids = args.filter((a) => /^cf-\d+[A-Z]\d?$/.test(a));
const fileArg = args.find((a) => !/^cf-/.test(a) && fs.existsSync(a) && fs.statSync(a).isFile());
if (fileArg) ids = fs.readFileSync(fileArg, 'utf8').split(/\s+/).filter((x) => /^cf-\d+[A-Z]\d?$/.test(x));
const outdir = args.find((a) => a !== fileArg && !a.startsWith('cf-') && !a.startsWith('--')) ?? 'lab-statements';
if (!ids.length) { console.error('usage: see the comment at the top of this file'); process.exit(1); }
fs.mkdirSync(outdir, { recursive: true });

const { chromium } = await import('playwright');
const browser = await chromium.launch({ headless: !process.env.HEADED, ...(process.env.CHROME ? { executablePath: process.env.CHROME } : {}) });
const page = await browser.newPage();
const indexFile = path.join(outdir, 'index.json');
const index = fs.existsSync(indexFile) ? JSON.parse(fs.readFileSync(indexFile, 'utf8')) : {};
let ok = 0, failed = 0;
for (const id of ids) {
  const out = path.join(outdir, `${id}.txt`);
  if (fs.existsSync(out)) continue;
  const m = /^cf-(\d+)([A-Z]\d?)$/.exec(id);
  const url = `https://codeforces.com/problemset/problem/${m[1]}/${m[2]}`;
  try {
    await page.goto(url, { timeout: 60000, waitUntil: 'domcontentloaded' });
    await page.waitForSelector('.problem-statement', { timeout: 60000 });
    const data = await page.evaluate(() => {
      const root = document.querySelector('.problem-statement');
      const t = (sel) => root.querySelector(sel)?.innerText.trim() ?? '';
      const header = root.querySelector('.header');
      const body = [...root.children].filter((c) => c !== header).map((c) => c.innerText.trim()).join('\n\n');
      const rating = [...document.querySelectorAll('.tag-box')].map((e) => e.innerText.trim()).find((x) => /^\*\d+$/.test(x)) ?? '';
      return { title: t('.title'), time: t('.time-limit'), memory: t('.memory-limit'), rating, body };
    });
    fs.writeFileSync(out, `${id}\n${url}\nTitle: ${data.title}\n${data.time}\n${data.memory}\nRating tag: ${data.rating}\n\n${data.body}\n`);
    index[id] = { title: data.title, rating: data.rating, fetched: new Date().toISOString().slice(0, 10) };
    fs.writeFileSync(indexFile, JSON.stringify(index, null, 1));
    ok++; console.log('saved', id, data.title);
  } catch (e) {
    failed++; console.error('FAILED', id, String(e.message).split('\n')[0]);
  }
  await new Promise((r) => setTimeout(r, 4000));
}
await browser.close();
console.log(`done: ${ok} saved, ${failed} failed (rerun the same command to retry the failed ones)`);
