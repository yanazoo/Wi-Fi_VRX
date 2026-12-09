#include "mode.h"

#include "hdz.h"
#include "tables.h"

namespace hdz {

namespace {

constexpr size_t grid(int rows, int units, int unit) { return size_t(rows) * units * unit; }

// 1056-sample symbols (tables.h T): 27e6 / 1056 / 60 = 426.1, / 90 = 284.1; 17e6 / 1056 / 60 = 268.3
constexpr Mode kTable[kModes] = {
    {ModeId::P720_60, "720p60", 960, 720, 90, 60, 62, 22, 9, STREAM, 27e6, FRAME, 27e6 / T / 60, true, 0x99},
    // 0x55: VDO_FMT_960x720P60, the Nano 90's 720p (the 0x99 of the other cameras is 1280 x 720 in)
    {ModeId::P720_60_N90, "720p60-n90", 960, 720, 90, 60, 56, 20, 8, grid(90, 60, 56), 27e6, FRAME, 27e6 / T / 60, true, 0x55},
    // 536 lines: the camera's input (hardware.c cfg_540p90: 0x218), 67 rows of 8; the 68th of the layout in #10 is
    // never sent. 0x44 (its crop) is listed in mode_of_format.
    {ModeId::P540_90, "540p90", 720, 536, 67, 45, 66, 23, 10, grid(67, 45, 66), 27e6, 284, 27e6 / T / 90, false, 0xEE},
    {ModeId::P540_60, "540p60", 720, 536, 67, 45, 62, 22, 9, grid(67, 45, 62), 17e6, 268, 17e6 / T / 60, false, 0x33},
};

}  // namespace

const Mode &mode(ModeId id) {
  const int i = static_cast<int>(id);
  return kTable[i >= 0 && i < kModes ? i : 0];
}

const Mode *mode_of_format(uint8_t format) {
  if (format == 0x44) return &kTable[2];  // VDO_FMT_540P90_CROP: the same picture over the air, the camera crops
  for (const Mode &m : kTable)
    if (m.format == format) return &m;
  return nullptr;
}

}  // namespace hdz
