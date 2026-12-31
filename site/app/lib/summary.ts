/** Totals of the whole code, worked out while the site is built. */
import type { Kind } from "../data/domain.ts";
import { isInScope, KINDS, LARGE, MANY_CALLERS, STATUS_LABELS } from "../data/domain.ts";
import type { GraphFunction } from "../data/functions.ts";
import type { HistoryPoint } from "../data/schema.ts";

export interface Tally {
  functions: number;
  bytes: number;
}

export function tally(functions: { size: number }[]): Tally {
  return {
    functions: functions.length,
    bytes: functions.reduce((sum, f) => sum + f.size, 0),
  };
}

/** Whether a function is still to be matched. Code out of scope never is. */
export const isLeft = (f: GraphFunction) => isInScope(f) && f.status !== "matched";

/** A small function in scope with no C++ yet that much of the code calls. */
export const isMuchCalled = (f: GraphFunction) =>
  f.kind === "unwritten" && f.size < LARGE && f.callers.length >= MANY_CALLERS;

// ---- progress ----

export interface Day {
  date: string;
  added: Tally;
  after: Tally;
}

/** Every calendar day of the history, those without a change included. */
export function days(history: HistoryPoint[]): Day[] {
  const last = new Map<string, Tally>();
  for (const { date, matched_code, matched_functions } of history) {
    if (date) last.set(date.slice(0, 10), { bytes: matched_code, functions: matched_functions });
  }
  const dates = [...last.keys()].sort();
  const end = dates.at(-1);
  const out: Day[] = [];
  let before: Tally = { functions: 0, bytes: 0 };
  for (let date = dates[0]; date && end && date <= end; date = nextDay(date)) {
    const after = last.get(date) ?? before;
    const added = {
      functions: after.functions - before.functions,
      bytes: after.bytes - before.bytes,
    };
    out.push({ date, added, after });
    before = after;
  }
  return out;
}

function nextDay(date: string): string {
  const day = new Date(`${date}T00:00:00Z`);
  day.setUTCDate(day.getUTCDate() + 1);
  return day.toISOString().slice(0, 10);
}

// ---- the pyramid ----

export interface HeightRow {
  height: number;
  kinds: Record<Kind, Tally>;
}

export function pyramid(functions: GraphFunction[]): HeightRow[] {
  const byHeight = Map.groupBy(functions, (f) => f.height);
  return [...byHeight]
    .sort(([a], [b]) => a - b)
    .map(([height, row]) => {
      const kinds = Object.fromEntries(
        KINDS.map((kind) => [kind, tally(row.filter((f) => f.kind === kind))]),
      ) as Record<Kind, Tally>;
      return { height, kinds };
    });
}

// ---- the remaining work ----

export interface Pool extends Tally {
  label: string;
  /** Those of LARGE bytes or more. */
  large: Tally;
  parts: (Tally & { label: string })[];
}

const SIZE_BANDS: [number, string][] = [
  [32, "under 32 B"],
  [64, "32 to 63 B"],
  [128, "64 to 127 B"],
  [256, "128 to 255 B"],
  [512, "256 to 511 B"],
  [LARGE, "512 B to 1 KB"],
  [Infinity, "1 KB or more"],
];

export interface SizeBand {
  label: string;
  matched: Tally;
  left: Tally;
  /** The part of what is left with no C++ yet. */
  unwritten: Tally;
}

export interface RemainingWork {
  left: Tally;
  pools: Pool[];
  sizes: SizeBand[];
}

const bySize = (f: GraphFunction) => (f.size >= LARGE ? "1 KB or more" : "Under 1 KB");

/** Whether everything a function is seen to call is matched, or out of scope and so never will be. */
const isReady = (f: GraphFunction) => !f.callees.some(isLeft);

export function remainingWork(functions: GraphFunction[]): RemainingWork {
  const pools: { label: string; holds: (f: GraphFunction) => boolean }[] = [
    { label: STATUS_LABELS.written, holds: (f) => f.status === "written" },
    { label: "No C++ yet, and calls nothing that is still to be matched", holds: isReady },
    { label: "No C++ yet, and calls code that is not matched", holds: () => true },
  ];
  const scope = functions.filter(isInScope);
  const left = scope.filter(isLeft);
  // each function is counted in the first pool that holds it
  const members = Map.groupBy(left, (f) => pools.find((pool) => pool.holds(f)));
  return {
    left: tally(left),
    pools: pools.map((pool) => {
      const inside = members.get(pool) ?? [];
      return {
        label: pool.label,
        ...tally(inside),
        large: tally(inside.filter((f) => f.size >= LARGE)),
        parts: [...Map.groupBy(inside, bySize)]
          .map(([label, part]) => ({ label, ...tally(part) }))
          .sort((a, b) => b.bytes - a.bytes),
      };
    }),
    sizes: SIZE_BANDS.map(([end, label], i) => {
      const start = SIZE_BANDS[i - 1]?.[0] ?? 0;
      const band = scope.filter((f) => f.size >= start && f.size < end);
      return {
        label,
        matched: tally(band.filter((f) => f.status === "matched")),
        left: tally(band.filter(isLeft)),
        unwritten: tally(band.filter((f) => f.status === "unwritten")),
      };
    }),
  };
}
