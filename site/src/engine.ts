/** The row a formula can read. */
export interface Row { readonly qty: number; readonly price: number }
export type Answer =
  | { readonly ok: true; readonly value: string }
  | { readonly ok: false; readonly code: string; readonly message: string; readonly col: number };
export interface Engine { answer(formula: string, row: Row): Answer }

interface FormulaExports extends WebAssembly.Exports {
  readonly memory: WebAssembly.Memory;
  /** Writes the address and length of a text at `result`. A text goes in as its address, length and capacity. */
  answer(result: number, formula: number, length: bigint, capacity: bigint, row: number, rowLength: bigint, rowCapacity: bigint): void;
}

const isRecord = (value: unknown): value is Record<string, unknown> => typeof value === 'object' && value !== null;

function readAnswer(text: string): Answer {
  const value: unknown = JSON.parse(text);
  if (isRecord(value)) {
    if (value['ok'] === true && typeof value['value'] === 'string') return { ok: true, value: value['value'] };
    const { code, message, col } = value;
    if (typeof code === 'string' && typeof message === 'string' && typeof col === 'number') return { ok: false, code, message, col };
  }
  throw new Error('The engine sent something else than an answer');
}

/** Loads the gate and the built-in engine, compiled to WebAssembly from `ferro/formula.ferro`. */
export async function loadEngine(): Promise<Engine> {
  const response = await fetch(`${import.meta.env.BASE_URL}wasm/formula.wasm`);
  if (!response.ok) throw new Error(`formula.wasm: ${response.status}`);
  const program = await WebAssembly.compile(await response.arrayBuffer());
  const encoder = new TextEncoder();
  return {
    answer(formula, row) {
      // The program never frees memory, so each formula gets a new copy of it.
      const { memory, answer } = new WebAssembly.Instance(program).exports as FormulaExports;
      const script = encoder.encode(formula), values = encoder.encode(JSON.stringify(row));
      const result = memory.buffer.byteLength, first = result + 64, second = first + script.length + 8;
      memory.grow(1);
      const bytes = new Uint8Array(memory.buffer);
      bytes.set(script, first);
      bytes.set(values, second);
      answer(result, first, BigInt(script.length), BigInt(script.length), second, BigInt(values.length), BigInt(values.length));
      const record = new DataView(memory.buffer, result);
      return readAnswer(new TextDecoder().decode(new Uint8Array(memory.buffer, record.getUint32(0, true), Number(record.getBigInt64(8, true)))));
    }
  };
}
