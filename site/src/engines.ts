type EngineName = 'built-in' | 'apple';
interface Reply { readonly script: string; readonly answer: string; readonly failed?: true }
interface EngineFacts { readonly line: string; readonly about: string; readonly replies: readonly Reply[] }

/** Recorded from both engines with Ferro JS 0.4.0. The row had qty 4, price 2.5 and three orders, two of them paid. */
const ENGINES: Readonly<Record<EngineName, EngineFacts>> = {
  'built-in': {
    line: 'let engine: FerroExprVm = ferro_expr_vm_new()',
    about: 'Knows formulas, and nothing else. It’s part of Ferro JS, so there is nothing more to install.',
    replies: [
      { script: 'qty * price', answer: '10' },
      { script: '10 / 3', answer: '3.33' },
      { script: 'qty > 3', answer: '1' },
      { script: 'orders.filter(o => o.paid).length', answer: 'E_JS_REF_ERROR', failed: true }
    ]
  },
  apple: {
    line: 'let engine: JscMacosProvider = jsc_macos_provider_new()',
    about: 'Knows all of JavaScript. Works on a Mac, with the engine macOS already has. It doesn’t stop a script that never ends.',
    replies: [
      { script: 'qty * price', answer: '10' },
      { script: '10 / 3', answer: '3.3333333333333335' },
      { script: 'qty > 3', answer: 'true' },
      { script: 'orders.filter(o => o.paid).length', answer: '2' }
    ]
  }
};
const isEngine = (value: string): value is EngineName => value in ENGINES;

/** The bench where one choice changes the engine, the line of code and the answers. */
export function startEngines(): void {
  const bench = document.querySelector<HTMLElement>('.bench');
  const line = bench?.querySelector('[data-line]'), rows = bench?.querySelector('tbody'), about = bench?.querySelector('.about');
  if (!bench || !line || !rows || !about) return;
  const show = (name: EngineName): void => {
    const facts = ENGINES[name];
    bench.dataset['engine'] = name;
    line.textContent = facts.line;
    about.textContent = facts.about;
    rows.replaceChildren(...facts.replies.map(({ script, answer, failed }) => {
      const row = document.createElement('tr'), head = document.createElement('th'), cell = document.createElement('td'), code = document.createElement('code');
      head.scope = 'row';
      code.textContent = script;
      head.append(code);
      cell.textContent = answer;
      if (failed) cell.dataset['failed'] = '';
      row.append(head, cell);
      return row;
    }));
  };
  bench.addEventListener('change', event => {
    if (event.target instanceof HTMLInputElement && isEngine(event.target.value)) show(event.target.value);
  });
  show('built-in');
}
