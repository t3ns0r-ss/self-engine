# Feedback

Write items in the format below (PLAN.md Section 16.3). The agent reads this file at the start of every session.

<!--
## 2026-10-12 — topic 1.3
- Type: confusing | error | wrong link | misplaced problem | too hard | too easy | missing | other
- Where: section 4, Theorem 1.3.1  (or problem id)
- What: …
- Status: open
-->

<!--
2026-12-05 review of the CP track (Phases 0–7) from a trainer's point of view. Items are in priority order: work on them top to bottom.
Items 1–3 fix correctness and problem quality, 4–11 change the method and the earlier phases, and 12 is the revised topic list (new cards, new topics, Phases 8 and 9).
Each new topic below must follow PLAN.md exactly like the existing ones (strict dependency order, tested code, purity notes, ladder, drill, checkpoint, reviews).
-->

## 2026-12-05 — problem bank (all topics)
- Type: error
- Where: `notes/bank/*.md`, every problem marked †; the summaries and hints on the site that come from those notes
- What: About 660 Codeforces problems (almost all of the Codeforces share) have notes written from a recalled statement, because the build environment could not read Codeforces statements. The site summaries, the hints and the topic-purity notes for these problems are therefore not checked against the real statement. A wrong hint is worse than no hint. Re-read each statement, through the browser or from the lab server, then fix the summary, hints, constraints and note, and remove the †. Until a problem is checked, show a small "statement not verified" mark next to it on the site. Start with problems that are ladder, checkpoint or exam problems, then reviews, then the rest.
- Status: open

## 2026-12-05 — problem bank (all topics)
- Type: other
- Where: `src/data/bank/*.yaml`, `src/data/topics/*.yaml`
- What: LeetCode is 967 of 2578 bank problems (37%) and outnumbers Codeforces in the practice set (357 vs 323). LeetCode problems give a function signature, no input reading and no multiple test cases, so they train implementation, not recognition. Worst topics: 1.6 (33 of 43 LeetCode, 1 Codeforces), 1.3 (34 LeetCode, 4 Codeforces), 3.6 (32 LeetCode), 6.3 (33 LeetCode), 7.2 and 7.4 (31 LeetCode each). Greedy 1.5 has only 6 Codeforces problems. Target mix for the whole bank, and for each topic's practice set: Codeforces 45–50%, AtCoder about 30%, CSES about 15%, LeetCode at most 10% (now: LeetCode 37%, AtCoder 29%, Codeforces 26%, CSES 7%). By phase: Phases 0–1 lean on AtCoder ABC A–C plus Codeforces Div. 2/3/4 A–B; Phases 2–4 are mostly Codeforces, with ABC D–F; Phases 5–6 are CSES, Codeforces and ABC F/G; the thinking-problems thread is Codeforces plus AtCoder ARC A–B. Do item 1 (statement checking) first, so the new Codeforces problems get notes from real statements. Changes: (a) replace LeetCode problems with Codeforces, AtCoder or CSES problems of the same pattern and tier until the target is met; keep LeetCode only where no other site has the pattern, never in a phase exam and never in a checkpoint; (b) for every LeetCode problem kept, set its tier from the zerotrac LeetCode contest ratings instead of `tier_basis: judgement` (problems with no rating keep `judgement`); (c) for AtCoder problems, set the tier from the AtCoder Problems (kenkoooo.com) difficulty estimate instead of `contest_letter`, since the same letter varies a lot between contests; (d) the bank has only 192 CSES problems: check every CSES problem set section against the curriculum and add each problem that fits a topic; (e) make `npm run validate` warn when a topic's practice set misses the target mix.
- Status: open

## 2026-12-05 — problem bank (topics 0.6, 1.6, 3.1, 3.8)
- Type: too hard
- Where: tier calibration of the topic banks
- What: Some banks sit above their phase band: 0.6 (band 800–1000, Codeforces problems 1100–1300), 1.6 (band 1000–1400, its only Codeforces problem is rated 1800), 3.1 (band 1500–1900, Codeforces median 2100), 3.8 (band 1500–1900, Codeforces median 2200). For every topic, rung 1 of the ladder must be inside the band and rungs must rise in small steps (about +100 to +200 rating per one or two rungs). Check all 48 ladders this way and add in-band rungs where the first rungs start too high.
- Status: open

## 2026-12-05 — curriculum: thinking problems thread
- Type: missing
- Where: `method.mdx`, curriculum, topic 7.7
- What: Constructive and ad hoc problems appear only in topic 7.7 (order 47 of 48, rated 2000–2400). But Codeforces Div. 2 A–C problems, which move a rating from about 1200 to 1600, are mostly observation, constructive, greedy and parity problems with no named algorithm. Add a "thinking problems" thread that runs alongside the topics from Phase 0: each week, 4–6 Codeforces problems tagged constructive, greedy or math, rated 100–300 above the learner's current rating, with the same hint and logging flow. Add a page that lists these sets by rating band (800, 1000, …, 2000), 30 or more problems per band, each with a one-line summary and hints. Teach common observations as cards in an early lesson (for example 0.3 or a new short topic): parity and invariants, MEX (the smallest non-negative integer not in a set), prefix maxima, "answer is always small", "try n = 1, 2, 3 and look for a pattern". Topic 7.7 stays as the capstone.
- Status: open

## 2026-12-05 — topic 0.5 (and method)
- Type: missing
- Where: topic 0.5, `method.mdx` section 3
- What: The course uses `scripts/stress.sh` to build its own bug catalogues, but no lesson teaches the learner to stress test. Add a section to 0.5: write `gen.cpp` (random small input), `brute.cpp` (slow but surely correct) and a bash loop that runs both and stops at the first different output; show it with tested code, as for other templates. Add a fixed "wrong answer routine" to the method page: re-read the statement, check edge cases (n = 1, all equal, largest values, overflow), stress test, and only then open hints or the editorial.
- Status: open

## 2026-12-05 — method: contests
- Type: other
- Where: `method.mdx` section 5 (weekly rhythm), contest log
- What: One contest a week is too little. From Phase 1, plan two a week: one live contest and one virtual contest (a past contest replayed under its original time limit). The contest log should record the minutes taken for each solved problem and show speed targets, for example Div. 2 A under 10 minutes, B under 25, and ABC A–C under 20 in total. Take the extra time from lesson reading (next item), not from problem solving.
- Status: open

## 2026-12-05 — all lessons
- Type: other
- Where: every lesson page
- What: Lessons are 25–47 KB each, about 1.7 MB of text for 48 topics. Reading can take the time meant for solving. Add a short "Summary" block at the very top of each lesson that fits on one screen: the decisive property of each card, the template as a gist function, and the two most common bugs. The full lesson stays below it as reference. Add a rule to the method page: at least 70% of weekly time goes to solving problems.
- Status: open

## 2026-12-05 — templates from memory
- Type: missing
- Where: new section on the Method page, and the Progress page
- What: Add timed drills for typing standard templates from memory and checking them on a known problem: binary search on the answer, DSU (disjoint set union), Dijkstra, BFS (breadth-first search) on a grid, Fenwick tree, segment tree with lazy propagation, modular power and inverse, sieve with smallest prime factor, KMP (Knuth–Morris–Pratt) prefix function, LCA (lowest common ancestor) with binary lifting. Give each a target time (for example DSU 3 minutes, Dijkstra 5, lazy segment tree 10) and track the last time and date on the Progress page. A template becomes due for a drill on the same 3, 14, 60 day schedule as reviews.
- Status: open

## 2026-12-05 — method: mistake categories
- Type: missing
- Where: `method.mdx` section 4, the mistake picker on problem pages, Progress page
- What: Add two categories: "Misread statement" (solved a different problem than the one asked) and "Slow I/O or constant factor" (right complexity, but TLE because of input/output speed, `endl`, `map` instead of an array, and so on). Both are common in contests and are now logged under the wrong category.
- Status: open

## 2026-12-05 — Phase 0
- Type: too easy
- Where: Phase 0 intro, Home page
- What: Add a placement test before Phase 0: 20 random Codeforces problems rated 800–1000 from the reserved sets. If at least 16 are solved, each in under 15 minutes, the learner may mark the Phase 0 ladders as skipped and do only the stress-testing section (item above), the I/O and overflow parts of 0.1, and the Phase 0 exam.
- Status: open

## 2026-12-05 — curriculum: revised topic list (checked against progvar.fun)
- Type: missing
- Where: `src/data/curriculum.yaml`, the lessons named below, and the "What this topic does not cover" lists
- What: The CP curriculum was compared with the problem sets on progvar.fun (about 200 topic sets; its contest sets were left out). This item replaces the earlier lists of missing topics. Rules for every change below:
  - Keep strict dependency order (PLAN.md Section 0). New topics get new ids and an `order` that puts them where stated; do not renumber existing topics.
  - Several lessons now say a topic is "not part of this course" (2.1: totient, Chinese remainder theorem, Möbius, Miller–Rabin, Pollard's rho; 2.2: Chinese remainder theorem, discrete logarithm; 2.3: Lucas, Catalan, Burnside, generating functions; 2.4: Markov chains; 3.7: broken profile DP). When a topic is added, change those lines to name the topic that now covers it.
  - progvar.fun's sets are a good source of candidate problems for the bank (most link to Codeforces, AtCoder or CSES). Every problem taken from them still goes through the normal checks (open the statement, write the note, prove topic purity).

  **A. New cards or sections in existing topics**
  - 1.4: ternary search (integer and real, unimodal functions); interactive problems and the query budget (the input/output format goes in 0.1).
  - 1.5: a third proof style, the structural argument (describe the shape every optimal answer must have, then search only that shape), next to the exchange argument and "greedy stays ahead".
  - 2.1: Euler's totient function (formula, sieve, counting coprime numbers); the harmonic lemma (⌊n/i⌋ takes O(√n) distinct values; looping over multiples of every i costs O(n log n)); check that the divisor sieve is taught as a template.
  - 2.2: Bézout's lemma and the Chinese remainder theorem (built on extended Euclid from 2.1).
  - 2.3: Fibonacci, Catalan, Stirling numbers of the second kind and Bell numbers.
  - 2.4: basic probability (independent events, conditional probability) and Markov chains (expected steps by a system of equations or by DP on states).
  - 3.2 / 3.5: DP tricks as cards: presorting the items so a simple order exists, and precalculation ("double DP", one DP feeding another).
  - 5.2: orthogonal range queries (2D points, answered offline with sorting and a Fenwick tree).
  - 5.4: check that square-root discrimination (treat "heavy" items above a threshold differently from "light" ones) has its own card.
  - 7.1: subtree convolution (tree knapsack, with the O(n²) bound from merging by subtree sizes).
  - 7.5: winning and losing positions as a card of its own, and strategy stealing.
  - The Phase 1–4 items from the earlier review stay: permutations as cycles and functional graphs (new topic after 4.2), expected value DP (card in 3.5).

  **B. New topics in Phases 2–7**
  - 2.5 Integer geometry: points and vectors, dot and cross product, orientation, segment intersection, point in polygon, polygon area by the shoelace formula, Pick's theorem, all in integers. Requires 0.4.
  - Divide and conquer, right after 3.1: split, solve halves, combine; counting inversions with merge sort; closest pair of points. Requires 3.1, 1.1, 2.5.
  - Broken profile DP, right after 3.7: tiling a grid row by row with the boundary as a bitmask. Requires 3.7.
  - Order statistics, after 5.2: `nth_element`, the k-th element with two heaps, by Fenwick tree descent and with the GNU policy-based ordered set. Requires 0.6, 5.2.
  - Data structure techniques, after 5.4: combining two structures, amortized analysis (potential argument), "global deltaing" (keep one global offset instead of updating every element), DFS with backup and restore (change the state on the way down and undo it on the way up). Requires 5.2, 4.5.
  - DP state design, before 7.3: flatten the memo, eliminate dependent parameters, skip useless states, rotate the recurrence, and solution bag optimization (read progvar.fun's set of that name for the exact meaning before writing the lesson). Requires 3.2–3.8.

  **C. Phase 8: towards Candidate Master (band 2100–2400).** Same lesson template, ladders, drills, checkpoint and phase exam. Move topic 7.8 (recognition) to the end of Phase 8 and include the new topics in it.
  - 8.1 XOR basis (linear basis over GF(2)). Requires 1.7.
  - 8.2 Small-to-large merging and DSU on tree ("sack"). Requires 4.5, 0.6.
  - 8.3 Heavy-light decomposition. Requires 4.6, 5.3.
  - 8.4 Tree centroids and centroid decomposition. Requires 4.5.
  - 8.5 Tree isomorphism by hashing rooted trees. Requires 4.5, 6.1.
  - 8.6 Euler paths and circuits (Hierholzer), and the Chinese postman problem. Requires 4.2, 4.3.
  - 8.7 2-SAT through strongly connected components. Requires 4.7.
  - 8.8 Network flows: maximum flow (Dinic), minimum cut, bipartite matching (Kuhn, König's theorem, Hall's theorem). Requires 4.1.
  - 8.9 Number theory II: Lucas's theorem, multiplicative functions and the linear sieve, Möbius inversion. Requires 2.3.
  - 8.10 Linear algebra: Gaussian elimination modulo a prime and over XOR. Requires 2.2, 8.1.
  - 8.11 DP optimisations: divide and conquer optimisation, Knuth's optimisation, convex hull trick and Li Chao tree. Requires 3.6, 2.5, 5.3.
  - 8.12 Treaps (implicit keys, split and merge, range reverse); splay trees briefly. Requires 5.3.
  - 8.13 Persistent segment tree. Requires 5.3.
  - 8.14 Offline techniques: DSU with rollback, offline dynamic connectivity, parallel binary search, CDQ divide and conquer. Requires 4.4, 5.2, 1.4.
  - 8.15 Strings II: Manacher's algorithm, Aho–Corasick automaton. Requires 6.2, 6.3.
  - 8.16 SOS DP (sum over subsets), subset convolution, bitset speed-ups. Requires 3.7.
  - 8.17 Geometry II: convex hull (Andrew's monotone chain), intersections and containment, rotating calipers. Requires 2.5.
  - 8.18 Randomized algorithms: random shuffles, random bases for hashing, randomized checks, expected-time arguments. Requires 6.1, 2.4.
  Sources in order of preference: progvar.fun sets for these topics, CSES (Advanced Techniques, Additional Problems), Codeforces, AtCoder ABC F/G and ARC.

  **D. Phase 9: towards Master (band 2400–2700).** Optional; lower priority than everything above.
  - 9.1 FFT and NTT (fast Fourier transform, number-theoretic transform). Requires 2.2.
  - 9.2 Fast Walsh–Hadamard transform (XOR, AND, OR convolutions). Requires 8.16.
  - 9.3 Generating functions, Lagrange interpolation, sums of powers (Bernoulli numbers). Requires 9.1, 2.3.
  - 9.4 Groups and Burnside's lemma (counting up to symmetry). Requires 2.3.
  - 9.5 Number theory III: Miller–Rabin, Pollard's rho, discrete logarithm (baby-step giant-step). Requires 2.2, 8.18.
  - 9.6 Suffix automaton. Requires 6.4.
  - 9.7 Minimum-cost flow and weighted bipartite matching (Hungarian algorithm). Requires 8.8, 4.3.
  - 9.8 Advanced segment trees: segment tree beats, merging segment trees. Requires 8.13.
  - 9.9 Link-cut trees. Requires 8.12.
  - 9.10 Geometry III: radial (angular) sweep, half-plane intersection. Requires 8.17.
  - 9.11 Game theory II: games on graphs with draws (retrograde analysis), misère games. Requires 7.5.
  Left out on purpose: linear programming (progvar.fun has only 2 problems; it almost never appears on Codeforces).
- Status: open
