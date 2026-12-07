// kepyur portable: the web version as one program, no install and no network. The built site (build/web/site) is
// inside it; it serves it at http://127.0.0.1:PORT with the cross-origin isolation headers the WebAssembly threads
// need (GitHub Pages gets them from the site's service worker instead), and opens it in Edge or Chrome as an app
// window with a profile of its own, beside the program. When that window closes, the program ends.
//
// The port is fixed: the browser keeps the adapter's WebUSB permission and the settings per origin, so the same
// port every time keeps them. A second start finds the first one serving and only opens another window.
//
//	scripts/build-portable.sh   (or: copy build/web/site to web/portable/site, then go build)
package main

import (
	"embed"
	"errors"
	"flag"
	"fmt"
	"io/fs"
	"net"
	"net/http"
	"os"
	"os/exec"
	"path"
	"path/filepath"
	"runtime"
	"strconv"
	"strings"
	"syscall"
	"time"
)

//go:embed all:site
var siteFS embed.FS

const (
	port  = 47851
	hello = "/__kepyur_portable" // answered by a running copy: a second start reuses it
)

var types = map[string]string{
	".html": "text/html; charset=utf-8", ".js": "text/javascript; charset=utf-8", ".mjs": "text/javascript; charset=utf-8",
	".wasm": "application/wasm", ".css": "text/css; charset=utf-8", ".svg": "image/svg+xml", ".png": "image/png",
	".json": "application/json", ".webmanifest": "application/manifest+json", ".ttf": "font/ttf", ".woff2": "font/woff2",
	".bmp": "image/bmp", ".ico": "image/x-icon", ".txt": "text/plain; charset=utf-8",
}

func handler(site fs.FS) http.Handler {
	return http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		h := w.Header()
		h.Set("Cross-Origin-Opener-Policy", "same-origin")
		h.Set("Cross-Origin-Embedder-Policy", "require-corp")
		h.Set("Cross-Origin-Resource-Policy", "same-origin")
		h.Set("Cache-Control", "no-store")
		if r.URL.Path == hello {
			fmt.Fprint(w, "kepyur")
			return
		}
		p := strings.TrimPrefix(path.Clean("/"+r.URL.Path), "/")
		if p == "" || strings.HasSuffix(r.URL.Path, "/") {
			p = path.Join(p, "index.html")
		}
		// No service worker here: the headers come from this server, and a worker's cache would outlive this
		// program's build. Its registration script is left empty, and the worker itself is not served.
		switch p {
		case "sw-register.js":
			h.Set("Content-Type", "text/javascript; charset=utf-8")
			fmt.Fprint(w, "// kepyur portable: no service worker (this program sends the headers)\n")
			return
		case "sw.js":
			http.NotFound(w, r)
			return
		}
		b, err := fs.ReadFile(site, p)
		if err != nil {
			http.NotFound(w, r)
			return
		}
		if t, ok := types[strings.ToLower(path.Ext(p))]; ok {
			h.Set("Content-Type", t)
		} else {
			h.Set("Content-Type", "application/octet-stream")
		}
		w.Write(b)
	})
}

// A copy of this program already serving on the port?
func running(addr string) bool {
	c := http.Client{Timeout: time.Second}
	r, err := c.Get("http://" + addr + hello)
	if err != nil {
		return false
	}
	defer r.Body.Close()
	return r.StatusCode == http.StatusOK
}

// Edge (in every Windows 10 / 11) or Chrome: both have WebUSB. Other browsers do not.
func browsers() []string {
	var c []string
	switch runtime.GOOS {
	case "windows":
		for _, env := range []string{"ProgramFiles(x86)", "ProgramFiles", "LocalAppData"} {
			if d := os.Getenv(env); d != "" {
				c = append(c, filepath.Join(d, `Microsoft\Edge\Application\msedge.exe`), filepath.Join(d, `Google\Chrome\Application\chrome.exe`))
			}
		}
	case "darwin":
		c = append(c, "/Applications/Microsoft Edge.app/Contents/MacOS/Microsoft Edge", "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome")
	default:
		for _, n := range []string{"microsoft-edge", "google-chrome", "google-chrome-stable", "chromium", "chromium-browser"} {
			if p, err := exec.LookPath(n); err == nil {
				c = append(c, p)
			}
		}
	}
	var found []string
	for _, p := range c {
		if st, err := os.Stat(p); err == nil && !st.IsDir() {
			found = append(found, p)
		}
	}
	return found
}

// The browser profile: beside the program (a USB stick carries it along), else the user's local app data
func profileDir() string {
	if exe, err := os.Executable(); err == nil {
		d := filepath.Join(filepath.Dir(exe), "kepyur-data")
		if os.MkdirAll(d, 0o755) == nil {
			if f, err := os.CreateTemp(d, "w"); err == nil {
				f.Close()
				os.Remove(f.Name())
				return d
			}
		}
	}
	base, err := os.UserCacheDir()
	if err != nil {
		base = os.TempDir()
	}
	d := filepath.Join(base, "kepyur-portable")
	os.MkdirAll(d, 0o755)
	return d
}

// Opens url in an app window; returns the browser's process to wait on, or nil when only the system's default
// browser could be asked (then nothing tells when it is closed).
func open(url string) *exec.Cmd {
	if b := browsers(); len(b) > 0 {
		cmd := exec.Command(b[0], "--app="+url, "--user-data-dir="+profileDir(), "--no-first-run", "--no-default-browser-check",
			"--window-size=1280,800")
		if err := cmd.Start(); err == nil {
			return cmd
		}
	}
	switch runtime.GOOS {
	case "windows":
		exec.Command("rundll32", "url.dll,FileProtocolHandler", url).Start()
	case "darwin":
		exec.Command("open", url).Start()
	default:
		exec.Command("xdg-open", url).Start()
	}
	return nil
}

func main() {
	noBrowser := flag.Bool("no-browser", false, "serve only (open the address yourself)")
	flag.Parse()

	site, err := fs.Sub(siteFS, "site")
	if err != nil {
		fmt.Println("kepyur: the site is missing from this build")
		os.Exit(1)
	}
	if _, err := fs.Stat(site, "index.html"); err != nil {
		fmt.Println("kepyur: this build has no site in it (build it with scripts/build-portable.sh)")
		os.Exit(1)
	}

	addr := fmt.Sprintf("127.0.0.1:%d", port)
	url := "http://" + addr + "/"
	if running(addr) {
		fmt.Println("kepyur は起動中です。ウィンドウを開きます / kepyur is already running: opening a window")
		if !*noBrowser {
			open(url)
		}
		return
	}
	ln, err := net.Listen("tcp", addr)
	if err != nil {
		// the port is someone else's: another one (the adapter's permission and the settings will not carry over)
		ln, err = net.Listen("tcp", "127.0.0.1:0")
		if err != nil {
			fmt.Println("kepyur: cannot listen:", err)
			waitKey()
			os.Exit(1)
		}
		url = "http://" + ln.Addr().String() + "/"
		fmt.Printf("ポート %d が使用中のため別のポートを使います（設定とアダプタの許可は引き継がれません）\n", port)
	}
	srv := &http.Server{Handler: handler(site), ReadHeaderTimeout: 10 * time.Second}
	go func() {
		if err := srv.Serve(ln); err != nil && !errors.Is(err, http.ErrServerClosed) {
			fmt.Println("kepyur:", err)
		}
	}()

	fmt.Println("kepyur portable:", url)
	if *noBrowser {
		fmt.Println("このアドレスを Edge か Chrome で開いてください。終了は Ctrl+C / Open it in Edge or Chrome; Ctrl+C ends.")
		select {}
	}
	cmd := open(url)
	if cmd == nil {
		fmt.Println("Edge / Chrome が見つからないため既定のブラウザで開きました。WebUSB が使えるのは Edge と Chrome だけです。")
		fmt.Println("終了するにはこのウィンドウを閉じてください / Close this window to quit.")
		select {}
	}
	fmt.Println("映像ウィンドウを閉じると終了します / Closing the kepyur window ends this program.")
	cmd.Wait()
	// a browser already running with this profile hands the window over and its starter exits at once: keep
	// serving while a window may still use it
	for running(addr) && profileInUse() {
		time.Sleep(2 * time.Second)
	}
}

// The profile's lock is held while a browser window of it is open (Chromium: "lockfile" on Windows,
// "SingletonLock" elsewhere).
func profileInUse() bool {
	d := profileDir()
	if runtime.GOOS == "windows" {
		f := filepath.Join(d, "lockfile")
		if _, err := os.Stat(f); err != nil {
			return false
		}
		// held open by the browser: it cannot be removed while in use
		return os.Remove(f) != nil
	}
	// a link to "host-pid": left behind when the browser crashed or was killed, so the process must still live
	l, err := os.Readlink(filepath.Join(d, "SingletonLock"))
	if err != nil {
		return false
	}
	pid, err := strconv.Atoi(l[strings.LastIndex(l, "-")+1:])
	if err != nil {
		return true
	}
	pr, err := os.FindProcess(pid)
	return err == nil && pr.Signal(syscall.Signal(0)) == nil
}

func waitKey() {
	fmt.Println("Enter で閉じます / Press Enter to close.")
	var b [1]byte
	os.Stdin.Read(b[:])
}
