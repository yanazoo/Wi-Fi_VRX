// The page's words in Japanese: t('English text') is its Japanese where the browser's language is Japanese (or
// ?lang=ja), else the English itself. {name} in a text is filled from vars. Under vitest always English, so the
// tests read the same anywhere.

const JA = {
  // StatusCard
  'Try again': 'もう一度',
  'Reload': '再読み込み',
  'Use Chrome or Edge': 'Chrome か Edge を使ってください',
  'kepyur needs Chrome or Edge on a computer: this browser cannot reach USB devices (WebUSB).':
    'kepyur はパソコンの Chrome か Edge で動きます。このブラウザは USB 機器（WebUSB）を扱えません。',
  'kepyur could not set itself up': 'kepyur の準備ができませんでした',
  'This browser would not let kepyur install its offline copy, which the receiver needs. Use a normal (not private) Chrome or Edge window with site data allowed, then reload.':
    '受信機に必要なオフライン用のコピーを、このブラウザが保存させてくれませんでした。サイトデータを許可した通常の（プライベートでない）Chrome か Edge のウィンドウで開き、再読み込みしてください。',
  'Getting kepyur ready…': 'kepyur を準備しています…',
  'The first visit saves kepyur on this computer, so it also works offline. This takes a few seconds.':
    '初回はこのパソコンに kepyur を保存するので、オフラインでも動きます。数秒かかります。',
  'Switching the adapter to USB 3…': 'アダプタを USB 3 に切り替えています…',
  'The adapter disconnects and reconnects once. Leave it plugged in.': 'アダプタが一度切断され、再接続されます。挿したままにしてください。',
  'Starting the radio…': '受信機を起動しています…',
  'Setting the adapter up as a 5.8 GHz video receiver.': 'アダプタを 5.8 GHz の映像受信機として設定しています。',
  'This adapter is USB 2 only': 'このアダプタは USB 2 専用です',
  "The Archer T3U Nano has a USB 2.0 plug, and video needs USB 3: it can't show video here. Use an Archer T4U v3, T3U or T3U Plus.":
    'Archer T3U Nano のインターフェースは USB 2.0 ですが、映像には USB 3 が必要なため、ここでは映像を表示できません。Archer T4U v3・T3U・T3U Plus を使ってください。',
  'The adapter is running at USB 2': 'アダプタが USB 2 で動いています',
  'Video needs USB 3. Plug the adapter into a USB 3 port (usually blue), not a hub or a USB 2 port, and replug it.':
    '映像には USB 3 が必要です。ハブや USB 2 のポートではなく USB 3 のポート（たいてい青色）に挿し直してください。',
  'Copied': 'コピーしました',
  'Copy details': '詳細をコピー',
  'Set up the driver (Windows)': 'ドライバを設定（Windows）',
  'Plug in the adapter': 'アダプタを挿してください',
  'Plug your TP-Link Archer T4U v3, T3U or T3U Plus into a USB 3 port, then click Connect.':
    'TP-Link Archer T4U v3・T3U・T3U Plus（または Buffalo WI-U3-866DHP）を USB 3 のポートに挿し、「接続」を押してください。',
  'Connect': '接続',
  'First time on Windows?': 'Windows で初めて使う場合',
  // app: errors
  'The receiver could not start': '受信機を起動できませんでした',
  'This browser could not run the receiver. Use a current Chrome or Edge.': 'このブラウザでは受信機を動かせません。最新の Chrome か Edge を使ってください。',
  'The receiver stopped': '受信機が止まりました',
  'The receiver in this page stopped responding. Try again, or reload the page.': 'このページの受信機が応答しなくなりました。もう一度試すか、ページを再読み込みしてください。',
  'Could not open the adapter': 'アダプタを開けませんでした',
  'Close other programs or tabs using it. On Windows, set up the driver first.': 'アダプタを使っている他のプログラムやタブを閉じてください。Windows では先にドライバを設定してください。',
  'The radio did not start': '受信機が起動しませんでした',
  'Unplug the adapter, plug it back in and try again.': 'アダプタを抜いて挿し直し、もう一度試してください。',
  'Could not connect': '接続できませんでした',
  'The adapter stopped': 'アダプタが止まりました',
  'Starting…': '開始しています…',
  // video: the status pill, the stutter tab, signal bars
  'Adapter unplugged': 'アダプタが抜かれました',
  'plug it back in': '挿し直してください',
  'Scanning…': 'スキャン中…',
  'step {a} of {b}': '{a} / {b}',
  'USB link unstable': 'USB 接続が不安定です',
  'Tuning': '選局中',
  'Searching': '探しています',
  'Signal lost': '信号が途切れました',
  'picture returns by itself': '映像は自動で戻ります',
  'No signal': '信号なし',
  'lost': '断',
  'STUTTER · frame held {ms} ms': 'カクつき · {ms} ms 停止',
  'Weak signal': '弱い信号', 'Fair signal': 'まずまずの信号', 'Good signal': '良い信号', 'Strong signal': '強い信号',
  '{w}, {l} of 4 bars': '{w}、4 本中 {l} 本',
  'Link status: {c}, FPS {f}, latency {l}': 'リンク状態: {c}、FPS {f}、遅延 {l}',
  // channel panel
  'Channels': 'チャンネル',
  'Settings': '設定',
  'Close channel list': 'チャンネル一覧を閉じる',
  'All': 'すべて', 'Analog': 'アナログ', 'HDZero': 'HDZero',
  'Scanning · {what}': 'スキャン中 · {what}',
  'listening on {ch}': '受信中: {ch}',
  'Stop': '停止',
  'Scan for': 'スキャン対象',
  'Scan': 'スキャン',
  'Rescan': '再スキャン',
  'Last used': '前回のチャンネル',
  'Nothing found': '見つかりませんでした',
  'Scan to find your video': 'スキャンして映像を探しましょう',
  'Is the drone powered, and its video transmitter on?': 'ドローンの電源と映像送信機（VTX）は入っていますか？',
  'Choose what to scan for, then Scan.': 'スキャン対象を選んで「スキャン」を押してください。',
  'Tune manually': '手動で選局',
  'Watching': '受信中',
  'Live': '受信可',
  'seen {n}s ago': '{n} 秒前に検出',
  '{n} found so far': '{n} 件見つかりました（スキャン中）',
  '{n} found': '{n} 件',
  // tune screen
  'Back': '戻る',
  'Video system': '映像方式',
  'Recent': '最近',
  ', tuned': '、選局中',
  ', not used by HDZero': '、HDZero では使わない',
  // controls
  'Tune': '選局',
  'Stats': '統計',
  'Stats, {s}': '統計、{s}',
  'on': 'オン', 'off': 'オフ',
  'Full screen (F)': '全画面（F）',
  'Exit full screen (F)': '全画面を終了（F）',
  'Full screen': '全画面',
  // settings
  'Video': '映像',
  'Link status': 'リンク状態',
  'About': 'このアプリについて',
  'Settings that cost CPU or add latency say so.': 'CPU を多く使う設定や遅延が増える設定には、その旨を表示しています。',
  'More CPU': 'CPU 増',
  'Colour filter': 'カラーフィルタ',
  'Fewer rainbow fringes on fine detail and OSD text. Uses more CPU.': '細かい模様や OSD の文字に出る虹色のにじみを減らします。CPU を多く使います。',
  'Diversity': 'ダイバーシティ',
  'Combine adds both antennas (A and B) together: the steadiest picture through fades, more CPU. Best receives on the better one alone: less CPU.':
    'Combine は 2 本のアンテナ（A と B）を合成します。フェードに最も強い映像になりますが、CPU を多く使います。Best は良い方のアンテナだけで受信します。CPU 負荷は少なめです。',
  'Combine': 'Combine', 'Best': 'Best',
  'HDZero mode': 'HDZero モード',
  'Auto follows the VTX (720p60, or a Nano 90\'s 720p / 540p90 / 540p60). Pick one if Auto does not lock.':
    'Auto は VTX に合わせます（720p60、または Nano 90 の 720p / 540p90 / 540p60）。Auto で映らないときはモードを選んでください。',
  'Decoding {m}': '復号中: {m}',
  ' (auto)': '（自動）',
  'If the readout shows dropped frames, turn these off first.': '測定値にフレーム落ちが出るときは、まずこれらをオフにしてください。',
  'Channel · frequency, signal A and B, FPS and latency.': 'チャンネル · 周波数、アンテナ A・B の信号、FPS、遅延。',
  'Show on video': '映像に表示',
  'Shown on the video view at all times.': '映像画面に常に表示します。',
  'Show link status on video': 'リンク状態を映像に表示',
  'Position': '位置',
  'Left and right sit in the black bars beside a 4:3 picture, stacked. Top and bottom run along the screen edge in one line.':
    '左・右は 4:3 映像の横の黒帯に縦に並べて表示します。上・下は画面の端に 1 行で表示します。',
  'Left': '左', 'Right': '右', 'Top': '上', 'Bottom': '下',
  'Version': 'バージョン',
  'Adapter': 'アダプタ',
  'Ready': '準備完了',
  'Developer tools': '開発者向けツール',
  'USB test': 'USB テスト',
  'Stops video': '映像が止まります',
  'Measures adapter throughput for bug reports. For developers.': '不具合報告用にアダプタの転送速度を測ります。開発者向けです。',
  'Run test': 'テスト実行',
  'Analog watch rate': 'アナログ受信のサンプルレート',
  'From the next watch. 20 MS/s is the default.': '次の受信から反映されます。既定は 20 MS/s です。',
  // driver guide
  'Set up the adapter (once)': 'アダプタの設定（初回のみ）',
};

function detect() {
  if (import.meta.env?.MODE === 'test') return 'en';
  try {
    const q = new URLSearchParams(globalThis.location?.search ?? '').get('lang');
    if (q === 'ja' || q === 'en') return q;
    const langs = globalThis.navigator?.languages ?? [globalThis.navigator?.language ?? 'en'];
    return /^ja\b/i.test(langs[0] ?? '') ? 'ja' : 'en'; // the browser's first language
  } catch {
    return 'en';
  }
}

export const lang = detect();
if (globalThis.document?.documentElement) globalThis.document.documentElement.lang = lang;

/** text in the page's language; {name} filled from vars */
export function t(text, vars) {
  const s = (lang === 'ja' && JA[text]) || text;
  return vars ? s.replace(/\{(\w+)\}/g, (m, k) => (k in vars ? String(vars[k]) : m)) : s;
}

export const _ja = JA; // the tests: every Japanese text keeps its English one's {names}
