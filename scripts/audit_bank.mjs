// Audit: platform mix of each topic's practice set, and ladder rungs against the phase band.
// Usage: node scripts/audit_bank.mjs   (read-only; prints a report)
import fs from 'node:fs';
import YAML from 'yaml';
const cur = YAML.parse(fs.readFileSync('src/data/curriculum.yaml', 'utf8'));
const topics = Array.isArray(cur) ? cur : cur.topics;
const TARGET = { codeforces: [45, 50], atcoder: [30, 30], cses: [15, 15], leetcode: [0, 10] };
const tot = { codeforces: 0, atcoder: 0, cses: 0, leetcode: 0 };
const rows = [], bandIssues = [];
for (const t of topics) {
  const dash = t.id.replace('.', '-');
  const bank = YAML.parse(fs.readFileSync(`src/data/bank/${dash}.yaml`, 'utf8'));
  const prac = bank.problems.filter((p) => p.set === 'practice');
  const c = { codeforces: 0, atcoder: 0, cses: 0, leetcode: 0 };
  for (const p of prac) { c[p.source]++; tot[p.source]++; }
  const n = prac.length || 1;
  rows.push({ id: t.id, n: prac.length, ...Object.fromEntries(Object.entries(c).map(([k, v]) => [k, Math.round((100 * v) / n)])) });
  const tf = YAML.parse(fs.readFileSync(`src/data/topics/${dash}.yaml`, 'utf8'));
  const byId = new Map(bank.problems.map((p) => [p.id, p]));
  const band = String(t.target_rating ?? '');
  const m = band.match(/(\d+)\D+(\d+)/);
  const lo = m ? +m[1] : null;
  const byCard = {};
  for (const p of tf.problems ?? []) if (p.role === 'ladder') (byCard[p.card] ??= []).push(p);
  for (const [card, ps] of Object.entries(byCard)) {
    ps.sort((a, b) => a.rung - b.rung);
    const ds = ps.map((p) => byId.get(p.id)).filter((b) => b?.source === 'codeforces').map((b) => +b.difficulty);
    if (lo && ds.length && ds[0] > lo + 100) bandIssues.push(`${t.id} ${card}: first CF rung ${ds[0]} vs band ${band}`);
    for (let i = 1; i < ds.length; i++) if (ds[i] - ds[i - 1] > 300) bandIssues.push(`${t.id} ${card}: jump ${ds[i - 1]}→${ds[i]}`);
  }
}
const all = Object.values(tot).reduce((a, b) => a + b, 0);
console.log('Whole practice set:', Object.entries(tot).map(([k, v]) => `${k} ${v} (${Math.round((100 * v) / all)}%)`).join(', '));
console.log('Target:', JSON.stringify(TARGET));
console.log('topic  n   CF  AC CSES  LC');
for (const r of rows) console.log(`${r.id.padEnd(5)} ${String(r.n).padStart(3)} ${String(r.codeforces).padStart(3)} ${String(r.atcoder).padStart(3)} ${String(r.cses).padStart(3)} ${String(r.leetcode).padStart(3)}${r.leetcode > 10 ? '  <- LC over 10%' : ''}`);
console.log('\nLadder issues (' + bandIssues.length + '):'); for (const s of bandIssues) console.log(' ', s);
