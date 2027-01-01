import type { Answer, Engine, Row } from './engine';
import { reducedMotion } from './motion';

/** Where the ingot is. CSS holds the position of each place, for the wide and the upright machine. */
type Place = 'in' | 'gate' | 'tray' | 'engine' | 'out';

const REASONS: Readonly<Record<string, string>> = {
  E_JS_EMPTY_SOURCE: 'There is nothing to run. Type a formula.',
  E_JS_REF_ERROR: 'It uses a name the row doesn’t have. This row has qty and price.',
  E_JS_DIV_ZERO: 'It divides by zero.',
  E_JS_UNKNOWN_FN: 'It calls a function the engine doesn’t have.',
  E_JS_ARITY: 'A function has too many or too few values.'
};
const LONGEST = 18;

function explain(answer: Answer, formula: string): string {
  if (answer.ok) return `${formula.trim()} is ${answer.value}.`;
  if (answer.code === 'E_JS_DENIED_API') return `Refused at the gate: it contains ${answer.message.split(': ').at(-1) ?? 'a blocked word'}. (${answer.code})`;
  if (answer.code === 'E_JS_SYNTAX' && answer.col > formula.trim().length) return `The formula stops too soon. The engine expected more. (${answer.code})`;
  if (answer.code === 'E_JS_SYNTAX') return `The engine can’t read it. It stopped at character ${answer.col}. (${answer.code})`;
  return `${REASONS[answer.code] ?? answer.message} (${answer.code})`;
}

/** Runs formulas in the real engine and shows each one going through the machine. */
export function startMachine(engine: Engine): void {
  const form = document.querySelector<HTMLFormElement>('.feed'), machine = document.querySelector<HTMLElement>('.hero .machine');
  const ingot = machine?.querySelector<HTMLElement>('.ingot'), result = form?.querySelector<HTMLElement>('.result');
  const formula = form?.querySelector<HTMLInputElement>('#formula'), qty = form?.querySelector<HTMLInputElement>('#qty'), price = form?.querySelector<HTMLInputElement>('#price');
  if (!form || !machine || !ingot || !result || !formula || !qty || !price) return;
  let run = 0;

  const put = (place: Place, text: string): void => {
    machine.dataset['at'] = place;
    ingot.textContent = text.length > LONGEST ? `${text.slice(0, LONGEST - 1)}…` : text;
  };
  const wait = (time: number): Promise<void> => new Promise(done => { setTimeout(done, reducedMotion.matches ? 0 : time); });

  const start = async (): Promise<void> => {
    const mine = ++run, script = formula.value, row: Row = { qty: qty.valueAsNumber || 0, price: price.valueAsNumber || 0 };
    const answer = engine.answer(script, row), refused = !answer.ok && (answer.code === 'E_JS_DENIED_API' || answer.code === 'E_JS_EMPTY_SOURCE');
    machine.toggleAttribute('data-still', true);
    put('in', script.trim() || 'nothing');
    machine.getBoundingClientRect();
    machine.removeAttribute('data-still');
    for (const [place, time] of refused ? [['gate', 120], ['tray', 560]] as const : [['gate', 120], ['engine', 560]] as const) {
      await wait(time);
      if (mine !== run) return;
      put(place, script.trim() || 'nothing');
    }
    if (answer.ok) {
      await wait(900);
      if (mine !== run) return;
      put('out', answer.value);
    }
    result.dataset['ok'] = String(answer.ok);
    result.textContent = explain(answer, script);
  };

  form.addEventListener('submit', event => { event.preventDefault(); void start(); });
  form.addEventListener('click', event => {
    const button = event.target instanceof Element ? event.target.closest<HTMLButtonElement>('[data-try]') : null;
    if (!button) return;
    formula.value = button.dataset['try'] ?? '';
    void start();
  });
  void start();
}
