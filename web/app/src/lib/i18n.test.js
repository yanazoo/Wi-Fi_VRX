import { test, expect } from 'vitest';
import { t, lang, _ja } from './i18n.js';

const names = (s) => [...s.matchAll(/\{(\w+)\}/g)].map((m) => m[1]).sort();

test('english_under_test', () => {
  expect(lang).toBe('en');
  expect(t('Signal lost')).toBe('Signal lost');
  expect(t('seen {n}s ago', { n: 5 })).toBe('seen 5s ago');
  expect(t('not in the dictionary')).toBe('not in the dictionary');
});

// every Japanese text fills the same {names} as its English one
test('ja_placeholders', () => {
  for (const [en, ja] of Object.entries(_ja)) expect([en, names(ja)]).toEqual([en, names(en)]);
});
