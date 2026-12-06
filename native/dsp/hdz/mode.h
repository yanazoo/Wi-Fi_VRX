// HDZero video modes: what the picture and its frames look like over the air in each. The 720p60 one is what this
// decoder was built on; the Nano 90's are from gilankpam/kepyur#9 / #10 (fumimatsu: layouts, sample rates, symbols
// per frame) and the VTX firmware (hd-zero/hdzero-vtx: the 720 x 536 camera input, the format byte, 17 MHz for 540p60).
#pragma once
#include <cstddef>
#include <cstdint>

namespace hdz {

enum class ModeId : int {
  P720_60 = 0,      // 960 x 720 at 60, 62 cells a unit: the decoder's own (Race / Freestyle cameras)
  P720_60_N90 = 1,  // 960 x 720 at 60 from a Nano 90 ("960X720@60"): 56 cells a unit
  P540_90 = 2,      // 720 x 536 at 90 (Nano 90 "540P@90", also its crop): 66 cells a unit
  P540_60 = 3,      // 720 x 536 at 60 (Nano 90 "540P@60"): 62 cells a unit, narrow band (17 MS/s)
};
constexpr int kModes = 4;

struct Mode {
  ModeId id;
  const char *name;       // "720p60", "720p60-n90", "540p90", "540p60"
  int width, height;      // the picture
  int rows, units, unit;  // picture rows of 8 lines, units (16 x 8 pixels) per row, cells per unit
  int y_cells, c_cells;   // of a unit: each luma block's cells (two), each chroma block's (Cb, Cr)
  size_t stream;          // picture cells a frame carries at most
  double fs;              // the OFDM's sample rate: 27 MS/s, 17 MS/s narrow
  int frame;              // symbols of a (short) frame
  double period;          // symbols per frame on average (fs / 1056 / fps)
  // 720p: the decoder's own rhythm (frames `frame` symbols apart and every 7th one more, started on schedule when a
  // header is missed). The others: a frame starts at its header only and ends at the next one, `frame` or
  // `frame` + 1 symbols later (gilankpam/kepyur#10: a frame's picture can go on into its symbol `frame`).
  bool rhythm7;
  uint8_t format;         // the VTX's status byte 0 in this mode (msp_displayport.c), 0: none known
};

const Mode &mode(ModeId id);
inline const Mode &mode(int id) { return mode(static_cast<ModeId>(id >= 0 && id < kModes ? id : 0)); }
// The mode the VTX says it sends (its status packet's first byte), or nullptr for a byte no mode here has.
const Mode *mode_of_format(uint8_t format);

}  // namespace hdz
