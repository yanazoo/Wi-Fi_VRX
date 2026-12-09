# Kepyur（Wi-Fi_VRX フォーク）

日本語 | [English](README.en.md)

> **このリポジトリは gilankpam 氏の [Kepyur](https://github.com/gilankpam/kepyur)（GPL-2.0）のフォークです。**
> 本家ではありません。このフォークでの主な変更点:
>
> - **TP-Link Archer T3U Nano**（`2357:012e`）を認識するようにしました。ただしインターフェースが USB 2.0 のため
>   映像は出せません（Web 版・Windows で確認済み。下の対応アダプタ表を参照）。
> - **Buffalo WI-U3-866DHP**（`0411:03d0`）を試験的に追加しました。T4U v3 と同じ RTL8812BU で USB 3.0 です（未検証）。
> - **HDZero Nano 90 の 540p90 / 540p60** をライブで復号できるようにしました（実機では未検証）。
> - **アプリの表示を日本語化**しました（Web 版・Android・Quest）。端末やブラウザの言語が日本語なら日本語で表示されます。
> - **Web 版のポータブル exe** を追加しました。インストール不要・ネット接続不要で、ダブルクリックするだけで動きます（下の「ポータブル版」）。
>
> 変更の一覧は [CHANGELOG](CHANGELOG.md) にあります。以下の Releases・Web 版・Issues はこのフォークのものです。
> 本家については [gilankpam/kepyur](https://github.com/gilankpam/kepyur) を参照してください。

**USB Wi-Fi アダプタ 1 本で、FPV 映像（アナログと HDZero）をスマホや Meta Quest で見られます。**

![スキャン中: 左に HDZero のライブ映像、右にここまでに見つかったチャンネル](docs/scanning.jpg)

<img src="docs/manual-tune.jpg" width="49%" alt="手動チューニング: チャンネル一覧と、左に最近使ったチャンネル"> <img src="docs/settings.jpg" width="49%" alt="設定: 映像の各オプション。CPU 負荷が増えるものには印付き">

TP-Link Archer T4U v3 をスマホやヘッドセットに挿して Scan を押すと、Kepyur は周囲のアナログと HDZero の映像信号を
すべて見つけ、選んだものを表示します。レースの観戦、友だちのフライトの追跡、自分の機体の確認に。ゴーグルも受信
モジュールも要りません。

## できること

- **アナログと HDZero を 1 つのアプリで。** 1 回のスキャンで両方が見つかります。アナログは 5.8 GHz の各バンド
  （NTSC と PAL、カラー）、HDZero は R1〜R8（960 × 720、パイロットの OSD を映像に重ねて表示）。Nano 90 の 540p90 / 540p60
  （720 × 536）にも試験対応（Settings → Video → HDZero mode。既定の Auto は VTX が送るモードに追従）。
- **Meta Quest 3 / 3S。** ゴーグルのように映像を目の前に固定する没入モード。背景は黒か、自分の部屋
  （パススルー）。映像のサイズと距離は好みで調整できます。
- **2 本のアンテナ。** アダプタの 2 本のアンテナを合成し、フェードに強いきれいな映像にします
  （Settings → Video → Diversity → Combine）。CPU 負荷を抑えたいなら Best もあります（良い方のアンテナだけで受信）。
  今のところ HDZero ではアンテナの切り替わりがやや荒く、切り替え時に映像が一瞬乱れることがあります。
- **観戦向けの作り。** 開始画面に最近使ったチャンネル、手動チューニングの一覧、信号強度と遅延をひと目で確認、
  信号が弱まると画面の端に警告のストライプ、信号断のあとも最後のフレームを表示したまま（機体がどこで落ちたか
  分かります）。
- **低遅延。** 測定値を画面に表示します。Quest 3S で HDZero のとき約 13 ms。
- **ブラウザでも。** [Web 版](https://yanazoo.github.io/Wi-Fi_VRX/) は同じ受信機をパソコンの Chrome や Edge で
  動かします。アナログも HDZero も、スマホアプリと同じ画面で使えます。インストール不要のノート PC 地上局として。
  オフラインでも動き、アプリとしてインストールもできます。

## 必要なもの

- 対応する **USB Wi-Fi アダプタ**（下記）。
- **Android スマホ**（Android 10 以降、64 ビット）と USB-C の OTG アダプタ、または **Meta Quest 3 / 3S**。

## 対応する Wi-Fi アダプタ

| アダプタ | USB ID | 状況 |
|---|---|---|
| TP-Link Archer T4U v3 | `2357:0115` | 動作確認済み |
| TP-Link Archer T3U | `2357:012d` | 動作確認済み |
| TP-Link Archer T3U Plus | `2357:0138` | 動作確認済み |
| TP-Link Archer T3U Nano | `2357:012e` | 認識のみ・映像は不可。チップは同じですがインターフェースが USB 2.0 のため、アプリは「This adapter is USB 2 only」と表示します（Web 版・Windows で確認） |
| Buffalo WI-U3-866DHP | `0411:03d0` | 試験対応・未検証。T4U v3 と同じ RTL8812BU（Linux の rtw88 ドライバの ID 一覧より）で、USB 3.0 なので映像も出るはず。Windows では Zadig で WinUSB に切り替えてください |
| Realtek 本来の ID を持つその他の RTL8812BU アダプタ | `0bda:b812` | 動くはず・未検証 |

[devourer](https://github.com/OpenIPC/devourer) が対応している別の USB 3 アダプタをお持ちですか？ 対応できる可能性が
あります。アダプタ名と USB ID を添えて [Issue を立ててください](https://github.com/yanazoo/Wi-Fi_VRX/issues)。

## 入手方法

最新の APK は [Releases ページ](https://github.com/yanazoo/Wi-Fi_VRX/releases) からダウンロードできます:

- `kepyur-vX.Y.Z-android.apk`: Android スマホ用
- `kepyur-vX.Y.Z-quest.apk`: Meta Quest 3 / 3S 用（開発者モードを有効にしてサイドロード）

新しいリリースは古いものの上にそのままインストールできます。変更点は [CHANGELOG](CHANGELOG.md) を参照してください。

Quest では、左手の手のひらを自分に向けてピンチするか、左コントローラーの ≡ ボタンで、チャンネル一覧と設定を開けます。

## Web 版

**https://yanazoo.github.io/Wi-Fi_VRX/**: アダプタをパソコンに挿して Connect をクリックすれば、モニターが映像受信機に
なります。Chrome と Edge で動作します（Firefox と Safari には WebUSB がありません）。中身はブラウザで動くスマホアプリで、
アナログと HDZero（OSD 付き）、2 本のアンテナ、チャンネルパネル、手動チューニング、設定、測定値表示が使えます。

- **ネットのない飛行場で使うには:** 自宅で一度ページを開いておきます。以後はオフラインで読み込め、Chrome や Edge
  でアプリとしてインストールもできます（アドレスバーのインストールアイコン）。
- **キー操作:** `C` チャンネル一覧、`S` 統計、`F` 全画面、`Esc` 閉じる。映像の上にマウスを乗せると Tune、Stats、
  Settings が出ます。
- **HDZero には十分速いパソコン**と、40 MS/s で安定した USB 3 接続が必要です。追いつかない場合は映像がカクつき、
  測定値表示と画面の端にそう表示されます（フレーム落ち、"USB link unstable"）。アナログは 20 MS/s で受信するので、
  USB 接続の余裕は 2 倍あります。

- **Windows:** 最初に一度だけ、[Zadig](https://zadig.akeo.ie/) でアダプタのドライバを WinUSB に置き換えます
  （Options → List All Devices → アダプタ（例: USB ID が 2357 0115 の "802.11ac NIC"）→ WinUSB → Replace Driver）。
  ページの "First time on Windows?" で手順を案内します。まだ未検証なので、報告を歓迎します（`?debug` を付けてページを
  開き、Copy report を使ってください）。
- **Linux:** `rtw88_8822bu` ドライバがアダプタを掴まないようにし、自分のユーザーにアクセス権を与えます（udev ルール）。
- **macOS:** 設定は不要です。

### ポータブル版（インストール不要・オフライン）

[portable-latest](https://github.com/yanazoo/Wi-Fi_VRX/releases/tag/portable-latest) から `kepyur-portable.exe`（Windows。ARM の Windows は `kepyur-portable-arm64.exe`）を
ダウンロードし、ダブルクリックするだけで動きます。インストールもネット接続も要りません。USB メモリに入れて持ち運べます。

- Web 版の一式が exe の中に入っていて、パソコンの中だけ（`127.0.0.1:47851`）で配信し、Edge（Windows 10 / 11 に
  標準で入っています）または Chrome のアプリウィンドウで開きます。そのウィンドウを閉じると exe も終了します。
- 設定とアダプタの許可は exe の隣の `kepyur-data` フォルダに保存されます（書き込めない場所では、ユーザーの
  ローカルのアプリデータに保存）。
- Windows のドライバ設定（上の Zadig で WinUSB）は、この版でも最初に一度必要です。
- 署名のない exe なので、初回は SmartScreen が「Windows によって PC が保護されました」と出すことがあります
  （「詳細情報」→「実行」）。
- Linux 用（`kepyur-portable-linux`）と macOS（Apple シリコン）用（`kepyur-portable-macos`）もあります。
- main ブランチが更新されるたびに GitHub Actions が作り直します。

## 既知の問題

- **Quest:** 1〜4 分に 1 回ほど、アプリがアダプタを再起動する間、映像が約 2.5 秒止まります。頻度はヘッドセットと
  Wi-Fi アダプタの間の USB-C アダプタによって変わるので、別のものや、より短い経路を試してください。

## ビルドと技術的な説明

仕組み、ビルド方法、その裏付けとなる測定は [docs/DEVELOPMENT.md](docs/DEVELOPMENT.md)（英語）にあります。

アナログデコーダの弱電界対策とコムフィルタは、kepyur のフォークである [fpvDROID](https://github.com/Auburn/fpvDROID)
によるものです。その画像処理は [Play RX](https://github.com/scerstt/PlayRX) から来ています。

Kepyur は、アダプタの Wi-Fi チップをソフトウェア無線（SDR）に変える [wifi-sdr](https://github.com/snokvist/wifi-sdr)
と [devourer](https://github.com/OpenIPC/devourer) の上に成り立っています。

## ライセンス

GPL-2.0（wifi-sdr が GPL-2.0-only のため）: [LICENSE](LICENSE) を参照してください。他のプロジェクトから取り込んだ
フォントは、そのライセンスとともに [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) に記載しています。

Kepyur は独立したプロジェクトであり、HDZero、Divimath、TP-Link、Meta とは提携しておらず、これらの承認を受けたもの
でもありません。
