import { useVirtualizer } from "@tanstack/react-virtual";
import type { ReactNode, Ref } from "react";
import { useState } from "react";

export interface TableColumn<T> {
  heading: string;
  cell: (row: T) => ReactNode;
  /** A column of words, set to the left; numbers are set to the right. */
  text?: boolean;
}

interface DataTableProps<T> {
  label: string;
  columns: TableColumn<T>[];
  rows: T[];
  rowKey: (row: T) => string | number;
  /** Rows set in, below the one before them. */
  indented?: (row: T) => boolean;
}

const side = <T,>(column: TableColumn<T>) => (column.text ? "text-left" : "text-right");

interface RowProps<T> extends Pick<DataTableProps<T>, "columns" | "indented"> {
  row: T;
  /** Its place in the table, for a row that is measured. */
  index?: number;
  ref?: Ref<HTMLTableRowElement>;
}

function Row<T>({ columns, indented, row, index, ref }: RowProps<T>) {
  return (
    <tr ref={ref} data-index={index} className="border-t border-line">
      {columns.map((column, i) => (
        <td
          key={column.heading}
          className={`px-2 py-1.5 align-top ${side(column)} ${i === 0 ? "min-w-28" : ""} ${
            i === 0 && indented?.(row) ? "pl-6 text-muted" : ""
          }`}
        >
          {column.cell(row)}
        </td>
      ))}
    </tr>
  );
}

/** More rows than this are drawn only near where the table is scrolled to. */
const MANY_ROWS = 100;
const ROW_HEIGHT = 33;

type LongBodyProps<T> = Omit<DataTableProps<T>, "label"> & { scroller: Element | null };

function LongBody<T>({ columns, rows, rowKey, indented, scroller }: LongBodyProps<T>) {
  // eslint-disable-next-line react-hooks/incompatible-library -- its values are read anew at each drawing
  const virtual = useVirtualizer({
    count: rows.length,
    getScrollElement: () => scroller,
    estimateSize: () => ROW_HEIGHT,
    overscan: 10,
  });
  const drawn = virtual.getVirtualItems();
  const above = drawn[0]?.start ?? 0;
  const below = virtual.getTotalSize() - (drawn.at(-1)?.end ?? 0);
  return (
    <tbody>
      <tr aria-hidden style={{ height: above }} />
      {drawn.map(({ index }) => {
        const row = rows[index];
        return (
          row !== undefined && (
            <Row
              key={rowKey(row)}
              ref={virtual.measureElement}
              index={index}
              row={row}
              columns={columns}
              {...(indented && { indented })}
            />
          )
        );
      })}
      <tr aria-hidden style={{ height: below }} />
    </tbody>
  );
}

/** A table that scrolls inside its card when it is wider or longer than there is room for. */
export function DataTable<T>({ label, ...table }: DataTableProps<T>) {
  const { columns, rows, rowKey, indented } = table;
  const [scroller, setScroller] = useState<Element | null>(null);
  return (
    <div
      ref={setScroller}
      className="max-h-[32rem] overflow-auto outline-accent focus-visible:outline-2"
      role="region"
      aria-label={label}
      tabIndex={0}
    >
      <table aria-rowcount={rows.length + 1} className="w-full text-sm tabular-nums">
        <thead className="sticky top-0 bg-surface text-muted">
          <tr>
            {columns.map((column) => (
              <th
                key={column.heading}
                className={`px-2 py-1.5 font-medium whitespace-nowrap ${side(column)}`}
              >
                {column.heading}
              </th>
            ))}
          </tr>
        </thead>
        {rows.length > MANY_ROWS ? (
          <LongBody {...table} scroller={scroller} />
        ) : (
          <tbody>
            {rows.map((row) => (
              <Row key={rowKey(row)} row={row} columns={columns} {...(indented && { indented })} />
            ))}
          </tbody>
        )}
      </table>
    </div>
  );
}
