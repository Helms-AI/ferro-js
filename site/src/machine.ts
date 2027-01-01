import type { Answer, Engine, Row } from './engine';
import { reducedMotion } from './motion';

/** What the scene shows: waiting, answered, refused at the gate, or a mistake that the engine found. */
type Scene = 'ready' | 'pass' | 'stop' | 'fault';
/** What the machine's screen says: a few big words, and the reason. */
interface Report { readonly scene: Scene; readonly title: string; readonly detail: string }

const REASONS: Readonly<Record<string, string>> = {
  E_JS_EMPTY_SOURCE: 'There is nothing to run. Type a formula.',
  E_JS_REF_ERROR: 'It uses a name the row doesn’t have. This row has qty and price.',
  E_JS_DIV_ZERO: 'It divides by zero.',
  E_JS_UNKNOWN_FN: 'It calls a function the engine doesn’t have.',
  E_JS_ARITY: 'A function has too many or too few values.'
};

function report(answer: Answer, formula: string): Report {
  if (answer.ok) return { scene: 'pass', title: answer.value, detail: formula.trim() };
  if (answer.code === 'E_JS_DENIED_API') return { scene: 'stop', title: 'Refused', detail: `The gate found “${answer.message.split(': ').at(-1) ?? 'a blocked word'}” in it. ${answer.code}` };
  if (answer.code === 'E_JS_EMPTY_SOURCE') return { scene: 'stop', title: 'Nothing to run', detail: `${REASONS[answer.code] ?? answer.message} ${answer.code}` };
  const title = answer.code === 'E_JS_SYNTAX' ? 'Can’t read it' : 'No answer';
  if (answer.code !== 'E_JS_SYNTAX') return { scene: 'fault', title, detail: `${REASONS[answer.code] ?? answer.message} ${answer.code}` };
  return { scene: 'fault', title, detail: `${answer.col > formula.trim().length ? 'The formula stops too soon.' : `The engine stopped at character ${answer.col}.`} ${answer.code}` };
}

/** Runs formulas in the real engine and shows what the worker at the gate does with each one. */
export function startMachine(engine: Engine): void {
  const scene = document.querySelector<HTMLElement>('.checkpoint'), form = scene?.querySelector<HTMLFormElement>('.feed');
  const plate = scene?.querySelector<HTMLElement>('.plate'), result = scene?.querySelector<HTMLElement>('.result'), tries = document.querySelector<HTMLElement>('.tries');
  const formula = form?.querySelector<HTMLInputElement>('#formula'), qty = form?.querySelector<HTMLInputElement>('#qty'), price = form?.querySelector<HTMLInputElement>('#price');
  if (!scene || !form || !plate || !result || !tries || !formula || !qty || !price) return;
  let run = 0;

  const start = async (asked: boolean): Promise<void> => {
    const mine = ++run, script = formula.value, row: Row = { qty: qty.valueAsNumber || 0, price: price.valueAsNumber || 0 };
    const { scene: next, title, detail } = report(engine.answer(script, row), script);
    plate.textContent = script.trim() || 'nothing';
    scene.dataset['at'] = 'ready';
    result.replaceChildren();
    await new Promise(done => { setTimeout(done, reducedMotion.matches ? 0 : 500); });
    if (mine !== run) return;
    scene.dataset['at'] = next;
    const big = document.createElement('strong'), small = document.createElement('span');
    big.textContent = title;
    small.textContent = detail;
    result.replaceChildren(big, small);
    // On an upright screen the answer is below the form, so bring it into view.
    if (asked) result.scrollIntoView({ block: 'nearest', behavior: reducedMotion.matches ? 'auto' : 'smooth' });
  };

  form.addEventListener('submit', event => { event.preventDefault(); void start(true); });
  tries.addEventListener('click', event => {
    const button = event.target instanceof Element ? event.target.closest<HTMLButtonElement>('[data-try]') : null;
    if (!button) return;
    formula.value = button.dataset['try'] ?? '';
    void start(true);
  });
  void start(false);
}
