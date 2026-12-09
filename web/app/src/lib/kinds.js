// com.kepyur.app.Native's numbers: what the radio's commands take
export const ANALOG = 0; // kind
export const HDZERO = 1;
export const SCAN_ANALOG = 1; // scan systems, a bit each
export const SCAN_HDZERO = 2;
export const SCAN_BOTH = 3;
export const DIV_ONE = 0; // diversity (kp::Diversity's order)
export const DIV_COMBINE = 1;
export const DIV_BEST = 2;
// HDZero video modes (hdz::ModeId's order; auto: the radio picks by the VTX's format byte and the band)
export const HDZ_MODES = ['auto', '720p60', '720p60-n90', '540p90', '540p60'];
export const hdzModeArg = (name) => Math.max(HDZ_MODES.indexOf(name), 0) - 1;
