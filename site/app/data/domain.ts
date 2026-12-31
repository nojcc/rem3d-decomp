/** The site's fixed vocabulary, defined once: the lists, their labels, and the lines drawn between sizes. */

/** What the build and the source show of a function. tools/site/function_table.py holds the same list. */
export const STATUSES = ["matched", "written", "unwritten"] as const;
export type Status = (typeof STATUSES)[number];

/**
 * Where a function lives: the engine or the main game by its address, then what the class its own
 * name gives derives from. tools/site/function_table.py holds the same list.
 */
export const GROUPS = [
  "engine-units",
  "engine-systems",
  "engine-other",
  "engine-none",
  "game-units",
  "game-other",
  "game-none",
  "unplaced",
  "demo",
  "libraries",
] as const;
export type Group = (typeof GROUPS)[number];

/** How the code views color a function: by status, with code out of the project's scope kept apart. */
export const KINDS = [...STATUSES, "outside"] as const;
export type Kind = (typeof KINDS)[number];

export const STATUS_LABELS: Record<Status, string> = {
  matched: "Matched",
  written: "C++ written, not matching yet",
  unwritten: "No C++ yet",
};

export const KIND_LABELS: Record<Kind, string> = {
  ...STATUS_LABELS,
  outside: "Demo and libraries",
};

export const GROUP_LABELS: Record<Group, string> = {
  "engine-units": "Engine: units",
  "engine-systems": "Engine: systems and resources",
  "engine-other": "Engine: other classes",
  "engine-none": "Engine: no class yet",
  "game-units": "Game: units",
  "game-other": "Game: other classes",
  "game-none": "Game: no class yet",
  unplaced: "Program not known",
  demo: "Revelations demo",
  libraries: "Libraries",
};

/** Code with no class on record. */
export const isClassless = (group: Group) =>
  group === "engine-none" || group === "game-none" || group === "unplaced";

export function kindOf(status: Status, group: Group): Kind {
  return group === "demo" || group === "libraries" ? "outside" : status;
}

/** Whether the project covers a function: the main game and the engine. */
export const isInScope = (f: { kind: Kind }) => f.kind !== "outside";

/** Bands of call-graph height, lowest first. */
export const LAYERS = ["0", "1", "2–3", "4–7", "8+"] as const;
export type Layer = (typeof LAYERS)[number];

export function layerOf(height: number): Layer {
  if (height === 0) return "0";
  if (height === 1) return "1";
  if (height <= 3) return "2–3";
  return height <= 7 ? "4–7" : "8+";
}

/** Bytes of code from which a function counts as large. */
export const LARGE = 1024;

/** Callers from which a function counts as called from many places. */
export const MANY_CALLERS = 10;
