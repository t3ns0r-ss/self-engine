const NAMES: Record<string, string> = { codeforces: 'Codeforces', atcoder: 'AtCoder', cses: 'CSES', leetcode: 'LeetCode' };
export default function PlatformBadge({ source, unverified }: { source: string; unverified?: boolean }) {
  return <><span className={`badge badge-${source}`}>{NAMES[source] ?? source}</span>{unverified && <span className="badge-unverified" title="The statement behind this summary and these hints was recalled, not read from the problem page. Check it against the real statement."> statement not verified</span>}</>;
}
