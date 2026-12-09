import { test, expect } from 'vitest';
import { HDZ_MODES, hdzModeArg } from './kinds.js';

// the radio's hdzmode argument: -1 auto, then hdz::ModeId
test('hdz_mode_arg', () => {
  expect(HDZ_MODES.map(hdzModeArg)).toEqual([-1, 0, 1, 2, 3]);
  expect(hdzModeArg('nonsense')).toBe(-1);
});
