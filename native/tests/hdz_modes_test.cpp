// The front end's frames in each video mode (dsp/hdz/mode.h), on an HDZero-like signal made here: OFDM symbols as
// the front end reads them (continual and scattered pilots, an empty centre, 16QAM picture cells through the XOR
// pattern, QPSK-like header and marker symbols), frames of each mode's length and rhythm, every frame's picture cells
// known. Checks that each frame's cells come out whole and in order, that a 540p frame's symbol `frame` is kept
// when the frame is a symbol longer and left out when it is the next frame's, in strips too; and the 17 MS/s
// resampler's band. No recording, no hardware: the real signal's layouts are gilankpam/kepyur#9 / #10's.
#include <algorithm>
#include <cmath>
#include <complex>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <random>
#include <vector>

#include "blocks.h"
#include "fft.h"
#include "frontend.h"
#include "mode.h"
#include "resample.h"
#include "tables.h"

using namespace hdz;
using cf = std::complex<float>;

namespace {

int fails = 0;
#define CHECK(c, ...)                                  \
  do {                                                 \
    if (!(c)) {                                        \
      std::printf("FAIL %s:%d: ", __FILE__, __LINE__); \
      std::printf(__VA_ARGS__);                        \
      std::printf("\n");                               \
      fails++;                                         \
    }                                                  \
  } while (0)

constexpr int carrier(int j) { return j - 513; }

// The carriers as the front end lays them out (frontend.cpp Layout), what the transmitter puts on each.
struct Tx {
  std::vector<int> comb;              // K = 4 mod 8, |K| <= 444, ascending
  std::vector<uint16_t> cells[4];     // per pilot phase: the picture cells' bins, from the highest down
  uint8_t gx[4][N];                   // per pilot phase: the XOR pattern as stream bits
  bool pilot[N] = {}, hole[N] = {}, band[N] = {};
  int pilot_sign[N] = {};
  Tx() {
    for (int i = 0; i < 24; i++) pilot[PILOTS[i] + 513] = true, pilot_sign[PILOTS[i] + 513] = PILOT_SIGNS[i];
    for (int j = 0; j < N; j++) {
      const int k = carrier(j);
      band[j] = std::abs(k) <= 444;
      hole[j] = k >= -8 && k <= 3;
      if (band[j] && ((k % 8) + 8) % 8 == 4) comb.push_back(j);
    }
    for (int ph = 0; ph < 4; ph++)
      for (int j = N - 1; j >= 0; j--) {
        const int fi = XOR_PATTERN[ph][j] >> 2, fq = XOR_PATTERN[ph][j] & 3;
        gx[ph][j] = uint8_t((fi >= 2) | (fq >= 2) << 1 | (fi == 0 || fi == 3) << 2 | (fq == 0 || fq == 3) << 3);
        if (DATA_CELL[ph][j] && band[j]) cells[ph].push_back(uint16_t(j));
      }
  }
};
const Tx TX;

// 16QAM point of four stream bits (the front end's decision, frontend.cpp: sign of I, of Q, I outer, Q outer)
cf point(uint8_t v) {
  const float i = (v & 4 ? 0.894f : 0.447f) * (v & 1 ? 1 : -1), q = (v & 8 ? 0.894f : 0.447f) * (v & 2 ? 1 : -1);
  return {i, q};
}

enum class Kind { Picture, Special, Filler };  // a picture symbol, a header's / marker's, one that only looks like picture

struct Signal {
  std::vector<cf> y;                         // at the mode's rate, CP + 1024 per symbol
  std::vector<std::vector<uint8_t>> frames;  // each frame's picture cells, in sending order
  std::vector<bool> long_;                   // each frame: one symbol more than the mode's `frame`
};

// `n_frames` frames of mode m. Frame f is `len(f)` symbols: 0-2 filler, 3-16 header, picture from 17 with markers
// (below), to its end. The pilot phase steps every symbol through all of them.
Signal make(const Mode &m, int n_frames, uint32_t seed) {
  std::mt19937 rng(seed);
  Signal sg;
  const auto len = [&](int f) {
    if (m.rhythm7) return m.frame + (f % 7 == 6);
    const double p = m.period - m.frame;  // the long frames' share
    return m.frame + int(std::floor((f + 1) * p) - std::floor(f * p));
  };
  // markers: single symbols that are no picture. At 720p six, 40 apart. In the 540p modes one in 10, so that a
  // frame carries less than the grid (a 540p90 frame's ~198 400 cells, gilankpam/kepyur#10, are about 241 symbols'
  // worth) and its long frames' symbol `frame` is seen in their cells
  const auto is_marker = [&](int s) { return m.rhythm7 ? s > 17 && (s - 17) % 40 == 0 && (s - 17) / 40 <= 6 : s > 17 && (s - 17) % 10 == 0; };
  uint64_t t = 0;
  std::vector<float> re(N), im(N), tr(N), ti(N);
  const auto symbol = [&](Kind kind, std::vector<uint8_t> *cells) {
    const int ph = int((1000 - t) % 4);  // the scattered pilots step one quarter down the comb a symbol
    cf X[N] = {};
    bool is_cell[N] = {};
    if (kind == Kind::Picture)
      for (uint16_t j : TX.cells[ph]) is_cell[j] = true;
    for (int j = 0; j < N; j++) {
      if (!TX.band[j] || TX.hole[j]) continue;
      cf v;
      if (TX.pilot[j]) v = float(TX.pilot_sign[j]);
      else if (kind == Kind::Special) v = cf(rng() & 1 ? 0.707f : -0.707f, rng() & 1 ? 0.707f : -0.707f);
      else if (is_cell[j]) continue;  // below
      else v = point(uint8_t(rng() & 15));
      X[(carrier(j) + 1) & (N - 1)] = v;
    }
    for (size_t n = 0; n < TX.comb.size(); n++)
      if (int(n % 4) == ph && !TX.hole[TX.comb[n]])  // a continual pilot there keeps its sign
        X[(carrier(TX.comb[n]) + 1) & (N - 1)] = 1.4f * float(TX.pilot[TX.comb[n]] ? TX.pilot_sign[TX.comb[n]] : 1);
    if (kind == Kind::Picture)
      for (uint16_t j : TX.cells[ph]) {
        const uint8_t v = uint8_t(rng() & 15);
        cells->push_back(v);
        X[(carrier(j) + 1) & (N - 1)] = point(v ^ TX.gx[ph][j]);
      }
    // x = IFFT(X) by the forward FFT of the conjugate
    for (int k = 0; k < N; k++) re[k] = X[k].real(), im[k] = -X[k].imag();
    fft1024(re.data(), im.data(), tr.data(), ti.data());
    const size_t at = sg.y.size();
    sg.y.resize(at + T);
    for (int n = 0; n < N; n++) sg.y[at + CP + n] = cf(tr[n], -ti[n]) * (1.0f / 32);
    for (int n = 0; n < CP; n++) sg.y[at + n] = sg.y[at + N + n];
    t++;
  };
  for (int f = 0; f < n_frames; f++) {
    sg.frames.emplace_back();
    std::vector<uint8_t> &cells = sg.frames.back();
    const int n = len(f);
    sg.long_.push_back(n > m.frame);
    for (int s = 0; s < n; s++) symbol(s < 3 ? Kind::Filler : s < 17 || is_marker(s) ? Kind::Special : Kind::Picture, &cells);
    // 720p: the frame's picture is its first FRAME symbols; its long one's last carries none (the front end has
    // ended the frame there)
    if (m.rhythm7 && n > m.frame) {
      size_t keep = 0;
      for (int s = 17; s < m.frame; s++)
        if (!is_marker(s)) keep += TX.cells[(1000 - (t - n + s)) % 4].size();
      cells.resize(keep);
    }
    if (cells.size() > m.stream) cells.resize(m.stream);
  }
  return sg;
}

struct Got {
  std::vector<uint8_t> cells;
  int strips = 0;
};

// The signal through a front end of mode m (strips: rows a strip, 0 for whole frames); the frames it gives.
std::vector<Got> receive(const Mode &m, const Signal &sg, int strips) {
  FrontEnd fe(-1.98e6, 8, 1, m.id);
  fe.set_strips(strips);
  std::vector<Got> got;
  Got cur;
  const size_t unit = size_t(m.units) * m.unit;
  const FrontEnd::FrameFn on = [&](const uint8_t *cells, size_t n, int row0, int row1) {
    // a strip brings rows row0 .. row1 - 1: whole ones, but the frame's last, which brings the rest
    if (row0 == 0) cur = {};
    const size_t from = std::min(n, size_t(row0) * unit), to = row1 == m.rows ? n : std::min(n, size_t(row1) * unit);
    CHECK(cur.cells.size() == from, "%s: strip from row %d: %zu cells before it, %zu given", m.name, row0, cur.cells.size(), from);
    cur.cells.insert(cur.cells.end(), cells + from, cells + to);
    cur.strips++;
    if (row1 == m.rows) got.push_back(std::move(cur)), cur = {};
  };
  for (size_t i = 0; i < sg.y.size(); i += 4096) fe.push_resampled(&sg.y[i], std::min<size_t>(4096, sg.y.size() - i), on);
  const Status st = fe.status();
  CHECK(st.locked, "%s: not locked at the end", m.name);
  return got;
}

void check_mode(ModeId id, int strips) {
  const Mode &m = mode(id);
  const int n_frames = m.rhythm7 ? 20 : 40;
  const Signal sg = make(m, n_frames, 7 + int(id));
  const std::vector<Got> got = receive(m, sg, strips);
  // each frame given out is one of the frames sent, whole: the first after the lock, then every one in order
  size_t f = 0;
  int matched = 0, longs = 0, shorts = 0;
  for (const Got &g : got) {
    while (f < sg.frames.size() && !(g.cells.size() >= 64 && std::equal(g.cells.begin(), g.cells.begin() + 64, sg.frames[f].begin()))) f++;
    CHECK(f < sg.frames.size(), "%s: a frame given out (%zu cells) is none of those sent", m.name, g.cells.size());
    if (f >= sg.frames.size()) break;
    const std::vector<uint8_t> &want = sg.frames[f];
    CHECK(g.cells == want, "%s strips %d: frame %zu: %zu cells given, %zu sent%s", m.name, strips, f, g.cells.size(), want.size(),
          g.cells.size() == want.size() ? " (different)" : "");
    if (g.cells == want) {
      matched++;
      if (!m.rhythm7) (sg.long_[f] ? longs : shorts)++;
    }
    if (strips) CHECK(g.strips > 1, "%s: frame %zu in one piece with strips of %d rows", m.name, f, strips);
    f++;
  }
  // the lock takes 200 + 64 symbols and the channel window, the first header after it starts the first frame
  const int need = n_frames - (m.rhythm7 ? 3 : 4);
  std::printf("%-11s strips %2d: %d of %d frames whole (%zu cells, %d+%d long/short)\n", m.name, strips, matched, n_frames,
              sg.frames.back().size(), longs, shorts);
  CHECK(matched >= need, "%s: %d frames whole, want %d", m.name, matched, need);
  if (!m.rhythm7) CHECK(longs > 0 && shorts > 0, "%s: long frames %d, short %d: both kinds should be there", m.name, longs, shorts);
  // and the picture decodes (no check of the pixels: the cells are random)
  std::vector<uint8_t> rgbx(size_t(m.width) * m.height * 4, 1);
  if (!got.empty()) decode_rows(m, got.back().cells.data(), got.back().cells.size(), rgbx.data(), 0, m.rows);
  CHECK(rgbx[3] == 255 && rgbx.back() == 255, "%s: the picture's alpha not written", m.name);
}

// The resampler at 17 MS/s: a tone in the band comes out where it should, at unit gain; one past the band is gone.
void check_resampler() {
  for (const double out_fs : {27e6, 17e6}) {
    const double offset = -1.98e6;
    const auto run = [&](double f_in, double &f_out, double &amp) {
      Resampler rs(offset, out_fs);
      const size_t n = 200000;
      std::vector<int16_t> iq(2 * n);
      for (size_t i = 0; i < n; i++) {
        const double a = 2 * M_PI * f_in * double(i) / 40e6;
        iq[2 * i] = int16_t(std::lround(16000 * std::cos(a))), iq[2 * i + 1] = int16_t(std::lround(16000 * std::sin(a)));
      }
      std::vector<cf> y(Resampler::out_max(n));
      y.resize(rs.process(iq.data(), n, y.data()));
      std::complex<double> turn = 0;
      double p = 0;
      for (size_t i = 1000; i + 1 < y.size(); i++) turn += std::complex<double>(y[i + 1]) * std::conj(std::complex<double>(y[i])), p += std::norm(y[i]);
      f_out = std::arg(turn) / (2 * M_PI) * out_fs, amp = std::sqrt(p / double(y.size() - 1001)) * 32768 / 16000;
      CHECK(std::abs(double(y.size()) - double(n) * out_fs / 40e6) < 4, "resampler %.0f: %zu out of %zu in", out_fs / 1e6, y.size(), n);
    };
    double f, a;
    const double inner = 0.4 * out_fs / 2;  // inside the occupied band
    run(offset + inner, f, a);
    std::printf("resampler %2.0f MS/s: %+.2f MHz in -> %+.3f MHz, gain %.3f\n", out_fs / 1e6, (offset + inner) / 1e6, f / 1e6, a);
    CHECK(std::abs(f - inner) < 2e3, "resampler %.0f: tone at %.3f MHz, want %.3f", out_fs / 1e6, f / 1e6, inner / 1e6);
    CHECK(a > 0.85 && a < 1.05, "resampler %.0f: gain %.3f in the band", out_fs / 1e6, a);
    // what would alias onto the band's edge: out_fs - (the outermost carrier) from the carrier
    const double edge = 444.0 / N * out_fs, alias = out_fs - edge + 0.5e6;
    run(offset + alias, f, a);
    std::printf("resampler %2.0f MS/s: %+.2f MHz in (would alias) -> %.1f dB\n", out_fs / 1e6, (offset + alias) / 1e6, 20 * std::log10(a + 1e-9));
    CHECK(a < 0.06, "resampler %.0f: %.1f dB left of a tone that aliases onto the band", out_fs / 1e6, 20 * std::log10(a));
  }
}

}  // namespace

int main() {
  check_resampler();
  for (int strips : {0, 10})
    for (const ModeId id : {ModeId::P720_60, ModeId::P720_60_N90, ModeId::P540_90, ModeId::P540_60}) check_mode(id, strips);
  // the format bytes (hd-zero/hdzero-vtx msp_displayport.c) name the modes
  CHECK(mode_of_format(0x99) == &mode(ModeId::P720_60) && mode_of_format(0x55) == &mode(ModeId::P720_60_N90) &&
            mode_of_format(0xEE) == &mode(ModeId::P540_90) && mode_of_format(0x44) == &mode(ModeId::P540_90) &&
            mode_of_format(0x33) == &mode(ModeId::P540_60) && mode_of_format(0x66) == nullptr,
        "format bytes");
  std::printf(fails ? "%d FAILED\n" : "all passed\n", fails);
  return fails ? 1 : 0;
}
