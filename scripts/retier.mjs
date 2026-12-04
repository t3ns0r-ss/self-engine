// Sets tier + tier_basis for AtCoder (kenkoooo difficulty) and LeetCode (zerotrac contest rating) bank problems.
// Usage: node scripts/retier.mjs <problem-models.json> <zerotrac-data.json>   (download both once; do not commit them)
// Problems with no estimate keep their old tier and basis. Edits the YAML text in place, one field at a time.
import fs from 'node:fs';
import YAML from 'yaml';
import { cfTierRange } from '../src/lib/validate.mjs';
const [acFile, lcFile] = process.argv.slice(2);
const ac = JSON.parse(fs.readFileSync(acFile, 'utf8'));
const lc = new Map(JSON.parse(fs.readFileSync(lcFile, 'utf8')).map((r) => [r.TitleSlug, r.Rating]));
const clip = (d) => Math.round(d >= 400 ? d : 400 / Math.exp((400 - d) / 400)); // AtCoder Problems' displayed value
const cur = YAML.parse(fs.readFileSync('src/data/curriculum.yaml', 'utf8'));
let changed = 0, kept = 0;
for (const t of cur) {
  const f = `src/data/bank/${t.id.replace('.', '-')}.yaml`;
  const parts = fs.readFileSync(f, 'utf8').split(/(?=^  - id: )/m);
  const out = parts.map((blk) => {
    const id = /^  - id: (\S+)/m.exec(blk)?.[1];
    if (!id) return blk;
    let rating = null;
    if (id.startsWith('ac-')) { const m = ac[id.slice(3)]; if (m && typeof m.difficulty === 'number') rating = clip(m.difficulty); }
    else if (id.startsWith('lc-')) { const r = lc.get(id.slice(3)); if (r) rating = Math.round(r); }
    if (rating === null) { if (/^  - id: (ac|lc)-/.test(blk)) kept++; return blk; }
    // highest tier whose range contains the rating ("when in doubt, choose the higher one")
    let tier = 1;
    for (let k = 5; k >= 1; k--) { const [lo, hi] = cfTierRange(k, t.target_rating, t.phase); if (rating >= lo && rating <= hi) { tier = k; break; } }
    if (rating > cfTierRange(5, t.target_rating, t.phase)[1]) tier = 5;
    changed++;
    let b = blk.replace(/^    tier: \d+/m, `    tier: ${tier}`).replace(/^    tier_basis: \S+/m, '    tier_basis: rating');
    if (id.startsWith('ac-')) b = b.replace(/^    difficulty: ".*"/m, `    difficulty: "${rating}"`);
    return b;
  });
  fs.writeFileSync(f, out.join(''));
}
console.log(`retiered ${changed}; kept ${kept} without an estimate`);
