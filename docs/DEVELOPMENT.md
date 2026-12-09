# Kepyur: 開発者向けメモ

観戦用の Android FPV 受信機（アナログと HDZero）。スマホに挿した TP-Link Archer T4U v3（RTL8812BU）が、
[wifi-sdr](https://github.com/snokvist/wifi-sdr)（フォーク: `gilankpam/wifi-sdr`、ブランチ `kepyur-android`）と
[devourer](https://github.com/OpenIPC/devourer) を通して 40 MS/s の生の IQ を流します。kepyur は 5.8 GHz の各バンドで
アナログ映像を、R1〜R8 で HDZero をスキャンし、両方のパイロットを 1 つの一覧に並べ、選んだものを復号します。
アナログはカラー（NTSC と PAL。カラーバーストが弱すぎるときは白黒）、HDZero は 960 × 720 で OSD 付きです。

リリース: `v*` タグを push すると、CI（`.github/workflows/release.yml`）が両方の APK をビルドして署名します。タグは
`v` + `versionName`（`android/app/build.gradle.kts`）と一致し、`CHANGELOG.md` に `## vX.Y.Z` の節が必要です。
リリースごとに `versionCode` を上げてください。

`main` から作った最新のスマホ版・Quest 版 APK は、常に更新される **main** プレリリース（タグ `main-latest`）です。
`main` への push のたびに CI（`.github/workflows/android.yml`）が作り直します。CI の鍵で署名したデバッグビルドなので、
これとリリース版や手元でビルドした kepyur を入れ替えるときは、先にアンインストールしてください
（`adb uninstall com.kepyur.app`）。

Web 版は、アプリ自身のデコーダを WebAssembly にコンパイルし、WebUSB でアダプタとやり取りするものです。
CI（`.github/workflows/pages.yml`）が `main` への push のたびに作り直します。（原文では「WebUSB で運べる 20 MS/s」と
ありますが、現在の Web 版は HDZero を 40 MS/s で受信します。CHANGELOG の v0.0.2 を参照。）

## HDZero

HDZero のデコーダは `native/dsp/hdz/` にあり、そのメモと測定値（速度、利得、2 本のアンテナ、Quest 3S）は
[`native/dsp/hdz/README.md`](../native/dsp/hdz/README.md) にあります（英語）。1 つの受信機で両方式を扱います:

- **スキャン**: アナログ、HDZero、または両方（`Radio::scan(systems)`）。HDZero の 8 チャンネルを先に（約 3 分の 1 秒）、
  そのあとアナログを掃引します。一覧の各パイロットは方式と 1〜4 本の信号バー（アナログは SNR、HDZero は EVM から）を
  持ちます。どちらのスキャンも、もう一方の方式の搬送波は一覧に載せません（両方の録画で確認）。
- **受信**: どの周波数でも、スキャンで見つかったかどうかに関係なく、どちらの方式としても受信できます
  （`Radio::watch(hz, kind)`）。
- **ステータス**: `watch` は両方式で同じキー（方式、チャンネル、ロック、fps、バー、アンテナ、遅延、負荷、ドロップ、
  USB 状態）を持ち、各方式固有の数値はその横にあります（`native/radio/radio.h`）。`watch.locked` は映像が来ている
  ことを意味します。HDZero 自身のロックフラグ（`video.locked`）は、1 チャンネル隣の送信機でもフレームなしで立ちます。
- HDZero のモード（720p60 / Nano 90 の 720p / 540p90 / 540p60）は `Radio::set_hdz_mode` で選べ、既定の Auto は
  VTX のステータスパケットに従います（詳しくは `native/dsp/hdz/README.md` の「Live video modes」）。
- （原文:「Web 版はアナログのみ。HDZero には 40 MS/s が必要で、WebUSB は 20 MS/s しか運べない」。現在は対応済み。）

アプリの画面が作り直されるまで、HDZero 側は同じ一覧（行に `HDZero` と表示）から使います。adb からは
`scripts/phone.sh scan analog|hdz|both`、`scripts/phone.sh tune 5769 hdz`。

## 構成

- `native/dsp/` — アナログ映像デコーダ（`demod.cpp` は FM 弁別器、`video.cpp` は同期とフィールド、残りはその
  モジュール。下の「弱い電波」を参照）、スペクトルとパイロット検出。ハードウェアなし。
- `native/dsp/hdz/` — HDZero デコーダ（リサンプラ、OFDM フロントエンド、等化器、ブロックデコーダ、データリンク / OSD）。
- `native/radio/` — アダプタ（wifi-sdr の `Receiver`）と DSP スレッド: スキャン、受信、ストリームテスト。`radio.cpp` は
  両方式の共通部分、`watch_analog.cpp` と `watch_hdz.cpp` は各方式のパイプライン、`rules.cpp` は一覧とスキャン後に
  何を受信するか。
- `native/jni/` — アプリのネイティブ側。フレームは映像の Surface に直接描かれます。
- `native/tools/` — デスクトップ用: `kp_replay` / `hdz_replay`（録画）、`kp_live`（この PC のアダプタ）、`kp_sim`
  （録画を選局可能なアダプタとして再生し、それに対して kp_live を動かす）。
- `native/tests/` — `build/desktop` で `ctest -L kp`。HDZero のチェックと sim の HDZero 側には HDZero の録画が必要で、
  リポジトリにはありません（`-DKEPYUR_HDZ_SPIKE=<dir>`）。ない場合は除外されます。合成信号で各 HDZero モードを
  確かめる `kp_hdz_modes_test` は録画なしで動きます。
- `android/` — アプリ（Kotlin、素の View）。`web/` — Web 版（`kepyur_web.cpp` と `app/`）。`scripts/` — ビルドと
  スマホ操作の補助。
- 画面の文言: 英語が元で、日本語は Web 版 `web/app/src/lib/i18n.js` と Android 版
  `android/app/src/main/java/com/kepyur/app/I18n.kt` の辞書にあります。文言を足したり変えたりしたら、両方の辞書も
  更新してください（英語のままでも動きますが、日本語の端末で英語が混ざります）。

## ビルド

必要なものはすべて `shell.nix` から入ります:

```sh
git clone https://github.com/yanazoo/Wi-Fi_VRX && cd Wi-Fi_VRX
git submodule update --init third_party/libusb third_party/wifi-sdr
git -C third_party/wifi-sdr submodule update --init external/devourer
nix-shell
scripts/build-desktop.sh      # build/desktop/kp_replay, hdz_replay, kp_live, kp_sim
scripts/build-android.sh      # android/app/build/outputs/apk/phone/debug/app-phone-debug.apk
scripts/build-android.sh quest  # Quest 版: .../apk/quest/debug/app-quest-debug.apk
scripts/build-web.sh          # build/web/site。配信: node web/serve.mjs (http://localhost:8080)
scripts/build-portable.sh     # build/portable/kepyur-portable.exe ほか（build-web.sh の後。Go 1.22 以降が必要）
```

CMake は、wifi-sdr をビルドする前に `patches/wifi-sdr/*.patch` をそのチェックアウトに当てます
（`native/cmake/wifi_sdr_patches.cmake`。すでに当たっているパッチは飛ばします）。サブモジュールのブランチより先に
kepyur が必要とする変更で、今は Archer T3U Nano（`2357:012e`）と Buffalo WI-U3-866DHP（`0411:03d0`）の USB ID を
wifi-sdr の別名表に足すものです。そのため `git status` ではチェックアウトが変更ありと表示されますが、その状態で
サブモジュールをコミットしないでください。変更がサブモジュールのブランチに入ったら、サブモジュールを更新して
パッチを削除します。

ポータブル版（`web/portable/main.go`）は Go の 1 ファイルで、`build/web/site` を `go:embed` で取り込み、
`127.0.0.1:47851`（固定: WebUSB の許可と設定はオリジンごとなので）で COOP/COEP 付きで配信します。Pages のような
service worker は使わず、`sw-register.js` は空で返し `sw.js` は 404 にします（キャッシュが exe の版より長生きしない
ように）。Edge / Chrome を `--app` と exe の隣の `kepyur-data` プロファイルで起動し、そのブラウザが終わると終了。
2 回目の起動はポートの `/__kepyur_portable` で 1 回目を見つけ、ウィンドウだけ開きます。`-no-browser` で配信だけ。
CI では pages.yml の `portable` ジョブが、Pages 用にビルドしたサイトから作って `portable-latest` に置きます。
nix 以外の環境で `build-web.sh` を動かすときは、libusb の pkg-config を見つけさせるために
`PKG_CONFIG_PATH`・`PKG_CONFIG_LIBDIR` を `build/web/prefix/lib/pkgconfig` に向けてください。

## スマホで

アダプタが USB-C ポートを使うので、adb は Wi-Fi 経由で動かします（開発者向けオプション → ワイヤレス デバッグ）:

```sh
scripts/phone.sh pair 192.168.1.23:37000 123456   # 初回のみ（「ペア設定コードによるデバイスのペア設定」）
scripts/phone.sh connect 192.168.1.23:41000       # ワイヤレス デバッグ画面に出るポート
scripts/phone.sh install
scripts/phone.sh usbtest    # 40 MS/s で 60 秒 + 20 MS/s で 60 秒、そのあとスキャン / 受信。ログ -> logs/
scripts/phone.sh run        # 通常起動
scripts/phone.sh scan hdz   # 起動中に: analog | hdz | both をスキャン
scripts/phone.sh tune 5769 hdz   # 周波数を analog | hdz として受信（見つかっていなくても可）
scripts/phone.sh logs NAME  # kepyur.log と logcat を取得
scripts/phone.sh record2    # 受信中に: 両アンテナを 5 秒間 rec/ に録画（「2 本のアンテナ」参照）
```

## Quest 3 / 3S で

`quest` ビルドは没入型アプリです。映像はゴーグルのように頭に固定され、測定値と端の警告はその横、周りは黒か自分の部屋
（設定 › Quest 表示 › パススルー）です。チャンネル一覧、手動選局、設定はシーンの上の Horizon ウィンドウで開きます:
左手のひらを自分に向けてピンチするか、左コントローラの ≡ を押します。チャンネルを選ぶと閉じます。

```sh
export KEPYUR_FLAVOR=quest ANDROID_SERIAL=QUEST_IP:5555   # phone.sh を Quest 版向けにする
scripts/phone.sh install
scripts/phone.sh run        # スキャン / 選局 / ログはスマホと同じ
```

設定 › Quest 表示: パススルー（既定オフ）、映像のサイズ 30〜60°（既定 40°）、距離 0.5〜5 m、統計。パススルーは
CPU を使います: オンの間、Horizon は CPU を 1.65 GHz（レベル 3、通常アプリの速度）に抑えます。オフならレベル 4〜5
（1.92〜2.05 GHz）が使えます（`trade_cpu_for_gpu_amount` -1）。ヘッドセットのリフレッシュレートは映像に合わせます
（60 fps なら 120 Hz）。映像とオーバーレイは、コンポジタが自分で読む Android サーフェスのレイヤーです（`native/quest/`）。

初回の実行（Quest 3S、2026-11-30、HDZero を 2 本のアンテナで）: 60 fps、120 Hz、約 13 ms。アプリは cpu3〜5 だけで
動き（`immersive` cpuset）、受信機のスレッドはその 3 コアのうち 2.4 コア分を 1.92 GHz で使います
（`/proc/PID/task/TID/schedstat`: どのスレッドも時間の 5 分の 1 はコア待ち。ステータス行のスレッドごとの `cpu %` には
現れません）。何も頼まなければ、Horizon は使用率で CPU レベルを決めます（logcat の `crcs`: 「Clock levels changed」）:
1.92 GHz で、1 分に何度か 1.65 GHz に下がり、アダプタを開き直すたびに 1.38 GHz まで下がりました。フロントエンドの
ブロックが大量に落ちた場面（10 分間に 4 回、105〜918 ブロック）は、どれもこの低下と重なっていました。そこでアプリは
セッション開始時に `XR_EXT_performance_settings` で CPU の sustained-high を要求します: その 2 分後もレベル 4
（1.92 GHz、コアの使用率 86 %）のままで、開き直し 2 回を含めて何も落ちませんでした。未測定: もっと長時間、飛行中、
パススルーをオンにした場合。余裕はまだ少ないです。（adb で `debug.oculus.cpuLevel` を設定すると、再起動するまで
CPU が固定され、これらがすべて見えなくなります。）

## 既知の問題

**Quest では 1〜4 分に 1 回、映像が約 2.5 秒止まります。** アダプタがストリームの途中でサンプルを送らなくなります
（「ジャム」）。アプリは 0.2 秒後に気づき、再開を試み、アダプタを開き直して（1.6〜1.9 秒）続けます。その間は最後の
フレームを表示したままです。Quest 3S でアナログでも HDZero でも、試した両方のアダプタ（`2357:0138`、`2357:0115`）で
起きます。デスクトップでは起きません（15 分間で 0 回）。頻度はヘッドセットと Wi-Fi アダプタの間の USB-C アダプタに
よって変わり、あるもので 1 分に 0.9 回、別のもので 0.26 回でした（2026-11-30）。別のアダプタや短い経路を試して
ください。原因は確定していません。測ったことと除外したことは
[`native/dsp/hdz/README.md`](../native/dsp/hdz/README.md) の「Quest 3S」にあります。

## デスクトップでの検証

```sh
build/desktop/kp_replay rec/demo.cs16            # ロックの数値
build/desktop/kp_replay rec/r4.cs16 --cnr 8      # ノイズを加えて（18 MHz のチャンネルでの CNR）
build/desktop/kp_replay rec/r4.cs16 --frames | ffplay -f rawvideo -pixel_format rgb0 -video_size 720x484 -i -
KP_SIM_FILE=rec/r4.cs16 build/desktop/kp_sim --scan   # ハードウェアなしでスキャン -> 受信
build/desktop/kp_live --scan analog --frames | ffplay -f rawvideo -pixel_format rgb0 -video_size 720x484 -framerate 60 -fflags nobuffer -i -
build/desktop/kp_live --watch 5658 --kind hdz --frames | ffplay -f rawvideo -pixel_format rgb0 -video_size 960x720 -framerate 60 -fflags nobuffer -i -
```

ベンチ録画（ベンチ上の R4 NTSC VTX）での測定値: ラインの 96.5 % がロック、10 秒間ロックの喪失なし。

## 弱い電波

2026-12-04 から、アナログデコーダは [fpvDROID](https://github.com/Auburn/fpvDROID)（GPL-2.0、kepyur のフォーク。
映像処理は [Play RX](https://github.com/scerstt/PlayRX) 由来）の `707d023` 時点のものです。映像を保つための仕組みは
それぞれ `DecoderOpts` のフラグで、`kp_replay` で個別にオフにして他のものだけの効果を見られます:

- `--no-hold`: 個々の水平同期が見つからなくなったら、多数のラインの重ね合わせでライングリッドを保持します
  （`line_hold.h`、`fold.h`。ステータス行に `held` と表示され `holds` を数えます）。そうした信号はこの重ね合わせで
  捕捉し（`acquire.h`）、フィールドは半ラインから見つけます（`vert_sync.h`）。
- `--no-flywheel`: 垂直同期が見つからないとき、前のフィールドから予想される位置でフィールドを始めます
  （`field_rhythm.h`、`fields coasted`）。
- `--no-coast`: 途切れの間、0.5 秒でロックをあきらめる代わりに、それまでロックしていた時間だけ（最大 5 秒）ラインと
  フィールドを進め続けます。その間画面には砂嵐が出ます。
- `--no-filter`: 同期がノイズっぽい間、弁別器の前に幅 7〜13 MHz のローパスを入れ（`channel_filter.h`。ステータス行に
  `sync snr` と `filter N MHz`）、それで失われるカラーを戻します（`filter_colour.h`）。
- `--no-levels`: 映像の明るさで信号が跳ねたりずれたりする送信機に、同期レベルを追従させます（`sync_levels.h`）。

映像は 720 × 484（NTSC）/ 720 × 576 で、BT.601 のラインの両側に少し余白を足したものです（`video_std.h`）。くし形
フィルタ（`Radio::set_comb`、設定のカラーフィルタ）はライン全体の分離器（`line_separator.h`）で、NTSC と PAL の両方に
効きます。`PictureOpts::smooth_lines` も一緒に入りましたが、設定項目はありません。保持中の信号はアプリにとってロック
扱いです（`watch.locked`、横に `video.holding`）。

旧デコーダ → 現在、表示フレーム数 / ロック喪失 / 水平同期が見つかったライン、`--cnr` でノイズを加えて:

| 録画 | CNR | 以前 | 現在 |
|---|---|---|---|
| `r4`、3 秒（175 フレーム） | 8 dB | 173 / 0 / 95.9 % | 175 / 0 / 96.6 % |
| | 6 dB | 151 / 0 / 91.0 % | 175 / 0 / 96.4 % |
| | 4 dB | 50 / 0 / 73.0 % | 176 / 0 / 95.1 % |
| | 3 dB | 9 / 1 / 0 % | 175 / 0 / 91.3 % |
| | 2 dB | 0 / 11 / 0 % | 175 / 0 / 84.9 % |
| `ab-still` アンテナ A、5 秒（297 フレーム） | 8 dB | 233 / 2 / 0 % | 296 / 0 / 92.5 % |
| | 4 dB | 150 / 3 / 0 % | 297 / 0 / 82.2 % |
| `ab-still` 両方を合成 | 4 dB | 262 / 1 / 0 % | 296 / 0 / 95.6 % |
| `ab-still` Best | 4 dB | 224 / 1 / 0 % | 297 / 0 / 91.7 % |

数えたフレームは「その場所にある映像」で、きれいな映像とは限りません。2〜3 dB ではほとんど砂嵐です。`--no-filter` では
ロックしたライン数は旧デコーダと同じ（`r4` の 5 dB で 84.1 %）で、フレームは全部残ります: 水平同期を見つけるのは
フィルタ、フィールドを保つのは保持とフライホイールです。未測定: 実際の弱い信号、飛行中、PAL の録画（テストの PAL は
合成）。

fpvDROID そのままではない点: フロントエンドは kepyur の手でベクトル化した DC 和とハーフバンドのまま、チャンネル
フィルタは手で 4 出力ずつ、輝度・カラー・同期のフィルタはパルス追跡の前にそれぞれ 1 パスで実行します
（`picture_filters.cpp`、リングを 2 倍の長さに: `rings.h`）。同期経路のローパスは映像フィルタの空きレーンに入れ、
そのメディアンは分岐なしです。そのため、くし形フィルタはデコーダ作成時に決まります（fpvDROID は復号中に切り替え
ます）。11 本のリプレイで fpvDROID のコードとロックのカウンタは同じ。映像のバイトの差は 0.001〜0.02 %、くし形
フィルタはきれいな信号で 4.8 %（1 レベル差）、何も残っていない信号（sync snr 2 未満）で 6.5 %。信号 1 秒あたりの CPU、
旧 → fpvDROID そのまま → 現在: この PC（GCC）で demod 73 → 127 → 73 ms、decode 92 → 170 → 130 ms。スマホの中コア
（vivo V2413 の cpu4、NDK の Clang、`bench.cs16` で `kp_replay`）で demod 141 → 194 → 143、decode 264 → 318 →
263〜270。チャンネルフィルタが入っている間は、40 MS/s の demod に 43 ms（PC）、82 ms（そのコア）が加わります。Quest は
未測定。

fpvDROID に残したもの: アダプタの DC フィルタの打ち消し（Blind spot repair）、チャンネルの横での選局、チップの
フレーム検出器をオフにしたうえでアプリが選ぶゲイン、スペクトルタブ。

## 速度

`kp_replay` の最後に、各段が信号 1 秒あたり 1 コアで使った CPU を表示します。`scripts/phone.sh bench` はそれを
arm64 向けにビルドし、スマホやヘッドセットで動かします（アダプタ不要: `rec/ab-still.cs16` の 1.2 秒を、アンテナ 1 本と
2 本で、最速クラスのコアと次のクラスのコアで実行し、実行中のコアのクロックも読みます）。

この PC、`rec/ab-still.cs16`（R4 NTSC、40 MS/s）の 5 秒、信号 1 秒あたりの CPU（ms）、2026-11-30 の高速化前 → 後。
端末向けビルドは NDK の Clang なので、GCC の横に、そのコンパイラと Android ツールチェーンのフラグで作った x86-64 ビルドを
ここで動かしたものを並べています:

| ビルド | demod | decode | カラーフィルタ付き decode | 合成（2 本のアンテナ） | アンパック、1 本 / 2 本 |
|---|---|---|---|---|---|
| GCC | 124 → 72 | 226 → 89 | 290 → 156 | 62 | |
| NDK Clang、x86-64 | 63 → 57 | 248 → **75** | 303 → 129 | 44 | 21.6 → 7.9 / 43.1 → 18.6 |

Quest 3S（`scripts/phone.sh bench`、2026-11-30、ヘッドセット起動中、1 セッションで両デコーダ。壁時計なので、そのコアで
ヘッドセットが動かしていた他の処理も含む）:

| コア、実行中に読んだクロック | demod | decode | 合成（2 本のアンテナ） |
|---|---|---|---|
| 上限 1.65 GHz の cpu2 | 371–393 → 309 | 1050–1107 → **489–502** | 252 |
| 1.92 GHz の cpu0 | 293 → 255 | 840 → 397 | 199 |

以前は decode スレッドが上限付きのコアの能力以上を必要としていました（その朝のライブ実行ではキューから毎秒 35 ブロック
落ちていました）。今は 1 コアの半分で足ります。向上は PC の 3.3 倍に対しそこでは 2.2 倍です: ヘッドセットのコアは
フィルタの帰還に足を引っ張られます（バイカッドの次のサンプルは前のサンプルの積和 2 回を待つ: 4 段 1 セクションだけで
1 サンプル 9 ns、両方で 10.9 ns、7 段を順にで 18 ns。そこでループ単体で計測）。上限時の各段の時間（490 ms 中）:
フィルタ 215、その入力と同期のメディアン 65、バースト・レベル・フレームを含む同期追跡 80、映像 125。

変えたこと。HDZero デコーダのやり方（コンパイラがベクトル化する、まっすぐな配列への素のループ。しない所は `dsp/vec.h`、
コンパイラのベクトル型で float 4 個）で:

- デコーダのフィルタ: 1 サンプルあたり 8 個のバイカッド（同期、輝度 × 2 とそのノッチ、カラー × 4）を、4 個並びの
  2 セクションにし、1024 サンプルのブロックでリングに書きます（ノッチは 2 番目のセクションの 4 番目のレーンで 1 サンプル
  遅れ: 輝度は 1 サンプル遅れてリングに入ります）。カラーの発振器はブロック先頭からの回転の表。同期経路のメディアンは
  独立したパス。
- 同期追跡は、パルスの間はしきい値を下回る（または期限を過ぎた）次のサンプルへ直接進みます: サンプルの 10 分の 9 で、
  16 個ずつ調べます。
- 映像: ラインごとに、各画素のサンプル上の位置を求め、そのあと輝度、カラー、U/V、PAL の平均、RGB を float の別々の
  パスで（以前は double 演算、リングのマスク、画素ごとの範囲チェック）。
- ハーフバンド: 偶数・奇数の位置をまっすぐな配列にし、1 出力あたり積 6 回（フィルタは両端から対称）、4 出力ずつ。
  DC 和は 4 分割。
- 受信機: バンクのサンプルを、アダプタのワードの 32 ビットの半分から、アンテナごとに別のループで切り出します。

出力: 丸めの範囲で同じ。以前のデコーダのフレームに対し、11 ケース（静止・移動の録画、20 と 40 MS/s、8 dB CNR、
カラーフィルタ、インターレース合成、2 本のアンテナ）で、バイトの 99.94〜99.99 % が一致し、差は最大 1（移動の録画で 3）、
フレーム数とロックしたライン数は同じ。合成 PAL（`fpv_sim.py`）も同じですが、最初のフレームだけ、カラーが一方では 13 ライン
早く、他方では遅く始まります: 最初のバーストの ±45° をどちらに読むかは丸めで決まるためです。`qemu-aarch64` 上の arm64
ビルドも同じフレームを描きます。

未測定: このデコーダでの Quest での受信（ステータス行の `cpu demod / decode`、ドロップ）、スマホでのすべて。未実施
（Quest での大きさ順）: フィルタを専用スレッドに（decode の半分以上。HDZero デコーダもフロントエンドを同様に分けて
います）、合成器の和を 4 サンプルごとに（2 本のアンテナが demod スレッドに加える分の大きい方）、カラーフィルタ専用の
ループ（オン時は decode の 5 分の 2）。そこで試して効果なし: 直接型 1 のフィルタ（1 サンプル 14.7 ns）、出力を丸ごと
保存してから並べ替え（11.6 ns）。

## 遅延

受信中、アプリのラベルの最後に、映像を画面に渡す時点での映像の経過時間（ms）が出ます: 受信機の各段の合計で、それぞれ
直近 1 秒のフレームの平均です（`native/radio/radio.h`、`note_display`）。内訳はステータス（`"latency"`）とログの
`status:` 行にあります:

| 段 | 内容 | 求め方 |
|---|---|---|
| usb queue | サンプルのバンクが DSP スレッドを待つ時間 | 測定 |
| demod | そのバンクのアンパック、合成、復調 | 測定 |
| decode queue | そのサンプルが decode スレッドを待つ時間（そのスレッドが遅れていると最大 26 ms） | 測定 |
| decode | そこからフレーム完成まで | 測定 |
| field | フィールドは完成したときに表示される: 最後のラインは新しく、最初のラインはほぼ 1 フィールド分古い。その平均 | 規格から: NTSC 7.9 ms、PAL 9.4 ms。スマホが表示用バッファに直接描く場合は 1.0 ms: フィールドは復号されたそばから 32 ラインずつの帯で表示されます（設定 → 映像 → 低遅延、既定オン）。Quest も同様で、帯ができるたびに映像のレイヤーへ映像全体を渡します（毎秒 485 回、1 バッファあたり 0.7 ms を超えない: レイヤーは最新を保持） |
| display | フレームのコピーと画面のキューへの投入 | 測定（アプリ。`kp_live` では 0） |

含まないもの: カメラと VTX、バンクが届くまでのアダプタと USB（1 バンクは 0.2 ms 分）、投入後の画面（コンポジタと
リフレッシュ）。この PC の `kp_sim`: 0.01 + 0.05 + 0.01 + 0.08 + 7.9 = 8.1 ms。

HDZero も同じ方法で、独自の段で測ります: usb queue、resample、front end、equalize（それぞれ前のキューから次のキュー
まで）、decode queue、decode、そして `field` の代わりに `frame`: 1 フレームの映像が占める 409 シンボルの半分（その前の
17 シンボルはヘッダ）に、フレームの最後のあと等化器が待つ 15 シンボルを足したもので、デコーダの定数から 8.6 ms
（スマホが表示用バッファに直接描く場合は 1.5 ms: フレームは 10 映像行・80 ラインずつの帯で表示。Quest では 18 行ずつの
帯で 2.2 ms。帯ごとに映像全体をレイヤーへ渡すため大きめ）。この PC の `kp_sim`、アンテナ 1 本:
0.0 + 0.1 + 0.0 + 0.1 + 0.0 + 1.3 + 8.6 = 10.0 ms。スマホと Quest ではまだ未測定。ステータスの `watch.latency_ms` は、
受信中の方式の合計です。

## 2 本のアンテナ

RTL8812BU は、どのサンプルにも 2 本のアンテナ両方の値を入れて送ります。設定 → 映像 → ダイバーシティ の **Combine**
（アプリの既定。`kp_live` と Web 版ではアンテナ 1 本。`kp_live --antennas 2`）は、FM 復調器の前で両者を位相をそろえて
足し、それぞれをきれいさで重み付けします（`native/dsp/combine.h`）: 片方のアンテナが落ちるフェードでも映像が保たれます。
スキャンは引き続きアンテナ A で受信します。

ダイバーシティの **Best**（`kp_live --antennas best`、`kp_replay --select`。デバッグ: `--es diversity best|combine`、
設定にはもうないアンテナ A 単独は `--ei antennas 1`）は、一度に 1 本のアンテナで受信し、CPU はアンテナ 1 本分程度です:
アナログはきれいな方（合成器の選択モード: 和はサンプルの 8 分の 1 で取り、アンテナの切り替えでも搬送波の位相を
引き継ぐので無償）、HDZero は使用中の方が弱い間は強い方（`native/dsp/hdz/select.h`。こちらは切り替えでそのフレームが
傷みます。`native/dsp/hdz/README.md` の「Best antenna」参照）。このときステータスに `ant_active`（0 = A、1 = B）が入り、
測定値表示がそのアンテナに印を付けます。HDZero の待機中アンテナの数値は 2 つのレベルからの推定です（`~17 dB`）。
この PC での測定（2026-12-01）: アナログで、信号 1 秒あたり Combine 58 ms、Best 16 ms。`ab-move` の 600 フレーム中:
A 489、B 558、Best 584、合成 585。ノイズを加えると、Best は合成が良い方のアンテナに上乗せする分の約 3 分の 1 を得ます
（315 と 413 に対し 348）。ノイズを加えた静止録画での映像のノイズ: 合成は良い方のアンテナより 2.0〜2.3 dB、Best は
0.1〜0.5 dB きれい。スマホと Quest では未測定。

両方で受信中は、アプリのラベルの最後に `A x B y dB`（ステータスの `ant_snr_db`）が出ます: 合成器が測る各アンテナの
搬送波対ノイズで、直近 1 秒の平均電力の比です。アンテナの区別やフェードの確認用で、引用できる CNR ではありません:
ベンチのきれいな信号で 12〜14 dB（映像の速いエッジは受信機のフィルタ後に振幅が一定でなく、ノイズとして数えられる）、
移動の録画で 6〜10 dB（A）と 8〜12 dB（B）、CNR 8 dB までノイズを加えた静止録画で 4〜6 dB。

```sh
build/desktop/kp_live --watch 5769 --antennas 2 --record 5 rec/take   # rec/take.cs16 + take-b.cs16 + take.json
scripts/antennas.sh rec/take.cs16          # A のみ、B のみ、両方合成: フレームとロックしたライン
build/desktop/kp_replay rec/take.cs16 --b rec/take-b.cs16 --frames | ffplay ...
ctest --test-dir build/desktop -L kp       # 合成器の自己チェック（先に ninja -C build/desktop kp_combine_test）
```

PC での測定（T3U Plus、R4 NTSC VTX、2026-11-30、`scripts/antennas.sh`）:

| 録画 | アンテナ A | アンテナ B | 合成 |
|---|---|---|---|
| 10 秒、VTX を動かす | 489 フレーム、ロック喪失 3 回、ライン 89.4 % | 558、0、91.9 % | 585、0、95.8 % |
| 5 秒静止、CNR 8 dB までノイズ（`--cnr 8`） | 233、2、0 % | 268、0、92.4 % | 295、0、96.0 % |
| 同じく CNR 6 dB | 211、4、0 % | 247、5、0 % | 285、0、94.4 % |

これらのアダプタでは、アンテナ B は A より先行しません（0.4 サンプル以下。`Combiner::kLeadNs`）。合成器のコストは
復調器の 1.5 倍です（Ryzen 9 7900 で IQ 1 秒あたり 61 ms）。スマホではまだ未測定。
