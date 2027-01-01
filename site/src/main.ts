import './fonts';
import './tokens.css';
import './base.css';
import './site.css';
import { startCopy } from './copy';
import { loadEngine } from './engine';
import { startEngines } from './engines';
import { startMachine } from './machine';
import { startMotion } from './motion';

startMotion();
startCopy();
startEngines();
loadEngine().then(startMachine, () => {
  const result = document.querySelector('.result span');
  if (result) result.textContent = 'The engine didn’t load. Reload the page to try again.';
});
