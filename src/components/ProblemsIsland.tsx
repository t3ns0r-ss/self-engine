import { useState, useEffect } from 'react';
import { getProfiles } from '../lib/sync/store';
import { linkAtCoder, linkCodeforces, syncPlatform } from '../lib/sync/runner';
import { url } from '../lib/url';
import { STATUS_LABELS, getTopics } from '../lib/storage';
import { useStatuses } from '../lib/sync/useStatuses';
import StatusChip from './StatusChip';
import { useStore } from '../lib/useStore';
import type { IndexedProblem } from '../lib/data';
import PlatformBadge from './PlatformBadge';

const HIDDEN = new Set(['checkpoint', 'review', 'exam']);
const ROLE_LABEL: Record<string, string> = { practice: 'practice', ladder: 'ladder', worked_example: 'worked example', drill: 'drill', lookalike: 'look-alike', checkpoint: 'checkpoint', review: 'review', exam: 'exam' };
type Key = 'title' | 'source' | 'difficulty' | 'topic' | 'role' | 'cardName' | 'status';
const num = (d: string) => (/^-?\d+$/.test(d) ? Number(d) : ({ Easy: 1, Medium: 2, Hard: 3 } as Record<string, number>)[d] ?? -1);

function UserCheck() {
  const profiles = useStore(getProfiles, {});
  const [cf, setCf] = useState('');
  const [ac, setAc] = useState('');
  const [busy, setBusy] = useState(false);
  const [msg, setMsg] = useState('');
  useEffect(() => {
    const p = getProfiles();
    setCf(p.codeforces?.handle ?? '');
    setAc(p.atcoder?.userId ?? '');
  }, []);
  async function run() {
    setBusy(true);
    setMsg('Checking…');
    const errs: string[] = [];
    if (cf.trim()) { const e = await linkCodeforces(cf); if (e) errs.push(`Codeforces: ${e}`); }
    if (ac.trim()) { const e = await linkAtCoder(ac); if (e) errs.push(`AtCoder: ${e}`); }
    setMsg(errs.length ? errs.join(' ') : 'Done. Statuses below are updated.');
    setBusy(false);
  }
  async function refresh() {
    setBusy(true);
    setMsg('Refreshing…');
    const errs: string[] = [];
    if (profiles.codeforces) { const r = await syncPlatform('cf'); if (r.error) errs.push(`Codeforces: ${r.error}`); }
    if (profiles.atcoder) { const r = await syncPlatform('ac'); if (r.error) errs.push(`AtCoder: ${r.error}`); }
    setMsg(errs.length ? errs.join(' ') : 'Refreshed.');
    setBusy(false);
  }
  return (
    <details className="user-check" open={!profiles.codeforces && !profiles.atcoder}>
      <summary>Check my status by username</summary>
      <p className="muted">Enter your usernames to see which problems you have solved. They are stored only in this browser; no account is needed.</p>
      <div className="filters">
        <input aria-label="Codeforces handle" placeholder="Codeforces handle" value={cf} onChange={(e) => setCf(e.target.value)} autoComplete="off" spellCheck={false} />
        <input aria-label="AtCoder user id" placeholder="AtCoder user id" value={ac} onChange={(e) => setAc(e.target.value)} autoComplete="off" spellCheck={false} />
        <button type="button" disabled={busy || (!cf.trim() && !ac.trim())} onClick={run}>Save and check</button>
        <button type="button" className="secondary" disabled={busy || (!profiles.codeforces && !profiles.atcoder)} onClick={refresh}>Refresh</button>
      </div>
      <p className="muted">LeetCode needs a short snippet; set it up on the <a href={url('/profiles/')}>Profiles page</a>.</p>
      {msg && <p role="status">{msg}</p>}
    </details>
  );
}

export default function ProblemsIsland({ rows, order, titles = {} }: { rows: IndexedProblem[]; order: Record<string, number>; titles?: Record<string, string> }) {
  const st = useStatuses();
  const topics = useStore(getTopics, {});
  const [f, setF] = useState({ source: '', topic: '', role: '', status: '', q: '' });
  const [sort, setSort] = useState<{ key: Key; dir: 1 | -1 }>({ key: 'topic', dir: 1 });
  const status = (id: string) => st(id).status ?? '';

  const visible = rows
    .filter((r) => !HIDDEN.has(r.role) || topics[r.topic]?.checkpointPassedOn)
    .filter((r) => (!f.source || r.source === f.source) && (!f.topic || r.topic === f.topic) && (!f.role || r.role === f.role))
    .filter((r) => !f.status || (f.status === 'none' ? !status(r.id) : status(r.id) === f.status))
    .filter((r) => !f.q || `${r.title} ${r.id} ${r.cardName}`.toLowerCase().includes(f.q.toLowerCase()));
  const hiddenCount = rows.filter((r) => HIDDEN.has(r.role) && !topics[r.topic]?.checkpointPassedOn).length;
  const value = (r: IndexedProblem, k: Key): string | number =>
    k === 'topic' ? order[r.topic] : k === 'difficulty' ? num(r.difficulty) : k === 'status' ? status(r.id) : r[k];
  visible.sort((a, b) => {
    const x = value(a, sort.key), y = value(b, sort.key);
    return (x < y ? -1 : x > y ? 1 : a.id.localeCompare(b.id)) * sort.dir;
  });
  const th = (k: Key, label: string) => (
    <th aria-sort={sort.key === k ? (sort.dir === 1 ? 'ascending' : 'descending') : 'none'}>
      <button type="button" className="th-sort" onClick={() => setSort({ key: k, dir: sort.key === k ? (-sort.dir as 1 | -1) : 1 })}>
        {label}{sort.key === k ? (sort.dir === 1 ? ' ▲' : ' ▼') : ''}
      </button>
    </th>
  );
  const uniq = (k: 'source' | 'topic' | 'role') => [...new Set(rows.map((r) => r[k]))];
  const set = (k: keyof typeof f) => (e: { target: { value: string } }) => setF({ ...f, [k]: e.target.value });
  const profiles = useStore(getProfiles, {});
  const [refreshing, setRefreshing] = useState(false);
  // Choosing a topic re-fetches the submissions of every linked account, so the statuses shown are current.
  async function pickTopic(e: { target: { value: string } }) {
    set('topic')(e);
    if (!e.target.value || (!profiles.codeforces && !profiles.atcoder)) return;
    setRefreshing(true);
    try {
      if (profiles.codeforces) await syncPlatform('cf');
      if (profiles.atcoder) await syncPlatform('ac');
    } finally {
      setRefreshing(false);
    }
  }

  if (!rows.length) return <p>No problems yet. They appear here as the problem bank fills.</p>;
  return (
    <>
      <UserCheck />
      <div className="filters">
        <input aria-label="Search" placeholder="Search" value={f.q} onChange={set('q')} />
        <select aria-label="Platform" value={f.source} onChange={set('source')}><option value="">All platforms</option>{uniq('source').map((s) => <option key={s} value={s}>{s}</option>)}</select>
        <select aria-label="Topic" value={f.topic} onChange={pickTopic}><option value="">All topics</option>{uniq('topic').sort((a, b) => order[a] - order[b]).map((s) => <option key={s} value={s}>{s} {titles[s] ?? ''}</option>)}</select>
        <select aria-label="Role" value={f.role} onChange={set('role')}><option value="">All roles</option>{uniq('role').map((s) => <option key={s} value={s}>{ROLE_LABEL[s]}</option>)}</select>
        <select aria-label="Status" value={f.status} onChange={set('status')}>
          <option value="">Any status</option><option value="none">Not started</option>
          {Object.entries(STATUS_LABELS).map(([k, l]) => <option key={k} value={k}>{l}</option>)}
        </select>
      </div>
      <p className="muted" role="status">{refreshing ? 'Refreshing statuses… ' : ''}{visible.length} shown{hiddenCount ? `; ${hiddenCount} hidden until their topic's checkpoint is passed` : ''}.</p>
      <div className="table-scroll">
        <table className="bank-table">
          <thead><tr>{th('title', 'Problem')}{th('source', 'Platform')}{th('difficulty', 'Difficulty')}{th('topic', 'Topic')}{th('role', 'Role')}{th('cardName', 'Card')}{th('status', 'Status')}</tr></thead>
          <tbody>
            {visible.map((r) => (
              <tr key={r.id} className={status(r.id) ? `status-${status(r.id)}` : undefined}>
                <td><a href={r.url} target="_blank" rel="noopener noreferrer">{r.title}</a><div className="problem-id">{r.id}</div></td>
                <td><PlatformBadge source={r.source} /></td>
                <td>{r.difficulty}</td>
                <td>{r.topic}</td>
                <td>{ROLE_LABEL[r.role]}{r.reviewSet ? ` ${r.reviewSet}` : ''}</td>
                <td>{r.cardName}</td>
                <td>{status(r.id) ? <StatusChip view={st(r.id)} /> : '—'}</td>
              </tr>
            ))}
          </tbody>
        </table>
      </div>
    </>
  );
}
