import { Link, useLoaderData } from "react-router";

import { PageHeading } from "../../components/ui.tsx";
import { isClassless, isInScope, MANY_CALLERS } from "../../data/domain.ts";
import { readGraph, readSite } from "../../data/generated.server.ts";
import { formatBytes, formatDay, formatNumber, formatPercent, share } from "../../lib/format.ts";
import { days, isLeft, isMuchCalled, remainingWork, tally } from "../../lib/summary.ts";

/** Each view, with what stands out in the current data. */
export function loader() {
  const graph = readGraph();
  const scope = graph.filter(isInScope);
  const all = tally(scope);
  const uncalled = scope.filter((f) => !f.callers.length).length;
  const leaves = tally(scope.filter((f) => f.height === 0));
  const intoEngine = scope
    .filter((f) => f.group.startsWith("game-"))
    .flatMap((f) => f.callees.filter((c) => c.group.startsWith("engine-"))).length;
  const muchCalled = tally(graph.filter(isMuchCalled));
  const left = tally(scope.filter(isLeft));
  const classless = tally(scope.filter((f) => isLeft(f) && isClassless(f.group)));
  const best = days(readSite().history).reduce((a, b) => (b.added.bytes > a.added.bytes ? b : a));
  const written = remainingWork(graph).pools[0];
  return [
    {
      to: "explorer",
      title: "Call graph explorer",
      what: "Search for a function and see what calls it and what it calls, up to three levels each way.",
      now: `${formatNumber(uncalled)} of the game's ${formatNumber(all.functions)} functions have no direct caller. Virtual calls and calls through other pointers don't show in the call graph.`,
    },
    {
      to: "pyramid",
      title: "The pyramid",
      what: "Every function by the longest chain of calls below it, split by status.",
      now: `Functions with no direct calls hold ${formatBytes(leaves.bytes)}, ${formatPercent(share(leaves.bytes, all.bytes))} of the game's code.`,
    },
    {
      to: "deps",
      title: "File dependency map",
      what: "Source files packed into their groups, with lines for the calls between them.",
      now: `${formatNumber(intoEngine)} calls go from the main game's code into the engine's.`,
    },
    {
      to: "scatter",
      title: "Size and callers",
      what: "Every function by its bytes of code and how many functions call it.",
      now: `${formatNumber(muchCalled.functions)} functions under 1 KB are called by ${MANY_CALLERS} or more others and have no C++ yet: ${formatNumber(muchCalled.bytes)} bytes.`,
    },
    {
      to: "treemap",
      title: "Where the remaining work is",
      what: "Every function not matched yet, sized by its code and grouped by where it lives.",
      now: `${formatBytes(left.bytes)} is not matched, and ${formatPercent(share(classless.bytes, left.bytes))} of it is in no known class.`,
    },
    {
      to: "progress",
      title: "Progress over time",
      what: "Bytes and functions matched, in all and day by day.",
      now: `The most matched in a day is ${formatNumber(best.added.bytes)} bytes, on ${formatDay(best.date)}.`,
    },
    {
      to: "pools",
      title: "Remaining work by kind",
      what: "Every function not matched yet, by what there is to work from.",
      now: written
        ? `${formatNumber(written.functions)} functions have C++ that does not match yet: ${formatBytes(written.bytes)}.`
        : "",
    },
  ];
}

export const shouldRevalidate = () => false;

export function meta() {
  return [{ title: "Code views | Resident Evil: The Mercenaries 3D decompilation" }];
}

export default function Views() {
  const views = useLoaderData<typeof loader>();
  return (
    <>
      <PageHeading title="Code views">
        The game&apos;s code, drawn from the calls in its machine code and the project&apos;s
        generated tables. Names, addresses and sizes only.
      </PageHeading>
      <ul className="grid gap-4 md:grid-cols-2">
        {views.map(({ to, title, what, now }) => (
          <li key={to}>
            <Link
              to={`/views/${to}`}
              className="block h-full rounded-xl border border-line bg-surface p-5 outline-accent hover:border-axis focus-visible:outline-2"
            >
              <h2 className="font-semibold text-link">{title}</h2>
              <p className="mt-1">{what}</p>
              <p className="mt-2 text-sm text-muted">{now}</p>
            </Link>
          </li>
        ))}
      </ul>
    </>
  );
}
