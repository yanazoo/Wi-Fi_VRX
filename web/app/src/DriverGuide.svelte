<script>
  // The adapter's one-time driver setup (Windows: WinUSB with Zadig; Linux: a udev rule; macOS: nothing)
  import Sheet from './widgets/Sheet.svelte';
  import { t, lang } from './lib/i18n.js';
  let { onback } = $props();
</script>

<Sheet title={t('Set up the adapter (once)')} {onback}>
  <div class="guide">
    {#if lang === 'ja'}
    <p>ブラウザが使える USB 機器は、Microsoft の汎用ドライバ <b>WinUSB</b> が割り当てられたものだけです。Windows は
    アダプタに Wi-Fi 用のドライバを割り当てるので、<b>Zadig</b> で一度だけ入れ替えてください:</p>
    <ol>
    <li>アダプタを挿し、<a href="https://zadig.akeo.ie/" target="_blank" rel="noopener">Zadig</a> をダウンロードします。</li>
    <li>Zadig を起動し、<b>Options → List All Devices</b> をオンにします。</li>
    <li>一覧からアダプタを選びます（T4U v3 は <b>802.11ac NIC</b> と表示されます）。USB ID が
    <b>2357 0115</b>（T4U v3）、<b>2357 012D</b>（T3U）、<b>2357 0138</b>（T3U Plus）、
    <b>2357 012E</b>（T3U Nano）、<b>0411 03D0</b>（Buffalo WI-U3-866DHP）のどれかであることを確認します。</li>
    <li>入れ替え先のドライバに <b>WinUSB</b> を選び、<b>Replace Driver</b>（または Install Driver）を押します。</li>
    <li>このページに戻って「<b>接続</b>」を押します。先にアダプタを使っている他のプログラムを閉じてください。</li>
    </ol>
    <p class="small dim">これ以降、このパソコンではアダプタを普通の Wi-Fi アダプタとしては使えなくなります。元に戻すには、
    デバイス マネージャーでデバイスを（ドライバごと）アンインストールしてから挿し直してください。他の Realtek アダプタでの
    同じ Zadig の手順は OpenIPC の
    <a href="https://docs.openipc.org/use-cases/fpv/net-cards/rtl8812au/" target="_blank" rel="noopener">アダプタの解説</a>
    にもあります。</p>
    <h3>Linux</h3>
    <p class="small">カーネルのドライバをアダプタから外し、自分のユーザーで開けるようにします:
    <code>sudo modprobe -r rtw88_8822bu</code>（または <code>rtw88_8822bu</code> をブラックリストに登録）と、次のような udev ルール
    <code>{'SUBSYSTEM=="usb", ATTR{idVendor}=="2357", ATTR{idProduct}=="0115|012d|0138|012e", MODE="0666"'}</code>
    （Buffalo WI-U3-866DHP は <code>{'ATTR{idVendor}=="0411", ATTR{idProduct}=="03d0"'}</code>）。</p>
    <h3>macOS</h3>
    <p class="small">設定は不要です。</p>
    {:else}
    <p>A browser can only use a USB device that has Microsoft's generic <b>WinUSB</b> driver. Windows gives the
    adapter its Wi-Fi driver, so swap it once with <b>Zadig</b>:</p>
    <ol>
    <li>Plug in the adapter and download <a href="https://zadig.akeo.ie/" target="_blank" rel="noopener">Zadig</a>.</li>
    <li>Run it and turn on <b>Options → List All Devices</b>.</li>
    <li>Pick the adapter from the list (the T4U v3 shows as <b>802.11ac NIC</b>). Check that the USB ID reads
    <b>2357 0115</b> (T4U v3), <b>2357 012D</b> (T3U), <b>2357 0138</b> (T3U Plus),
    <b>2357 012E</b> (T3U Nano) or <b>0411 03D0</b> (Buffalo WI-U3-866DHP).</li>
    <li>Choose <b>WinUSB</b> as the target driver and click <b>Replace Driver</b> (or Install Driver).</li>
    <li>Come back here and click <b>Connect</b>. Close other programs that use the adapter first.</li>
    </ol>
    <p class="small dim">After this the adapter no longer works as a normal Wi-Fi adapter on this PC. To undo it, open
    Device Manager, uninstall the device (with its driver) and replug it. OpenIPC's
    <a href="https://docs.openipc.org/use-cases/fpv/net-cards/rtl8812au/" target="_blank" rel="noopener">adapter notes</a>
    show the same Zadig steps for other Realtek adapters.</p>
    <h3>Linux</h3>
    <p class="small">Keep the kernel driver off the card and let your user open it:
    <code>sudo modprobe -r rtw88_8822bu</code> (or blacklist <code>rtw88_8822bu</code>), and a udev rule such as
    <code>{'SUBSYSTEM=="usb", ATTR{idVendor}=="2357", ATTR{idProduct}=="0115|012d|0138|012e", MODE="0666"'}</code>
    (Buffalo WI-U3-866DHP: <code>{'ATTR{idVendor}=="0411", ATTR{idProduct}=="03d0"'}</code>).</p>
    <h3>macOS</h3>
    <p class="small">Nothing to set up.</p>
    {/if}
  </div>
</Sheet>

<style>
  .guide { overflow-y: auto; padding: 12px 24px 24px; max-width: 760px; font: 400 15px/1.45 var(--sans); color: var(--text2); }
  .guide :global(b) { color: var(--text); font-weight: 600; }
  .guide :global(a) { color: var(--accent); }
  .guide :global(h3) { font: 600 16px var(--sans); color: var(--text); margin: 24px 0 6px; }
  .guide :global(code) { font: 400 13px var(--mono); color: var(--text); background: var(--raised); padding: 1px 5px; border-radius: 4px; overflow-wrap: anywhere; }
  .guide :global(.small) { font-size: 13px; }
  .guide :global(.dim) { color: var(--text3); }
  .guide :global(li) { margin: 4px 0; }
</style>
