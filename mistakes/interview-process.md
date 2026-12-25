# Interview Process

Framework: REACTO (Repeat → Example → Approach, with time/space for each → Coding → Test → Optimization). See [../mock-interviews/](../mock-interviews/).

| # | Mistake | Better | Times | Where |
|---|---------|--------|-------|-------|
| 1 | Misread the problem when repeating it ("words that appear k times" instead of "the k most frequent") | repeat it back with the example's numbers and wait for a yes | 1 | 2026-12 Q1 692 |
| 2 | Skipped clarification ("no"), asked about ties only while coding | ask before the approach: empty? ties? k range? characters? impossible case? | 2 | 2026-12 Q1 692; 2026-11 gas station (directed or not) |
| 3 | Tested by tracing the intended algorithm, not the code; or didn't trace until asked | trace **the code as written**, line by line, on tiny inputs | 3 | 2026-12 Q1, Q2; 2026-11 322 |
| 4 | Complexity given without saying what n is | "n = total queries, m = distinct queries: O(n + m log m)" | 1 | 2026-12 Q1 692 |
| 5 | Complexity not stated for each approach (2026-11 feedback #1) | state time and space for every approach mentioned | 1 | 2026-11 |
| 6 | Didn't compare with the alternative when asked (heap vs sort: "easier to implement") | give both complexities, then pick | 1 | 2026-12 Q1 692 |
| 7 | Many fix-and-repost rounds instead of checking once carefully | after each fix, re-run the same tiny inputs before posting | — | 2026-12 Q1 (~4 rounds), Q2 (~6 rounds) |
| 8 | Didn't think of multiple sources until asked | ask "can there be more than one start?" | 1 | 2026-12 Q2 994 |

## What worked

- 2026-12 Q2 / Q3: good clarifying questions (special characters, impossible case, what "consecutive" means).
- 2026-12 Q3: traced `"bbbbb"` and `"a"` and found both bugs alone, then fixed them in one round.

## Interviewer notes (2026-11)

Clarify first; give the high-level solution before coding and watch the interviewer's reaction; use clear variable names; ask whether a more complex example is needed; state time/space complexity; at the start, ask roughly how many problems there will be; don't rush; watch syntax.
