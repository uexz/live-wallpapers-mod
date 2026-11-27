// ==WindhawkMod==
// @id              live-video-wallpaper
// @name            Live Video Wallpaper
// @description     Use local videos or HTML pages as your Windows desktop wallpaper, with hardware-accelerated playback, playlists, a classic/modern picker, and configurable hotkeys.
// @version         1.9.3
// @author          uexz
// @github          https://github.com/uexz
// @license         MIT
// @include         explorer.exe
// @compilerOptions -lgdi32 -lshlwapi -lshell32 -lcomdlg32 -ldwmapi -lmfplat -lmfuuid -luuid -ld3d11 -ldxgi -lole32 -loleaut32 -lpsapi -lwtsapi32 -ladvapi32 -lcomctl32 -luxtheme -lmsimg32 -lgdiplus -lshcore -ld2d1 -ldwrite
// ==/WindhawkMod==
// ==WindhawkModReadme==
/*
# Live Video Wallpaper

Use local videos or HTML pages as your Windows desktop wallpaper. The mod runs
inside Explorer through Windhawk and uses Direct3D 11 and Windows Media
Foundation for video playback.

## Features

- **Video playback:** Hardware-accelerated rendering through Direct3D 11 and
  Windows Media Foundation. Supported files depend on the media codecs
  available on your Windows installation.
- **Scaling:** Fill, Cover and Fit modes, with support for wide and square
  displays.
- **Multiple monitors:** Span one video across the desktop or show the same
  video on each monitor.
- **Wallpaper picker:** Browse supported video and HTML files with thumbnails,
  folder navigation, filename search and configurable appearance.
- **Playlists:** Browse a wallpaper folder with next, previous and random
  shortcuts, optionally including subfolders. Automatic switching is optional.
- **Audio controls:** Mute and adjust video volume.
- **Battery saving:** Pause playback, reduce the frame rate or keep normal
  playback while running on battery.
- **Visibility handling:** Reduce wallpaper work when the desktop is covered or
  the wallpaper is hidden.
- **Recovery:** Attempts to recover from Direct3D device loss and playback
  stalls.
- **Explorer integration:** Optionally add a per-user `Set as wallpaper`
  command for supported video and HTML files.
- **HTML / web wallpapers:** Display a local HTML file or an `https://` page
  using the Microsoft Edge WebView2 Runtime.
- **Mouse forwarding:** Optionally forward mouse movement, scrolling and
  clicks to an interactive HTML wallpaper. The low-level hook passes the
  original input on to Windows.
- **Configurable hotkeys:** Change or disable shortcuts in the Windhawk
  settings.


## Requirements

- Windows 10 or later.
- [Windhawk](https://windhawk.net/).
- Microsoft Edge WebView2 Runtime for HTML / web wallpapers. Video playback
  does not require WebView.


## HTML / Web Wallpapers

Set **Web page / HTML wallpaper** to an `https://` address or the full path of
a local `.html` file. HTML files in the wallpaper folder can also be selected
 from the picker and playlist.

WebView2 is initialized only when an HTML wallpaper is selected. The mod
releases its WebView2 controller when switching back to video. Web content can
run scripts and make network requests as allowed by the page and WebView2; only
use pages you trust. The WebView2 runtime is a separate component and may use
its own browser processes.

Mouse movement, scrolling and clicks can be forwarded separately through the
corresponding settings. The hook observes input and calls the next hook, so it
does not intentionally consume the original mouse events.

If WebView2 cannot start, check that the WebView2 Runtime is installed and that
the loader path points to a valid `WebView2Loader.dll`. Video wallpapers remain
available even if HTML support is unavailable.

## Wallpaper Picker

Press `Ctrl+Shift+G` to open or close the picker. Select a thumbnail with the
mouse, or use the arrow keys and Enter / Space. Use the mouse wheel to change
pages. The breadcrumb lets you choose another folder, and typing filters by
filename. Escape clears the search before closing the picker.

Video thumbnails are provided by the Windows shell. HTML files and formats
without a shell thumbnail use their file icon. Picker theme, background and
position options are available in the Windhawk settings.

The picker UI design is based on *Simple Wallpaper Switcher* by HHeitlager:
https://github.com/hheitlager/windhawk-mods/tree/simple-wallpaper-switcher-v0.1.3

## Controls & Hotkeys

Hotkeys can be changed or disabled in the Windhawk settings. Leave a setting
empty to disable that action.

Syntax: modifier(s) + key, for example `Ctrl+Shift+G` or `Win+Alt+Left`.
Supported modifiers are `Ctrl`, `Alt`, `Shift` and `Win`. Supported keys include
letters, numbers, function keys, navigation keys, common editing keys, keypad
keys and the media keys listed by the settings parser.

| Default | Action |
| --- | --- |
| `Ctrl+Shift+G` | Open / close the wallpaper picker. |
| `Ctrl+Shift+O` | Choose the wallpaper folder used by the picker and playlist. |
| `Ctrl+Shift+Right` | Next wallpaper in the folder. |
| `Ctrl+Shift+Left` | Previous wallpaper in the folder. |
| `Ctrl+Shift+R` | Random wallpaper from the folder. |
| `Ctrl+Shift+P` | Pause / resume playback. |
| `Ctrl+Shift+B` | Restart the current video. |
| `Ctrl+Shift+H` | Hide / show the wallpaper. |
| `Ctrl+Shift+M` | Mute / unmute audio. |
| `Ctrl+Shift+Up` | Increase volume. |
| `Ctrl+Shift+Down` | Decrease volume. |

If another application already owns a shortcut, registration may fail.

## Credits

- **AKS HAY** — Main code design, based on [Live Video Wallpaper](https://github.com/sysakshay/wh-live-wallpaper).
- **HHeitlager** — Wallpaper picker UI design, based on [Simple Wallpaper Switcher](https://github.com/hheitlager/windhawk-mods/tree/simple-wallpaper-switcher-v0.1.3) (MIT).

Licensed under the MIT License.
*/
// ==/WindhawkModReadme==

// clang-format off
// ==WindhawkModSettings==
/*
- pickerUi: modern
  $name: Wallpaper picker UI
  $description: Choose between the Classic and Modern picker UI. Both use the existing video/HTML wallpaper engine. On Windows 10, some legacy picker glyphs may render as boxes.
  $options:
    - classic: Classic
    - modern: Modern

- videoPath: ""
  $name: Local video path
  $description: Full path to a local video file. Leave empty to use the wallpaper directory playlist. Press Ctrl+Shift+G to open the wallpaper picker.

- fitMode: fit
  $name: Fit mode
  $description: How to scale the video within the chosen display layout
  $options:
    - fill: Fill / Stretch (stretch both horizontally & vertically to fill screen)
    - cover: Cover / Zoom (zoom and crop edges to fill screen without distortion)
    - fit: Fit (letterbox with aspect ratio preserved and black borders)

- videoTransitionMs: "0"
  $name: Video transition duration
  $description: Duration of the selected Fast Wallpaper Changer transition between video wallpapers.
  $options:
    - "0": Disabled
    - "350": Quick (350 ms)
    - "650": Smooth (650 ms)
    - "1000": Slow (1 second)

- videoTransition: circle
  $name: Video transition
  $description: Wallpaper Change transition used when switching between videos.
  $options:
    - fade: Fade
    - circle: Circle
    - slide: Slide
    - zoom: Zoom
    - ink: Ink
    - slash: Slash
    - whip: Whip
    - glitch: Glitch
    - warp: Warp
    - burn: Burn
    - freeze: Freeze
    - dust: Dust

- displayLayout: clone
  $name: Display layout
  $description: Span one video across all screens, or show the same video on each screen.
  $options:
    - span: Span all screens (one continuous video)
    - clone: Same video on each screen

- batteryMode: drop
  $name: Battery saving mode
  $description: What to do when running on laptop battery power
  $options:
    - pause: Pause video (maximum battery life)
    - drop: Drop to 15 FPS (reduced power consumption)
    - normal: Play normally (ignore battery status)

- targetFps: "30"
  $name: Target frame rate (FPS)
  $description: Max frame rate to render wallpaper at. Set to monitor to sync with display refresh rate.
  $options:
    - monitor: Monitor refresh rate (V-Sync)
    - "60": 60 FPS
    - "30": 30 FPS
    - "15": 15 FPS

- audioMuted: false
  $name: Mute audio output
  $description: Whether to mute any audio track embedded in the MP4 file.

- audioVolume: "50"
  $name: Audio volume
  $description: Volume percentage for unmuted audio playback.
  $options:
    - "100": 100% (Maximum)
    - "90": 90%
    - "80": 80%
    - "70": 70%
    - "60": 60%
    - "50": 50%
    - "40": 40%
    - "30": 30%
    - "20": 20%
    - "10": 10%
    - "0": Muted (0%)

- occlusionInterval: normal
  $name: Occlusion check interval
  $description: Polling frequency for desktop occlusion safety-net (fast=100ms, normal=250ms, relaxed=500ms).
  $options:
    - fast: Fast (100 ms)
    - normal: Normal (250 ms)
    - relaxed: Battery Saver / Relaxed (500 ms)

- wallpaperDirectory: ""
  $name: Wallpaper directory (playlist)
  $description: Optional folder containing video wallpapers. Leave the Local video path above empty to play files from this folder and scroll through them with the next/previous/random hotkeys.

- includeSubfolders: false
  $name: Include subfolders in the playlist
  $description: Also pick up videos from subfolders of the wallpaper directory.

- autoCycleMinutes: "0"
  $name: Auto-advance interval (minutes)
  $description: Automatically switch to the next wallpaper in the folder after this many minutes. 0 disables auto-advance.
  $options:
    - "0": Disabled
    - "1": Every minute
    - "5": Every 5 minutes
    - "10": Every 10 minutes
    - "15": Every 15 minutes
    - "30": Every 30 minutes
    - "60": Every hour

- showOnStartup: true
  $name: Show wallpaper on startup
  $description: When enabled, the wallpaper is visible and playing as soon as the mod starts. When disabled, it starts hidden and paused until you press the hide/show hotkey.

- enableContextMenu: false
  $name: Enable context menu key
  $description: Adds a 'Set as wallpaper' item to the Explorer right-click menu of supported wallpaper files (.mp4, .m4v, .mov, .wmv, .webm, .html, .htm).

- webPage: ""
  $name: Web page / HTML wallpaper
  $description: URL (https://...) or full path to a local .html file.

- forwardMouse: true
  $name: Send mouse input to HTML wallpapers
  $description: Forward mouse movement and scrolling to interactive HTML wallpapers. Only active while an HTML wallpaper is visible; video wallpapers are not affected.

- forwardClicks: true
  $name: Send mouse clicks to HTML wallpapers
  $description: forward mouse buttons to interactive HTML wallpapers. The hook never consumes input.

- htmlHidesIcons: true
  $name: Hide desktop icons while an HTML wallpaper is active

- toastBgColor: "#111827"
  $name: Notification background color
  $description: Hex color (RRGGBB) of the wallpaper hide/show notification's panel.

- toastTextColor: "#F8FAFC"
  $name: Notification text color
  $description: Hex color (RRGGBB) of the notification's main line ("Wallpaper shown/hidden"). The small hint line is a dimmed blend of this color into the background.

- toastAccentColor: "#60A5FA"
  $name: Notification accent color
  $description: Hex color (RRGGBB) of the notification's border.

- toastOpacity: 94
  $name: Notification opacity
  $description: Overall opacity of the notification panel in percent (15-100).

- toastHoldMs: 1600
  $name: Notification hold time
  $description: How long (milliseconds) the notification stays fully visible before fading out.

- Appearance:
  - Theme: system
    $name: Picker theme
    $description: Use Windows colors or a shared theme palette.
    $options:
      - system: Windows / System
      - monochrome: Monochrome
      - catppuccin: Catppuccin Mocha
      - catppuccin-latte: Catppuccin Latte
      - emberveil: Emberveil
      - emberveil-midnight: Emberveil Midnight
      - emberveil-daybreak: Emberveil Daybreak
      - emerald: Emerald
      - dracula: Dracula
      - dracula-light: Dracula Light
      - nord: Nord
      - nord-light: Nord Light
      - gruvbox: Gruvbox Dark
      - gruvbox-light: Gruvbox Light
      - tokyo-night: Tokyo Night
      - tokyo-night-day: Tokyo Night Day
      - solarized-dark: Solarized Dark
      - solarized-light: Solarized Light
      - rose-pine: Rosé Pine
      - everforest: Everforest
      - synthwave-84: SynthWave '84
      - flexoki: Flexoki
      - kanagawa: Kanagawa
      - ayu: Ayu
      - one-dark: One Dark
  - AutomaticTheme: false
    $name: Automatic light/dark picker theme
    $description: Switch matching theme variants when Windows changes between light and dark mode.
  - BackgroundMaterial: solid
    $name: Picker background material
    $description: Choose a solid, blurred, or acrylic window background. Blur and Acrylic fall back to Solid if Windows composition is unavailable.
    $options:
      - solid: Solid
      - blur: Blur
      - acrylic: Acrylic

- Picker:
  - Position: center
    $name: Picker position
    $description: Choose where the picker opens within the monitor's usable area.
    $options:
      - top-left: Top left
      - top-center: Top center
      - top-right: Top right
      - middle-left: Middle left
      - center: Center
      - middle-right: Middle right
      - bottom-left: Bottom left
      - bottom-center: Bottom center
      - bottom-right: Bottom right
  - OffsetX: 0
    $name: Picker horizontal offset
    $description: Move the picker left or right from its anchor position, in pixels. Positive values move right.
  - OffsetY: 0
    $name: Picker vertical offset
    $description: Move the picker up or down from its anchor position, in pixels. Positive values move down.

- webview2LoaderPath: ""
  $name: override the default WebView2Loader.dll path
  $description: Only needed if HTML wallpapers fail to start.

- hotkeyPickFile: "Ctrl+Shift+G"
  $name: Open wallpaper picker
  $description: Opens or closes the thumbnail picker for videos and .html wallpapers. Key combination like Ctrl+Shift+G (see the readme for all supported key names). Leave empty to disable.
- hotkeyPickFolder: "Ctrl+Shift+O"
  $name: Choose wallpaper folder
  $description: Opens the picker and asks for the wallpaper folder -- every video in the folder becomes a playlist entry.
- hotkeyNextWallpaper: "Ctrl+Shift+Right"
  $name: Next wallpaper in folder
- hotkeyPrevWallpaper: "Ctrl+Shift+Left"
  $name: Previous wallpaper in folder
- hotkeyRandomWallpaper: "Ctrl+Shift+R"
  $name: Random wallpaper in folder
- hotkeyPauseResume: "Ctrl+Shift+P"
  $name: Pause / resume
- hotkeyRestart: "Ctrl+Shift+B"
  $name: Restart video from the beginning
- hotkeyHideShow: "Ctrl+Shift+H"
  $name: Hide / show wallpaper
- hotkeyMute: "Ctrl+Shift+M"
  $name: Mute / unmute audio
- hotkeyVolumeUp: "Ctrl+Shift+Up"
  $name: Volume up
- hotkeyVolumeDown: "Ctrl+Shift+Down"
  $name: Volume down
*/
// ==/WindhawkModSettings==
// clang-format on


// ============================================================================
// Global / System Includes
// ============================================================================
#include <algorithm>
#include <atomic>
#include <windows.h>
#include <windowsx.h>
#include <commdlg.h>
#include <d2d1.h>
#include <d3d11.h>
#include <dwrite.h>
#include <dwmapi.h>
#include <dxgi1_2.h>
#include <dxgi1_4.h>
#include <mfapi.h>
#include <mferror.h>
#include <mfmediaengine.h>
#include <wincodec.h>
#include <psapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <stdio.h>
#include <string>
#include <vector>
#include <cstdlib>
#include <cwctype>
#include <wrl/client.h>
#include <shellapi.h>
#include <wtsapi32.h>
#include <propidl.h>
#include <gdiplus.h>
#include <commctrl.h>
#include <uxtheme.h>
#include <shobjidl.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include <cmath>
#include <cstdint>
#include <memory>
#include <random>

// ============================================================================
// Project Headers
// ============================================================================
// ============================================================================
// PerformanceProfiler.h
// Professional-Grade Runtime Profiling & Diagnostics System for Windhawk Mods
// ============================================================================
//
// This module provides comprehensive CPU, GPU, VRAM, RAM, and Frame Timing
// diagnostics modeled after built-in developer profiling systems in Unity,
// Unreal Engine, and Chrome Tracing.
//
// CRITICAL DESIGN GUARANTEES:
// 1. Zero Runtime Overhead when Disabled (Mode 0): Every profiling entry point
//    is guarded by an inline relaxed atomic branch check. When disabled, section
//    timers, QPC queries, and memory inspections do not execute.
// 2. Pure Instrumentation: Does not alter rendering logic, architecture, or
//    playback timing.
// 3. Native Windows APIs Only: Uses QueryPerformanceCounter, GetProcessTimes,
//    GetThreadTimes, K32GetProcessMemoryInfo, and DXGI memory queries.
// 4. Thread-Safe & Allocation-Free During Rendering: Uses static circular ring
//    buffers and lock-free atomic counters to eliminate heap churn.
// ============================================================================

// #pragma once (header guard handled by build engine)


// ---------------------------------------------------------------------------
// Minimal COM smart pointer (kept dependency-free rather than relying on
// <wrl/client.h>, which isn't reliably available in this MinGW toolchain).
// ---------------------------------------------------------------------------
template <typename T> struct ComPtr {
  T *ptr = nullptr;
  ComPtr() = default;
  ComPtr(T *p) : ptr(p) {
    if (ptr)
      ptr->AddRef();
  }
  ComPtr(const ComPtr &other) {
    ptr = other.ptr;
    if (ptr)
      ptr->AddRef();
  }
  ComPtr(ComPtr &&other) noexcept : ptr(other.ptr) { other.ptr = nullptr; }
  ComPtr &operator=(T *p) {
    if (ptr != p) {
      Reset();
      ptr = p;
      if (ptr)
        ptr->AddRef();
    }
    return *this;
  }
  ComPtr &operator=(const ComPtr &other) {
    if (this != &other) {
      Reset();
      ptr = other.ptr;
      if (ptr)
        ptr->AddRef();
    }
    return *this;
  }
  ComPtr &operator=(ComPtr &&other) noexcept {
    if (this != &other) {
      Reset();
      ptr = other.ptr;
      other.ptr = nullptr;
    }
    return *this;
  }
  ~ComPtr() { Reset(); }
  void Reset() {
    if (ptr) {
      ptr->Release();
      ptr = nullptr;
    }
  }
  T **operator&() {
    // Prevent leaks: release any existing object before handing out the
    // raw pointer for a COM creation call to overwrite.
    Reset();
    return &ptr;
  }
  T *operator->() const { return ptr; }
  T *Get() const { return ptr; }
  operator T *() const { return ptr; }
};

// ----------------------------------------------------------------------------
// Profiler Operating Modes
// ----------------------------------------------------------------------------
enum class ProfilerMode {
  Disabled = 0,          // Absolutely zero overhead (single relaxed branch check)
  Overlay = 1,           // Live on-screen statistics and bottleneck analysis
  OverlayAndLogging = 2  // Live overlay plus detailed 5-second periodic logs
};

// ----------------------------------------------------------------------------
// Rolling Ring Buffer (History & Histogram Calculation)
// Fixed-capacity circular buffer avoiding dynamic allocations during rendering.
// ----------------------------------------------------------------------------
template <size_t Capacity> class RollingHistory {
public:
  float values[Capacity] = {};
  size_t count = 0;
  size_t head = 0;

  void Record(float v) {
    values[head] = v;
    head = (head + 1) % Capacity;
    if (count < Capacity) {
      count++;
    }
  }

  void Reset() {
    count = 0;
    head = 0;
  }

  float GetAverage() const {
    if (count == 0)
      return 0.0f;
    double sum = 0.0;
    for (size_t i = 0; i < count; ++i) {
      sum += values[i];
    }
    return static_cast<float>(sum / count);
  }

  float GetMin() const {
    if (count == 0)
      return 0.0f;
    float m = values[0];
    for (size_t i = 1; i < count; ++i) {
      if (values[i] < m)
        m = values[i];
    }
    return m;
  }

  float GetMax() const {
    if (count == 0)
      return 0.0f;
    float m = values[0];
    for (size_t i = 1; i < count; ++i) {
      if (values[i] > m)
        m = values[i];
    }
    return m;
  }

  // Computes statistical percentile (0.0 to 1.0, e.g. 0.95 for 95th percentile).
  // Computes statistical percentile (0.0 to 1.0, e.g. 0.95 for 95th percentile).
  // Uses a stack-allocated buffer when count > 0 to avoid heap allocations.
  float GetPercentile(float p) const {
    if (count == 0)
      return 0.0f;
    if (count == 1)
      return values[0];

    float temp[Capacity];
    for (size_t i = 0; i < count; ++i) {
      temp[i] = values[i];
    }
    size_t idx = static_cast<size_t>(p * (count - 1));
    if (idx >= count)
      idx = count - 1;
    std::nth_element(temp, temp + idx, temp + count);
    return temp[idx];
  }

  // Computes two statistical percentiles in a single sorting pass to avoid
  // duplicate sorting overhead when querying both P95 and P99 simultaneously.
  void GetSortedPercentiles(float p1, float p2, float &out1, float &out2) const {
    if (count == 0) {
      out1 = 0.0f;
      out2 = 0.0f;
      return;
    }
    if (count == 1) {
      out1 = values[0];
      out2 = values[0];
      return;
    }

    float temp[Capacity];
    for (size_t i = 0; i < count; ++i) {
      temp[i] = values[i];
    }
    std::sort(temp, temp + count);
    size_t idx1 = static_cast<size_t>(p1 * (count - 1));
    if (idx1 >= count)
      idx1 = count - 1;
    size_t idx2 = static_cast<size_t>(p2 * (count - 1));
    if (idx2 >= count)
      idx2 = count - 1;
    out1 = temp[idx1];
    out2 = temp[idx2];
  }
};

// ----------------------------------------------------------------------------
// Section Timer for Code Brackets
// Tracks high-precision execution metrics across individual code sections.
// ----------------------------------------------------------------------------
struct SectionTimer {
  LONGLONG totalTicks = 0;
  LONGLONG lastTicks = 0;
  LONGLONG minTicks = LLONG_MAX;
  LONGLONG maxTicks = 0;
  UINT64 callCount = 0;

  void RecordTicks(LONGLONG ticks) {
    totalTicks += ticks;
    lastTicks = ticks;
    if (ticks < minTicks)
      minTicks = ticks;
    if (ticks > maxTicks)
      maxTicks = ticks;
    callCount++;
  }

  void Reset() {
    totalTicks = 0;
    lastTicks = 0;
    minTicks = LLONG_MAX;
    maxTicks = 0;
    callCount = 0;
  }
};

// ----------------------------------------------------------------------------
// Frame Breakdown Record
// Captures exact timing split for each individual rendered frame.
// ----------------------------------------------------------------------------
struct FrameRecord {
  DWORD frameNumber = 0;
  float totalFrameTimeMs = 0.0f;
  float decodeMs = 0.0f;
  float transferMs = 0.0f;
  float gpuCopyMs = 0.0f;
  float presentMs = 0.0f;
  float occlusionMs = 0.0f;
  float windowEnumMs = 0.0f;
  float batteryMs = 0.0f;
  float miscMs = 0.0f;
};

// ----------------------------------------------------------------------------
// Comprehensive Diagnostic State Structs
// ----------------------------------------------------------------------------

struct CPUStats {
  float explorerProcessPct = 0.0f;
  float wallpaperThreadPct = 0.0f;
  float averagePct = 0.0f;
  float peakPct = 0.0f;
  float minPct = 0.0f;
  float pct5s = 0.0f;
  float pct60s = 0.0f;
};

struct GPUStats {
  float engineUtilizationPct = 0.0f;
  float decodePct = 0.0f;
  float processingPct = 0.0f;
  float copyPct = 0.0f;
  UINT64 dedicatedVRAMBytes = 0;
  UINT64 sharedGPUBytes = 0;
  UINT64 committedBytes = 0;
  float frameTimeMs = 0.0f;
  float presentLatencyMs = 0.0f;
  bool idle = false;
  bool saturated = false;
  bool decodeLimited = false;
  bool presentationLimited = false;
};

struct MemoryStats {
  UINT64 workingSetBytes = 0;
  UINT64 privateBytes = 0;
  UINT64 commitSizeBytes = 0;
  UINT64 pagedPoolBytes = 0;
  UINT64 nonPagedPoolBytes = 0;
  UINT64 peakWorkingSetBytes = 0;
  UINT64 peakCommitBytes = 0;
  float allocationRateKbps = 0.0f;
  bool continuousGrowthWarning = false;
};

struct VideoStats {
  int width = 0;
  int height = 0;
  float fps = 0.0f;
  wchar_t codec[32] = L"Unknown";
  float playbackSpeed = 1.0f;
  UINT64 framesDecoded = 0;
  UINT64 framesRendered = 0;
  UINT64 framesDropped = 0;
  UINT64 decodeFailures = 0;
  UINT64 transferFailures = 0;
};

struct RenderingStats {
  float targetFPS = 60.0f;
  float actualFPS = 0.0f;
  float averageFPS = 0.0f;
  float minFPS = 0.0f;
  float maxFPS = 0.0f;
  float avgFrameTimeMs = 0.0f;
  float worstFrameTimeMs = 0.0f;
  float bestFrameTimeMs = 0.0f;
  float p99FrameTimeMs = 0.0f;
  float p95FrameTimeMs = 0.0f;
  float frameJitterMs = 0.0f;
  UINT64 missedFrames = 0;
  UINT64 skippedFrames = 0;
  UINT64 successfulPresent = 0;
  UINT64 failedPresent = 0;
  UINT64 successfulTransfer = 0;
  UINT64 failedTransfer = 0;
  float tickRate = 0.0f;
  float cpuRenderTimeMs = 0.0f;
};

struct DeviceHealth {
  UINT32 dxgiDeviceLostCount = 0;
  UINT32 dxgiResetCount = 0;
  UINT32 mfErrorCount = 0;
  UINT32 recoveryCount = 0;
  UINT32 reloadCount = 0;
  UINT32 swapChainRecreationCount = 0;
  UINT32 resizeCount = 0;
  UINT32 powerStateChangeCount = 0;
  UINT32 displayChangeCount = 0;
  UINT32 videoReloadCount = 0;
};

struct WindowsState {
  int batteryPct = -1; // -1 if on desktop / no battery
  bool isCharging = true;
  bool fullscreenPauseActive = false;
  bool batteryPauseActive = false;
  bool sessionPauseActive = false;
  bool wallpaperHidden = false;
  int refreshRate = 60;
  int screenWidth = 0;
  int screenHeight = 0;
  int virtualDesktopWidth = 0;
  int virtualDesktopHeight = 0;
  int numMonitors = 1;
};

struct ResourceStats {
  UINT32 textures = 0;
  UINT32 swapChains = 0;
  UINT32 mediaEngines = 0;
  UINT32 videoSurfaces = 0;
  UINT32 liveComObjects = 0;
};

// ----------------------------------------------------------------------------
// Static Profiler Engine API
// ----------------------------------------------------------------------------
class Profiler {
public:
  static void Initialize(ID3D11Device *device, IDXGISwapChain *swapChain);
  static void Shutdown();

  static inline ProfilerMode GetMode() {
    return g_mode.load(std::memory_order_relaxed);
  }
  static void SetMode(ProfilerMode mode);
  static void CycleMode();

  static inline bool IsEnabled() {
    return GetMode() != ProfilerMode::Disabled;
  }

  // --------------------------------------------------------------------------
  // Frame & Bracket Timing Gates (Inline & Zero-Overhead when Disabled)
  // --------------------------------------------------------------------------
  static inline void BeginFrame(DWORD frameNumber) {
    if (!IsEnabled())
      return;
    BeginFrameImpl(frameNumber);
  }

  static inline void RecordTickCall() {
    if (!IsEnabled())
      return;
    RecordTickCallImpl();
  }

  static inline void EndFrame() {
    if (!IsEnabled())
      return;
    EndFrameImpl();
  }

  static inline void BeginSection(const char *name) {
    if (!IsEnabled())
      return;
    BeginSectionImpl(name);
  }

  static inline void EndSection(const char *name) {
    if (!IsEnabled())
      return;
    EndSectionImpl(name);
  }

  // --------------------------------------------------------------------------
  // Event & Metric Recording API
  // --------------------------------------------------------------------------
  static inline void RecordPresent(HRESULT hr, double durationMs) {
    if (!IsEnabled())
      return;
    RecordPresentImpl(hr, durationMs);
  }

  static inline void RecordTransfer(HRESULT hr, double durationMs) {
    if (!IsEnabled())
      return;
    RecordTransferImpl(hr, durationMs);
  }

  static inline void RecordEvent(const wchar_t *eventName) {
    if (!IsEnabled())
      return;
    RecordEventImpl(eventName);
  }

  static inline void RecordVideoMetadata(int w, int h, const wchar_t *codecStr,
                                         float fps) {
    if (!IsEnabled())
      return;
    RecordVideoMetadataImpl(w, h, codecStr, fps);
  }

  static inline void UpdateWindowsState(bool fullscreenPaused,
                                        bool batteryPaused, bool sessionPaused,
                                        bool hidden, bool onBattery) {
    if (!IsEnabled())
      return;
    UpdateWindowsStateImpl(fullscreenPaused, batteryPaused, sessionPaused, hidden, onBattery);
  }

  static inline void UpdateResourceStats(int textures, int swapChains,
                                         int mediaEngines, int videoSurfaces,
                                         int liveComObjects) {
    if (!IsEnabled())
      return;
    UpdateResourceStatsImpl(textures, swapChains, mediaEngines, videoSurfaces,
                            liveComObjects);
  }

  // --------------------------------------------------------------------------
  // Diagnostics Rendering & Output
  // --------------------------------------------------------------------------
  static void DrawOverlay(HWND hwnd, ID3D11Texture2D *targetTexture);
  static void LogStatistics(bool force = false);

private:
  static std::atomic<ProfilerMode> g_mode;

  static void BeginFrameImpl(DWORD frameNumber);
  static void EndFrameImpl();
  static void BeginSectionImpl(const char *name);
  static void EndSectionImpl(const char *name);
  static void RecordPresentImpl(HRESULT hr, double durationMs);
  static void RecordTransferImpl(HRESULT hr, double durationMs);
  static void RecordEventImpl(const wchar_t *eventName);
  static void RecordVideoMetadataImpl(int w, int h, const wchar_t *codecStr,
                                      float fps);
  static void UpdateWindowsStateImpl(bool fullscreenPaused, bool batteryPaused,
                                     bool sessionPaused, bool hidden, bool onBattery);
  static void UpdateResourceStatsImpl(int textures, int swapChains,
                                      int mediaEngines, int videoSurfaces,
                                      int liveComObjects);
  static void RecordCPU();
  static void RecordMemory();
  static void RecordTickCallImpl();
};
// ============================================================================
// CPP Implementations
// ============================================================================
// ============================================================================
// PerformanceProfiler.cpp
// Professional-Grade Runtime Profiling & Diagnostics System for Windhawk Mods
// ============================================================================
//
// Implements high-precision QPC timing, circular ring buffer statistics,
// psapi process memory queries, DXGI VRAM tracking, bottleneck detection,
// periodic 5-second logging, and live on-screen overlay rendering.
// ============================================================================

// [Deduplicated] #include "PerformanceProfiler.h" (already included)

// ----------------------------------------------------------------------------
// Static Profiler State
// ----------------------------------------------------------------------------
std::atomic<ProfilerMode> Profiler::g_mode{ProfilerMode::Disabled};

namespace {
LARGE_INTEGER s_qpcFreq = {};
double s_ticksPerMs = 1.0;

// Rolling histories
RollingHistory<60> s_history60;
RollingHistory<300> s_history300;

// Named section timers
struct SectionEntry {
  const char *rawPtr;
  char name[64];
  SectionTimer timer;
};
SectionEntry s_sections[16] = {};
int s_numSections = 0;

// Section call stack (supports up to 8 nested BeginSection/EndSection levels)
struct SectionStackItem {
  SectionTimer *timer;
  LONGLONG startTicks;
};
SectionStackItem s_sectionStack[8] = {};
int s_stackDepth = 0;

// Frame timing state
LONGLONG s_frameStartTicks = 0;
DWORD s_currentFrameNum = 0;
LONGLONG s_lastLogTicks = 0;
LONGLONG s_lastCPUCheckTicks = 0;
LONGLONG s_lastTickRateWindowTicks = 0;
UINT32 s_tickCallCountInWindow = 0;
LONGLONG s_lastFramePresentTicks = 0;

// CPU utilization tracking
ULONGLONG s_lastProcessTime = 0;
ULONGLONG s_lastThreadTime = 0;
int s_numProcessors = 1;

// Global diagnostic structures
CPUStats s_cpuStats = {};
GPUStats s_gpuStats = {};
MemoryStats s_memStats = {};
VideoStats s_videoStats = {};
RenderingStats s_renderStats = {};
DeviceHealth s_deviceHealth = {};
WindowsState s_winState = {};
ResourceStats s_resourceStats = {};

// DXGI adapter reference for VRAM queries
[[clang::no_destroy]] ComPtr<IDXGIAdapter3> s_dxgiAdapter3;

// Cached D3D11 device and offscreen texture for overlay rendering when backbuffer is flip-model
[[clang::no_destroy]] ComPtr<ID3D11Device> s_d3dDevice;
[[clang::no_destroy]] ComPtr<ID3D11DeviceContext> s_d3dContext;
[[clang::no_destroy]] ComPtr<ID3D11Texture2D> s_overlayTexture;

// Cached overlay lines and font handle for GDI/DXGI rendering
struct OverlayCache {
  struct Line {
    wchar_t text[128];
    COLORREF color;
  } lines[36];
  int numLines = 0;
  LONGLONG lastUpdateTicks = 0;
  HFONT hFont = nullptr;

  ~OverlayCache() {
    if (hFont) {
      DeleteObject(hFont);
      hFont = nullptr;
    }
  }
};
OverlayCache s_overlayCache;

// Helper to retrieve or register a section by name without allocations
SectionTimer *GetOrRegisterSection(const char *name) {
  for (int i = 0; i < s_numSections; ++i) {
    if (s_sections[i].rawPtr == name || strcmp(s_sections[i].name, name) == 0) {
      return &s_sections[i].timer;
    }
  }
  if (s_numSections < 16) {
    int idx = s_numSections++;
    s_sections[idx].rawPtr = name;
    strncpy(s_sections[idx].name, name, sizeof(s_sections[idx].name) - 1);
    s_sections[idx].name[sizeof(s_sections[idx].name) - 1] = '\0';
    s_sections[idx].timer.Reset();
    return &s_sections[idx].timer;
  }
  return nullptr;
}

// Converts FILETIME pair (kernel + user) to 100ns units
ULONGLONG FileTimeToULL(const FILETIME &ftKernel, const FILETIME &ftUser) {
  ULARGE_INTEGER uKernel, uUser;
  uKernel.LowPart = ftKernel.dwLowDateTime;
  uKernel.HighPart = ftKernel.dwHighDateTime;
  uUser.LowPart = ftUser.dwLowDateTime;
  uUser.HighPart = ftUser.dwHighDateTime;
  return uKernel.QuadPart + uUser.QuadPart;
}
} // namespace

// ----------------------------------------------------------------------------
// Initialization & Shutdown
// ----------------------------------------------------------------------------
void Profiler::Initialize(ID3D11Device *device, IDXGISwapChain *swapChain) {
  QueryPerformanceFrequency(&s_qpcFreq);
  if (s_qpcFreq.QuadPart > 0) {
    s_ticksPerMs = static_cast<double>(s_qpcFreq.QuadPart) / 1000.0;
  }

  SYSTEM_INFO sysInfo = {};
  GetSystemInfo(&sysInfo);
  s_numProcessors =
      sysInfo.dwNumberOfProcessors > 0 ? sysInfo.dwNumberOfProcessors : 1;

  s_history60.Reset();
  s_history300.Reset();
  s_numSections = 0;
  s_stackDepth = 0;
  s_frameStartTicks = 0;

  s_d3dDevice.Reset();
  s_d3dContext.Reset();
  s_overlayTexture.Reset();
  if (device) {
    s_d3dDevice = device;
    device->GetImmediateContext(&s_d3dContext);
  }

  // Attempt to acquire IDXGIAdapter3 for video memory queries
  s_dxgiAdapter3.Reset();
  if (device) {
    ComPtr<IDXGIDevice> dxgiDevice;
    if (SUCCEEDED(
            device->QueryInterface(__uuidof(IDXGIDevice), (void **)&dxgiDevice))) {
      ComPtr<IDXGIAdapter> dxgiAdapter;
      if (SUCCEEDED(dxgiDevice->GetAdapter(&dxgiAdapter))) {
        dxgiAdapter->QueryInterface(__uuidof(IDXGIAdapter3),
                                    (void **)&s_dxgiAdapter3);
      }
    }
  }

  LARGE_INTEGER now;
  QueryPerformanceCounter(&now);
  s_lastLogTicks = now.QuadPart;
  s_lastCPUCheckTicks = now.QuadPart;

  FILETIME ftCreation, ftExit, ftKernel, ftUser;
  if (GetProcessTimes(GetCurrentProcess(), &ftCreation, &ftExit, &ftKernel,
                      &ftUser)) {
    s_lastProcessTime = FileTimeToULL(ftKernel, ftUser);
  }
  if (GetThreadTimes(GetCurrentThread(), &ftCreation, &ftExit, &ftKernel,
                     &ftUser)) {
    s_lastThreadTime = FileTimeToULL(ftKernel, ftUser);
  }

  Wh_Log(L"PerformanceProfiler: Initialized (Frequency: %lld Hz, Processors: "
         L"%d, VRAM Query Supported: %d)",
         s_qpcFreq.QuadPart, s_numProcessors,
         s_dxgiAdapter3.Get() != nullptr ? 1 : 0);
}

void Profiler::Shutdown() {
  if (s_overlayCache.hFont) {
    DeleteObject(s_overlayCache.hFont);
    s_overlayCache.hFont = nullptr;
  }
  s_dxgiAdapter3.Reset();
  s_d3dDevice.Reset();
  s_d3dContext.Reset();
  s_overlayTexture.Reset();
  s_history60.Reset();
  s_history300.Reset();
  Wh_Log(L"PerformanceProfiler: Shutdown complete");
}

void Profiler::SetMode(ProfilerMode mode) {
  ProfilerMode old = g_mode.exchange(mode, std::memory_order_relaxed);
  if (old != mode) {
    const wchar_t *statusStr = (mode == ProfilerMode::Disabled) ? L"OFF" : L"ON";
    Wh_Log(L"PerformanceProfiler: Toggled %s", statusStr);
  }
}

void Profiler::CycleMode() {
  static ULONGLONG s_lastCycleTick = 0;
  ULONGLONG now = GetTickCount64();
  if (now - s_lastCycleTick < 250) {
    return;
  }
  s_lastCycleTick = now;

  ProfilerMode current = GetMode();
  ProfilerMode next = (current == ProfilerMode::Disabled) ? ProfilerMode::Overlay : ProfilerMode::Disabled;
  SetMode(next);
}

// ----------------------------------------------------------------------------
// Frame & Section Bracket Implementations
// ----------------------------------------------------------------------------
void Profiler::RecordTickCallImpl() {
  LARGE_INTEGER now;
  QueryPerformanceCounter(&now);
  if (s_lastTickRateWindowTicks == 0) {
    s_lastTickRateWindowTicks = now.QuadPart;
  }
  s_tickCallCountInWindow++;
  LONGLONG elapsed = now.QuadPart - s_lastTickRateWindowTicks;
  if (elapsed >= s_qpcFreq.QuadPart) {
    s_renderStats.tickRate =
        static_cast<float>(s_tickCallCountInWindow) * static_cast<float>(s_qpcFreq.QuadPart) / static_cast<float>(elapsed);
    s_tickCallCountInWindow = 0;
    s_lastTickRateWindowTicks = now.QuadPart;
  }
}

void Profiler::BeginFrameImpl(DWORD frameNumber) {
  LARGE_INTEGER now;
  QueryPerformanceCounter(&now);
  s_frameStartTicks = now.QuadPart;
  s_currentFrameNum = frameNumber;
  s_stackDepth = 0; // Reset stack safety guard

  // Update CPU & Memory statistics periodically (~every 100 ms)
  if (s_frameStartTicks - s_lastCPUCheckTicks >=
      static_cast<LONGLONG>(s_qpcFreq.QuadPart * 0.1)) {
    RecordCPU();
    RecordMemory();
    s_lastCPUCheckTicks = s_frameStartTicks;
  }
}

void Profiler::EndFrameImpl() {
  LARGE_INTEGER now;
  QueryPerformanceCounter(&now);
  LONGLONG deltaTicks = now.QuadPart - s_frameStartTicks;
  float cpuRenderTimeMs = static_cast<float>(deltaTicks / s_ticksPerMs);
  s_renderStats.cpuRenderTimeMs = cpuRenderTimeMs;

  // Detect bottlenecks based on CPU render block time and section timers
  SectionTimer *presentTimer = GetOrRegisterSection("Present");
  SectionTimer *transferTimer = GetOrRegisterSection("TransferVideoFrame");
  SectionTimer *tickTimer = GetOrRegisterSection("OnVideoStreamTick");

  float presentMs = presentTimer ? (float)(presentTimer->lastTicks / s_ticksPerMs) : 0.0f;
  float transferMs = transferTimer ? (float)(transferTimer->lastTicks / s_ticksPerMs) : 0.0f;
  float decodeMs = tickTimer ? (float)(tickTimer->lastTicks / s_ticksPerMs) : 0.0f;

  s_gpuStats.idle = (cpuRenderTimeMs < 16.0f && presentMs < 2.0f && transferMs < 1.0f);
  s_gpuStats.decodeLimited = (decodeMs > 5.0f || transferMs > 4.0f);
  s_gpuStats.presentationLimited = (presentMs > 10.0f);
  s_gpuStats.saturated = (cpuRenderTimeMs >= 16.67f && !s_gpuStats.decodeLimited &&
                          !s_gpuStats.presentationLimited);

  // Periodic 5-second logging trigger
  if (GetMode() == ProfilerMode::OverlayAndLogging &&
      now.QuadPart - s_lastLogTicks >=
          static_cast<LONGLONG>(s_qpcFreq.QuadPart * 5)) {
    LogStatistics(false);
    s_lastLogTicks = now.QuadPart;
  }
}

void Profiler::BeginSectionImpl(const char *name) {
  if (s_stackDepth >= 8)
    return;
  SectionTimer *timer = GetOrRegisterSection(name);
  if (!timer)
    return;

  LARGE_INTEGER now;
  QueryPerformanceCounter(&now);
  s_sectionStack[s_stackDepth].timer = timer;
  s_sectionStack[s_stackDepth].startTicks = now.QuadPart;
  s_stackDepth++;
}

void Profiler::EndSectionImpl(const char *name) {
  if (s_stackDepth <= 0)
    return;
  LARGE_INTEGER now;
  QueryPerformanceCounter(&now);

  s_stackDepth--;
  SectionStackItem &item = s_sectionStack[s_stackDepth];
  LONGLONG elapsed = now.QuadPart - item.startTicks;
  if (item.timer) {
    item.timer->RecordTicks(elapsed);
  }
}

// ----------------------------------------------------------------------------
// Recording Helpers
// ----------------------------------------------------------------------------
void Profiler::RecordPresentImpl(HRESULT hr, double durationMs) {
  if (SUCCEEDED(hr)) {
    s_renderStats.successfulPresent++;

    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    if (s_lastFramePresentTicks != 0 && now.QuadPart > s_lastFramePresentTicks) {
      LONGLONG deltaTicks = now.QuadPart - s_lastFramePresentTicks;
      float frameIntervalMs = static_cast<float>(deltaTicks / s_ticksPerMs);
      s_history60.Record(frameIntervalMs);
      s_history300.Record(frameIntervalMs);

      if (frameIntervalMs > 0.0f) {
        s_renderStats.actualFPS = 1000.0f / frameIntervalMs;
      }
      if (frameIntervalMs > 16.67f) {
        s_renderStats.missedFrames++;
      }
    }
    s_lastFramePresentTicks = now.QuadPart;

    s_renderStats.avgFrameTimeMs = s_history60.GetAverage();
    if (s_renderStats.avgFrameTimeMs > 0.0f) {
      s_renderStats.averageFPS = 1000.0f / s_renderStats.avgFrameTimeMs;
    } else {
      s_renderStats.averageFPS = 0.0f;
    }
    s_renderStats.worstFrameTimeMs = s_history60.GetMax();
    s_renderStats.bestFrameTimeMs = s_history60.GetMin();
    s_history60.GetSortedPercentiles(0.95f, 0.99f, s_renderStats.p95FrameTimeMs,
                                     s_renderStats.p99FrameTimeMs);
  } else {
    s_renderStats.failedPresent++;
    if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET) {
      s_deviceHealth.dxgiDeviceLostCount++;
    }
  }
  s_gpuStats.presentLatencyMs = static_cast<float>(durationMs);
}

void Profiler::RecordTransferImpl(HRESULT hr, double durationMs) {
  if (SUCCEEDED(hr)) {
    s_renderStats.successfulTransfer++;
  } else {
    s_renderStats.failedTransfer++;
  }
}

void Profiler::RecordEventImpl(const wchar_t *eventName) {
  if (wcscmp(eventName, L"DeviceLost") == 0) {
    s_deviceHealth.dxgiDeviceLostCount++;
  } else if (wcscmp(eventName, L"DeviceReset") == 0) {
    s_deviceHealth.dxgiResetCount++;
  } else if (wcscmp(eventName, L"Recover") == 0) {
    s_deviceHealth.recoveryCount++;
  } else if (wcscmp(eventName, L"Reload") == 0) {
    s_deviceHealth.reloadCount++;
  } else if (wcscmp(eventName, L"Resize") == 0) {
    s_deviceHealth.resizeCount++;
  } else if (wcscmp(eventName, L"DisplayChange") == 0) {
    s_deviceHealth.displayChangeCount++;
  } else if (wcscmp(eventName, L"MFError") == 0) {
    s_deviceHealth.mfErrorCount++;
  }
}

void Profiler::RecordVideoMetadataImpl(int w, int h, const wchar_t *codecStr,
                                       float fps) {
  s_videoStats.width = w;
  s_videoStats.height = h;
  s_videoStats.fps = fps;
  if (codecStr) {
    wcsncpy(s_videoStats.codec, codecStr,
            sizeof(s_videoStats.codec) / sizeof(wchar_t) - 1);
    s_videoStats.codec[sizeof(s_videoStats.codec) / sizeof(wchar_t) - 1] = L'\0';
  }
}

void Profiler::UpdateWindowsStateImpl(bool fullscreenPaused,
                                      bool batteryPaused, bool sessionPaused,
                                      bool hidden, bool onBattery) {
  s_winState.fullscreenPauseActive = fullscreenPaused;
  s_winState.batteryPauseActive = batteryPaused;
  s_winState.sessionPauseActive = sessionPaused;
  s_winState.wallpaperHidden = hidden;
  s_winState.batteryPct = onBattery ? 0 : -1; // Only the power source is tracked.
}

void Profiler::UpdateResourceStatsImpl(int textures, int swapChains,
                                       int mediaEngines, int videoSurfaces,
                                       int liveComObjects) {
  s_resourceStats.textures = textures;
  s_resourceStats.swapChains = swapChains;
  s_resourceStats.mediaEngines = mediaEngines;
  s_resourceStats.videoSurfaces = videoSurfaces;
  s_resourceStats.liveComObjects = liveComObjects;
}

// ----------------------------------------------------------------------------
// Internal System Metrics Collection
// ----------------------------------------------------------------------------
void Profiler::RecordCPU() {
  LARGE_INTEGER now;
  QueryPerformanceCounter(&now);
  double deltaWallSec =
      static_cast<double>(now.QuadPart - s_lastCPUCheckTicks) /
      static_cast<double>(s_qpcFreq.QuadPart);
  if (deltaWallSec <= 0.0)
    return;

  FILETIME ftCreation, ftExit, ftKernel, ftUser;
  if (GetProcessTimes(GetCurrentProcess(), &ftCreation, &ftExit, &ftKernel,
                      &ftUser)) {
    ULONGLONG curProcTime = FileTimeToULL(ftKernel, ftUser);
    ULONGLONG deltaProcTicks = curProcTime - s_lastProcessTime;
    s_lastProcessTime = curProcTime;

    // Convert 100ns units (deltaProcTicks * 1e-7) to seconds and divide by wall time
    double procSec = static_cast<double>(deltaProcTicks) * 1e-7;
    s_cpuStats.explorerProcessPct =
        static_cast<float>((procSec / deltaWallSec) / s_numProcessors * 100.0);
  }

  if (GetThreadTimes(GetCurrentThread(), &ftCreation, &ftExit, &ftKernel,
                     &ftUser)) {
    ULONGLONG curThreadTime = FileTimeToULL(ftKernel, ftUser);
    ULONGLONG deltaThreadTicks = curThreadTime - s_lastThreadTime;
    s_lastThreadTime = curThreadTime;

    double threadSec = static_cast<double>(deltaThreadTicks) * 1e-7;
    s_cpuStats.wallpaperThreadPct =
        static_cast<float>((threadSec / deltaWallSec) * 100.0);
  }

  // Update rolling averages
  s_cpuStats.averagePct = (s_cpuStats.averagePct * 0.9f) +
                          (s_cpuStats.explorerProcessPct * 0.1f);
  if (s_cpuStats.explorerProcessPct > s_cpuStats.peakPct) {
    s_cpuStats.peakPct = s_cpuStats.explorerProcessPct;
  }
}

void Profiler::RecordMemory() {
  PROCESS_MEMORY_COUNTERS pmc = {};
  if (K32GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc))) {
    UINT64 prevWorkingSet = s_memStats.workingSetBytes;
    s_memStats.workingSetBytes = pmc.WorkingSetSize;
    s_memStats.commitSizeBytes = pmc.PagefileUsage;
    s_memStats.peakWorkingSetBytes = pmc.PeakWorkingSetSize;
    s_memStats.peakCommitBytes = pmc.PeakPagefileUsage;

    if (pmc.WorkingSetSize > prevWorkingSet + 1024 * 1024) {
      s_memStats.continuousGrowthWarning = true;
    } else if (pmc.WorkingSetSize <= prevWorkingSet) {
      s_memStats.continuousGrowthWarning = false;
    }
  }

  if (s_dxgiAdapter3.Get()) {
    DXGI_QUERY_VIDEO_MEMORY_INFO localMem = {};
    if (SUCCEEDED(s_dxgiAdapter3->QueryVideoMemoryInfo(
            0, DXGI_MEMORY_SEGMENT_GROUP_LOCAL, &localMem))) {
      s_gpuStats.dedicatedVRAMBytes = localMem.CurrentUsage;
    }
    DXGI_QUERY_VIDEO_MEMORY_INFO nonLocalMem = {};
    if (SUCCEEDED(s_dxgiAdapter3->QueryVideoMemoryInfo(
            0, DXGI_MEMORY_SEGMENT_GROUP_NON_LOCAL, &nonLocalMem))) {
      s_gpuStats.sharedGPUBytes = nonLocalMem.CurrentUsage;
    }
  }
}

// ----------------------------------------------------------------------------
// Overlay Rendering & Logging
// ----------------------------------------------------------------------------
void Profiler::DrawOverlay(HWND hwnd, ID3D11Texture2D *targetTexture) {
  if (!IsEnabled())
    return;

  LARGE_INTEGER now;
  QueryPerformanceCounter(&now);
  if (s_overlayCache.lastUpdateTicks == 0 ||
      (now.QuadPart - s_overlayCache.lastUpdateTicks) >=
          static_cast<LONGLONG>(s_qpcFreq.QuadPart * 0.35)) {
    s_overlayCache.numLines = 0;
    auto AddLine = [&](const wchar_t *text, COLORREF clr) {
      if (s_overlayCache.numLines < 36) {
        wcsncpy(s_overlayCache.lines[s_overlayCache.numLines].text, text, 127);
        s_overlayCache.lines[s_overlayCache.numLines].text[127] = L'\0';
        s_overlayCache.lines[s_overlayCache.numLines].color = clr;
        s_overlayCache.numLines++;
      }
    };

    COLORREF clrHeader = RGB(140, 215, 255); // Cyan
    COLORREF clrText = RGB(220, 220, 220);   // White/Silver
    COLORREF clrGood = RGB(80, 255, 80);     // Green
    COLORREF clrWarn = RGB(255, 220, 50);    // Yellow
    COLORREF clrCrit = RGB(255, 80, 80);     // Red

    SectionTimer *presentTimer = GetOrRegisterSection("Present");
    SectionTimer *transferTimer = GetOrRegisterSection("TransferVideoFrame");
    SectionTimer *decodeTimer = GetOrRegisterSection("OnVideoStreamTick");
    SectionTimer *occlusionTimer = GetOrRegisterSection("OcclusionCheck");

    float presentMs = presentTimer ? (float)(presentTimer->lastTicks / s_ticksPerMs) : 0.0f;
    float transferMs = transferTimer ? (float)(transferTimer->lastTicks / s_ticksPerMs) : 0.0f;
    float decodeMs = decodeTimer ? (float)(decodeTimer->lastTicks / s_ticksPerMs) : 0.0f;
    float occlusionMs = occlusionTimer ? (float)(occlusionTimer->lastTicks / s_ticksPerMs) : 0.0f;

    wchar_t lBuf[128];
    AddLine(L"=== LIVE WALLPAPER PROFILER ===", clrHeader);
    AddLine(L"", clrText);

    AddLine(L"Performance", clrHeader);
    AddLine(L"---------------------------------------------", clrHeader);
    const wchar_t *fpsTag = (s_renderStats.actualFPS >= 28.0f)
                                ? L"[OK Good]"
                                : ((s_renderStats.actualFPS >= 20.0f) ? L"[WARN Warn]" : L"[CRIT Crit]");
    COLORREF fpsClr = (s_renderStats.actualFPS >= 28.0f)
                          ? clrGood
                          : ((s_renderStats.actualFPS >= 20.0f) ? clrWarn : clrCrit);
    _snwprintf(lBuf, 127, L"FPS:         %.2f (Avg: %.1f | Ticks: %.1f Hz) %s",
               s_renderStats.actualFPS, s_renderStats.averageFPS, s_renderStats.tickRate, fpsTag);
    AddLine(lBuf, fpsClr);

    const wchar_t *ftTag = (s_renderStats.avgFrameTimeMs <= 18.0f)
                               ? L"[OK Good]"
                               : ((s_renderStats.avgFrameTimeMs <= 33.0f) ? L"[WARN Warn]" : L"[CRIT Crit]");
    COLORREF ftClr = (s_renderStats.avgFrameTimeMs <= 18.0f)
                         ? clrGood
                         : ((s_renderStats.avgFrameTimeMs <= 33.0f) ? clrWarn : clrCrit);
    _snwprintf(lBuf, 127, L"Frame Time:  %.2f ms (P95: %.1f ms, P99: %.1f ms) %s",
               s_renderStats.avgFrameTimeMs, s_renderStats.p95FrameTimeMs, s_renderStats.p99FrameTimeMs, ftTag);
    AddLine(lBuf, ftClr);

    const wchar_t *crTag = (s_renderStats.cpuRenderTimeMs <= 8.0f)
                               ? L"[OK Good]"
                               : ((s_renderStats.cpuRenderTimeMs <= 15.0f) ? L"[WARN Warn]" : L"[CRIT Crit]");
    COLORREF crClr = (s_renderStats.cpuRenderTimeMs <= 8.0f)
                         ? clrGood
                         : ((s_renderStats.cpuRenderTimeMs <= 15.0f) ? clrWarn : clrCrit);
    _snwprintf(lBuf, 127, L"CPU Render:  %.2f ms %s", s_renderStats.cpuRenderTimeMs, crTag);
    AddLine(lBuf, crClr);

    const wchar_t *cpuTag = (s_cpuStats.explorerProcessPct <= 3.0f)
                                ? L"[OK Good]"
                                : ((s_cpuStats.explorerProcessPct <= 6.0f) ? L"[WARN Warn]" : L"[CRIT Crit]");
    COLORREF cpuClr = (s_cpuStats.explorerProcessPct <= 3.0f)
                          ? clrGood
                          : ((s_cpuStats.explorerProcessPct <= 6.0f) ? clrWarn : clrCrit);
    _snwprintf(lBuf, 127, L"CPU Process: %.2f %% (Thread: %.2f %%) %s",
               s_cpuStats.explorerProcessPct, s_cpuStats.wallpaperThreadPct, cpuTag);
    AddLine(lBuf, cpuClr);
    AddLine(L"", clrText);

    AddLine(L"Memory", clrHeader);
    AddLine(L"---------------------------------------------", clrHeader);
    _snwprintf(lBuf, 127, L"VRAM Ded/Sh: %llu MB / %llu MB",
               s_gpuStats.dedicatedVRAMBytes / (1024 * 1024),
               s_gpuStats.sharedGPUBytes / (1024 * 1024));
    AddLine(lBuf, clrText);

    UINT64 wsMB = s_memStats.workingSetBytes / (1024 * 1024);
    const wchar_t *memTag = (wsMB <= 150) ? L"[OK Good]" : ((wsMB <= 300) ? L"[WARN Warn]" : L"[CRIT Crit]");
    COLORREF memClr = (wsMB <= 150) ? clrGood : ((wsMB <= 300) ? clrWarn : clrCrit);
    _snwprintf(lBuf, 127, L"Working Set: %llu MB (Commit: %llu MB) %s", wsMB,
               s_memStats.commitSizeBytes / (1024 * 1024), memTag);
    AddLine(lBuf, memClr);
    AddLine(L"", clrText);

    AddLine(L"Pipeline", clrHeader);
    AddLine(L"---------------------------------------------", clrHeader);
    _snwprintf(lBuf, 127, L"Decode:      %.2f ms | Transfer: %.2f ms", decodeMs, transferMs);
    AddLine(lBuf, clrText);
    _snwprintf(lBuf, 127, L"Present:     %.2f ms | Occlusion: %.2f ms", presentMs, occlusionMs);
    AddLine(lBuf, clrText);
    AddLine(L"", clrText);

    AddLine(L"Status & Bottleneck", clrHeader);
    AddLine(L"---------------------------------------------", clrHeader);
    const wchar_t *pauseReason = L"No";
    if (s_winState.sessionPauseActive) {
      pauseReason = L"Yes (Locked/RDP)";
    } else if (s_winState.fullscreenPauseActive) {
      pauseReason = L"Yes (Occluded)";
    } else if (s_winState.batteryPauseActive) {
      pauseReason = L"Yes (Battery)";
    }
    _snwprintf(lBuf, 127, L"Paused:      %s (Power: %s)",
               pauseReason,
               s_winState.batteryPct < 0 ? L"AC" : L"Battery");
    AddLine(lBuf, clrText);
    _snwprintf(lBuf, 127, L"Video:       %dx%d (%s)", s_videoStats.width,
               s_videoStats.height, s_videoStats.codec);
    AddLine(lBuf, clrText);
    _snwprintf(lBuf, 127, L"Recoveries:  %u | Reloads: %u | Dropped: %llu",
               s_deviceHealth.recoveryCount, s_deviceHealth.reloadCount, s_renderStats.missedFrames);
    AddLine(lBuf, clrText);

    const wchar_t *boundStr = L"YES Decode | NO CPU | NO GPU (Optimal / 60 FPS Sync)";
    COLORREF boundClr = clrGood;
    if (decodeMs > 5.0f || transferMs > 4.0f) {
      boundStr = L"YES Decode (Waiting on MF) | NO CPU | NO GPU";
      boundClr = clrWarn;
    } else if (presentMs > 10.0f) {
      boundStr = L"NO Decode | NO CPU | YES GPU (Present Blocked by DWM)";
      boundClr = clrWarn;
    } else if (s_renderStats.cpuRenderTimeMs > 15.0f) {
      boundStr = L"NO Decode | YES CPU | NO GPU";
      boundClr = clrWarn;
    }
    _snwprintf(lBuf, 127, L"Bound By:    %s", boundStr);
    AddLine(lBuf, boundClr);
    AddLine(L"", clrText);

    AddLine(L"Resources & Lifetime", clrHeader);
    AddLine(L"---------------------------------------------", clrHeader);
    _snwprintf(lBuf, 127, L"Tracked textures: %u | Swapchains: %u",
               s_resourceStats.textures, s_resourceStats.swapChains);
    AddLine(lBuf, clrText);
    _snwprintf(lBuf, 127, L"Engines:     %u | Tracked COM refs: %u",
               s_resourceStats.mediaEngines, s_resourceStats.liveComObjects);
    AddLine(lBuf, clrText);
    AddLine(L"", clrText);
    AddLine(L"[Hotkeys] Pick: Ctrl+Shift+G | Folder: Ctrl+Shift+O | Next: Ctrl+Shift+Right | Hide: Ctrl+Shift+H | HUD: configurable", RGB(180, 200, 220));

    s_overlayCache.lastUpdateTicks = now.QuadPart;
  }

  HDC hdc = nullptr;
  ComPtr<IDXGISurface1> dxgiSurface;
  bool usingDxgiSurface = false;
  bool usingOffscreenOverlayTexture = false;

  if (targetTexture &&
      SUCCEEDED(targetTexture->QueryInterface(__uuidof(IDXGISurface1),
                                              (void **)&dxgiSurface))) {
    if (SUCCEEDED(dxgiSurface->GetDC(FALSE, &hdc))) {
      usingDxgiSurface = true;
    }
  }

  // If GetDC directly on targetTexture failed (e.g. because targetTexture is a flip-model swapchain buffer),
  // copy to our offscreen GDI-compatible texture, get its DC, and blit back right before present.
  if (!hdc && targetTexture) {
    if (!s_d3dDevice.Get()) {
      targetTexture->GetDevice(&s_d3dDevice);
      if (s_d3dDevice.Get()) {
        s_d3dDevice->GetImmediateContext(&s_d3dContext);
      }
    }
    if (s_d3dDevice.Get() && s_d3dContext.Get()) {
      D3D11_TEXTURE2D_DESC desc = {};
      targetTexture->GetDesc(&desc);

      D3D11_TEXTURE2D_DESC curDesc = {};
      if (s_overlayTexture.Get()) {
        s_overlayTexture->GetDesc(&curDesc);
      }
      if (!s_overlayTexture.Get() || curDesc.Width != desc.Width ||
          curDesc.Height != desc.Height) {
        s_overlayTexture.Reset();
        D3D11_TEXTURE2D_DESC overDesc = desc;
        overDesc.MipLevels = 1;
        overDesc.ArraySize = 1;
        overDesc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
        overDesc.MiscFlags = D3D11_RESOURCE_MISC_GDI_COMPATIBLE;
        overDesc.Usage = D3D11_USAGE_DEFAULT;
        s_d3dDevice->CreateTexture2D(&overDesc, nullptr, &s_overlayTexture);
      }

      if (s_overlayTexture.Get()) {
        s_d3dContext->CopyResource(s_overlayTexture.Get(), targetTexture);
        if (SUCCEEDED(s_overlayTexture->QueryInterface(__uuidof(IDXGISurface1),
                                                       (void **)&dxgiSurface))) {
          if (SUCCEEDED(dxgiSurface->GetDC(FALSE, &hdc))) {
            usingDxgiSurface = true;
            usingOffscreenOverlayTexture = true;
          }
        }
      }
    }
  }

  if (!hdc && hwnd) {
    hdc = GetDC(hwnd);
  }

  if (hdc) {
    if (!s_overlayCache.hFont) {
      s_overlayCache.hFont = CreateFontW(15, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                                         DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                         CLEARTYPE_QUALITY, FIXED_PITCH | FF_MODERN, L"Consolas");
    }
    HFONT hOldFont = (HFONT)SelectObject(hdc, s_overlayCache.hFont);
    SetBkMode(hdc, OPAQUE);
    SetBkColor(hdc, RGB(18, 18, 18));

    int y = 12;
    int lineHeight = 16;
    for (int i = 0; i < s_overlayCache.numLines; ++i) {
      SetTextColor(hdc, s_overlayCache.lines[i].color);
      RECT rc = {12, y, 620, y + lineHeight};
      DrawTextW(hdc, s_overlayCache.lines[i].text, -1, &rc,
                DT_LEFT | DT_TOP | DT_NOCLIP);
      y += lineHeight;
    }

    SelectObject(hdc, hOldFont);
    if (usingDxgiSurface && dxgiSurface.Get()) {
      dxgiSurface->ReleaseDC(nullptr);
    } else if (hwnd) {
      ReleaseDC(hwnd, hdc);
    }

    if (usingOffscreenOverlayTexture && s_overlayTexture.Get() && s_d3dContext.Get() && targetTexture) {
      s_d3dContext->CopyResource(targetTexture, s_overlayTexture.Get());
    }
  }
}

void Profiler::LogStatistics(bool force) {
  if (!force && GetMode() != ProfilerMode::OverlayAndLogging)
    return;

  // Evaluate status indicators
  const wchar_t *cpuStatus =
      s_cpuStats.explorerProcessPct < 1.0f
          ? L"Excellent"
          : (s_cpuStats.explorerProcessPct < 3.0f
                 ? L"Good"
                 : (s_cpuStats.explorerProcessPct < 5.0f ? L"Warning"
                                                         : L"Poor/Alert"));
  const wchar_t *frameStatus =
      s_renderStats.avgFrameTimeMs < 8.0f
          ? L"Excellent"
          : (s_renderStats.avgFrameTimeMs < 14.0f
                 ? L"Good"
                 : (s_renderStats.avgFrameTimeMs < 16.67f ? L"Warning"
                                                          : L"Poor/Alert"));
  const wchar_t *memStatus =
      (s_memStats.workingSetBytes / (1024 * 1024)) < 60
          ? L"Excellent"
          : ((s_memStats.workingSetBytes / (1024 * 1024)) < 120
                 ? L"Good"
                 : ((s_memStats.workingSetBytes / (1024 * 1024)) < 250
                        ? L"Warning"
                        : L"Poor/Alert"));

  Wh_Log(L"=== [PERFORMANCE PROFILER 5-SECOND SUMMARY] ===");
  Wh_Log(L"FPS: Avg %.2f | Min %.2f | Max %.2f | Target %.0f",
         s_renderStats.averageFPS, s_history60.GetMin() > 0 ? 1000.0f / s_history60.GetMax() : 0.0f,
         s_history60.GetMin() > 0 ? 1000.0f / s_history60.GetMin() : 0.0f, s_renderStats.targetFPS);
  Wh_Log(L"Frame Time: Avg %.2f ms [%s] | Worst %.2f ms | P95 %.2f ms | P99 "
         L"%.2f ms",
         s_renderStats.avgFrameTimeMs, frameStatus,
         s_renderStats.worstFrameTimeMs, s_renderStats.p95FrameTimeMs,
         s_renderStats.p99FrameTimeMs);
  Wh_Log(L"CPU Utilization: Explorer %.2f %% [%s] | Wallpaper Thread %.2f %% | "
         L"Peak %.2f %%",
         s_cpuStats.explorerProcessPct, cpuStatus,
         s_cpuStats.wallpaperThreadPct, s_cpuStats.peakPct);
  Wh_Log(
      L"Memory: Working Set %llu MB [%s] | Commit %llu MB | Dedicated VRAM "
      L"%llu MB | Shared GPU %llu MB",
      s_memStats.workingSetBytes / (1024 * 1024), memStatus,
      s_memStats.commitSizeBytes / (1024 * 1024),
      s_gpuStats.dedicatedVRAMBytes / (1024 * 1024),
      s_gpuStats.sharedGPUBytes / (1024 * 1024));
  Wh_Log(
      L"Health & Errors: Device Lost %u | Resets %u | MF Errors %u | Reloads "
      L"%u | Dropped Frames %llu",
      s_deviceHealth.dxgiDeviceLostCount, s_deviceHealth.dxgiResetCount,
      s_deviceHealth.mfErrorCount, s_deviceHealth.reloadCount,
      s_renderStats.missedFrames);

  // Alerts
  if (s_renderStats.avgFrameTimeMs > 16.67f) {
    Wh_Log(L"[ALERT] Frame time exceeds 16.67 ms budget (%.2f ms)!",
           s_renderStats.avgFrameTimeMs);
  }
  if (s_cpuStats.explorerProcessPct > 5.0f) {
    Wh_Log(L"[ALERT] Explorer CPU utilization exceeds 5.0 %% (%.2f %%)!",
           s_cpuStats.explorerProcessPct);
  }
  if (s_memStats.continuousGrowthWarning) {
    Wh_Log(L"[ALERT] Continuous memory growth detected! Check for resource "
           L"leaks.");
  }
  if (s_deviceHealth.dxgiDeviceLostCount > 0) {
    Wh_Log(L"[ALERT] DXGI device loss events occurred (%u total).",
           s_deviceHealth.dxgiDeviceLostCount);
  }
  Wh_Log(L"===============================================");
}
// ============================================================================
// Main Translation Unit (LiveVideoWallpaper.cpp)
// ============================================================================

#ifndef WS_EX_NOREDIRECTIONBITMAP
#define WS_EX_NOREDIRECTIONBITMAP 0x00200000L
#endif

#ifndef DWMWA_EXTENDED_FRAME_BOUNDS
#define DWMWA_EXTENDED_FRAME_BOUNDS 9
#endif
#ifndef DWMWA_CLOAKED
#define DWMWA_CLOAKED 14
#endif

#ifndef MOD_NOREPEAT
#define MOD_NOREPEAT 0x4000
#endif

// [Deduplicated] #include "PerformanceProfiler.h" (already included)


// ---------------------------------------------------------------------------
// Window / message constants
// ---------------------------------------------------------------------------

HWND g_wallpaperWnd = nullptr;
HANDLE g_shutdownEvent = nullptr;
const UINT_PTR kRenderTimerId = 1;
const UINT_PTR kZOrderTimerId = 2;
const UINT_PTR kOcclusionTimerId = 3;
const UINT_PTR kSourceRetryTimerId = 4;
const UINT_PTR kAutoCycleTimerId = 5;
const UINT_PTR kHtmlRetryTimerId = 6;
const UINT_PTR kContextMenuRequestTimerId = 7;
const UINT_PTR kVideoTransitionTimerId = 9;

// Hotkey identifiers (WM_HOTKEY wParam). Combinations are configured as
// strings in the mod's settings; an empty string disables a hotkey.
enum WallpaperHotkeyId {
  kHotkeyIdPickFile = 1,
  kHotkeyIdPickFolder = 2,
  kHotkeyIdNextWallpaper = 3,
  kHotkeyIdPrevWallpaper = 4,
  kHotkeyIdRandomWallpaper = 5,
  kHotkeyIdPauseResume = 6,
  kHotkeyIdRestart = 7,
  kHotkeyIdHideShow = 8,
  kHotkeyIdMute = 9,
  kHotkeyIdVolumeUp = 10,
  kHotkeyIdVolumeDown = 11,
  kHotkeyIdProfilerHud = 12,
  kHotkeyIdCount = 12,
};
const wchar_t kWindowClassName[] = L"VideoWallpaperEngine_WorkerWindow";
const UINT kMsgReloadSource = WM_APP + 1;
const UINT kMsgMediaEngineEvent = WM_APP + 2;
const UINT kMsgUpdateSettings = WM_APP + 3;
const UINT kMsgPlaylistRefresh = WM_APP + 4;

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

enum class BatteryMode { Pause, DropFps, Normal };

// g_videoPath is written from Wh_ModSettingsChanged (called on whatever
// thread Windhawk invokes it from) and read from the wallpaper thread
// (ResolveVideoSource) -- both sides go through g_pathLock rather than
// touching the std::wstring directly, since a bare reassignment racing a
// concurrent read is undefined behavior, not just "usually fine".
//
// fitStretch/batteryMode are read every frame/tick on the wallpaper
// thread, so they're plain atomics instead of being behind the same lock
// -- correct without adding any lock contention to the render path.
CRITICAL_SECTION g_pathLock;
std::wstring g_videoPath;
std::atomic<int> g_fitMode{0}; // 0 = fill/stretch, 1 = cover/zoom, 2 = fit/letterbox
std::atomic<int> g_videoTransitionMs{650};
std::atomic<int> g_videoTransitionMode{1}; // Fast transition enum: circle
std::atomic<bool> g_videoTransitionPending{false};
std::atomic<bool> g_cloneDisplays{false};
std::atomic<BatteryMode> g_batteryMode{BatteryMode::Pause};
std::atomic<int> g_targetFps{60};
std::atomic<bool> g_audioMuted{true};
std::atomic<int> g_audioVolume{100};
std::atomic<int> g_occlusionIntervalMs{250};
std::atomic<bool> g_userPaused{false};  // manual pause/resume hotkey
std::atomic<int> g_autoCycleMinutes{0}; // 0 = auto-advance disabled
std::atomic<bool> g_includeSubfolders{false};
std::atomic<bool> g_showOnStartup{true};
std::atomic<bool> g_forwardMouse{true};   // send mouse moves/wheel to HTML wallpapers
std::atomic<bool> g_forwardClicks{true};  // send mouse clicks to HTML wallpapers
std::atomic<bool> g_htmlHidesIcons{true}; // toggle "Show desktop icons" off while HTML is active

// Toast notification look (colors as RGB). Loaded with the other settings.
COLORREF g_toastColorBg = RGB(0x11, 0x18, 0x27);
COLORREF g_toastColorText = RGB(0xF8, 0xFA, 0xFC);
COLORREF g_toastColorAccent = RGB(0x60, 0xA5, 0xFA);
int g_toastOpacityPercent = 94; // panel opacity (15-100)
int g_toastHoldMs = 1600;

// Parses an "RRGGBB" or "#RRGGBB" hex color; falls back to `fallback`.
COLORREF ParseHexColorSetting(PCWSTR raw, COLORREF fallback) {
  if (!raw)
    return fallback;
  const wchar_t *p = raw;
  if (*p == L'#')
    ++p;
  auto hexVal = [](wchar_t c) -> int {
    if (c >= L'0' && c <= L'9') return c - L'0';
    if (c >= L'a' && c <= L'f') return c - L'a' + 10;
    if (c >= L'A' && c <= L'F') return c - L'A' + 10;
    return -1;
  };
  unsigned r = 0, g = 0, b = 0;
  if (hexVal(p[0]) >= 0 && hexVal(p[1]) >= 0 && hexVal(p[2]) >= 0 &&
      hexVal(p[3]) >= 0 && hexVal(p[4]) >= 0 && hexVal(p[5]) >= 0 && !p[6]) {
    r = hexVal(p[0]) * 16 + hexVal(p[1]);
    g = hexVal(p[2]) * 16 + hexVal(p[3]);
    b = hexVal(p[4]) * 16 + hexVal(p[5]);
    return RGB(r, g, b);
  }
  return fallback;
}
// Selected backend. The value is fixed for the current mod load; toggle the mod after changing it.
std::atomic<bool> g_modernPicker{false};
std::atomic<bool> g_htmlActive{false};    // an HTML/URL wallpaper is loaded
std::atomic<bool> g_htmlCovered{false};   // desktop fully covers the wallpaper
std::wstring g_webPage;                   // optional web/HTML override (g_pathLock)

// Playlist state (wallpaper directory + resolved video files). Guarded by
// g_pathLock like g_videoPath -- written from the settings thread and the
// wallpaper thread, always read back on the wallpaper thread only.
std::wstring g_wallpaperDir;
std::vector<std::wstring> g_playlist;
size_t g_playlistIndex = 0;
std::wstring g_playlistDir;
bool g_playlistRecursive = false;

// The video switch path dispatches into the Fast Wallpaper Changer renderer
// below. It captures the outgoing and first incoming video frames and feeds
// them to the existing Slide/Zoom/Slash/Whip/Glitch/Warp/Burn/Freeze/Dust and
// other animation classes instead of using a separate generic fade.
void BeginVideoTransition();
void DestroyVideoTransitionWindow();
void VideoTransitionOnFirstFrame();
void VideoTransitionTick();

std::wstring GetVideoPathSetting() {
  EnterCriticalSection(&g_pathLock);
  std::wstring copy = g_videoPath;
  LeaveCriticalSection(&g_pathLock);
  return copy;
}

std::wstring GetWallpaperDirSetting() {
  EnterCriticalSection(&g_pathLock);
  std::wstring copy = g_wallpaperDir;
  LeaveCriticalSection(&g_pathLock);
  return copy;
}

std::wstring GetWebPageSetting() {
  EnterCriticalSection(&g_pathLock);
  std::wstring copy = g_webPage;
  LeaveCriticalSection(&g_pathLock);
  return copy;
}

// Reads all settings and applies them. Returns the *previous* videoPath
// so Wh_ModSettingsChanged can tell whether the source actually changed,
// as opposed to just fitMode/batteryMode -- only a real source change
// needs to interrupt playback with a reload.
static std::wstring s_lastWindhawkSettingVideoPath;
static bool s_lastSettingLoaded = false;
static std::wstring s_lastWindhawkSettingWallpaperDir;
static bool s_wallpaperDirSettingLoaded = false;
static bool s_wallpaperDirRestored = false;

std::wstring ReadStoredPath(PCWSTR name) {
  std::wstring storedPath(32768, L'\0');
  if (Wh_GetStringValue(name, storedPath.data(), storedPath.size()) == 0)
    return L"";
  return storedPath.c_str();
}

std::wstring LoadSettings(std::wstring *oldWallpaperDirOut,
                          std::wstring *oldWebPageOut) {
  PCWSTR pickerUiRaw = Wh_GetStringSetting(L"pickerUi");
  g_modernPicker = pickerUiRaw && wcscmp(pickerUiRaw, L"modern") == 0;
  if (pickerUiRaw) Wh_FreeStringSetting(pickerUiRaw);
  PCWSTR videoPathSettingRaw = Wh_GetStringSetting(L"videoPath");
  std::wstring settingPath = videoPathSettingRaw ? videoPathSettingRaw : L"";
  if (videoPathSettingRaw)
    Wh_FreeStringSetting(videoPathSettingRaw);

  EnterCriticalSection(&g_pathLock);
  std::wstring oldPath = g_videoPath;
  if (!s_lastSettingLoaded) {
    s_lastWindhawkSettingVideoPath = ReadStoredPath(L"LastSettingVideoPath");
    s_lastSettingLoaded = true;
  }

  // Check if the user explicitly changed the videoPath setting text inside the Windhawk UI
  if (settingPath != s_lastWindhawkSettingVideoPath) {
    s_lastWindhawkSettingVideoPath = settingPath;
    Wh_SetStringValue(L"LastSettingVideoPath", settingPath.c_str());
    g_videoPath = settingPath;
    Wh_SetStringValue(L"LastPickedVideoPath", settingPath.c_str());
  }

  // Restore the last picker choice if the settings path is empty on startup.
  if (g_videoPath.empty()) {
    g_videoPath = ReadStoredPath(L"LastPickedVideoPath");
  }

  // Wallpaper directory (playlist source folder). Same pattern as videoPath:
  // adopt the setting text when the user edits it in the Windhawk UI, keep
  // runtime folder-picker choices otherwise, and restore the last picked
  // folder on the first load after the mod (re)starts.
  PCWSTR wallpaperDirRaw = Wh_GetStringSetting(L"wallpaperDirectory");
  std::wstring settingDir = wallpaperDirRaw ? wallpaperDirRaw : L"";
  if (wallpaperDirRaw)
    Wh_FreeStringSetting(wallpaperDirRaw);
  if (!s_wallpaperDirSettingLoaded) {
    s_lastWindhawkSettingWallpaperDir =
        ReadStoredPath(L"LastSettingWallpaperDir");
    s_wallpaperDirSettingLoaded = true;
  }
  std::wstring oldWallpaperDir = g_wallpaperDir;
  if (settingDir != s_lastWindhawkSettingWallpaperDir) {
    s_lastWindhawkSettingWallpaperDir = settingDir;
    Wh_SetStringValue(L"LastSettingWallpaperDir", settingDir.c_str());
    g_wallpaperDir = settingDir;
    if (!settingDir.empty())
      Wh_SetStringValue(L"LastWallpaperDir", settingDir.c_str());
  } else if (g_wallpaperDir.empty() && !s_wallpaperDirRestored) {
    g_wallpaperDir = ReadStoredPath(L"LastWallpaperDir");
    s_wallpaperDirRestored = true;
  }

  g_includeSubfolders = Wh_GetIntSetting(L"includeSubfolders") != 0;
  g_showOnStartup = Wh_GetIntSetting(L"showOnStartup") != 0;
  g_forwardMouse = Wh_GetIntSetting(L"forwardMouse") != 0;
  g_forwardClicks = Wh_GetIntSetting(L"forwardClicks") != 0;
  g_htmlHidesIcons = Wh_GetIntSetting(L"htmlHidesIcons") != 0;

  PCWSTR toastBg = Wh_GetStringSetting(L"toastBgColor");
  g_toastColorBg = ParseHexColorSetting(toastBg, RGB(0x11, 0x18, 0x27));
  if (toastBg)
    Wh_FreeStringSetting(toastBg);
  PCWSTR toastText = Wh_GetStringSetting(L"toastTextColor");
  g_toastColorText = ParseHexColorSetting(toastText, RGB(0xF8, 0xFA, 0xFC));
  if (toastText)
    Wh_FreeStringSetting(toastText);
  PCWSTR toastAccent = Wh_GetStringSetting(L"toastAccentColor");
  g_toastColorAccent = ParseHexColorSetting(toastAccent, RGB(0x60, 0xA5, 0xFA));
  if (toastAccent)
    Wh_FreeStringSetting(toastAccent);
  int toastOpacity = Wh_GetIntSetting(L"toastOpacity");
  if (toastOpacity < 15)
    toastOpacity = 15;
  if (toastOpacity > 100)
    toastOpacity = 100;
  g_toastOpacityPercent = toastOpacity;
  int holdMs = Wh_GetIntSetting(L"toastHoldMs");
  if (holdMs <= 0)
    holdMs = 1600;
  if (holdMs > 10000)
    holdMs = 10000;
  g_toastHoldMs = holdMs;

  std::wstring oldWebPage = g_webPage;
  PCWSTR webPageRaw = Wh_GetStringSetting(L"webPage");
  std::wstring settingWebPage = webPageRaw ? webPageRaw : L"";
  if (webPageRaw)
    Wh_FreeStringSetting(webPageRaw);
  g_webPage = settingWebPage;

  PCWSTR autoCycleStr = Wh_GetStringSetting(L"autoCycleMinutes");
  int newAutoCycleMinutes = 0;
  if (autoCycleStr) {
    newAutoCycleMinutes = _wtoi(autoCycleStr);
    if (newAutoCycleMinutes < 0)
      newAutoCycleMinutes = 0;
    if (newAutoCycleMinutes > 1440)
      newAutoCycleMinutes = 1440;
    Wh_FreeStringSetting(autoCycleStr);
  }
  g_autoCycleMinutes = newAutoCycleMinutes;

  PCWSTR fitModeStr = Wh_GetStringSetting(L"fitMode");
  if (fitModeStr) {
    if (wcscmp(fitModeStr, L"cover") == 0) {
      g_fitMode = 1;
    } else if (wcscmp(fitModeStr, L"fit") == 0) {
      g_fitMode = 2;
    } else {
      g_fitMode = 0;
    }
    Wh_FreeStringSetting(fitModeStr);
  } else {
    g_fitMode = 0;
  }

  PCWSTR videoTransitionMsStr = Wh_GetStringSetting(L"videoTransitionMs");
  int videoTransitionMs = videoTransitionMsStr ? _wtoi(videoTransitionMsStr) : 650;
  if (videoTransitionMsStr)
    Wh_FreeStringSetting(videoTransitionMsStr);
  if (videoTransitionMs < 0)
    videoTransitionMs = 0;
  if (videoTransitionMs > 5000)
    videoTransitionMs = 5000;
  g_videoTransitionMs = videoTransitionMs;

  int videoTransitionMode = 1;
  PCWSTR videoTransitionRaw = Wh_GetStringSetting(L"videoTransition");
  if (videoTransitionRaw) {
    static constexpr PCWSTR kModes[] = {
        L"fade", L"circle", L"slide", L"zoom", L"ink", L"slash",
        L"whip", L"glitch", L"warp", L"burn", L"freeze", L"dust"};
    for (int i = 0; i < 12; ++i) {
      if (wcscmp(videoTransitionRaw, kModes[i]) == 0) {
        videoTransitionMode = i;
        break;
      }
    }
    Wh_FreeStringSetting(videoTransitionRaw);
  }
  g_videoTransitionMode = videoTransitionMode;

  PCWSTR displayLayoutStr = Wh_GetStringSetting(L"displayLayout");
  g_cloneDisplays = displayLayoutStr && wcscmp(displayLayoutStr, L"clone") == 0;
  if (displayLayoutStr)
    Wh_FreeStringSetting(displayLayoutStr);

  PCWSTR batteryModeStr = Wh_GetStringSetting(L"batteryMode");
  BatteryMode newBatteryMode;
  if (wcscmp(batteryModeStr, L"drop") == 0) {
    newBatteryMode = BatteryMode::DropFps;
  } else if (wcscmp(batteryModeStr, L"normal") == 0) {
    newBatteryMode = BatteryMode::Normal;
  } else {
    newBatteryMode = BatteryMode::Pause;
  }
  g_batteryMode = newBatteryMode;
  Wh_FreeStringSetting(batteryModeStr);

  PCWSTR targetFpsStr = Wh_GetStringSetting(L"targetFps");
  int newTargetFps = 60;
  if (targetFpsStr) {
    if (wcscmp(targetFpsStr, L"monitor") == 0) {
      newTargetFps = 0;
    } else {
      newTargetFps = _wtoi(targetFpsStr);
      if (newTargetFps <= 0) newTargetFps = 60;
    }
    Wh_FreeStringSetting(targetFpsStr);
  }
  g_targetFps = newTargetFps;

  int audioMutedInt = Wh_GetIntSetting(L"audioMuted");
  g_audioMuted = (audioMutedInt != 0);

  PCWSTR audioVolumeStr = Wh_GetStringSetting(L"audioVolume");
  int newVolume = 100;
  if (audioVolumeStr) {
    newVolume = _wtoi(audioVolumeStr);
    if (newVolume < 0) newVolume = 0;
    if (newVolume > 100) newVolume = 100;
    Wh_FreeStringSetting(audioVolumeStr);
  }
  g_audioVolume = newVolume;

  PCWSTR occlusionIntervalStr = Wh_GetStringSetting(L"occlusionInterval");
  int newOcclusionMs = 250;
  if (occlusionIntervalStr) {
    if (wcscmp(occlusionIntervalStr, L"fast") == 0) {
      newOcclusionMs = 100;
    } else if (wcscmp(occlusionIntervalStr, L"relaxed") == 0) {
      newOcclusionMs = 500;
    } else {
      newOcclusionMs = 250;
    }
    Wh_FreeStringSetting(occlusionIntervalStr);
  }
  g_occlusionIntervalMs = newOcclusionMs;

  if (oldWallpaperDirOut)
    *oldWallpaperDirOut = oldWallpaperDir;

  if (oldWebPageOut)
    *oldWebPageOut = oldWebPage;

  LeaveCriticalSection(&g_pathLock);
  return oldPath;
}

// ---------------------------------------------------------------------------
// Window / message constants
// ---------------------------------------------------------------------------

// Undocumented Progman message that triggers creation of the
// behind-desktop WorkerW window on classic shell builds.
constexpr UINT WM_SPAWN_WORKER = 0x052C;

bool g_topLevelMode = false;
int g_sourceRetryAttempts = 0;
bool g_wallpaperHidden = false;
bool g_isOnBattery = false;

bool ResolveVideoSource(std::wstring &outPath);

// ---------------------------------------------------------------------------
// Media Foundation notify callback
// ---------------------------------------------------------------------------
//
// EventNotify is invoked on an internal Media Foundation work-queue thread,
// NOT the wallpaper thread. It must not touch the engine, D3D objects, or
// window state directly -- everything is forwarded via PostMessage and
// handled back on the wallpaper thread's own message loop, same as
// kMsgReloadSource already does.

class MediaEngineNotify : public IMFMediaEngineNotify {
public:
  explicit MediaEngineNotify(HWND targetWnd) : refCount(1), wnd(targetWnd) {}
  virtual ~MediaEngineNotify() = default;

  STDMETHODIMP QueryInterface(REFIID riid, void **ppv) override {
    if (!ppv)
      return E_POINTER;
    if (riid == IID_IUnknown || riid == __uuidof(IMFMediaEngineNotify)) {
      *ppv = static_cast<IMFMediaEngineNotify *>(this);
      AddRef();
      return S_OK;
    }
    *ppv = nullptr;
    return E_NOINTERFACE;
  }
  STDMETHODIMP_(ULONG) AddRef() override {
    return InterlockedIncrement(&refCount);
  }
  STDMETHODIMP_(ULONG) Release() override {
    ULONG c = InterlockedDecrement(&refCount);
    if (c == 0)
      delete this;
    return c;
  }

  STDMETHODIMP EventNotify(DWORD event, DWORD_PTR param1,
                           DWORD param2) override {
    Profiler::BeginSection("MediaEngineNotify");
    PostMessageW(wnd, kMsgMediaEngineEvent, (WPARAM)event, (LPARAM)param1);
    Profiler::EndSection("MediaEngineNotify");
    return S_OK;
  }

private:
  volatile LONG refCount;
  HWND wnd;
};

// ---------------------------------------------------------------------------
// Video player: D3D11 device, DXGI swap chain bound to the wallpaper HWND,
// and the Media Foundation media engine that decodes into it.
// ---------------------------------------------------------------------------

struct MonitorRects {
  std::vector<RECT>* rects;
  POINT origin;
  int width;
  int height;

  static BOOL CALLBACK Collect(HMONITOR, HDC, LPRECT monitor, LPARAM param) {
    auto* data = reinterpret_cast<MonitorRects*>(param);
    RECT rect = {monitor->left - data->origin.x,
                 monitor->top - data->origin.y,
                 monitor->right - data->origin.x,
                 monitor->bottom - data->origin.y};
    rect.left = (std::max)(0L, rect.left);
    rect.top = (std::max)(0L, rect.top);
    rect.right = (std::min)(static_cast<LONG>(data->width), rect.right);
    rect.bottom = (std::min)(static_cast<LONG>(data->height), rect.bottom);
    if (rect.right > rect.left && rect.bottom > rect.top)
      data->rects->push_back(rect);
    return TRUE;
  }
};

struct VideoPlayer {
  ComPtr<ID3D11Device> d3dDevice;
  ComPtr<ID3D11DeviceContext> d3dContext;
  ComPtr<IDXGISwapChain1> swapChain;
  ComPtr<IMFDXGIDeviceManager> dxgiManager;
  ComPtr<IMFMediaEngine> engine;
  MediaEngineNotify *notify = nullptr; // ref-owned by `engine` after creation
  UINT resetToken = 0;

  // TransferVideoFrame's target -- deliberately NOT the swap chain's own
  // back buffer. Flip-model (DXGI_SWAP_EFFECT_FLIP_DISCARD) back buffers
  // have presentation-timing constraints that Media Foundation's internal
  // video processor isn't necessarily written to respect; writing into an
  // ordinary offscreen render target and then CopyResource-ing that into
  // the actual back buffer each frame is the documented-safe pattern.
  ComPtr<ID3D11Texture2D> renderTarget;
  ComPtr<ID3D11RenderTargetView> renderTargetRTV;
  ComPtr<ID3D11RenderTargetView> tempRTV;
  ID3D11Texture2D* tempRTVTex = nullptr;

  void ResetRTVs() {
    renderTargetRTV.Reset();
    tempRTV.Reset();
    tempRTVTex = nullptr;
  }

  enum class TransferMode { Unknown, DirectBackBuffer, OffscreenFallback };
  TransferMode transferMode = TransferMode::Unknown;

  bool loaded = false;
  bool canPlay = false;
  bool wantsPlay =
      false; // true once caller asked to play, even if CANPLAY hasn't fired yet
  bool needsInitialFrame = false; // true right after load until frame 0 is presented
  bool pausedForFullscreen = false;
  bool pausedForBattery = false;
  bool pausedForSession = false;
  DWORD loadStartTickMs = 0;
  DWORD canPlayTickMs = 0;
  bool loadTimeoutLogged = false;
  int loadTimeoutRetryCount = 0;
  static const int kMaxLoadTimeoutRetries = 3;

  DWORD cachedVideoW = 0;
  DWORD cachedVideoH = 0;
  RECT cachedDestRect = {0, 0, 0, 0};
  bool destRectValid = false;

  int width = 0;
  int height = 0;

  bool InitD3DAndSwapChain(HWND hwnd, int w, int h) {
    boundHwnd = hwnd;
    width = w;
    height = h;

    // VIDEO_SUPPORT: required for the device to be usable for hardware
    // video decode/processing at all -- without it, Media Foundation
    // may still accept the device but hit driver-level trouble doing
    // real decode work against it, matching what we're seeing.
    UINT deviceFlags =
        D3D11_CREATE_DEVICE_BGRA_SUPPORT | D3D11_CREATE_DEVICE_VIDEO_SUPPORT;
    D3D_FEATURE_LEVEL featureLevel;
    HRESULT hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
                                   deviceFlags, nullptr, 0, D3D11_SDK_VERSION,
                                   &d3dDevice, &featureLevel, &d3dContext);
    if (FAILED(hr)) {
      Wh_Log(L"VideoPlayer::InitD3DAndSwapChain: D3D11CreateDevice failed, "
             L"hr=0x%08lX",
             (unsigned long)hr);
      return false;
    }

    // Enable multithread protection -- required when sharing the device
    // with Media Foundation's internal decoder/video-processor threads.
    // Without this, concurrent access causes an immediate GPU fault
    // (DXGI_ERROR_DEVICE_REMOVED) the moment real decode work begins.
    {
      ComPtr<ID3D10Multithread> multithread;
      hr = d3dDevice->QueryInterface(__uuidof(ID3D10Multithread),
                                     (void **)&multithread);
      if (SUCCEEDED(hr)) {
        multithread->SetMultithreadProtected(TRUE);
      }
    }

    ComPtr<IDXGIDevice> dxgiDevice;
    hr = d3dDevice->QueryInterface(__uuidof(IDXGIDevice), (void **)&dxgiDevice);
    if (FAILED(hr))
      return false;

    ComPtr<IDXGIAdapter> dxgiAdapter;
    hr = dxgiDevice->GetAdapter(&dxgiAdapter);
    if (FAILED(hr))
      return false;

    ComPtr<IDXGIFactory2> dxgiFactory;
    hr = dxgiAdapter->GetParent(__uuidof(IDXGIFactory2), (void **)&dxgiFactory);
    if (FAILED(hr))
      return false;

    DXGI_SWAP_CHAIN_DESC1 scDesc = {};
    scDesc.Width = w;
    scDesc.Height = h;
    scDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    scDesc.SampleDesc.Count = 1;
    scDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    scDesc.BufferCount = 2;
    scDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

    hr = dxgiFactory->CreateSwapChainForHwnd(d3dDevice.Get(), hwnd, &scDesc,
                                             nullptr, nullptr, &swapChain);
    if (FAILED(hr)) {
      Wh_Log(L"VideoPlayer::InitD3DAndSwapChain: CreateSwapChainForHwnd "
             L"failed, hr=0x%08lX",
             (unsigned long)hr);
      return false;
    }

    hr = MFCreateDXGIDeviceManager(&resetToken, &dxgiManager);
    if (FAILED(hr)) {
      Wh_Log(L"VideoPlayer::InitD3DAndSwapChain: MFCreateDXGIDeviceManager "
             L"failed, hr=0x%08lX",
             (unsigned long)hr);
      return false;
    }
    hr = dxgiManager->ResetDevice(d3dDevice.Get(), resetToken);
    if (FAILED(hr)) {
      Wh_Log(
          L"VideoPlayer::InitD3DAndSwapChain: ResetDevice failed, hr=0x%08lX",
          (unsigned long)hr);
      return false;
    }

    if (transferMode == TransferMode::OffscreenFallback) {
      if (!CreateRenderTarget(w, h))
        return false;
    }

    Profiler::Initialize(d3dDevice.Get(), swapChain.Get());
    return true;
  }

  // (Re)creates the offscreen texture TransferVideoFrame writes into.
  // Must be called any time width/height changes (initial creation and
  // Resize()).
  bool CreateRenderTarget(int w, int h) {
    renderTarget.Reset();
    ResetRTVs();

    D3D11_TEXTURE2D_DESC desc = {};
    desc.Width = w;
    desc.Height = h;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    desc.SampleDesc.Count = 1;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_RENDER_TARGET;
    desc.MiscFlags = Profiler::IsEnabled() ? D3D11_RESOURCE_MISC_GDI_COMPATIBLE : 0;

    HRESULT hr = d3dDevice->CreateTexture2D(&desc, nullptr, &renderTarget);
    if (FAILED(hr)) {
      Wh_Log(L"VideoPlayer::CreateRenderTarget: CreateTexture2D failed, "
             L"hr=0x%08lX",
             (unsigned long)hr);
      return false;
    }
    return true;
  }

  void ClearTexture(ID3D11Texture2D* tex) {
    if (!tex || !d3dDevice.Get() || !d3dContext.Get()) return;
    ComPtr<ID3D11RenderTargetView>* rtvPtr = nullptr;
    if (tex == renderTarget.Get()) {
      rtvPtr = std::addressof(renderTargetRTV);
    } else {
      if (tempRTVTex != tex) {
        tempRTV.Reset();
        tempRTVTex = tex;
      }
      rtvPtr = std::addressof(tempRTV);
    }
    if (!rtvPtr->Get()) {
      HRESULT hr = d3dDevice->CreateRenderTargetView(tex, nullptr, &(*rtvPtr));
      if (FAILED(hr)) return;
    }
    static const float kBlack[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    d3dContext->ClearRenderTargetView(rtvPtr->Get(), kBlack);
  }

  bool InitMediaEngine(HWND notifyTargetWnd) {
    ComPtr<IMFAttributes> attrs;
    HRESULT hr = MFCreateAttributes(&attrs, 3);
    if (FAILED(hr))
      return false;

    notify = new MediaEngineNotify(notifyTargetWnd);
    hr = attrs->SetUnknown(MF_MEDIA_ENGINE_CALLBACK, (IUnknown *)notify);
    if (FAILED(hr))
      return false;

    hr = attrs->SetUnknown(MF_MEDIA_ENGINE_DXGI_MANAGER, dxgiManager.Get());
    if (FAILED(hr))
      return false;

    // TransferVideoFrame's D3D11 path expects this to match the swap
    // chain's back buffer format (B8G8R8A8_UNORM above).
    hr = attrs->SetUINT32(MF_MEDIA_ENGINE_VIDEO_OUTPUT_FORMAT,
                          DXGI_FORMAT_B8G8R8A8_UNORM);
    if (FAILED(hr))
      return false;

    ComPtr<IMFMediaEngineClassFactory> factory;
    hr = CoCreateInstance(CLSID_MFMediaEngineClassFactory, nullptr,
                          CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory));
    if (FAILED(hr)) {
      Wh_Log(L"VideoPlayer::InitMediaEngine: "
             L"CoCreateInstance(MFMediaEngineClassFactory) "
             L"failed, hr=0x%08lX",
             (unsigned long)hr);
      return false;
    }

    hr = factory->CreateInstance(0, attrs.Get(), &engine);
    if (FAILED(hr)) {
      Wh_Log(L"VideoPlayer::InitMediaEngine: CreateInstance failed, hr=0x%08lX",
             (unsigned long)hr);
      return false;
    }

    engine->SetLoop(TRUE);
    engine->SetMuted(g_audioMuted.load() ? TRUE : FALSE);
    engine->SetVolume(static_cast<double>(g_audioVolume.load()) / 100.0);

    return true;
  }

  // file:// URL builder. UrlCreateFromPathW (shlwapi, already linked) is
  // the real RFC3986-aware Win32 API for this -- it correctly escapes
  // '#', '%', '&', '+', non-ASCII characters, etc, which a hand-rolled
  // escaper handling only backslashes and spaces would mangle.
  static std::wstring BuildFileUrl(const std::wstring &path) {
    // INTERNET_MAX_URL_LENGTH (2048 + 36) without pulling in wininet.h.
    constexpr DWORD kMaxUrlLength = 2084;
    wchar_t urlBuf[kMaxUrlLength] = {};
    DWORD urlLen = ARRAYSIZE(urlBuf);
    HRESULT hr = UrlCreateFromPathW(path.c_str(), urlBuf, &urlLen, 0);
    if (SUCCEEDED(hr)) {
      return std::wstring(urlBuf);
    }

    Wh_Log(L"VideoPlayer::BuildFileUrl: UrlCreateFromPathW failed for %s, "
           L"hr=0x%08lX, falling back to minimal escaper",
           path.c_str(), (unsigned long)hr);
    std::wstring result;
    result.reserve(path.size() + 16);
    result += L"file:///";
    for (wchar_t c : path) {
      if (c == L'\\') {
        result += L'/';
      } else if (c == L' ') {
        result += L"%20";
      } else {
        result += c;
      }
    }
    return result;
  }

  bool Load(const std::wstring &path) {
    Profiler::BeginSection("VideoLoading");
    struct LoadGuard {
      ~LoadGuard() { Profiler::EndSection("VideoLoading"); }
    } loadGuard;

    if (deviceLost || !engine.Get() || !d3dDevice.Get()) {
      if (!Recover())
        return false;
    }
    if (!engine.Get())
      return false;

    loaded = false;
    canPlay = false;
    needsInitialFrame = true;
    lastDistinctPts = -1;
    lastDistinctPtsTickMs = 0;
    repeatedPtsRecoveryLogged = false;

    std::wstring url = BuildFileUrl(path);
    BSTR bstrUrl = SysAllocString(url.c_str());
    if (!bstrUrl)
      return false;

    HRESULT hr = engine->SetSource(bstrUrl);
    SysFreeString(bstrUrl);

    if (FAILED(hr)) {
      Wh_Log(L"VideoPlayer::Load: SetSource failed for %s, hr=0x%08lX",
             path.c_str(), (unsigned long)hr);
      return false;
    }

    loaded = true;
    wantsPlay = true;
    destRectValid = false;
    loadStartTickMs = GetTickCount();
    canPlayTickMs = 0;
    loadTimeoutLogged = false;
    loadTimeoutRetryCount = 0;
    Wh_Log(L"VideoPlayer::Load: source set to %s", path.c_str());
    return true;
  }

  // Copies the currently rendered swap-chain frame into a WIC bitmap. This
  // is used only at the two boundaries of a video switch, never in the normal
  // render loop, so the Fast Wallpaper Changer animations can operate on real
  // video frames without opening the video as a still image.
  ComPtr<IWICBitmap> CaptureFrame() {
    if (!swapChain.Get() || !d3dDevice.Get() || !d3dContext.Get() ||
        width <= 0 || height <= 0)
      return nullptr;
    ComPtr<ID3D11Texture2D> source;
    if (FAILED(swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D),
                                    (void **)&source)))
      return nullptr;
    D3D11_TEXTURE2D_DESC desc = {};
    source->GetDesc(&desc);
    desc.Usage = D3D11_USAGE_STAGING;
    desc.BindFlags = 0;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    desc.MiscFlags = 0;
    ComPtr<ID3D11Texture2D> staging;
    if (FAILED(d3dDevice->CreateTexture2D(&desc, nullptr, &staging)))
      return nullptr;
    d3dContext->CopyResource(staging.Get(), source.Get());
    d3dContext->Flush();
    D3D11_MAPPED_SUBRESOURCE mapped = {};
    if (FAILED(d3dContext->Map(staging.Get(), 0, D3D11_MAP_READ, 0,
                               &mapped)))
      return nullptr;
    ComPtr<IWICImagingFactory> wic;
    ComPtr<IWICBitmap> bitmap;
    HRESULT hr = CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                                  CLSCTX_INPROC_SERVER,
                                  IID_PPV_ARGS(&wic));
    if (SUCCEEDED(hr)) {
      hr = wic->CreateBitmapFromMemory(
          static_cast<UINT>(desc.Width), static_cast<UINT>(desc.Height),
          GUID_WICPixelFormat32bppBGRA, mapped.RowPitch,
          mapped.RowPitch * desc.Height, static_cast<BYTE *>(mapped.pData),
          &bitmap);
    }
    d3dContext->Unmap(staging.Get(), 0);
    if (FAILED(hr))
      bitmap.Reset();
    return bitmap;
  }

  // Called on the occlusion timer (every 250ms) regardless of readiness.
  // A load that never becomes playable and never raises
  // MF_MEDIA_ENGINE_EVENT_ERROR either used to just sit there silently
  // forever. Now it retries a bounded number of times via the same
  // kMsgReloadSource path used for device-loss recovery, and only gives
  // up (with a clear log line) after kMaxLoadTimeoutRetries attempts --
  // so a transient decode/driver stall recovers on its own, while a
  // genuinely bad file/codec doesn't retry forever.
  void CheckLoadTimeout() {
    if (g_htmlActive.load())
      return; // HTML mode: the video pipeline is intentionally torn down.
    if (canPlay || deviceLost)
      return;
    if (loadStartTickMs == 0) {
      if ((!engine.Get() || !d3dDevice.Get()) && boundHwnd) {
        Wh_Log(L"VideoPlayer::CheckLoadTimeout: engine or d3dDevice missing on tick, posting reload to recover");
        PostMessageW(boundHwnd, kMsgReloadSource, 0, 0);
      } else if (g_sourceRetryAttempts >= 30 && boundHwnd) {
        static DWORD s_lastLowFreqRetryTick = 0;
        DWORD now = GetTickCount();
        if (now - s_lastLowFreqRetryTick > 10000 || s_lastLowFreqRetryTick == 0) {
          s_lastLowFreqRetryTick = now;
          std::wstring path;
          if (ResolveVideoSource(path)) {
            Wh_Log(L"VideoPlayer::CheckLoadTimeout: video file is now accessible after initial startup delay -- reloading wallpaper source");
            g_sourceRetryAttempts = 0;
            PostMessageW(boundHwnd, kMsgReloadSource, 0, 0);
          }
        }
      }
      return;
    }
    if (GetTickCount() - loadStartTickMs <= 8000)
      return;

    if (loadTimeoutRetryCount >= kMaxLoadTimeoutRetries) {
      if (!loadTimeoutLogged) {
        loadTimeoutLogged = true;
        Profiler::RecordEvent(L"LoadTimeout");
        Wh_Log(L"VideoPlayer: gave up after %d reload attempt(s) -- video "
               L"never became playable. Likely an unsupported codec/file "
               L"rather than a transient stall; wallpaper will stay black "
               L"until videoPath is changed or the mod is reloaded.",
               kMaxLoadTimeoutRetries);
      }
      return;
    }

    loadTimeoutRetryCount++;
    // Zero this out so we don't re-trigger again before the reload's own
    // Load() call resets it and starts a fresh 8s window.
    loadStartTickMs = 0;
    Profiler::RecordEvent(L"LoadTimeout");
    Wh_Log(L"VideoPlayer: video did not become playable within 8s of Load() "
           L"(attempt %d/%d) -- reloading",
           loadTimeoutRetryCount, kMaxLoadTimeoutRetries);
    if (boundHwnd) {
      OnDeviceLost();
    }
  }

  // Called when MF_MEDIA_ENGINE_EVENT_CANPLAY (or similar readiness event)
  // arrives via kMsgMediaEngineEvent, back on the wallpaper thread.
  bool IsEffectivePaused() const {
    return pausedForFullscreen || pausedForBattery || pausedForSession ||
           g_userPaused.load() || g_wallpaperHidden;
  }

  bool ShouldPauseNow() const {
    // The first frame may be rendered while paused for battery/fullscreen,
    // but a hidden wallpaper should not decode or play audio at all.
    return IsEffectivePaused() && (!needsInitialFrame || g_wallpaperHidden);
  }

  static UINT GetMonitorRefreshIntervalMs() {
    int target = g_targetFps.load();
    if (target > 0) {
      return (std::max)(1u, 1000u / static_cast<UINT>(target));
    }
    HDC hdc = GetDC(nullptr);
    int vrefresh = 60;
    if (hdc) {
      vrefresh = GetDeviceCaps(hdc, VREFRESH);
      ReleaseDC(nullptr, hdc);
    }
    if (vrefresh <= 0)
      vrefresh = 60;
    return (std::max)(1u, 1000u / static_cast<UINT>(vrefresh));
  }

  void UpdatePlaybackState() {
    Wh_Log(L"VideoPlayer::UpdatePlaybackState: engine=%d canPlay=%d IsEffectivePaused=%d (fullscreen=%d, battery=%d, session=%d) wantsPlay=%d needsInitial=%d",
           engine.Get() != nullptr, canPlay ? 1 : 0, IsEffectivePaused() ? 1 : 0,
           pausedForFullscreen ? 1 : 0, pausedForBattery ? 1 : 0, pausedForSession ? 1 : 0, wantsPlay ? 1 : 0, needsInitialFrame ? 1 : 0);
    if (!engine.Get() || !canPlay) {
      if (boundHwnd)
        KillTimer(boundHwnd, kRenderTimerId);
      return;
    }
    if (engine.Get()) {
      engine->SetMuted(g_audioMuted.load() ? TRUE : FALSE);
      engine->SetVolume(static_cast<double>(g_audioVolume.load()) / 100.0);
    }
    if (ShouldPauseNow()) {
      engine->Pause();
      if (boundHwnd)
        KillTimer(boundHwnd, kRenderTimerId);
    } else if (wantsPlay) {
      engine->Play();
      if (boundHwnd) {
        UINT interval =
            (g_isOnBattery && g_batteryMode.load() == BatteryMode::DropFps)
                ? 66
                : GetMonitorRefreshIntervalMs();
        SetTimer(boundHwnd, kRenderTimerId, interval, nullptr);
      }
    }
  }

  void OnCanPlay() {
    canPlay = true;
    if (canPlayTickMs == 0) {
      canPlayTickMs = GetTickCount();
    }
    DWORD videoW = 0, videoH = 0;
    if (SUCCEEDED(engine->GetNativeVideoSize(&videoW, &videoH)) && videoW > 0 && videoH > 0) {
      cachedVideoW = videoW;
      cachedVideoH = videoH;
      destRectValid = false;
      Profiler::RecordVideoMetadata((int)videoW, (int)videoH,
                                    L"Media Foundation", 0.0f);
    }
    if (engine.Get()) {
      engine->SetMuted(g_audioMuted.load() ? TRUE : FALSE);
      engine->SetVolume(static_cast<double>(g_audioVolume.load()) / 100.0);
    }
    Wh_Log(L"VideoPlayer::OnCanPlay: canPlay=true, wantsPlay=%d, "
           L"pausedForFullscreen=%d, pausedForBattery=%d",
           wantsPlay ? 1 : 0, pausedForFullscreen ? 1 : 0,
           pausedForBattery ? 1 : 0);
    if (wantsPlay) {
      if (ShouldPauseNow()) {
        engine->Pause();
      } else {
        HRESULT hr = engine->Play();
        Wh_Log(L"VideoPlayer::OnCanPlay: Play() hr=0x%08lX", (unsigned long)hr);
      }
    }
  }

  void SetPausedForFullscreen(bool paused) {
    if (paused == pausedForFullscreen)
      return;
    pausedForFullscreen = paused;
    if (paused) {
      Wh_Log(L"VideoPlayer::SetPausedForFullscreen: pausing (fullscreen app "
             L"took focus)");
    } else {
      Wh_Log(L"VideoPlayer::SetPausedForFullscreen: unpausing");
    }
    UpdatePlaybackState();
  }

  void SetPausedForBattery(bool paused) {
    if (paused == pausedForBattery)
      return;
    pausedForBattery = paused;
    if (paused) {
      Wh_Log(L"VideoPlayer::SetPausedForBattery: pausing (running on battery)");
    } else {
      Wh_Log(L"VideoPlayer::SetPausedForBattery: unpausing");
    }
    UpdatePlaybackState();
  }

  void SetPausedForSession(bool paused) {
    if (paused == pausedForSession)
      return;
    pausedForSession = paused;
    if (paused) {
      Wh_Log(L"VideoPlayer::SetPausedForSession: pausing (session locked or RDP)");
    } else {
      Wh_Log(L"VideoPlayer::SetPausedForSession: unpausing");
    }
    UpdatePlaybackState();
  }

  void OnSystemResume() {
    Wh_Log(L"VideoPlayer::OnSystemResume: system resumed or display changed");
    if (d3dDevice.Get() && FAILED(d3dDevice->GetDeviceRemovedReason())) {
      OnDeviceLost();
      return;
    }
    if (engine.Get()) {
      if (wantsPlay && !IsEffectivePaused()) {
        engine->Play();
      }
    }
  }

  void Resize(int w, int h) {
    if (!swapChain.Get() || (w == width && h == height))
      return;
    width = w;
    height = h;
    destRectValid = false;
    ResetRTVs();
    HRESULT hr =
        swapChain->ResizeBuffers(0, w, h, DXGI_FORMAT_B8G8R8A8_UNORM, 0);
    if (FAILED(hr)) {
      Wh_Log(L"VideoPlayer::Resize: ResizeBuffers failed, hr=0x%08lX",
             (unsigned long)hr);
      if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET) {
        OnDeviceLost();
      }
      return;
    }
    if (transferMode == TransferMode::OffscreenFallback || renderTarget.Get()) {
      CreateRenderTarget(w, h);
    }
    Profiler::RecordEvent(L"Resize");
  }

  void ComputeDestRect(RECT &dest, int fitMode) {
    Profiler::BeginSection("ComputeDestRect");
    struct DestGuard {
      ~DestGuard() { Profiler::EndSection("ComputeDestRect"); }
    } destGuard;
    if (fitMode != 2 || !engine.Get()) {
      dest = {0, 0, width, height};
      if (engine.Get() && (cachedVideoW == 0 || cachedVideoH == 0)) {
        DWORD videoW = 0, videoH = 0;
        if (SUCCEEDED(engine->GetNativeVideoSize(&videoW, &videoH)) && videoW > 0 && videoH > 0) {
          cachedVideoW = videoW;
          cachedVideoH = videoH;
        }
      }
      return;
    }
    if (destRectValid && cachedDestRect.right > 0) {
      dest = cachedDestRect;
      return;
    }

    DWORD videoW = cachedVideoW, videoH = cachedVideoH;
    if (videoW == 0 || videoH == 0) {
      if (FAILED(engine->GetNativeVideoSize(&videoW, &videoH)) || videoW == 0 || videoH == 0) {
        dest = {0, 0, width, height};
        return;
      }
      cachedVideoW = videoW;
      cachedVideoH = videoH;
    }
    float scaleX = (float)width / videoW;
    float scaleY = (float)height / videoH;
    float scale = (scaleX < scaleY) ? scaleX : scaleY;
    int drawW = (int)(videoW * scale);
    int drawH = (int)(videoH * scale);
    dest.left = (width - drawW) / 2;
    dest.top = (height - drawH) / 2;
    dest.right = dest.left + drawW;
    dest.bottom = dest.top + drawH;
    cachedDestRect = dest;
    destRectValid = true;
  }

  // Called on the render timer. Returns true if a frame was presented.
  bool deviceLost = false;
  HWND boundHwnd = nullptr;

  // Full teardown-and-rebuild of the D3D device, swap chain, DXGI device
  // manager, and media engine. Needed after DXGI_ERROR_DEVICE_REMOVED/
  // RESET, since none of those objects are usable again once the
  // underlying device is gone -- there's no partial-repair path, the
  // whole chain has to be recreated from scratch.
  bool Recover() {
    Profiler::RecordEvent(L"Recover");
    if (!boundHwnd && g_wallpaperWnd) {
      boundHwnd = g_wallpaperWnd;
    }
    if (!boundHwnd)
      return false;
    Wh_Log(L"VideoPlayer::Recover: rebuilding D3D device/swap chain/media engine after device loss or cold-start failure");

    HWND hwnd = boundHwnd;
    int w = width > 0 ? width : GetSystemMetrics(SM_CXVIRTUALSCREEN);
    int h = height > 0 ? height : GetSystemMetrics(SM_CYVIRTUALSCREEN);
    Shutdown();

    if (!InitD3DAndSwapChain(hwnd, w, h) || !InitMediaEngine(hwnd)) {
      Wh_Log(L"VideoPlayer::Recover: rebuild failed, wallpaper will retry on next source reload");
      if (hwnd && IsWindowVisible(hwnd)) {
        ShowWindow(hwnd, SW_HIDE);
      }
      return false;
    }

    deviceLost = false;
    Wh_Log(L"VideoPlayer::Recover: rebuild succeeded");
    return true;
  }

  // Logs *why* the device was lost (driver crash/timeout/hang recovery,
  // out of memory, etc) -- this is the single most useful piece of
  // diagnostic info for a TDR-style GPU hang, so always try to capture it
  // the moment device loss is first detected.
  void LogDeviceRemovedReason() {
    if (!d3dDevice.Get())
      return;
    HRESULT reason = d3dDevice->GetDeviceRemovedReason();
    Wh_Log(L"VideoPlayer: D3D device lost, reason=0x%08lX",
           (unsigned long)reason);
  }

  // Called the moment device loss is first detected, from any of the
  // three Tick() call sites below. Stops the media engine immediately
  // (it has no idea its D3D device is dead and will otherwise keep
  // internally retrying decode and firing MF_MEDIA_ENGINE_EVENT_ERROR
  // repeatedly, as seen in the log, until something tells it to stop).
  // Full rebuild happens later, in Recover(), triggered by the next
  // Load() call -- not here, since a Load() may never come.
  void OnDeviceLost() {
    Profiler::RecordEvent(L"DeviceLost");
    if (deviceLost)
      return; // already handled
    deviceLost = true;
    LogDeviceRemovedReason();
    if (engine.Get()) {
      engine->Shutdown();
    }
    // Trigger recovery: kMsgReloadSource → ReloadWallpaperSource() →
    // Load() → Recover() rebuilds the entire D3D/MF stack.
    if (boundHwnd) {
      PostMessageW(boundHwnd, kMsgReloadSource, 0, 0);
    }
  }

  // Diagnostic-only counters/state for Tick() -- see the logging added
  // inside Tick() itself below.
  UINT tickCallCount = 0;
  UINT tickSuccessCount = 0;
  DWORD lastTickLogMs = 0;

  // Frame-rate throttle and stall-detection timestamps.
  // These are member variables (not function-local statics) so that
  // Shutdown() can reset them, preventing stale timestamps from the
  // previous device lifetime from triggering false stall-recovery
  // reloads after Recover() rebuilds the pipeline.
  DWORD lastDropFpsTick = 0;
  DWORD lastSuccessTickMs = 0;
  LONGLONG lastDistinctPts = -1;
  DWORD lastDistinctPtsTickMs = 0;
  bool repeatedPtsRecoveryLogged = false;

  bool Tick(int fitMode, bool isOnBattery) {
    tickCallCount++;
    Profiler::RecordTickCall();
    Profiler::UpdateWindowsState(pausedForFullscreen, pausedForBattery, pausedForSession, g_wallpaperHidden, isOnBattery);

    if (deviceLost || !engine.Get() || !canPlay || ShouldPauseNow() ||
        !swapChain.Get() || (transferMode == TransferMode::OffscreenFallback && !renderTarget.Get())) {
// Throttled diagnostic: if we're perpetually blocked on one of
// these gate conditions (most likely canPlay never becoming
// true), say so periodically instead of being silent forever.
#ifdef DEBUG
      DWORD now = GetTickCount();
      if (now - lastTickLogMs > 3000) {
        lastTickLogMs = now;
        Wh_Log(L"VideoPlayer::Tick: gated -- deviceLost=%d hasEngine=%d "
               L"canPlay=%d IsEffectivePaused=%d hasSwapChain=%d "
               L"hasRenderTarget=%d transferMode=%d",
               deviceLost ? 1 : 0, engine.Get() != nullptr, canPlay ? 1 : 0,
               IsEffectivePaused() ? 1 : 0, swapChain.Get() != nullptr,
               renderTarget.Get() != nullptr, (int)transferMode);
      }
#endif
      return false;
    }

    if (g_batteryMode.load() == BatteryMode::DropFps && isOnBattery) {
      DWORD now = GetTickCount();
      if (now - lastDropFpsTick < 66 && lastDropFpsTick != 0) {
        return false;
      }
      lastDropFpsTick = now;
    }

    LONGLONG pts = 0;
    Profiler::BeginSection("OnVideoStreamTick");
    HRESULT hr = engine->OnVideoStreamTick(&pts);
    Profiler::EndSection("OnVideoStreamTick");
    DWORD now = GetTickCount();
    if (hr != S_OK) {
#ifdef DEBUG
      if (now - lastTickLogMs > 3000) {
        lastTickLogMs = now;
        Wh_Log(L"VideoPlayer::Tick: OnVideoStreamTick not ready, hr=0x%08lX, "
               L"tickCalls=%u tickSuccesses=%u currentTime=%.3fs",
               (unsigned long)hr, tickCallCount, tickSuccessCount,
               engine->GetCurrentTime());
      }
#endif
      // If stalled while active and unpaused (either >4s after last frame or >5s right
      // after boot/CANPLAY before the first frame ever presents), recover:
      if (canPlay && wantsPlay && !IsEffectivePaused()) {
        if ((lastSuccessTickMs != 0 && (now - lastSuccessTickMs > 4000)) ||
            (lastSuccessTickMs == 0 && canPlayTickMs != 0 && (now - canPlayTickMs > 5000))) {
          Wh_Log(L"VideoPlayer::Tick: stalled after sleep/lock/boot (>4s without "
                 L"ready frame), triggering recovery");
          lastSuccessTickMs = now;
          canPlayTickMs = now;
          OnDeviceLost();
        }
      }
      return false;
    }
    // On some VFR/oddly muxed files OnVideoStreamTick keeps returning S_OK
    // while the media timestamp stops advancing. The old stall detector only
    // watched failed ticks, so those files could visibly replay one frame
    // forever without recovery. Treat a repeated timestamp as a decoder stall,
    // but allow normal low-FPS repetition and the first timestamp through.
    if (pts >= 0) {
      if (lastDistinctPts < 0 || pts > lastDistinctPts + 1000) {
        lastDistinctPts = pts;
        lastDistinctPtsTickMs = now;
        repeatedPtsRecoveryLogged = false;
      } else if (lastDistinctPtsTickMs != 0 &&
                 now - lastDistinctPtsTickMs > 4000 &&
                 !repeatedPtsRecoveryLogged && canPlay && wantsPlay &&
                 !IsEffectivePaused()) {
        repeatedPtsRecoveryLogged = true;
        Wh_Log(L"VideoPlayer::Tick: decoder timestamp stalled at %.3f s for "
               L"over 4 seconds; rebuilding Media Foundation pipeline",
               static_cast<double>(pts) / 10000000.0);
        OnDeviceLost();
        return false;
      }
    }
    lastSuccessTickMs = now;

    tickSuccessCount++;

    Profiler::BeginFrame(tickSuccessCount);
    struct FrameGuard {
      ~FrameGuard() { Profiler::EndFrame(); }
    } frameGuard;

    RECT spanDest;
    ComputeDestRect(spanDest, fitMode);

    // Monitor rectangles are converted from screen to wallpaper-client coordinates.
    // Enumerate here so hot-plugging, rearranging, and WorkerW reparenting all
    // take effect without restarting the video.
    std::vector<RECT> displayRects;
    if (g_cloneDisplays.load() && boundHwnd) {
      POINT origin = {0, 0};
      ClientToScreen(boundHwnd, &origin);
      MonitorRects data{&displayRects, origin, width, height};
      EnumDisplayMonitors(nullptr, nullptr, MonitorRects::Collect,
                          reinterpret_cast<LPARAM>(&data));
    }
    if (displayRects.empty())
      displayRects.push_back({0, 0, width, height});
    bool clone = g_cloneDisplays.load() && displayRects.size() > 1;

    ComPtr<ID3D11Texture2D> backBuffer;
    hr = swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D),
                              (void **)&backBuffer);
    if (FAILED(hr)) {
      if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET) {
        OnDeviceLost();
      }
      return false;
    }

    // Fit leaves letterbox borders; clone can also leave gaps between monitors.
    // Clear those areas before drawing the current frame.
    if (fitMode == 2 || clone) {
      ClearTexture(backBuffer.Get());
      if (renderTarget.Get()) {
        ClearTexture(renderTarget.Get());
      }
    }

    if ((fitMode == 1 || (clone && fitMode == 2)) && engine.Get() &&
        (cachedVideoW == 0 || cachedVideoH == 0)) {
      DWORD videoW = 0, videoH = 0;
      if (SUCCEEDED(engine->GetNativeVideoSize(&videoW, &videoH)) && videoW > 0 && videoH > 0) {
        cachedVideoW = videoW;
        cachedVideoH = videoH;
      }
    }

    static const MFARGB kBorderColor = {0, 0, 0, 0xFF};
    auto transferDisplays = [&](ID3D11Texture2D* target) -> HRESULT {
      size_t count = clone ? displayRects.size() : 1;
      for (size_t i = 0; i < count; ++i) {
        RECT area = clone ? displayRects[i] : RECT{0, 0, width, height};
        RECT dest = clone ? area : spanDest;
        int areaW = area.right - area.left;
        int areaH = area.bottom - area.top;
        MFVideoNormalizedRect src = {0.0f, 0.0f, 1.0f, 1.0f};
        bool cropped = false;
        if (cachedVideoW > 0 && cachedVideoH > 0 && areaW > 0 && areaH > 0) {
          float videoAspect = static_cast<float>(cachedVideoW) / cachedVideoH;
          float areaAspect = static_cast<float>(areaW) / areaH;
          if (fitMode == 1) {
            if (videoAspect > areaAspect) {
              float cropW = areaAspect / videoAspect;
              src.left = (1.0f - cropW) / 2.0f;
              src.right = src.left + cropW;
              cropped = true;
            } else if (videoAspect < areaAspect) {
              float cropH = videoAspect / areaAspect;
              src.top = (1.0f - cropH) / 2.0f;
              src.bottom = src.top + cropH;
              cropped = true;
            }
          } else if (clone && fitMode == 2) {
            float scale = (std::min)(static_cast<float>(areaW) / cachedVideoW,
                                     static_cast<float>(areaH) / cachedVideoH);
            int drawW = static_cast<int>(cachedVideoW * scale);
            int drawH = static_cast<int>(cachedVideoH * scale);
            dest.left = area.left + (areaW - drawW) / 2;
            dest.top = area.top + (areaH - drawH) / 2;
            dest.right = dest.left + drawW;
            dest.bottom = dest.top + drawH;
          }
        }
        HRESULT result = engine->TransferVideoFrame(target, cropped ? &src : nullptr,
                                                    &dest, &kBorderColor);
        if (FAILED(result))
          return result;
      }
      return S_OK;
    };

    LARGE_INTEGER tStart, tEnd;
    LARGE_INTEGER qpcFreq;
    QueryPerformanceFrequency(&qpcFreq);

    QueryPerformanceCounter(&tStart);
    Profiler::BeginSection("TransferVideoFrame");
    bool usedDirectBackBuffer = false;
    if (transferMode == TransferMode::DirectBackBuffer || transferMode == TransferMode::Unknown) {
      hr = transferDisplays(backBuffer.Get());
      if (SUCCEEDED(hr)) {
        if (transferMode == TransferMode::Unknown) {
          Wh_Log(L"VideoPlayer::Tick: direct TransferVideoFrame to backBuffer succeeded; locking in DirectBackBuffer mode");
        }
        transferMode = TransferMode::DirectBackBuffer;
        usedDirectBackBuffer = true;
      } else if (transferMode == TransferMode::Unknown) {
        Wh_Log(L"VideoPlayer::Tick: direct TransferVideoFrame to backBuffer failed (hr=0x%08lX); switching to offscreen fallback mode and lazy-creating renderTarget", (unsigned long)hr);
        transferMode = TransferMode::OffscreenFallback;
      }
    }
    if (transferMode == TransferMode::OffscreenFallback) {
      if (!renderTarget.Get()) {
        CreateRenderTarget(width, height);
        ClearTexture(renderTarget.Get());
      }
      if (renderTarget.Get()) {
        hr = transferDisplays(renderTarget.Get());
        usedDirectBackBuffer = false;
      } else {
        hr = E_FAIL;
      }
    }
    Profiler::EndSection("TransferVideoFrame");
    QueryPerformanceCounter(&tEnd);
    double transferMs = static_cast<double>(tEnd.QuadPart - tStart.QuadPart) * 1000.0 / static_cast<double>(qpcFreq.QuadPart);
    Profiler::RecordTransfer(hr, transferMs);
    if (FAILED(hr)) {
#ifdef DEBUG
      if (now - lastTickLogMs > 3000) {
        lastTickLogMs = now;
        Wh_Log(L"VideoPlayer::Tick: TransferVideoFrame failed, hr=0x%08lX",
               (unsigned long)hr);
      }
#endif
      if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET) {
        OnDeviceLost();
      }
      return false;
    }

    if (cachedVideoW > 0 && cachedVideoH > 0) {
      Profiler::RecordVideoMetadata((int)cachedVideoW, (int)cachedVideoH,
                                    L"Media Foundation", 0.0f);
    }
    int activeTextures = (renderTarget.Get() ? 1 : 0) + (backBuffer.Get() ? 1 : 0);
    int activeSwapChains = swapChain.Get() ? 1 : 0;
    int activeMediaEngines = engine.Get() ? 1 : 0;
    int activeSurfaces = 0; // Media Foundation internals are not observable here.
    int activeComObjects = (d3dDevice.Get() ? 1 : 0) + (d3dContext.Get() ? 1 : 0) + (swapChain.Get() ? 1 : 0) +
                           (dxgiManager.Get() ? 1 : 0) + (engine.Get() ? 1 : 0) + (renderTarget.Get() ? 1 : 0) +
                           (backBuffer.Get() ? 1 : 0);
    Profiler::UpdateResourceStats(activeTextures, activeSwapChains, activeMediaEngines, activeSurfaces, activeComObjects);

    ID3D11Texture2D *overlayTarget = usedDirectBackBuffer ? backBuffer.Get() : renderTarget.Get();
    Profiler::DrawOverlay(boundHwnd, overlayTarget);

    if (!usedDirectBackBuffer && renderTarget.Get()) {
      Profiler::BeginSection("CopyResource");
      d3dContext->CopyResource(backBuffer.Get(), renderTarget.Get());
      Profiler::EndSection("CopyResource");
    }

    QueryPerformanceCounter(&tStart);
    Profiler::BeginSection("Present");
    hr = swapChain->Present(1, 0);
    Profiler::EndSection("Present");
    QueryPerformanceCounter(&tEnd);
    double presentMs = static_cast<double>(tEnd.QuadPart - tStart.QuadPart) * 1000.0 / static_cast<double>(qpcFreq.QuadPart);
    Profiler::RecordPresent(hr, presentMs);

    if (SUCCEEDED(hr) && !g_wallpaperHidden && boundHwnd &&
        !IsWindowVisible(boundHwnd)) {
      ShowWindow(boundHwnd, SW_SHOWNOACTIVATE);
      SetWindowPos(boundHwnd, HWND_BOTTOM, 0, 0, 0, 0,
                   SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
    if (SUCCEEDED(hr) && needsInitialFrame) {
      needsInitialFrame = false;
      Wh_Log(L"VideoPlayer: initial frame presented successfully");
      UpdatePlaybackState();
      VideoTransitionOnFirstFrame();
    }

    if (FAILED(hr) &&
        (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET)) {
      OnDeviceLost();
      return false;
    }
    return true;
  }

  void Shutdown() {
    Profiler::Shutdown();
    if (engine.Get()) {
      engine->Shutdown();
    }
    engine.Reset();
    notify = nullptr;
    ResetRTVs();
    swapChain.Reset();
    renderTarget.Reset();
    dxgiManager.Reset();
    d3dContext.Reset();
    d3dDevice.Reset();
    loaded = false;
    canPlay = false;
    wantsPlay = false;
    pausedForFullscreen = false;
    pausedForBattery = false;
    pausedForSession = false;
    transferMode = TransferMode::Unknown;
    deviceLost = false;
    boundHwnd = nullptr;
    // Reset frame-timing state so stale timestamps from the previous
    // device lifetime don't trigger false stall-recovery reloads.
    tickCallCount = 0;
    tickSuccessCount = 0;
    lastTickLogMs = 0;
    lastDropFpsTick = 0;
    lastSuccessTickMs = 0;
    lastDistinctPts = -1;
    lastDistinctPtsTickMs = 0;
    repeatedPtsRecoveryLogged = false;
  }
};

[[clang::no_destroy]] VideoPlayer g_player;

// ---------------------------------------------------------------------------
// Window finding (unchanged from the working GIF build)
// ---------------------------------------------------------------------------

BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM lParam) {
  HWND shellDllDefView =
      FindWindowExW(hwnd, nullptr, L"SHELLDLL_DefView", nullptr);
  if (shellDllDefView) {
    HWND *result = reinterpret_cast<HWND *>(lParam);
    *result = FindWindowExW(nullptr, hwnd, L"WorkerW", nullptr);
    return FALSE;
  }
  return TRUE;
}

HWND FindClassicTopLevelWorkerW(HWND progman, bool verbose = true) {
  HWND workerW = nullptr;
  EnumWindows(EnumWindowsProc, reinterpret_cast<LPARAM>(&workerW));
  if (workerW) {
    if (verbose) {
      Wh_Log(L"FindClassicTopLevelWorkerW: found top-level WorkerW sibling 0x%p",
             workerW);
    }
    return workerW;
  }
  return nullptr;
}

HWND FindChildWorkerW(HWND progman, bool verbose = true) {
  HWND workerW = nullptr;
  while ((workerW = FindWindowExW(progman, workerW, L"WorkerW", nullptr)) !=
         nullptr) {
    HWND defView =
        FindWindowExW(workerW, nullptr, L"SHELLDLL_DefView", nullptr);
    if (!defView) {
      if (verbose) {
        Wh_Log(
            L"FindChildWorkerW: found child WorkerW 0x%p (no SHELLDLL_DefView)",
            workerW);
      }
      return workerW;
    }
  }
  if (verbose) {
    Wh_Log(L"FindChildWorkerW: no usable child WorkerW found under Progman");
  }
  return nullptr;
}

HWND TryFindClassicWorkerWWithRetries(HWND progman) {
  DWORD_PTR result = 0;
  SendMessageTimeoutW(progman, WM_SPAWN_WORKER, 0, 0, SMTO_NORMAL, 1000,
                      &result);

  for (int attempt = 0; attempt < 10; attempt++) {
    if (WaitForSingleObject(g_shutdownEvent, 0) == WAIT_OBJECT_0)
      return nullptr;
    HWND workerW = FindClassicTopLevelWorkerW(progman);
    if (workerW)
      return workerW;
    HWND childWorkerW = FindChildWorkerW(progman);
    if (childWorkerW)
      return childWorkerW;
    if (WaitForSingleObject(g_shutdownEvent, 200) == WAIT_OBJECT_0)
      return nullptr;
    SendMessageTimeoutW(progman, WM_SPAWN_WORKER, 0, 0, SMTO_NORMAL, 1000,
                        &result);
  }
  Wh_Log(L"TryFindClassicWorkerWWithRetries: no usable WorkerW (sibling or "
         L"child) on this build");
  return nullptr;
}

void GetVirtualScreenRect(RECT &rc) {
  rc.left = GetSystemMetrics(SM_XVIRTUALSCREEN);
  rc.top = GetSystemMetrics(SM_YVIRTUALSCREEN);
  rc.right = rc.left + GetSystemMetrics(SM_CXVIRTUALSCREEN);
  rc.bottom = rc.top + GetSystemMetrics(SM_CYVIRTUALSCREEN);
}

void PinBehindTargetWindow() {
  if (!g_wallpaperWnd || g_wallpaperHidden)
    return;

  static HWND s_cachedWorkerW = nullptr;
  HWND activeWorkerW = nullptr;

  HWND progman = FindWindowW(L"Progman", nullptr);
  if (progman) {
    // Always check if a classic top-level WorkerW sibling hosting or adjacent to SHELLDLL_DefView exists.
    // On cold boot, Explorer creates SHELLDLL_DefView after initial mod load, so we must dynamically
    // detect when the true desktop WorkerW appears rather than relying on a stale early cached handle.
    HWND topWorker = FindClassicTopLevelWorkerW(progman, false);
    if (topWorker) {
      activeWorkerW = topWorker;
    } else if (s_cachedWorkerW && IsWindow(s_cachedWorkerW)) {
      activeWorkerW = s_cachedWorkerW;
    } else {
      activeWorkerW = FindChildWorkerW(progman, false);
    }
    s_cachedWorkerW = activeWorkerW;
  }

  if (activeWorkerW) {
    // If we were previously top-level or attached to a stale/destroyed WorkerW parent,
    // reparent dynamically to the active WorkerW hosting desktop icons.
    HWND currentParent = GetParent(g_wallpaperWnd);
    if (g_topLevelMode || currentParent != activeWorkerW) {
      Wh_Log(L"PinBehindTargetWindow: attaching wallpaper window to active WorkerW 0x%p (old parent 0x%p, topLevel=%d)",
             activeWorkerW, currentParent, g_topLevelMode ? 1 : 0);
      g_topLevelMode = false;
      SetParent(g_wallpaperWnd, activeWorkerW);
      DWORD style = GetWindowLongW(g_wallpaperWnd, GWL_STYLE);
      style = (style & ~WS_POPUP) | WS_CHILD | WS_CLIPSIBLINGS;
      SetWindowLongW(g_wallpaperWnd, GWL_STYLE, style);
      DWORD exStyle = GetWindowLongW(g_wallpaperWnd, GWL_EXSTYLE);
      exStyle |= WS_EX_TRANSPARENT | WS_EX_NOACTIVATE;
      SetWindowLongW(g_wallpaperWnd, GWL_EXSTYLE, exStyle);
    }

    // Ensure dimensions match activeWorkerW client area.
    RECT rcHost = {};
    if (GetClientRect(activeWorkerW, &rcHost)) {
      int w = rcHost.right - rcHost.left;
      int h = rcHost.bottom - rcHost.top;
      if (w <= 0 || h <= 0) {
        w = GetSystemMetrics(SM_CXVIRTUALSCREEN);
        h = GetSystemMetrics(SM_CYVIRTUALSCREEN);
      }
      if (w > 0 && h > 0 && (w != g_player.width || h != g_player.height)) {
        Wh_Log(L"PinBehindTargetWindow: host dimensions changed to %dx%d, resizing", w, h);
        SetWindowPos(g_wallpaperWnd, nullptr, 0, 0, w, h, SWP_NOZORDER | SWP_NOACTIVATE);
        g_player.Resize(w, h);
      }
    }
  } else if (!g_topLevelMode && !GetParent(g_wallpaperWnd)) {
    // WorkerW disappeared or detached; switch to top-level fallback mode.
    Wh_Log(L"PinBehindTargetWindow: WorkerW detached, switching to top-level fallback mode");
    g_topLevelMode = true;
    DWORD style = GetWindowLongW(g_wallpaperWnd, GWL_STYLE);
    style = (style & ~WS_CHILD) | WS_POPUP | WS_CLIPSIBLINGS;
    SetWindowLongW(g_wallpaperWnd, GWL_STYLE, style);
  }

  // Always keep at the bottom of the Z-order (both inside WorkerW and in top-level mode)
  SetWindowPos(g_wallpaperWnd, HWND_BOTTOM, 0, 0, 0, 0,
               SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOREDRAW);

  // If rendering is active and canPlay is true, make sure our window hasn't been hidden
  // by Explorer during startup/theme transition. HTML wallpapers don't play
  // through the video player -- they need the same "re-show" treatment while
  // they are the active wallpaper (fresh mod launches create the window
  // hidden, and without this the HTML wallpaper would never appear while its
  // WebView burns GPU rendering into an invisible window).
  bool htmlWantsShow = g_htmlActive.load() && !g_wallpaperHidden;
  if ((g_player.canPlay || htmlWantsShow) && !g_wallpaperHidden &&
      !IsWindowVisible(g_wallpaperWnd)) {
    ShowWindow(g_wallpaperWnd, SW_SHOWNOACTIVATE);
  }
}

// ---------------------------------------------------------------------------
// Fullscreen-pause heuristic (unchanged)
// ---------------------------------------------------------------------------

// RAII guard for GDI HRGN handles -- ensures DeleteObject is called on
// all exit paths without manual bookkeeping.
struct HRGNGuard {
  HRGN h = nullptr;
  HRGNGuard() = default;
  ~HRGNGuard() {
    if (h)
      DeleteObject(h);
  }
  // Non-copyable.
  HRGNGuard(const HRGNGuard &) = delete;
  HRGNGuard &operator=(const HRGNGuard &) = delete;
};

bool IsDesktopFullyCovered(bool forceCheck = false) {
  static DWORD lastCheckTick = 0;
  static bool cachedResult = false;
  DWORD now = GetTickCount();
  int checkIntervalMs = g_occlusionIntervalMs.load();
  if (!forceCheck && now - lastCheckTick < static_cast<DWORD>(checkIntervalMs) && lastCheckTick != 0) {
    return cachedResult;
  }
  lastCheckTick = now;

  Profiler::BeginSection("OcclusionCheck");
  struct OcclusionGuard {
    ~OcclusionGuard() { Profiler::EndSection("OcclusionCheck"); }
  } occGuard;

  // Determine target screen bounds that our wallpaper covers.
  // If g_wallpaperWnd exists and has valid bounds, use it; otherwise use
  // virtual screen bounds.
  RECT rcTarget = {};
  if (!g_wallpaperWnd || !GetWindowRect(g_wallpaperWnd, &rcTarget) ||
      IsRectEmpty(&rcTarget)) {
    GetVirtualScreenRect(rcTarget);
  }

  static HWND s_desktopHost = nullptr;
  if (s_desktopHost && !IsWindow(s_desktopHost)) {
    s_desktopHost = nullptr;
  }

  HRGNGuard uncoveredGuard;
  HWND hwnd = GetTopWindow(nullptr);
  while (hwnd) {
    // Fast O(1) stop conditions: our own window, direct parent, or known
    // desktop host
    if (hwnd == g_wallpaperWnd ||
        (g_wallpaperWnd && hwnd == GetParent(g_wallpaperWnd)) ||
        (s_desktopHost && hwnd == s_desktopHost)) {
      break;
    }

    // Fast-path filter: immediately skip hidden or minimized windows
    // right up front before making string or attribute queries.
    if (!IsWindowVisible(hwnd) || IsIconic(hwnd)) {
      hwnd = GetWindow(hwnd, GW_HWNDNEXT);
      continue;
    }

    LONG style = GetWindowLongW(hwnd, GWL_STYLE);
    LONG exStyle = GetWindowLongW(hwnd, GWL_EXSTYLE);

    // 1. Skip click-through / transparent hit-test windows (e.g. Discord
    // overlay, RTSS overlay, recording indicator borders, crosshairs).
    if (exStyle & WS_EX_TRANSPARENT) {
      hwnd = GetWindow(hwnd, GW_HWNDNEXT);
      continue;
    }

    // 2. Skip tool windows unless they explicitly opt into being taskbar app
    // windows (e.g. NVIDIA GeForce recording overlay, floating status popups,
    // hidden background helpers).
    if ((exStyle & WS_EX_TOOLWINDOW) && !(exStyle & WS_EX_APPWINDOW)) {
      hwnd = GetWindow(hwnd, GW_HWNDNEXT);
      continue;
    }

    // 3. Skip non-activating overlay/indicator windows (e.g. Game Bar
    // background capture, performance monitors, widgets that never take
    // keyboard focus).
    if ((exStyle & WS_EX_NOACTIVATE) && !(exStyle & WS_EX_APPWINDOW)) {
      hwnd = GetWindow(hwnd, GW_HWNDNEXT);
      continue;
    }

    // Fast bounding screening: GetWindowRect is orders of magnitude faster
    // than DWM attribute queries or class name strings. If the coarse rect
    // doesn't even intersect our target screen bounds, skip this window
    // immediately without calling DWM or string APIs!
    RECT wr = {};
    if (!GetWindowRect(hwnd, &wr) || IsRectEmpty(&wr)) {
      hwnd = GetWindow(hwnd, GW_HWNDNEXT);
      continue;
    }
    RECT dummyFast;
    if (!IntersectRect(&dummyFast, &wr, &rcTarget)) {
      hwnd = GetWindow(hwnd, GW_HWNDNEXT);
      continue;
    }

    wchar_t className[64] = {};
    GetClassNameW(hwnd, className, ARRAYSIZE(className));
    if (wcscmp(className, L"Progman") == 0) {
      break;
    }
    if (wcscmp(className, L"WorkerW") == 0) {
      if (FindWindowExW(hwnd, nullptr, L"SHELLDLL_DefView", nullptr) !=
          nullptr) {
        s_desktopHost = hwnd;
        break;
      }
      hwnd = GetWindow(hwnd, GW_HWNDNEXT);
      continue;
    }

    // Check cloaked by DWM (e.g. UWP background apps or windows on other
    // virtual desktops)
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked,
                                        sizeof(cloaked))) &&
        cloaked != 0) {
      hwnd = GetWindow(hwnd, GW_HWNDNEXT);
      continue;
    }

    // Check layered/transparent windows
    if (exStyle & WS_EX_LAYERED) {
      BYTE alpha = 0;
      DWORD flags = 0;
      if (GetLayeredWindowAttributes(hwnd, nullptr, &alpha, &flags)) {
        // If nearly invisible alpha OR chroma-keyed (transparent background
        // cutouts), skip
        if (((flags & LWA_ALPHA) && alpha < 15) || (flags & LWA_COLORKEY)) {
          hwnd = GetWindow(hwnd, GW_HWNDNEXT);
          continue;
        }
      }
    }

    // Fullscreen browser videos are usually borderless windows. If the
    // foreground app covers an entire monitor, pause playback even when its
    // window has no caption or thick frame. This also handles a fullscreen
    // video on just one monitor of a multi-monitor desktop.
    HWND foreground = GetForegroundWindow();
    if (foreground && hwnd == GetAncestor(foreground, GA_ROOT) &&
        hwnd != GetDesktopWindow()) {
      HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
      MONITORINFO mi = {sizeof(mi)};
      if (GetMonitorInfoW(monitor, &mi) &&
          wr.left <= mi.rcMonitor.left + 4 &&
          wr.top <= mi.rcMonitor.top + 4 &&
          wr.right >= mi.rcMonitor.right - 4 &&
          wr.bottom >= mi.rcMonitor.bottom - 4) {
        cachedResult = true;
        return true;
      }
    }

    // Borderless windows without WS_CAPTION/WS_THICKFRAME that are NOT explicit
    // taskbar app windows (WS_EX_APPWINDOW) are modern composition/overlay
    // helpers or desktop backdrop hosts, not occluding applications.
    if (!(style & WS_CAPTION) && !(style & WS_THICKFRAME) &&
        !(exStyle & WS_EX_APPWINDOW)) {
      hwnd = GetWindow(hwnd, GW_HWNDNEXT);
      continue;
    }

    // Refine to true visible bounds (excluding invisible DWM drop shadows
    // around normal windows)
    if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &wr,
                                     sizeof(wr)))) {
      if (!GetWindowRect(hwnd, &wr)) {
        hwnd = GetWindow(hwnd, GW_HWNDNEXT);
        continue;
      }
    }

    // If maximized, ensure we cover the exact monitor bounds across border edge
    // discrepancies
    if (IsZoomed(hwnd)) {
      HMONITOR mon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
      MONITORINFO mi = {sizeof(mi)};
      if (GetMonitorInfoW(mon, &mi)) {
        wr = mi.rcMonitor;
      }
    }

    // Fast-path check: if this single window completely covers our target rect
    // right now, return true immediately without allocating any GDI regions or
    // calling CombineRgn!
    if (wr.left <= rcTarget.left + 4 && wr.top <= rcTarget.top + 4 &&
        wr.right >= rcTarget.right - 4 && wr.bottom >= rcTarget.bottom - 4) {
      if (!cachedResult) {
        wchar_t title[128] = {};
        GetWindowTextW(hwnd, title, ARRAYSIZE(title));
        Wh_Log(L"IsDesktopFullyCovered: covered (fast-path) by hwnd=0x%p class='%s' title='%s' rect=[%ld,%ld,%ld,%ld]",
               hwnd, className, title, wr.left, wr.top, wr.right, wr.bottom);
      }
      cachedResult = true;
      return true;
    }

    // Check if this window intersects our target at all before doing region
    // math
    RECT dummy;
    if (IntersectRect(&dummy, &wr, &rcTarget)) {
      // Lazy-initialize the uncovered region only when encountering the first
      // overlapping window
      if (!uncoveredGuard.h) {
        uncoveredGuard.h = CreateRectRgnIndirect(&rcTarget);
      }
      HRGN hrgnWnd = CreateRectRgnIndirect(&wr);
      if (hrgnWnd) {
        CombineRgn(uncoveredGuard.h, uncoveredGuard.h, hrgnWnd, RGN_DIFF);
        DeleteObject(hrgnWnd);
      }

      RECT rcBox = {};
      int rgnType = GetRgnBox(uncoveredGuard.h, &rcBox);
      LONGLONG remainingArea = static_cast<LONGLONG>(rcBox.right - rcBox.left) *
                               static_cast<LONGLONG>(rcBox.bottom - rcBox.top);
      LONGLONG totalArea = static_cast<LONGLONG>(rcTarget.right - rcTarget.left) *
                           static_cast<LONGLONG>(rcTarget.bottom - rcTarget.top);
      if (rgnType == NULLREGION || IsRectEmpty(&rcBox) ||
          (rcBox.right - rcBox.left <= 4 || rcBox.bottom - rcBox.top <= 4) ||
          (totalArea > 0 && remainingArea < (totalArea / 10))) {
        if (!cachedResult) {
          wchar_t title[128] = {};
          GetWindowTextW(hwnd, title, ARRAYSIZE(title));
          Wh_Log(L"IsDesktopFullyCovered: covered (rgn-box/partial >90%%) by hwnd=0x%p class='%s' title='%s'",
                 hwnd, className, title);
        }
        cachedResult = true;
        return true;
      }
    }

    hwnd = GetWindow(hwnd, GW_HWNDNEXT);
  }

  // uncoveredGuard's destructor handles DeleteObject automatically.
  cachedResult = false;
  return false;
}

// ---------------------------------------------------------------------------
// Battery / power management helper
// ---------------------------------------------------------------------------

void CheckBatteryState() {
  static DWORD lastBatteryCheckTick = 0;
  DWORD now = GetTickCount();
  if (now - lastBatteryCheckTick < 1000 && lastBatteryCheckTick != 0) {
    return;
  }
  lastBatteryCheckTick = now;

  Profiler::BeginSection("BatteryCheck");
  struct BatteryGuard {
    ~BatteryGuard() { Profiler::EndSection("BatteryCheck"); }
  } batGuard;

  SYSTEM_POWER_STATUS status = {};
  if (GetSystemPowerStatus(&status)) {
    g_isOnBattery = (status.ACLineStatus == 0);
  } else {
    g_isOnBattery = false;
  }

  if (g_batteryMode.load() == BatteryMode::Pause) {
    g_player.SetPausedForBattery(g_isOnBattery);
  } else {
    g_player.SetPausedForBattery(false);
  }
}

// ---------------------------------------------------------------------------
// Window procedure
// ---------------------------------------------------------------------------

bool IsDesktopFullyCovered(bool forceCheck);
namespace FastWallpaperBackend {
void OpenPanel();
void StartModernUi();
void OpenModernPicker();
void CloseModernPicker();
void SettingsChanged();
void Shutdown();
} // namespace FastWallpaperBackend
namespace Swp {
void OpenPicker();
void OpenFolderChooser();
void SettingsChanged();
void Shutdown();
} // namespace Swp
void AdvancePlaylist(int delta);
void PickRandomWallpaper();
void ToggleUserPause();
void RestartPlayback();
void ToggleWallpaperVisibility(HWND hwnd);
void ToggleMute();
void AdjustVolume(int delta);
void AutoCyclePlaylistTick();
void UpdateAutoCycleTimer();
void RefreshPlaylistFromSettings();
bool IsHtmlSource(const std::wstring &source);
void HtmlLoadSource(const std::wstring &source);
void HtmlShutdown();
void HtmlUpdateOcclusion(bool covered);
void HtmlUpdateBounds();
void HtmlApplyAudioSettings();
void HtmlRestartPlayback();
bool ResolveVideoSource(std::wstring &outPath);
void ReloadWallpaperSource();
void MarkWallpaperSourceChanged();
extern DWORD g_threadId;
void CheckContextMenuRequestFile();
void DesktopIconsSetHidden(bool wantHidden);
extern std::wstring g_loadedHtmlSource; // defined with the other WebView2 state

HWINEVENTHOOK g_hWinEventHook = nullptr;

VOID CALLBACK WinEventProc(HWINEVENTHOOK hWinEventHook, DWORD event, HWND hwnd,
                           LONG idObject, LONG idChild, DWORD dwEventThread,
                           DWORD dwmsEventTime) {
  if (!g_wallpaperWnd) return;
  if (event == EVENT_SYSTEM_FOREGROUND || event == EVENT_SYSTEM_MINIMIZEEND || event == EVENT_SYSTEM_MINIMIZESTART) {
    bool covered = IsDesktopFullyCovered(true);
    g_player.SetPausedForFullscreen(covered);
  }
}

LRESULT CALLBACK WallpaperWndProc(HWND hwnd, UINT msg, WPARAM wParam,
                                  LPARAM lParam) {
  switch (msg) {
  case WM_NCHITTEST:
    return HTTRANSPARENT;
  case WM_MOUSEACTIVATE:
    return MA_NOACTIVATEANDEAT;
  case WM_SETFOCUS:
    return 0;
  case WM_CONTEXTMENU:
  case WM_RBUTTONDOWN:
  case WM_RBUTTONUP:
  case WM_LBUTTONDOWN:
  case WM_LBUTTONUP:
    return 0;
  case WM_ERASEBKGND:
    // The class background brush is black; actually fill now instead of
    // claiming "already erased" -- otherwise the last video frame stays
    // baked on the window surface underneath the WebView layer.
    return DefWindowProcW(hwnd, msg, wParam, lParam);
  case WM_PAINT: {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hwnd, &ps);
    if (hdc)
      FillRect(hdc, &ps.rcPaint, (HBRUSH)GetStockObject(BLACK_BRUSH));
    EndPaint(hwnd, &ps);
    return 0;
  }
  case WM_TIMER: {
    if (wParam == kRenderTimerId) {
      g_player.Tick(g_fitMode.load(), g_isOnBattery);
    } else if (wParam == kOcclusionTimerId) {
      g_player.CheckLoadTimeout();
      CheckBatteryState();
      bool covered = IsDesktopFullyCovered();
      g_player.SetPausedForFullscreen(covered);
      HtmlUpdateOcclusion(covered);
    } else if (wParam == kZOrderTimerId) {
      PinBehindTargetWindow();
      HtmlUpdateBounds();
    } else if (wParam == kSourceRetryTimerId) {
      KillTimer(hwnd, kSourceRetryTimerId);
      ReloadWallpaperSource();
    } else if (wParam == kAutoCycleTimerId) {
      AutoCyclePlaylistTick();
    } else if (wParam == kHtmlRetryTimerId) {
      KillTimer(hwnd, kHtmlRetryTimerId);
      // An HTML wallpaper died (process failure or engine load failure):
      // re-load the same HTML instead of re-resolving the source, which
      // could silently fall back to a playlist video.
      if (g_htmlActive.load() && !g_loadedHtmlSource.empty()) {
        Wh_Log(L"HtmlRetry: re-loading previous HTML wallpaper");
        HtmlLoadSource(g_loadedHtmlSource);
      } else {
        ReloadWallpaperSource();
      }
    } else if (wParam == kContextMenuRequestTimerId) {
      CheckContextMenuRequestFile();
    } else if (wParam == kVideoTransitionTimerId) {
      VideoTransitionTick();
    }
    return 0;
  }
  case kMsgMediaEngineEvent: {
    DWORD event = (DWORD)wParam;
    if (event == MF_MEDIA_ENGINE_EVENT_CANPLAY) {
      g_player.OnCanPlay();
    } else if (event == MF_MEDIA_ENGINE_EVENT_LOADEDMETADATA) {
      // Some containers/codecs reliably fire LOADEDMETADATA but
      // are flaky about CANPLAY specifically -- treat both as
      // "ready", same as the D3D9/GIF-era player did. OnCanPlay()
      // is idempotent (just sets canPlay=true again and re-checks
      // wantsPlay), so it's safe to call from both events.
      Wh_Log(L"WallpaperWndProc: MF_MEDIA_ENGINE_EVENT_LOADEDMETADATA");
      g_player.OnCanPlay();
    } else if (event == MF_MEDIA_ENGINE_EVENT_ERROR) {
      Profiler::RecordEvent(L"MFError");
      Wh_Log(L"WallpaperWndProc: MF_MEDIA_ENGINE_EVENT_ERROR, param1=%ld",
             (long)lParam);
    } else if (event != MF_MEDIA_ENGINE_EVENT_TIMEUPDATE &&
               event != (DWORD)18) {
      // Filter TIMEUPDATE (spams every ~250ms) -- check both the
      // symbolic constant and the literal 18 since MinGW headers may
      // define different enum values than the Windows SDK.
      Wh_Log(L"WallpaperWndProc: media engine event %lu, param1=%ld",
             (unsigned long)event, (long)lParam);
    }
    return 0;
  }
  case WM_HOTKEY: {
    switch (wParam) {
      case kHotkeyIdPickFile:
        Swp::OpenPicker();
        break;
      case kHotkeyIdPickFolder:
        Swp::OpenFolderChooser();
        break;
      case kHotkeyIdNextWallpaper:
        AdvancePlaylist(1);
        break;
      case kHotkeyIdPrevWallpaper:
        AdvancePlaylist(-1);
        break;
      case kHotkeyIdRandomWallpaper:
        PickRandomWallpaper();
        break;
      case kHotkeyIdPauseResume:
        ToggleUserPause();
        break;
      case kHotkeyIdRestart:
        RestartPlayback();
        break;
      case kHotkeyIdHideShow:
        ToggleWallpaperVisibility(hwnd);
        break;
      case kHotkeyIdMute:
        ToggleMute();
        break;
      case kHotkeyIdVolumeUp:
        AdjustVolume(10);
        break;
      case kHotkeyIdVolumeDown:
        AdjustVolume(-10);
        break;
      case kHotkeyIdProfilerHud:
        Profiler::CycleMode();
        break;
      default:
        break;
    }
    return 0;
  }
  case WM_POWERBROADCAST: {
    if (wParam == PBT_APMRESUMEAUTOMATIC || wParam == PBT_APMRESUMESUSPEND ||
        wParam == PBT_APMPOWERSTATUSCHANGE) {
      Wh_Log(L"WallpaperWndProc: WM_POWERBROADCAST (wParam=0x%04lX)",
             (unsigned long)wParam);
      CheckBatteryState();
      g_player.OnSystemResume();
    }
    return TRUE;
  }
  case WM_DISPLAYCHANGE: {
    Wh_Log(L"WallpaperWndProc: WM_DISPLAYCHANGE");
    g_player.destRectValid = false;

    // A monitor being added/removed/resized changes the bounds we need
    // to cover -- previously only the dest-rect cache was invalidated,
    // so the window itself (and the player's swap chain) kept the old
    // size until the next manual reload, leaving clipping or letterbox
    // artifacts on the new layout.
    if (g_topLevelMode) {
      RECT vr;
      GetVirtualScreenRect(vr);
      int w = vr.right - vr.left;
      int h = vr.bottom - vr.top;
      SetWindowPos(hwnd, nullptr, vr.left, vr.top, w, h,
                   SWP_NOZORDER | SWP_NOACTIVATE);
      g_player.Resize(w, h);
      PinBehindTargetWindow();
    } else {
      HWND parent = GetParent(hwnd);
      if (parent) {
        RECT hostClient = {};
        GetClientRect(parent, &hostClient);
        int w = hostClient.right - hostClient.left;
        int h = hostClient.bottom - hostClient.top;
        if (w > 0 && h > 0) {
          SetWindowPos(hwnd, nullptr, 0, 0, w, h,
                       SWP_NOZORDER | SWP_NOACTIVATE);
          g_player.Resize(w, h);
        }
      }
    }

    g_player.OnSystemResume();
    return 0;
  }
  case WM_WTSSESSION_CHANGE: {
    Wh_Log(L"WallpaperWndProc: WM_WTSSESSION_CHANGE wParam=%lu", (unsigned long)wParam);
    if (wParam == WTS_SESSION_LOCK || wParam == WTS_REMOTE_CONNECT) {
      g_player.SetPausedForSession(true);
    } else if (wParam == WTS_SESSION_UNLOCK || wParam == WTS_REMOTE_DISCONNECT) {
      g_player.SetPausedForSession(false);
    }
    return 0;
  }
  case WM_DESTROY:
    KillTimer(hwnd, kRenderTimerId);
    KillTimer(hwnd, kZOrderTimerId);
    KillTimer(hwnd, kOcclusionTimerId);
    KillTimer(hwnd, kSourceRetryTimerId);
    KillTimer(hwnd, kAutoCycleTimerId);
    KillTimer(hwnd, kHtmlRetryTimerId);
    KillTimer(hwnd, kContextMenuRequestTimerId);
    DestroyVideoTransitionWindow();
    return 0;
  }
  return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// ---------------------------------------------------------------------------
// Wallpaper playlist -- directory scrolling support
// ---------------------------------------------------------------------------

const size_t kMaxPlaylistEntries = 2048;

// All file extensions the wallpaper can play (videos + HTML wallpapers).
// Used by folder scans / playlist filtering, the wallpaper picker and the
// registered Explorer context menu entries, so it must stay in sync.
static const PCWSTR kWallpaperExtensions[] = {L".mp4",  L".m4v",  L".mov",
                                              L".wmv", L".webm", L".html",
                                              L".htm"};

bool IsVideoFileName(const wchar_t *name) {
  PCWSTR ext = wcsrchr(name, L'.');
  if (!ext)
    return false;
  for (PCWSTR e : kWallpaperExtensions) {
    if (_wcsicmp(ext, e) == 0)
      return true;
  }
  return false;
}

std::wstring PlaylistJoinPath(const std::wstring &dir, const wchar_t *name) {
  if (!dir.empty() && dir.back() != L'\\' && dir.back() != L'/')
    return dir + L"\\" + name;
  return dir + name;
}

// Caller must hold g_pathLock.
void BuildPlaylistLocked(const std::wstring &dir, bool recursive) {
  g_playlist.clear();
  g_playlistIndex = 0;
  g_playlistDir = dir;
  g_playlistRecursive = recursive;
  if (dir.empty())
    return;

  // Breadth-first directory walk; caps the total entry count so a huge
  // directory tree can never stall the wallpaper thread.
  std::vector<std::wstring> pendingDirs;
  pendingDirs.push_back(dir);
  while (!pendingDirs.empty() && g_playlist.size() < kMaxPlaylistEntries) {
    std::wstring current = pendingDirs.back();
    pendingDirs.pop_back();

    WIN32_FIND_DATAW fd = {};
    HANDLE find = FindFirstFileExW(PlaylistJoinPath(current, L"*").c_str(),
                                   FindExInfoBasic, &fd, FindExSearchNameMatch,
                                   nullptr, FIND_FIRST_EX_LARGE_FETCH);
    if (find == INVALID_HANDLE_VALUE)
      continue;
    do {
      if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0)
        continue;
      if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
        if (recursive)
          pendingDirs.push_back(PlaylistJoinPath(current, fd.cFileName));
        continue;
      }
      if (IsVideoFileName(fd.cFileName))
        g_playlist.push_back(PlaylistJoinPath(current, fd.cFileName));
    } while (FindNextFileW(find, &fd));
    FindClose(find);
  }

  std::sort(g_playlist.begin(), g_playlist.end(),
            [](const std::wstring &a, const std::wstring &b) {
              return _wcsicmp(a.c_str(), b.c_str()) < 0;
            });
}

// Makes sure a playlist exists for the active wallpaper directory. If no
// directory is configured, falls back to the current video's own folder so
// the next/previous hotkeys work right after picking a single file.
bool EnsurePlaylistForCurrentDirectory() {
  EnterCriticalSection(&g_pathLock);
  std::wstring dir = g_wallpaperDir;
  bool recursive = g_includeSubfolders.load();
  if (dir.empty()) {
    std::wstring video = g_videoPath;
    size_t slash = video.find_last_of(L"\\/");
    if (slash != std::wstring::npos)
      dir = video.substr(0, slash);
  }
  if (g_playlist.empty() || g_playlistDir != dir ||
      g_playlistRecursive != recursive) {
    BuildPlaylistLocked(dir, recursive);
  }
  bool ok = !g_playlist.empty();
  LeaveCriticalSection(&g_pathLock);
  return ok;
}

void UpdateAutoCycleTimer() {
  if (!g_wallpaperWnd || !IsWindow(g_wallpaperWnd))
    return;
  int minutes = g_autoCycleMinutes.load();
  if (minutes > 0) {
    SetTimer(g_wallpaperWnd, kAutoCycleTimerId,
             static_cast<UINT>(minutes) * 60000u, nullptr);
  } else {
    KillTimer(g_wallpaperWnd, kAutoCycleTimerId);
  }
}


void SelectWallpaperFromPlaylist(int delta, bool random) {
  static bool s_randomSeeded = []() {
    srand(static_cast<unsigned>(GetTickCount()));
    return true;
  }();
  (void)s_randomSeeded;

  if (!EnsurePlaylistForCurrentDirectory()) {
    Wh_Log(L"Wallpaper playlist: no wallpaper directory set or the folder "
           L"contains no supported videos");
    return;
  }

  std::wstring newPath;
  EnterCriticalSection(&g_pathLock);
  size_t count = g_playlist.size();
  size_t index = g_playlistIndex < count ? g_playlistIndex : 0;
  if (random && count > 1) {
    // Pick any entry except the one currently playing.
    index = (index + 1 + rand() % (count - 1)) % count;
  } else if (count > 0) {
    long long next = static_cast<long long>(index) + delta;
    next %= static_cast<long long>(count);
    if (next < 0)
      next += static_cast<long long>(count);
    index = static_cast<size_t>(next);
  }
  g_playlistIndex = index;
  newPath = g_playlist[index];
  g_videoPath = newPath;
  LeaveCriticalSection(&g_pathLock);

  Wh_SetStringValue(L"LastPlaylistFile", newPath.c_str());
  Wh_SetStringValue(L"LastPickedVideoPath", newPath.c_str());
  Wh_Log(L"Wallpaper playlist: switching to %s", newPath.c_str());
  g_videoTransitionPending = true;
  MarkWallpaperSourceChanged();
  ReloadWallpaperSource();
}

void AdvancePlaylist(int delta) { SelectWallpaperFromPlaylist(delta, false); }

void PickRandomWallpaper() { SelectWallpaperFromPlaylist(0, true); }

// Called on the wallpaper thread when the wallpaperDirectory setting changed.
void RefreshPlaylistFromSettings() {
  std::wstring dir;
  EnterCriticalSection(&g_pathLock);
  dir = g_wallpaperDir;
  BuildPlaylistLocked(dir, g_includeSubfolders.load());
  // Keep playing the current video if it is still part of the new playlist.
  std::wstring current = g_videoPath;
  if (!current.empty()) {
    for (size_t i = 0; i < g_playlist.size(); ++i) {
      if (_wcsicmp(g_playlist[i].c_str(), current.c_str()) == 0) {
        g_playlistIndex = i;
        break;
      }
    }
  }
  bool playlistEmpty = g_playlist.empty();
  LeaveCriticalSection(&g_pathLock);

  if (playlistEmpty) {
    Wh_Log(L"Wallpaper playlist: directory '%s' contains no supported videos",
           dir.c_str());
  } else {
    std::wstring currentNow = GetVideoPathSetting();
    if (currentNow.empty() || !PathFileExistsW(currentNow.c_str()))
      SelectWallpaperFromPlaylist(0, false);
  }
  UpdateAutoCycleTimer();
}

void AutoCyclePlaylistTick() {
  // Skip while the video is paused for any reason (hidden, fullscreen app,
  // battery saver, lock screen, manual pause) so we never burn decode/present
  // cycles on a wallpaper nobody can see.
  if (g_player.IsEffectivePaused())
    return;
  if (GetWallpaperDirSetting().empty())
    return;
  AdvancePlaylist(1);
}


// ---------------------------------------------------------------------------
// Hotkey actions
// ---------------------------------------------------------------------------

void ToggleUserPause() {
  bool paused = !g_userPaused.load();
  g_userPaused = paused;
  Profiler::RecordEvent(paused ? L"UserPause" : L"UserResume");
  g_player.UpdatePlaybackState();
  Wh_Log(L"Pause/resume hotkey: userPaused=%d", paused ? 1 : 0);
}

void RestartPlayback() {
  if (g_htmlActive.load()) {
    HtmlRestartPlayback();
    return;
  }
  if (g_player.engine.Get()) {
    g_player.engine->SetCurrentTime(0.0);
    Wh_Log(L"Restart hotkey: video restarted from the beginning");
  }
}

// ---------------------------------------------------------------------------
// Toggle toast ("wallpaper shown / hidden")
// ---------------------------------------------------------------------------
//
// A small translucent rounded notification slides down and fades in near the
// top-right of the primary monitor when the wallpaper is hidden or shown,
// pauses briefly and fades out and slides back up. It is click-through and
// never takes focus, lives entirely on the wallpaper thread (which already
// runs a message loop), touches no external UI libraries, and uses a GDI
// UpdateLayeredWindow bitmap with per-pixel alpha plus a global slide/fade
// animation driven by a 16 ms timer.

struct ToastUiState {
  HWND wnd = nullptr;
  unsigned tick = 0;
  int x = 0;      // animation anchor (computed at start)
  int finY = 0;   // resting y
  int startY = 0; // spawn y (behind the taskbar edge)
  std::wstring title;
  std::wstring hint;
  std::wstring bakedTitle; // texts actually baked into `baked`
  std::wstring bakedHint;
  HBITMAP baked = nullptr;   // premultiplied ARGB artwork (opaque content)
  HBITMAP animBmp = nullptr; // DIB reused for animations
  HDC animDc = nullptr;
  SIZE bakedSize = {};
};

extern HMODULE g_modInstance; // defined in the mod lifecycle section

static ToastUiState g_toast;
static const wchar_t kToastWindowClass[] = L"LiveVideoWallpaperToast";
const UINT_PTR kToastTimerIdAnim = 8;

static void ToastStep(HWND hwnd);

// The window is only positioned; content goes through UpdateLayeredWindow.
LRESULT CALLBACK ToastWndProc(HWND hwnd, UINT msg, WPARAM wParam,
                              LPARAM lParam) {
  switch (msg) {
    case WM_TIMER:
      if (wParam == kToastTimerIdAnim) {
        ToastStep(hwnd);
      }
      return 0;
    case WM_PAINT: {
      PAINTSTRUCT ps;
      BeginPaint(hwnd, &ps);
      EndPaint(hwnd, &ps);
      return 0;
    }
    case WM_DESTROY:
      g_toast.wnd = nullptr;
      break;
  }
  return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// bakes the notification artwork once per text change: opaque artwork
// (rounded dim panel + accent border + two text lines), then a per-pixel
// alpha pass that premultiplies the content and discards everything outside
// the rounded rectangle.
static void ToastBake() {
  bool reuse = !g_toast.title.empty() && g_toast.baked &&
               g_toast.title == g_toast.bakedTitle &&
               g_toast.hint == g_toast.bakedHint;
  if (reuse)
    return;

  if (g_toast.baked) {
    DeleteObject(g_toast.baked);
    g_toast.baked = nullptr;
  }
  if (g_toast.animDc) {
    DeleteDC(g_toast.animDc);
    g_toast.animDc = nullptr;
  }
  if (g_toast.animBmp) {
    DeleteObject(g_toast.animBmp);
    g_toast.animBmp = nullptr;
  }

  int dpi;
  HDC screen = GetDC(nullptr);
  dpi = GetDeviceCaps(screen, LOGPIXELSX);
  double S = static_cast<double>(dpi) / 96.0;
  int padX = static_cast<int>(32 * S);      // wider side padding
  int padTop = static_cast<int>(14 * S);
  int padBottom = static_cast<int>(13 * S);
  int radius = static_cast<int>(16 * S);    // rounder corners
  int borderPen = static_cast<int>(2 * S);  // thicker accent border
  int accentBarW = static_cast<int>(6 * S); // left accent stripe
  int gap = static_cast<int>(8 * S);

  // Measure the text.
  HDC measureDc = CreateCompatibleDC(screen);
  UINT align = TA_LEFT | TA_TOP;
  SetTextAlign(measureDc, align);

  HFONT titleFont = CreateFontW(
      -static_cast<int>(15.0 * S), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
      DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
      CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
  HFONT hintFont = CreateFontW(
      -static_cast<int>(12.0 * S), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
      DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
      CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");

  SIZE titleSize = {}, hintSize = {};
  HGDIOBJ oldTitleFont = SelectObject(measureDc, titleFont);
  GetTextExtentPoint32W(measureDc, g_toast.title.c_str(),
                        static_cast<int>(g_toast.title.size()), &titleSize);
  SelectObject(measureDc, hintFont);
  GetTextExtentPoint32W(measureDc, g_toast.hint.c_str(),
                        static_cast<int>(g_toast.hint.size()), &hintSize);
  SelectObject(measureDc, oldTitleFont);
  DeleteDC(measureDc);

  // Wider: min width 440dp, content-driven otherwise.
  int contentW = (titleSize.cx > hintSize.cx ? titleSize.cx : hintSize.cx);
  int w = contentW + 2 * padX + accentBarW;
  if (w < static_cast<int>(440 * S))
    w = static_cast<int>(440 * S);
  int h = padTop + titleSize.cy + gap + hintSize.cy + padBottom;

  // 32bpp top-down premultiplied DIB.
  BITMAPINFO bi = {};
  bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
  bi.bmiHeader.biWidth = w;
  bi.bmiHeader.biHeight = -h;
  bi.bmiHeader.biPlanes = 1;
  bi.bmiHeader.biBitCount = 32;
  bi.bmiHeader.biCompression = BI_RGB;

  void *bits = nullptr;
  HBITMAP bmp = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
  if (!bmp || !bits) {
    if (bmp)
      DeleteObject(bmp);
    ReleaseDC(nullptr, screen);
    DeleteObject(titleFont);
    DeleteObject(hintFont);
    return;
  }

  HDC mem = CreateCompatibleDC(screen);
  HGDIOBJ oldBmp = SelectObject(mem, bmp);

  // Opaque artwork first: panel fill + accent border + left accent stripe +
  // text. The alpha pass below reshapes it into a rounded, premultiplied
  // ARGB bitmap using the chosen colors.
  RECT full = {0, 0, w, h};
  FillRect(mem, &full, (HBRUSH)GetStockObject(BLACK_BRUSH));

  // Panel fill (custom bg color).
  HBRUSH fill = CreateSolidBrush(g_toastColorBg);
  HGDIOBJ removeBrush = SelectObject(mem, fill);
  RoundRect(mem, 0, 0, w, h, radius, radius);
  SelectObject(mem, removeBrush);
  DeleteObject(fill);

  // Left accent stripe (custom accent color).
  HBRUSH accent = CreateSolidBrush(g_toastColorAccent);
  removeBrush = SelectObject(mem, accent);
  Rectangle(mem, 0, 0, accentBarW, h);
  SelectObject(mem, removeBrush);
  DeleteObject(accent);

  // Accent border (1px, custom accent color) inset so it follows the panel.
  // Drawn as a thin rounded rect stroke via a pen.
  HPEN border = CreatePen(PS_SOLID, borderPen, g_toastColorAccent);
  HGDIOBJ removePen = SelectObject(mem, border);
  SelectObject(mem, GetStockObject(NULL_BRUSH));
  RoundRect(mem, borderPen / 2, borderPen / 2, w - borderPen / 2,
            h - borderPen / 2, radius, radius);
  SelectObject(mem, removePen);
  DeleteObject(border);

  SetBkMode(mem, TRANSPARENT);

  int textX = padX + accentBarW;
  RECT titleRect = {textX, padTop, w - padX, padTop + titleSize.cy};
  HGDIOBJ oldFont = SelectObject(mem, titleFont);
  SetTextColor(mem, g_toastColorText);
  DrawTextW(mem, g_toast.title.c_str(), -1, &titleRect, DT_LEFT | DT_SINGLELINE);

  RECT hintRect = {textX, padTop + titleSize.cy + gap, w - padX, h - padBottom};
  SelectObject(mem, hintFont);
  // Hint = text color dimmed toward the background by ~45%.
  BYTE tr = GetRValue(g_toastColorBg), tg = GetGValue(g_toastColorBg),
       tb = GetBValue(g_toastColorBg);
  BYTE rr = GetRValue(g_toastColorText), rg = GetGValue(g_toastColorText),
       rb = GetBValue(g_toastColorText);
  COLORREF hintCol = RGB(
      (BYTE)(rr + (tr - rr) * 45 / 100),
      (BYTE)(rg + (tg - rg) * 45 / 100),
      (BYTE)(rb + (tb - rb) * 45 / 100));
  SetTextColor(mem, hintCol);
  DrawTextW(mem, g_toast.hint.c_str(), -1, &hintRect, DT_LEFT | DT_SINGLELINE);

  SelectObject(mem, oldFont);
  GdiFlush();

  // Post pass: rounded-rect alpha mask + premultiplication + global opacity.
  const unsigned kPanelAlphaMask = 210; // base panel opacity (0-255)
  unsigned panelAlpha = kPanelAlphaMask * g_toastOpacityPercent / 100;
  auto *pixels = static_cast<unsigned *>(bits);
  for (int y = 0; y < h; ++y) {
    unsigned *row = pixels + static_cast<size_t>(y) * w;
    for (int x = 0; x < w; ++x) {
      unsigned char a = 0;
      // Rounded-rectangle mask test (same geometry as the GDI panel).
      int dx = x < radius ? radius - x : (x >= w - radius ? x - (w - radius - 1) : 0);
      int dy = y < radius ? radius - y : (y >= h - radius ? y - (h - radius - 1) : 0);
      if (dx * dx + dy * dy <= radius * radius)
        a = panelAlpha;
      unsigned px = row[x];
      unsigned r = (px >> 16) & 0xFF, g = (px >> 8) & 0xFF, b = px & 0xFF;
      r = r * a / 255;
      g = g * a / 255;
      b = b * a / 255;
      row[x] = (static_cast<unsigned>(a) << 24) | (r << 16) | (g << 8) | b;
    }
  }

  SelectObject(mem, oldBmp);
  DeleteDC(mem);
  ReleaseDC(nullptr, screen);
  DeleteObject(titleFont);
  DeleteObject(hintFont);

  g_toast.baked = bmp;
  g_toast.bakedSize.cx = w;
  g_toast.bakedSize.cy = h;
  g_toast.bakedTitle = g_toast.title;
  g_toast.bakedHint = g_toast.hint;

  // The animation bitmap must match the new artwork size.
  if (g_toast.animDc) {
    BITMAP abm = {};
    bool ok = g_toast.animBmp &&
              GetObjectW(g_toast.animBmp, sizeof(abm), &abm) &&
              abm.bmWidth == w && abm.bmHeight == h;
    if (!ok) {
      if (g_toast.animBmp)
        DeleteObject(g_toast.animBmp);
      DeleteDC(g_toast.animDc);
      g_toast.animBmp = nullptr;
      g_toast.animDc = nullptr;
    }
  }
}

// Bottom edge of the top taskbar (Shell_TrayWnd), or 0 if it isn't a
// top-positioned taskbar.
static int ToastTaskbarBottom() {
  HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
  if (!tray)
    return 0;
  RECT rc = {};
  if (!GetWindowRect(tray, &rc))
    return 0;
  // Top taskbar sits at the very top of the screen.
  if (rc.top <= rc.bottom && rc.top <= 20)
    return rc.bottom;
  return 0;
}

// Animation phases: slide+fade in (12 ticks ~200ms), hold, fade out (20
// ticks). On exit the panel slides back up *behind* the taskbar's bottom
// edge while fading to alpha 0 -- so it "fades into" a top taskbar.
static void ToastStep(HWND hwnd) {
  const unsigned kTicksIn = 12, kTicksOut = 20;
  unsigned holdTicks = static_cast<unsigned>(g_toastHoldMs) / 16;
  g_toast.tick++;

  unsigned inEnd = kTicksIn;
  unsigned outStart = kTicksIn + holdTicks;
  unsigned total = outStart + kTicksOut;

  double alphaF;
  int y;
  int slideMax = g_toast.finY - g_toast.startY; // full travel distance
  if (slideMax <= 0)
    slideMax = static_cast<int>(g_toast.bakedSize.cy) + 24;

  if (g_toast.tick <= inEnd) {
    double t = static_cast<double>(g_toast.tick) / kTicksIn;
    double eased = 1.0 - (1.0 - t) * (1.0 - t) * (1.0 - t);
    y = g_toast.startY + static_cast<int>(eased * slideMax);
    alphaF = t;
  } else if (g_toast.tick <= outStart) {
    y = g_toast.finY;
    alphaF = 1.0;
  } else if (g_toast.tick <= total) {
    double t = static_cast<double>(g_toast.tick - outStart) / kTicksOut;
    double eased = t * t * t; // ease-in: slow start, then slips up behind taskbar
    y = g_toast.finY + static_cast<int>((g_toast.startY - g_toast.finY) * eased);
    alphaF = 1.0 - t;
  } else {
    KillTimer(hwnd, kToastTimerIdAnim);
    DestroyWindow(hwnd);
    return;
  }

  // Re-anchor X each frame (taskbar width almost never changes, but safe).
  int screenW = GetSystemMetrics(SM_CXSCREEN);
  HDC screenDc = GetDC(nullptr);
  int margin = static_cast<int>(10 * (GetDeviceCaps(screenDc, LOGPIXELSX) / 96.0));
  ReleaseDC(nullptr, screenDc);
  int x = screenW - g_toast.bakedSize.cx - margin;
  SetWindowPos(hwnd, HWND_TOPMOST, x, y, 0, 0,
               SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOZORDER);

  if (g_toast.baked && g_toast.bakedSize.cx > 0) {
    HDC screen = GetDC(nullptr);
    BLENDFUNCTION blend = {AC_SRC_OVER, 0,
                           static_cast<BYTE>(alphaF * 255.0 + 0.5),
                           AC_SRC_ALPHA};
    POINT origin = {0, 0};
    UpdateLayeredWindow(hwnd, screen, nullptr, &g_toast.bakedSize,
                        g_toast.animDc, &origin, 0, &blend, ULW_ALPHA);
    ReleaseDC(nullptr, screen);
  }
}

// Shows (or restarts) the toggle notification on the wallpaper thread.
// Anchors to a top taskbar: spawns just behind its bottom edge, slides down
// into view below it, holds, then slides back up behind the edge while
// fading out.
void ShowWallpaperToast(BOOL shown) {
  g_toast.title = shown ? L"Wallpaper shown" : L"Wallpaper hidden";
  g_toast.hint = L"Ctrl+Shift+H to toggle";
  ToastBake();
  if (!g_toast.baked)
    return;

  if (!g_toast.wnd) {
    WNDCLASSW wc = {};
    wc.lpfnWndProc = ToastWndProc;
    wc.hInstance = g_modInstance;
    wc.lpszClassName = kToastWindowClass;
    RegisterClassW(&wc);
    g_toast.wnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE |
            WS_EX_TRANSPARENT,
        kToastWindowClass, L"", WS_POPUP, 0, -10000, 0, 0, nullptr, nullptr,
        g_modInstance, nullptr);
  }
  if (!g_toast.wnd)
    return;

  g_toast.tick = 0;

  // Seed the animation bitmap DC for UpdateLayeredWindow.
  if (!g_toast.animDc) {
    if (g_toast.animBmp) {
      DeleteObject(g_toast.animBmp);
      g_toast.animBmp = nullptr;
    }
    g_toast.animDc = CreateCompatibleDC(nullptr);
    g_toast.animBmp = (HBITMAP)CopyImage(g_toast.baked, IMAGE_BITMAP, 0, 0,
                                         LR_CREATEDIBSECTION);
    if (g_toast.animBmp)
      SelectObject(g_toast.animDc, g_toast.animBmp);
  }

  HDC desktopDc = GetDC(nullptr);
  double S = GetDeviceCaps(desktopDc, LOGPIXELSX) / 96.0;
  ReleaseDC(nullptr, desktopDc);
  int margin = static_cast<int>(10 * S);

  int taskbarBottom = ToastTaskbarBottom();
  // Resting position: just below the taskbar's bottom edge.
  g_toast.finY = taskbarBottom + margin;
  // Hidden position: bottom edge flush with taskbar bottom, panel tucked up
  // behind it (invisible because the taskbar covers it).
  g_toast.startY = taskbarBottom - g_toast.bakedSize.cy - margin;

  int screenW = GetSystemMetrics(SM_CXSCREEN);
  int x = screenW - g_toast.bakedSize.cx - margin;
  // Start hidden behind the taskbar edge.
  SetWindowPos(g_toast.wnd, HWND_TOPMOST, x, g_toast.startY,
               g_toast.bakedSize.cx, g_toast.bakedSize.cy, SWP_NOACTIVATE);
  ShowWindow(g_toast.wnd, SW_SHOWNOACTIVATE);
  SetTimer(g_toast.wnd, kToastTimerIdAnim, 16, nullptr);
}

void ToggleWallpaperVisibility(HWND hwnd) {
  g_wallpaperHidden = !g_wallpaperHidden;
  g_player.UpdatePlaybackState();
  ShowWindow(hwnd, g_wallpaperHidden ? SW_HIDE : SW_SHOWNOACTIVATE);
  if (!g_wallpaperHidden)
    PinBehindTargetWindow();
  HtmlUpdateOcclusion(g_htmlCovered.load());
  Wh_Log(L"Visibility toggled, hidden=%d", g_wallpaperHidden ? 1 : 0);
  ShowWallpaperToast(g_wallpaperHidden ? FALSE : TRUE);
}

void ToggleMute() {
  bool muted = !g_audioMuted.load();
  g_audioMuted = muted;
  if (g_player.engine.Get())
    g_player.engine->SetMuted(muted ? TRUE : FALSE);
  HtmlApplyAudioSettings();
  Wh_Log(L"Mute hotkey: muted=%d", muted ? 1 : 0);
}

void AdjustVolume(int delta) {
  // Wallpaper's own volume (this mod's audio engine), not the machine volume.
  int volume = g_audioVolume.load() + delta;
  if (volume < 0)
    volume = 0;
  if (volume > 100)
    volume = 100;
  if (volume != g_audioVolume.load()) {
    g_audioVolume = volume;
    if (g_player.engine.Get())
      g_player.engine->SetVolume(static_cast<double>(volume) / 100.0);
    HtmlApplyAudioSettings();
  }
  Wh_Log(L"Volume hotkey: volume=%d%%", volume);
}


// ---------------------------------------------------------------------------
// Configurable hotkeys
// ---------------------------------------------------------------------------

enum HotkeyParseResult {
  HotkeyDisabled, // empty setting string -> hotkey off
  HotkeyOk,
  HotkeyInvalid, // unparseable -> logged and ignored
};

bool HotkeyTokenIsModifier(const std::wstring &token, UINT *mods) {
  if (_wcsicmp(token.c_str(), L"ctrl") == 0 ||
      _wcsicmp(token.c_str(), L"control") == 0) {
    *mods |= MOD_CONTROL;
    return true;
  }
  if (_wcsicmp(token.c_str(), L"alt") == 0) {
    *mods |= MOD_ALT;
    return true;
  }
  if (_wcsicmp(token.c_str(), L"shift") == 0) {
    *mods |= MOD_SHIFT;
    return true;
  }
  if (_wcsicmp(token.c_str(), L"win") == 0 ||
      _wcsicmp(token.c_str(), L"windows") == 0 ||
      _wcsicmp(token.c_str(), L"logo") == 0) {
    *mods |= MOD_WIN;
    return true;
  }
  return false;
}

bool HotkeyTokenIsNamedKey(const std::wstring &token, UINT *vk) {
  static const struct {
    const wchar_t *name;
    UINT key;
  } kNamedKeys[] = {
      {L"space", VK_SPACE},       {L"tab", VK_TAB},
      {L"enter", VK_RETURN},      {L"return", VK_RETURN},
      {L"esc", VK_ESCAPE},        {L"escape", VK_ESCAPE},
      {L"backspace", VK_BACK},    {L"back", VK_BACK},
      {L"delete", VK_DELETE},     {L"del", VK_DELETE},
      {L"insert", VK_INSERT},     {L"ins", VK_INSERT},
      {L"home", VK_HOME},         {L"end", VK_END},
      {L"pageup", VK_PRIOR},      {L"pgup", VK_PRIOR},
      {L"pagedown", VK_NEXT},     {L"pgdn", VK_NEXT},
      {L"left", VK_LEFT},         {L"right", VK_RIGHT},
      {L"up", VK_UP},             {L"down", VK_DOWN},
      {L"plus", VK_OEM_PLUS},     {L"minus", VK_OEM_MINUS},
      {L"comma", VK_OEM_COMMA},   {L"period", VK_OEM_PERIOD},
      {L"dot", VK_OEM_PERIOD},    {L"slash", VK_OEM_2},
      {L"semicolon", VK_OEM_1},   {L"quote", VK_OEM_7},
      {L"bracketleft", VK_OEM_4}, {L"bracketright", VK_OEM_6},
      {L"backslash", VK_OEM_5},   {L"grave", VK_OEM_3},
      {L"multiply", VK_MULTIPLY}, {L"divide", VK_DIVIDE},
      {L"add", VK_ADD},           {L"subtract", VK_SUBTRACT},
      {L"decimal", VK_DECIMAL},   {L"numlock", VK_NUMLOCK},
      {L"scrolllock", VK_SCROLL}, {L"capslock", VK_CAPITAL},
      {L"printscreen", VK_SNAPSHOT}, {L"prtsc", VK_SNAPSHOT},
      {L"pausebreak", VK_PAUSE},  {L"apps", VK_APPS},
      {L"medianexttrack", VK_MEDIA_NEXT_TRACK},
      {L"mediaprevtrack", VK_MEDIA_PREV_TRACK},
      {L"mediaplaypause", VK_MEDIA_PLAY_PAUSE},
      {L"mediastop", VK_MEDIA_STOP},
      {L"volumemute", VK_VOLUME_MUTE},
      {L"volumeup", VK_VOLUME_UP},
      {L"volumedown", VK_VOLUME_DOWN},
  };
  for (const auto &entry : kNamedKeys) {
    if (_wcsicmp(token.c_str(), entry.name) == 0) {
      *vk = entry.key;
      return true;
    }
  }
  // Numpad keys: numpad0 .. numpad9
  if (token.size() == 7 && _wcsnicmp(token.c_str(), L"numpad", 6) == 0 &&
      token[6] >= L'0' && token[6] <= L'9') {
    *vk = VK_NUMPAD0 + (token[6] - L'0');
    return true;
  }
  // Function keys: f1 .. f24
  if (token.size() >= 2 && (token[0] == L'f' || token[0] == L'F')) {
    wchar_t *end = nullptr;
    long n = wcstol(token.c_str() + 1, &end, 10);
    if (end && *end == L'\0' && n >= 1 && n <= 24) {
      *vk = VK_F1 + static_cast<UINT>(n) - 1;
      return true;
    }
  }
  return false;
}


bool HotkeyTokenIsKey(const std::wstring &token, UINT *vk) {
  if (token.size() != 1)
    return false;
  wchar_t c = towupper(token[0]);
  if ((c >= L'A' && c <= L'Z') || (c >= L'0' && c <= L'9')) {
    *vk = static_cast<UINT>(c);
    return true;
  }
  // Punctuation characters.
  switch (token[0]) {
    case L',': *vk = VK_OEM_COMMA; return true;
    case L'.': *vk = VK_OEM_PERIOD; return true;
    case L'/': *vk = VK_OEM_2; return true;
    case L';': *vk = VK_OEM_1; return true;
    case L'\'': *vk = VK_OEM_7; return true;
    case L'[': *vk = VK_OEM_4; return true;
    case L']': *vk = VK_OEM_6; return true;
    case L'\\': *vk = VK_OEM_5; return true;
    case L'-': *vk = VK_OEM_MINUS; return true;
    case L'=': *vk = VK_OEM_PLUS; return true;
    case L'`': *vk = VK_OEM_3; return true;
  }
  // Fall back to the current keyboard layout for anything else.
  SHORT scan = VkKeyScanW(token[0]);
  if (scan != -1 && (scan & 0xff) != 0xff) {
    *vk = static_cast<UINT>(scan & 0xff);
    return true;
  }
  return false;
}

HotkeyParseResult ParseHotkeyString(const wchar_t *setting, UINT *modsOut,
                                    UINT *vkOut) {
  if (!setting)
    return HotkeyDisabled;
  const wchar_t *p = setting;
  while (*p == L' ' || *p == L'\t')
    p++;
  if (!*p)
    return HotkeyDisabled;

  UINT mods = 0;
  UINT vk = 0;
  bool haveKey = false;
  while (*p) {
    while (*p == L' ' || *p == L'\t')
      p++;
    if (!*p)
      break;
    const wchar_t *tokenStart = p;
    while (*p && *p != L'+' && *p != L' ' && *p != L'\t')
      p++;
    std::wstring token(tokenStart, p);
    while (*p == L' ' || *p == L'\t')
      p++;
    if (*p == L'+')
      p++;

    if (HotkeyTokenIsModifier(token, &mods))
      continue;
    UINT key = 0;
    if (HotkeyTokenIsNamedKey(token, &key) || HotkeyTokenIsKey(token, &key)) {
      vk = key;
      haveKey = true;
      continue;
    }
    return HotkeyInvalid;
  }

  if (!haveKey)
    return HotkeyInvalid;
  *modsOut = mods;
  *vkOut = vk;
  return HotkeyOk;
}


struct HotkeySettingDef {
  int id;
  PCWSTR settingName;
  PCWSTR actionName;
};

const HotkeySettingDef kHotkeyDefs[] = {
    {kHotkeyIdPickFile, L"hotkeyPickFile", L"open wallpaper picker"},
    {kHotkeyIdPickFolder, L"hotkeyPickFolder", L"choose wallpaper folder"},
    {kHotkeyIdNextWallpaper, L"hotkeyNextWallpaper", L"next wallpaper"},
    {kHotkeyIdPrevWallpaper, L"hotkeyPrevWallpaper", L"previous wallpaper"},
    {kHotkeyIdRandomWallpaper, L"hotkeyRandomWallpaper", L"random wallpaper"},
    {kHotkeyIdPauseResume, L"hotkeyPauseResume", L"pause/resume"},
    {kHotkeyIdRestart, L"hotkeyRestart", L"restart video"},
    {kHotkeyIdHideShow, L"hotkeyHideShow", L"hide/show wallpaper"},
    {kHotkeyIdMute, L"hotkeyMute", L"mute/unmute"},
    {kHotkeyIdVolumeUp, L"hotkeyVolumeUp", L"volume up"},
    {kHotkeyIdVolumeDown, L"hotkeyVolumeDown", L"volume down"},
    {kHotkeyIdProfilerHud, L"hotkeyProfilerHud", L"profiler HUD"},
};


// ---------------------------------------------------------------------------
// HTML / web wallpapers -- Edge WebView2 (lazy-loaded) + mouse forwarding
// ---------------------------------------------------------------------------
//
// Web wallpapers (local .html files or https:// URLs) are rendered with the
// system's WebView2 Runtime -- the same Edge-based engine Windows already
// ships for widgets and Office. The browser runs in its own
// msedgewebview2.exe processes; explorer.exe only hosts a lightweight
// controller window, and the whole engine is created lazily: switching back
// to a video wallpaper tears it down again, so the video profile of this mod
// is unchanged and no extra process exists unless an HTML wallpaper is
// actually selected.
//
// WebView2 is COM-based. The interface declarations below mirror the
// official WebView2.h vtable layouts (SDK 1.0.4314.35) so the mod needs no
// SDK headers; the tiny WebView2Loader.dll is located at runtime (see
// WvEnsureLoader).
//
// NOTE: this block sits above WndProc's section but below VideoPlayer, so it
// may use g_player, g_wallpaperWnd, Profiler and the reload helpers via
// their existing forward declarations.

typedef struct WvEventRegistrationToken {
  INT64 value;
} WvEventRegistrationToken;

struct ICoreWebView2;
struct ICoreWebView2_3;
struct ICoreWebView2_8;
struct ICoreWebView2Controller;
struct ICoreWebView2Settings;
struct ICoreWebView2TrySuspendCompletedHandler;
struct ICoreWebView2ProcessFailedEventArgs;
struct ICoreWebView2ProcessFailedEventHandler;
struct ICoreWebView2Environment;
struct ICoreWebView2CreateCoreWebView2ControllerCompletedHandler;

// ---------------------------------------------------------------------------
// Desktop icons auto-hide for HTML wallpapers ("Show desktop icons" toggle)
// ---------------------------------------------------------------------------
//
// When an HTML/web wallpaper becomes active, the desktop icons are hidden
// via the very same mechanism the desktop's own right-click > View menu
// ("Show desktop icons") uses: a WM_COMMAND with the shell's toggle command
// id posted to the desktop's SHELLDLL_DefView window. The current state is
// read from Explorer's own setting first, so we only toggle when the state
// would actually change. Icons are restored when the HTML wallpaper ends.
// If the user had icons hidden themselves before an HTML session started,
// that choice is preserved (mod only restores what it hid).
//
// NOTE: the desktop's icon view usually lives under Progman, but anything
// that reparents the wallpaper (including this mod's WorkerW hosting) moves
// it to a toplevel WorkerW sibling -- so both trees are searched.

static const UINT kDesktopIconsToggleCmdId = 0x7402; // "Show desktop icons"
static bool g_desktopIconsHiddenByHtml = false;      // we toggled them off

bool WallpaperIconsCurrentlyHidden() {
  DWORD hideIcons = 0, size = sizeof(hideIcons);
  LSTATUS st = RegGetValueW(HKEY_CURRENT_USER,
                            L"Software\\Microsoft\\Windows\\CurrentVersion\\"
                            L"Explorer\\Advanced",
                            L"HideIcons", RRF_RT_REG_DWORD, nullptr,
                            &hideIcons, &size);
  if (st != ERROR_SUCCESS || size != sizeof(hideIcons))
    hideIcons = 0; // value absent == icons shown
  return hideIcons != 0;
}

BOOL CALLBACK DesktopDefViewEnumProc(HWND hwnd, LPARAM lParam) {
  HWND defView = FindWindowExW(hwnd, nullptr, L"SHELLDLL_DefView", nullptr);
  if (defView) {
    *reinterpret_cast<HWND *>(lParam) = defView;
    return FALSE;
  }
  return TRUE;
}

// The desktop icon host window: under Progman, or under any top-level
// WorkerW when the icons were reparented.
HWND FindDesktopDefView() {
  HWND defView = nullptr;
  HWND progman = FindWindowW(L"Progman", nullptr);
  if (progman)
    defView = FindWindowExW(progman, nullptr, L"SHELLDLL_DefView", nullptr);
  if (!defView)
    EnumWindows(DesktopDefViewEnumProc, reinterpret_cast<LPARAM>(&defView));
  return defView;
}

// Toggles "Show desktop icons" (Windows' own context-menu toggle) only when
// the state would change. `wantHidden=false` restores only if we hid.
void DesktopIconsSetHidden(bool wantHidden) {
  bool alreadyHidden = WallpaperIconsCurrentlyHidden();
  if (wantHidden) {
    if (alreadyHidden || !g_htmlHidesIcons.load())
      return;                    // user's own hidden state stays untouched
    g_desktopIconsHiddenByHtml = true;
  } else {
    if (!g_desktopIconsHiddenByHtml)
      return;                    // nothing of ours to restore
    g_desktopIconsHiddenByHtml = false;
    if (!alreadyHidden)
      return;                    // user re-enabled them meanwhile
  }
  HWND defView = FindDesktopDefView();
  if (!defView) {
    Wh_Log(L"Desktop icons: no SHELLDLL_DefView found (wantHidden=%d)",
           wantHidden ? 1 : 0);
    if (!wantHidden)
      g_desktopIconsHiddenByHtml = true; // retry restore later? keep simple
    return;
  }
  PostMessageW(defView, WM_COMMAND,
               MAKELPARAM(kDesktopIconsToggleCmdId, 0), 0);
  Wh_Log(L"Desktop icons: %s via the shell's own toggle (SendDesktopContext)",
         wantHidden ? L"hidden" : L"shown");
}

// IIDs (from WebView2.h). The EnvironmentOptions IID is not needed since the
// loader's default options are used.
static const IID kWvIID_Environment = {
    0xb96d755e, 0x0319, 0x4e92, {0xa2, 0x96, 0x23, 0x43, 0x6f, 0x46, 0xa1, 0xfc}};
static const IID kWvIID_Controller = {
    0x4d00c0d1, 0x9434, 0x4eb6, {0x80, 0x78, 0x86, 0x97, 0xa5, 0x60, 0x33, 0x4f}};
static const IID kWvIID_CoreWebView2 = {
    0x76eceacb, 0x0462, 0x4d94, {0xac, 0x83, 0x42, 0x3a, 0x67, 0x93, 0x77, 0x5e}};
static const IID kWvIID_CoreWebView2_2 = {
    0x9E8F0CF8, 0xE670, 0x4B5E, {0xB2, 0xBC, 0x73, 0xE0, 0x61, 0xE3, 0x18, 0x4C}};
static const IID kWvIID_CoreWebView2_3 = {
    0xA0D6DF20, 0x3B92, 0x416D, {0xAA, 0x0C, 0x43, 0x7A, 0x9C, 0x72, 0x78, 0x57}};
static const IID kWvIID_CoreWebView2_8 = {
    0xE9632730, 0x6E1E, 0x43AB, {0xB7, 0xB8, 0x7B, 0x2C, 0x9E, 0x62, 0xE0, 0x94}};
static const IID kWvIID_Settings = {
    0xe562e4f0, 0xd7fa, 0x43ac, {0x8d, 0x71, 0xc0, 0x51, 0x50, 0x49, 0x9f, 0x00}};
static const IID kWvIID_EnvCompletedHandler = {
    0x4e8a3389, 0xc9d8, 0x4bd2, {0xb6, 0xb5, 0x12, 0x4f, 0xee, 0x6c, 0xc1, 0x4d}};
static const IID kWvIID_CtrlCompletedHandler = {
    0x6c4819f3, 0xc9b7, 0x4260, {0x81, 0x27, 0xc9, 0xf5, 0xbd, 0xe7, 0xf6, 0x8c}};
static const IID kWvIID_SuspendCompletedHandler = {
    0x00f206a7, 0x9d17, 0x4605, {0x91, 0xf6, 0x4e, 0x8e, 0x4d, 0xe1, 0x92, 0xe3}};
static const IID kWvIID_ProcessFailedHandler = {
    0x79e0aea4, 0x990b, 0x42d9, {0xaa, 0x1d, 0x0f, 0xcc, 0x2e, 0x5b, 0xc7, 0xf1}};

// ICoreWebView2EnvironmentOptions (vtable: WebView2.h).
struct ICoreWebView2EnvironmentOptions : public IUnknown {
 public:
  virtual HRESULT STDMETHODCALLTYPE get_AdditionalBrowserArguments(LPWSTR *value) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_AdditionalBrowserArguments(LPCWSTR value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Language(LPWSTR *value) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_Language(LPCWSTR value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_TargetCompatibleBrowserVersion(LPWSTR *value) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_TargetCompatibleBrowserVersion(LPCWSTR value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_AllowSingleSignOnUsingOSPrimaryAccount(BOOL *allow) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_AllowSingleSignOnUsingOSPrimaryAccount(BOOL allow) = 0;
};

// ICoreWebView2Environment (vtable: WebView2.h; composition hosting not used).
struct ICoreWebView2Environment : public IUnknown {
 public:
  virtual HRESULT STDMETHODCALLTYPE CreateCoreWebView2Controller(
      HWND parentWindow,
      ICoreWebView2CreateCoreWebView2ControllerCompletedHandler *handler) = 0;
  virtual HRESULT STDMETHODCALLTYPE CreateWebResourceResponse(
      void *content, int statusCode, LPCWSTR reasonPhrase, LPCWSTR headers,
      void **response) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_BrowserVersionString(LPWSTR *versionInfo) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_NewBrowserVersionAvailable(
      IUnknown *eventHandler, WvEventRegistrationToken *token) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_NewBrowserVersionAvailable(
      WvEventRegistrationToken token) = 0;
};

// ICoreWebView2 (base; vtable: WebView2.h). Only the methods the mod calls
// need exact signatures; the rest only need the correct slot order.
struct ICoreWebView2 : public IUnknown {
 public:
  virtual HRESULT STDMETHODCALLTYPE get_Settings(ICoreWebView2Settings **settings) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Source(LPWSTR *uri) = 0;
  virtual HRESULT STDMETHODCALLTYPE Navigate(LPCWSTR uri) = 0;
  virtual HRESULT STDMETHODCALLTYPE NavigateToString(LPCWSTR htmlContent) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_NavigationStarting(IUnknown *h, WvEventRegistrationToken *t) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_NavigationStarting(WvEventRegistrationToken t) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_ContentLoading(IUnknown *h, WvEventRegistrationToken *t) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_ContentLoading(WvEventRegistrationToken t) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_SourceChanged(IUnknown *h, WvEventRegistrationToken *t) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_SourceChanged(WvEventRegistrationToken t) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_HistoryChanged(IUnknown *h, WvEventRegistrationToken *t) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_HistoryChanged(WvEventRegistrationToken t) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_NavigationCompleted(IUnknown *h, WvEventRegistrationToken *t) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_NavigationCompleted(WvEventRegistrationToken t) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_FrameNavigationStarting(IUnknown *h, WvEventRegistrationToken *t) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_FrameNavigationStarting(WvEventRegistrationToken t) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_FrameNavigationCompleted(IUnknown *h, WvEventRegistrationToken *t) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_FrameNavigationCompleted(WvEventRegistrationToken t) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_ScriptDialogOpening(IUnknown *h, WvEventRegistrationToken *t) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_ScriptDialogOpening(WvEventRegistrationToken t) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_PermissionRequested(IUnknown *h, WvEventRegistrationToken *t) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_PermissionRequested(WvEventRegistrationToken t) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_ProcessFailed(
      ICoreWebView2ProcessFailedEventHandler *eventHandler, WvEventRegistrationToken *token) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_ProcessFailed(WvEventRegistrationToken token) = 0;
  virtual HRESULT STDMETHODCALLTYPE AddScriptToExecuteOnDocumentCreated(LPCWSTR js, IUnknown *h) = 0;
  virtual HRESULT STDMETHODCALLTYPE RemoveScriptToExecuteOnDocumentCreated(LPCWSTR id) = 0;
  virtual HRESULT STDMETHODCALLTYPE ExecuteScript(LPCWSTR js, IUnknown *h) = 0;
  virtual HRESULT STDMETHODCALLTYPE CapturePreview(int format, void *stream, IUnknown *h) = 0;
  virtual HRESULT STDMETHODCALLTYPE Reload(void) = 0;
  virtual HRESULT STDMETHODCALLTYPE PostWebMessageAsJson(LPCWSTR messageJson) = 0;
  virtual HRESULT STDMETHODCALLTYPE PostWebMessageAsString(LPCWSTR messageString) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_WebMessageReceived(IUnknown *h, WvEventRegistrationToken *t) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_WebMessageReceived(WvEventRegistrationToken t) = 0;
  virtual HRESULT STDMETHODCALLTYPE CallDevToolsProtocolMethod(LPCWSTR name, LPCWSTR json, IUnknown *h) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_BrowserProcessId(UINT32 *value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_CanGoBack(BOOL *canGoBack) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_CanGoForward(BOOL *canGoForward) = 0;
  virtual HRESULT STDMETHODCALLTYPE GoBack(void) = 0;
  virtual HRESULT STDMETHODCALLTYPE GoForward(void) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetDevToolsProtocolEventReceiver(LPCWSTR name, IUnknown **receiver) = 0;
  virtual HRESULT STDMETHODCALLTYPE Stop(void) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_NewWindowRequested(IUnknown *h, WvEventRegistrationToken *t) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_NewWindowRequested(WvEventRegistrationToken t) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_DocumentTitleChanged(IUnknown *h, WvEventRegistrationToken *t) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_DocumentTitleChanged(WvEventRegistrationToken t) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_DocumentTitle(LPWSTR *title) = 0;
  virtual HRESULT STDMETHODCALLTYPE AddHostObjectToScript(LPCWSTR name, void *object) = 0;
  virtual HRESULT STDMETHODCALLTYPE RemoveHostObjectFromScript(LPCWSTR name) = 0;
  virtual HRESULT STDMETHODCALLTYPE OpenDevToolsWindow(void) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_ContainsFullScreenElementChanged(IUnknown *h, WvEventRegistrationToken *t) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_ContainsFullScreenElementChanged(WvEventRegistrationToken t) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_ContainsFullScreenElement(BOOL *value) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_WebResourceRequested(IUnknown *h, WvEventRegistrationToken *t) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_WebResourceRequested(WvEventRegistrationToken t) = 0;
  virtual HRESULT STDMETHODCALLTYPE AddWebResourceRequestedFilter(LPCWSTR uri, int context) = 0;
  virtual HRESULT STDMETHODCALLTYPE RemoveWebResourceRequestedFilter(LPCWSTR uri, int context) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_WindowCloseRequested(IUnknown *h, WvEventRegistrationToken *t) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_WindowCloseRequested(WvEventRegistrationToken t) = 0;
};

// ICoreWebView2_2 .. _8 (vtable: WebView2.h). _3 adds suspend/resume (used
// to stop rendering while the desktop is occluded), _8 adds IsMuted.
struct ICoreWebView2_2 : public ICoreWebView2 {
 public:
  virtual HRESULT STDMETHODCALLTYPE add_WebResourceResponseReceived(IUnknown *h, WvEventRegistrationToken *t) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_WebResourceResponseReceived(WvEventRegistrationToken t) = 0;
  virtual HRESULT STDMETHODCALLTYPE NavigateWithWebResourceRequest(IUnknown *request) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_DOMContentLoaded(IUnknown *h, WvEventRegistrationToken *t) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_DOMContentLoaded(WvEventRegistrationToken t) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_CookieManager(IUnknown **cookieManager) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Environment(ICoreWebView2Environment **environment) = 0;
};

struct ICoreWebView2TrySuspendCompletedHandler : public IUnknown {
 public:
  virtual HRESULT STDMETHODCALLTYPE Invoke(HRESULT errorCode, BOOL isSuspended) = 0;
};

struct ICoreWebView2_3 : public ICoreWebView2_2 {
 public:
  virtual HRESULT STDMETHODCALLTYPE TrySuspend(ICoreWebView2TrySuspendCompletedHandler *handler) = 0;
  virtual HRESULT STDMETHODCALLTYPE Resume(void) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_IsSuspended(BOOL *isSuspended) = 0;
  virtual HRESULT STDMETHODCALLTYPE SetVirtualHostNameToFolderMapping(LPCWSTR hostName, LPCWSTR folderPath, int accessKind) = 0;
  virtual HRESULT STDMETHODCALLTYPE ClearVirtualHostNameToFolderMapping(LPCWSTR hostName) = 0;
};

struct ICoreWebView2_4 : public ICoreWebView2_3 {
 public:
  virtual HRESULT STDMETHODCALLTYPE add_FrameCreated(IUnknown *h, WvEventRegistrationToken *t) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_FrameCreated(WvEventRegistrationToken t) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_DownloadStarting(IUnknown *h, WvEventRegistrationToken *t) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_DownloadStarting(WvEventRegistrationToken t) = 0;
};

struct ICoreWebView2_5 : public ICoreWebView2_4 {
 public:
  virtual HRESULT STDMETHODCALLTYPE add_ClientCertificateRequested(IUnknown *h, WvEventRegistrationToken *t) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_ClientCertificateRequested(WvEventRegistrationToken t) = 0;
};

struct ICoreWebView2_6 : public ICoreWebView2_5 {
 public:
  virtual HRESULT STDMETHODCALLTYPE OpenTaskManagerWindow(void) = 0;
};

struct ICoreWebView2_7 : public ICoreWebView2_6 {
 public:
  virtual HRESULT STDMETHODCALLTYPE PrintToPdf(LPCWSTR resultFilePath, IUnknown *h) = 0;
};

struct ICoreWebView2_8 : public ICoreWebView2_7 {
 public:
  virtual HRESULT STDMETHODCALLTYPE add_IsMutedChanged(IUnknown *h, WvEventRegistrationToken *t) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_IsMutedChanged(WvEventRegistrationToken t) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_IsMuted(BOOL *value) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_IsMuted(BOOL value) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_IsDocumentPlayingAudioChanged(IUnknown *h, WvEventRegistrationToken *t) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_IsDocumentPlayingAudioChanged(WvEventRegistrationToken t) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_IsDocumentPlayingAudio(BOOL *value) = 0;
};

// ICoreWebView2Settings (vtable: WebView2.h).
struct ICoreWebView2Settings : public IUnknown {
 public:
  virtual HRESULT STDMETHODCALLTYPE get_IsScriptEnabled(BOOL *v) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_IsScriptEnabled(BOOL v) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_IsWebMessageEnabled(BOOL *v) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_IsWebMessageEnabled(BOOL v) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_AreDefaultScriptDialogsEnabled(BOOL *v) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_AreDefaultScriptDialogsEnabled(BOOL v) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_IsStatusBarEnabled(BOOL *v) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_IsStatusBarEnabled(BOOL v) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_AreDevToolsEnabled(BOOL *v) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_AreDevToolsEnabled(BOOL v) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_AreDefaultContextMenusEnabled(BOOL *v) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_AreDefaultContextMenusEnabled(BOOL v) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_AreHostObjectsAllowed(BOOL *v) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_AreHostObjectsAllowed(BOOL v) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_IsZoomControlEnabled(BOOL *v) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_IsZoomControlEnabled(BOOL v) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_IsBuiltInErrorPageEnabled(BOOL *v) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_IsBuiltInErrorPageEnabled(BOOL v) = 0;
};

// ICoreWebView2Controller / Controller2 (vtable: WebView2.h).
struct ICoreWebView2Controller : public IUnknown {
 public:
  virtual HRESULT STDMETHODCALLTYPE get_IsVisible(BOOL *v) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_IsVisible(BOOL v) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Bounds(RECT *bounds) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_Bounds(RECT bounds) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_ZoomFactor(double *v) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_ZoomFactor(double v) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_ZoomFactorChanged(IUnknown *h, WvEventRegistrationToken *t) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_ZoomFactorChanged(WvEventRegistrationToken t) = 0;
  virtual HRESULT STDMETHODCALLTYPE SetBoundsAndZoomFactor(RECT bounds, double zoomFactor) = 0;
  virtual HRESULT STDMETHODCALLTYPE MoveFocus(int reason) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_MoveFocusRequested(IUnknown *h, WvEventRegistrationToken *t) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_MoveFocusRequested(WvEventRegistrationToken t) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_GotFocus(IUnknown *h, WvEventRegistrationToken *t) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_GotFocus(WvEventRegistrationToken t) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_LostFocus(IUnknown *h, WvEventRegistrationToken *t) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_LostFocus(WvEventRegistrationToken t) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_AcceleratorKeyPressed(IUnknown *h, WvEventRegistrationToken *t) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_AcceleratorKeyPressed(WvEventRegistrationToken t) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_ParentWindow(HWND *parentWindow) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_ParentWindow(HWND parentWindow) = 0;
  virtual HRESULT STDMETHODCALLTYPE NotifyParentWindowPositionChanged(void) = 0;
  virtual HRESULT STDMETHODCALLTYPE Close(void) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_CoreWebView2(ICoreWebView2 **coreWebView2) = 0;
};

struct ICoreWebView2Controller2 : public ICoreWebView2Controller {
 public:
  virtual HRESULT STDMETHODCALLTYPE get_DefaultBackgroundColor(UINT32 *value) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_DefaultBackgroundColor(UINT32 value) = 0;
};

// Completion / event handler interfaces (vtable: WebView2.h).
struct ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler : public IUnknown {
 public:
  virtual HRESULT STDMETHODCALLTYPE Invoke(HRESULT errorCode, ICoreWebView2Environment *result) = 0;
};

struct ICoreWebView2CreateCoreWebView2ControllerCompletedHandler : public IUnknown {
 public:
  virtual HRESULT STDMETHODCALLTYPE Invoke(HRESULT errorCode, ICoreWebView2Controller *result) = 0;
};

struct ICoreWebView2ProcessFailedEventArgs : public IUnknown {
 public:
  virtual HRESULT STDMETHODCALLTYPE get_ProcessFailedKind(UINT32 *value) = 0;
};

struct ICoreWebView2ProcessFailedEventHandler : public IUnknown {
 public:
  virtual HRESULT STDMETHODCALLTYPE Invoke(ICoreWebView2 *sender, ICoreWebView2ProcessFailedEventArgs *args) = 0;
};

// ---------------------------------------------------------------------------
// WebView2 state & loader
// ---------------------------------------------------------------------------

HMODULE g_wvLoaderModule = nullptr;
typedef HRESULT (STDMETHODCALLTYPE *WvCreateEnvironmentWithOptionsFn)(
    PCWSTR browserExecutableFolder, PCWSTR userDataFolder,
    ICoreWebView2EnvironmentOptions *environmentOptions,
    ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler *environmentCreatedHandler);
WvCreateEnvironmentWithOptionsFn g_wvCreateEnvFn = nullptr;

// All of the pointers below are only touched on the wallpaper thread (the
// STA thread that owns the WebView2 objects); the mouse hook callbacks also
// run on that same thread, so no extra locking is needed.
ComPtr<ICoreWebView2Environment> g_webviewEnv;
ComPtr<ICoreWebView2Controller> g_webviewController;
ComPtr<ICoreWebView2> g_webview;
ComPtr<ICoreWebView2_3> g_webview3;   // suspend/resume
ComPtr<ICoreWebView2_8> g_webview8;   // IsMuted
std::wstring g_htmlSource;            // resolved navigation target
// Last HTML source that was actually loaded. Used by the kHtmlRetryTimerId
// recovery path: whenever the engine dies (process failure, controller
// failure) while an HTML wallpaper is active, we re-load THIS source -- not
// whatever ResolveVideoSource would pick (that path may resolve a playlist
// video, which silently "switched back the old video wallpaper").
std::wstring g_loadedHtmlSource;
bool g_htmlNavPending = false;        // controller not ready yet
bool g_htmlVisible = false;
HWND g_webviewHwnd = nullptr;         // Chromium child window (mouse target)
HHOOK g_mouseHook = nullptr;
RECT g_wallpaperScreenRect = {};      // cached window rect for the hook

// No custom ICoreWebView2EnvironmentOptions is passed to
// CreateCoreWebView2Environment: the loader's default options are exactly
// what this mod needs (no extra browser arguments, no language override),
// and a hand-rolled options facade made environment creation fail with
// 0x80070002 on current loaders (reproduced and isolated with wv2-probe.cpp
// -- defaults worked twice, the facade failed both times).

bool WvTryLoadLoaderFrom(const std::wstring &path) {
  if (path.empty() || PathIsRelativeW(path.c_str()))
    return false;
  DWORD attrs = GetFileAttributesW(path.c_str());
  if (attrs == INVALID_FILE_ATTRIBUTES || (attrs & FILE_ATTRIBUTE_DIRECTORY))
    return false;
  HMODULE module = LoadLibraryExW(
      path.c_str(), nullptr,
      LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);
  if (!module)
    return false;
  auto fn = reinterpret_cast<WvCreateEnvironmentWithOptionsFn>(
      GetProcAddress(module, "CreateCoreWebView2EnvironmentWithOptions"));
  if (!fn) {
    FreeLibrary(module);
    return false;
  }
  g_wvLoaderModule = module;
  g_wvCreateEnvFn = fn;
  Wh_Log(L"WebView2: loader loaded from %s", path.c_str());
  return true;
}

// Locates WebView2Loader.dll without shipping it: explicit override first,
// then our per-user folder, followed by a bounded scan of installed app
// folders. Every candidate is loaded by an explicit path; the process-wide
// DLL search path is deliberately not used. This runs lazily for HTML only.
bool WvEnsureLoader() {
  if (g_wvCreateEnvFn)
    return true;

  PCWSTR raw = Wh_GetStringSetting(L"webview2LoaderPath");
  std::wstring overridePath = raw ? raw : L"";
  if (raw)
    Wh_FreeStringSetting(raw);
  if (WvTryLoadLoaderFrom(overridePath))
    return true;

  wchar_t localAppData[MAX_PATH] = {};
  if (GetEnvironmentVariableW(L"LOCALAPPDATA", localAppData, MAX_PATH) &&
      localAppData[0]) {
    std::wstring dir = std::wstring(localAppData) + L"\\LiveVideoWallpaper";
    if (WvTryLoadLoaderFrom(dir + L"\\WebView2Loader.dll"))
      return true;
  }

  // Bounded two-level scan of installed application folders.
  const wchar_t *roots[2] = {};
  wchar_t pf[MAX_PATH] = {};
  wchar_t pf86[MAX_PATH] = {};
  if (GetEnvironmentVariableW(L"ProgramFiles", pf, MAX_PATH))
    roots[0] = pf;
  if (GetEnvironmentVariableW(L"ProgramFiles(x86)", pf86, MAX_PATH))
    roots[1] = pf86;
  for (const wchar_t *root : roots) {
    if (!root)
      continue;
    std::wstring pattern = std::wstring(root) + L"\\*";
    WIN32_FIND_DATAW fd = {};
    HANDLE find = FindFirstFileExW(pattern.c_str(), FindExInfoBasic, &fd,
                                   FindExSearchNameMatch, nullptr,
                                   FIND_FIRST_EX_LARGE_FETCH);
    if (find == INVALID_HANDLE_VALUE)
      continue;
    do {
      if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ||
          wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0)
        continue;
      std::wstring appDir = std::wstring(root) + L"\\" + fd.cFileName;
      // Level 1: <root>\\<app>\\WebView2Loader.dll
      if (WvTryLoadLoaderFrom(appDir + L"\\WebView2Loader.dll")) {
        FindClose(find);
        return true;
      }

      // Level 2: <root>\\<app>\\<sub>\\WebView2Loader.dll
      std::wstring subPattern = appDir + L"\\*";
      WIN32_FIND_DATAW subFd = {};
      HANDLE subFind = FindFirstFileExW(subPattern.c_str(), FindExInfoBasic,
                                        &subFd, FindExSearchNameMatch, nullptr,
                                        FIND_FIRST_EX_LARGE_FETCH);
      if (subFind == INVALID_HANDLE_VALUE)
        continue;
      do {
        if (!(subFd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ||
            wcscmp(subFd.cFileName, L".") == 0 ||
            wcscmp(subFd.cFileName, L"..") == 0)
          continue;
        if (WvTryLoadLoaderFrom(appDir + L"\\" + subFd.cFileName +
                                L"\\WebView2Loader.dll")) {
          FindClose(subFind);
          FindClose(find);
          return true;
        }
      } while (FindNextFileW(subFind, &subFd));
      FindClose(subFind);
    } while (FindNextFileW(find, &fd));
    FindClose(find);
  }

  Wh_Log(L"WebView2: WebView2Loader.dll was not found -- HTML wallpapers are "
         L"disabled. Install any WebView2-based app, copy the redistributable "
         L"WebView2Loader.dll into %%LOCALAPPDATA%%\\LiveVideoWallpaper, or "
         L"set the webview2LoaderPath setting.");
  return false;
}

// ---------------------------------------------------------------------------
// WebView2 async completion handlers (COM objects)
// ---------------------------------------------------------------------------

// These Invokes fire on the wallpaper thread (STA, dispatched through the
// wallpaper thread's message loop), so they may touch the wallpaper-thread
// globals directly.

void WvOnEnvironmentCreated(HRESULT errorCode, ICoreWebView2Environment *env);
void WvOnControllerCreated(HRESULT errorCode, ICoreWebView2Controller *controller);
void WvOnProcessFailed(UINT32 failedKind);

class WvEnvironmentCompletedHandler
    : public ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler {
 public:
  WvEnvironmentCompletedHandler() : refCount_(1) {}

  HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppvObject) override {
    if (!ppvObject)
      return E_POINTER;
    *ppvObject = nullptr;
    if (IsEqualGUID(riid, IID_IUnknown) ||
        IsEqualGUID(riid, kWvIID_EnvCompletedHandler)) {
      *ppvObject = static_cast<ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler *>(this);
      AddRef();
      return S_OK;
    }
    return E_NOINTERFACE;
  }
  ULONG STDMETHODCALLTYPE AddRef() override { return ++refCount_; }
  ULONG STDMETHODCALLTYPE Release() override {
    ULONG count = --refCount_;
    if (!count)
      delete this;
    return count;
  }
  HRESULT STDMETHODCALLTYPE Invoke(HRESULT errorCode,
                                   ICoreWebView2Environment *result) override {
    WvOnEnvironmentCreated(errorCode, result);
    return S_OK;
  }

 private:
  std::atomic<ULONG> refCount_;
};

class WvControllerCompletedHandler
    : public ICoreWebView2CreateCoreWebView2ControllerCompletedHandler {
 public:
  WvControllerCompletedHandler() : refCount_(1) {}

  HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppvObject) override {
    if (!ppvObject)
      return E_POINTER;
    *ppvObject = nullptr;
    if (IsEqualGUID(riid, IID_IUnknown) ||
        IsEqualGUID(riid, kWvIID_CtrlCompletedHandler)) {
      *ppvObject = static_cast<ICoreWebView2CreateCoreWebView2ControllerCompletedHandler *>(this);
      AddRef();
      return S_OK;
    }
    return E_NOINTERFACE;
  }
  ULONG STDMETHODCALLTYPE AddRef() override { return ++refCount_; }
  ULONG STDMETHODCALLTYPE Release() override {
    ULONG count = --refCount_;
    if (!count)
      delete this;
    return count;
  }
  HRESULT STDMETHODCALLTYPE Invoke(HRESULT errorCode,
                                   ICoreWebView2Controller *result) override {
    WvOnControllerCreated(errorCode, result);
    return S_OK;
  }

 private:
  std::atomic<ULONG> refCount_;
};

class WvSuspendCompletedHandler : public ICoreWebView2TrySuspendCompletedHandler {
 public:
  WvSuspendCompletedHandler() : refCount_(1) {}

  HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppvObject) override {
    if (!ppvObject)
      return E_POINTER;
    *ppvObject = nullptr;
    if (IsEqualGUID(riid, IID_IUnknown) ||
        IsEqualGUID(riid, kWvIID_SuspendCompletedHandler)) {
      *ppvObject = static_cast<ICoreWebView2TrySuspendCompletedHandler *>(this);
      AddRef();
      return S_OK;
    }
    return E_NOINTERFACE;
  }
  ULONG STDMETHODCALLTYPE AddRef() override { return ++refCount_; }
  ULONG STDMETHODCALLTYPE Release() override {
    ULONG count = --refCount_;
    if (!count)
      delete this;
    return count;
  }
  HRESULT STDMETHODCALLTYPE Invoke(HRESULT errorCode, BOOL isSuspended) override {
    UNREFERENCED_PARAMETER(errorCode);
    UNREFERENCED_PARAMETER(isSuspended);
    return S_OK;
  }

 private:
  std::atomic<ULONG> refCount_;
};

class WvProcessFailedHandler : public ICoreWebView2ProcessFailedEventHandler {
 public:
  WvProcessFailedHandler() : refCount_(1) {}

  HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppvObject) override {
    if (!ppvObject)
      return E_POINTER;
    *ppvObject = nullptr;
    if (IsEqualGUID(riid, IID_IUnknown) ||
        IsEqualGUID(riid, kWvIID_ProcessFailedHandler)) {
      *ppvObject = static_cast<ICoreWebView2ProcessFailedEventHandler *>(this);
      AddRef();
      return S_OK;
    }
    return E_NOINTERFACE;
  }
  ULONG STDMETHODCALLTYPE AddRef() override { return ++refCount_; }
  ULONG STDMETHODCALLTYPE Release() override {
    ULONG count = --refCount_;
    if (!count)
      delete this;
    return count;
  }
  HRESULT STDMETHODCALLTYPE Invoke(ICoreWebView2 *sender,
                                   ICoreWebView2ProcessFailedEventArgs *args) override {
    UNREFERENCED_PARAMETER(sender);
    UINT32 kind = 0;
    if (args)
      args->get_ProcessFailedKind(&kind);
    WvOnProcessFailed(kind);
    return S_OK;
  }

 private:
  std::atomic<ULONG> refCount_;
};

// ---------------------------------------------------------------------------
// Mouse forwarding ("mouse sender") for interactive HTML wallpapers
// ---------------------------------------------------------------------------
//
// The wallpaper window sits behind the desktop icons layer, so it never
// receives native input. A low-level mouse hook *observes* system mouse
// input (it never consumes anything -- CallNextHookEx is always returned)
// and re-posts the relevant events to the WebView2 child window. The hook
// is only installed while an HTML wallpaper is actually active, its body is
// a couple of atomic loads plus one PostMessage, and it exits immediately
// when the wallpaper is hidden or fully occluded, so system-wide mouse
// latency is not affected.

std::atomic<bool> g_mouseForwardActive{false};

LRESULT CALLBACK WvMouseHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
  if (nCode == HC_ACTION && g_mouseForwardActive.load(std::memory_order_relaxed) &&
      g_webviewHwnd) {
    const MSLLHOOKSTRUCT *info = reinterpret_cast<const MSLLHOOKSTRUCT *>(lParam);
    // Never echo injected input back into the browser (feedback loops).
    if (!(info->flags & LLMHF_INJECTED)) {
      UINT message = 0;
      WPARAM wp = 0;
      bool screenCoords = false;
      switch (wParam) {
        case WM_MOUSEMOVE:
          if (g_forwardMouse.load(std::memory_order_relaxed))
            message = WM_MOUSEMOVE;
          break;
        case WM_MOUSEWHEEL:
        case WM_MOUSEHWHEEL:
          if (g_forwardMouse.load(std::memory_order_relaxed)) {
            message = static_cast<UINT>(wParam);
            wp = info->mouseData; // wheel delta in the high word
            screenCoords = true;
          }
          break;
        case WM_LBUTTONDOWN:
        case WM_LBUTTONUP:
        case WM_RBUTTONDOWN:
        case WM_RBUTTONUP:
        case WM_MBUTTONDOWN:
        case WM_MBUTTONUP:
          if (g_forwardClicks.load(std::memory_order_relaxed))
            message = static_cast<UINT>(wParam);
          break;
        default:
          break;
      }
      if (message && IsWindow(g_webviewHwnd) &&
          PtInRect(&g_wallpaperScreenRect, info->pt)) {
        POINT pt = info->pt;
        if (!screenCoords)
          ScreenToClient(g_webviewHwnd, &pt);
        PostMessageW(g_webviewHwnd, message, wp, MAKELPARAM(pt.x, pt.y));
      }
    }
  }
  return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

void WvInstallMouseHook() {
  if (g_mouseHook)
    return;
  g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, WvMouseHookProc, nullptr, 0);
  if (!g_mouseHook)
    Wh_Log(L"WebView2: failed to install the mouse hook, error=%lu",
           GetLastError());
}

void UpdateMouseForwardActive() {
  g_mouseForwardActive = g_webviewHwnd != nullptr && !g_htmlCovered.load() &&
                         !g_wallpaperHidden;
}

// The WebView2 controller creates a nested Chromium window inside the
// wallpaper window (parent -> Chrome_WidgetWin_0 -> Chrome_WidgetWin_1 ->
// Chrome_RenderWidgetHostHWND). Chromium only processes window-message
// input through its legacy input window, Chrome_RenderWidgetHostHWND --
// posting WM_MOUSE* anywhere else in that hierarchy is silently ignored.
namespace WvEnum {
struct ClassCtx {
  const wchar_t *className;
  HWND found;
};

static BOOL CALLBACK EnumChildByClass(HWND hwnd, LPARAM lParam) {
  ClassCtx *ctx = reinterpret_cast<ClassCtx *>(lParam);
  wchar_t cls[64] = {};
  if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) &&
      wcscmp(cls, ctx->className) == 0) {
    ctx->found = hwnd;
    return FALSE;
  }
  return TRUE;
}
} // namespace WvEnum

HWND WvFindChildByClass(HWND root, const wchar_t *className) {
  WvEnum::ClassCtx ctx = {className, nullptr};
  EnumChildWindows(root, (WNDENUMPROC)WvEnum::EnumChildByClass,
                   reinterpret_cast<LPARAM>(&ctx));
  return ctx.found;
}

HWND WvFindWebviewHwnd() {
  if (!g_wallpaperWnd)
    return nullptr;
  if (HWND host = WvFindChildByClass(g_wallpaperWnd, L"Chrome_RenderWidgetHostHWND")) {
    static bool s_logged = false;
    if (!s_logged) {
      s_logged = true;
      Wh_Log(L"WebView2: mouse-forward target = Chrome_RenderWidgetHostHWND");
    }
    return host;
  }
  // The legacy input window appears shortly after the browser windows; the
  // z-order tick retries until it does. Don't return a generic child window:
  // Chromium ignores mouse messages posted anywhere else.
  return nullptr;
}

bool IsHtmlSource(const std::wstring &source) {
  if (_wcsnicmp(source.c_str(), L"http://", 7) == 0 ||
      _wcsnicmp(source.c_str(), L"https://", 8) == 0 ||
      _wcsnicmp(source.c_str(), L"file:///", 8) == 0)
    return true;
  PCWSTR ext = wcsrchr(source.c_str(), L'.');
  return ext && (_wcsicmp(ext, L".html") == 0 || _wcsicmp(ext, L".htm") == 0);
}

std::wstring WvBuildNavigateUrl(const std::wstring &source) {
  if (_wcsnicmp(source.c_str(), L"http://", 7) == 0 ||
      _wcsnicmp(source.c_str(), L"https://", 8) == 0 ||
      _wcsnicmp(source.c_str(), L"file:///", 8) == 0)
    return source;
  wchar_t urlBuffer[MAX_PATH * 4] = {};
  DWORD length = ARRAYSIZE(urlBuffer);
  if (SUCCEEDED(UrlCreateFromPathW(source.c_str(), urlBuffer, &length, 0)) &&
      urlBuffer[0])
    return urlBuffer;
  return source;
}

// ---------------------------------------------------------------------------
// HTML wallpaper lifecycle
// ---------------------------------------------------------------------------

void HtmlLoadSource(const std::wstring &source) {
  Profiler::RecordEvent(L"HtmlLoad");
  g_htmlSource = WvBuildNavigateUrl(source);
  g_loadedHtmlSource = g_htmlSource;
  g_htmlNavPending = true;
  g_htmlActive = true;

  if (!WvEnsureLoader()) {
    g_htmlActive = false;
    return;
  }

  if (g_webviewEnv.Get()) {
    // Environment already alive from a previous HTML wallpaper -- reuse it.
    HRESULT hr = g_webviewEnv->CreateCoreWebView2Controller(
        g_wallpaperWnd, new WvControllerCompletedHandler());
    if (FAILED(hr)) {
      Wh_Log(L"WebView2: CreateCoreWebView2Controller failed, hr=0x%08lX",
             static_cast<unsigned long>(hr));
      g_htmlActive = false;
      SetTimer(g_wallpaperWnd, kHtmlRetryTimerId, 30000, nullptr);
    }
    return;
  }

  wchar_t localAppData[MAX_PATH] = {};
  std::wstring userDataFolder;
  if (GetEnvironmentVariableW(L"LOCALAPPDATA", localAppData, MAX_PATH) &&
      localAppData[0]) {
    userDataFolder = std::wstring(localAppData) + L"\\LiveVideoWallpaper\\WebView2";
    std::wstring parent = std::wstring(localAppData) + L"\\LiveVideoWallpaper";
    CreateDirectoryW(parent.c_str(), nullptr);
    CreateDirectoryW(userDataFolder.c_str(), nullptr);
  }
  if (userDataFolder.empty())
    userDataFolder = L"%LOCALAPPDATA%\\LiveVideoWallpaper\\WebView2";

  Wh_Log(L"WebView2: creating environment (userData=%s)", userDataFolder.c_str());
  HRESULT hr = g_wvCreateEnvFn(nullptr, userDataFolder.c_str(), nullptr,
                               new WvEnvironmentCompletedHandler());
  if (FAILED(hr)) {
    Wh_Log(L"WebView2: CreateCoreWebView2EnvironmentWithOptions failed, "
           L"hr=0x%08lX",
           static_cast<unsigned long>(hr));
    g_htmlActive = false;
    if (g_wallpaperWnd)
      SetTimer(g_wallpaperWnd, kHtmlRetryTimerId, 30000, nullptr);
  }
}

void WvOnEnvironmentCreated(HRESULT errorCode, ICoreWebView2Environment *env) {
  if (FAILED(errorCode) || !env) {
    Wh_Log(L"WebView2: environment creation failed, hr=0x%08lX",
           static_cast<unsigned long>(errorCode));
    g_htmlActive = false;
    if (g_wallpaperWnd)
      SetTimer(g_wallpaperWnd, kHtmlRetryTimerId, 30000, nullptr);
    return;
  }
  g_webviewEnv = env;
  Wh_Log(L"WebView2: environment created");
  if (!g_wallpaperWnd || !IsWindow(g_wallpaperWnd))
    return;
  HRESULT hr = g_webviewEnv->CreateCoreWebView2Controller(
      g_wallpaperWnd, new WvControllerCompletedHandler());
  if (FAILED(hr))
    Wh_Log(L"WebView2: CreateCoreWebView2Controller failed, hr=0x%08lX",
           static_cast<unsigned long>(hr));
}

void WvOnControllerCreated(HRESULT errorCode, ICoreWebView2Controller *controller) {
  if (FAILED(errorCode) || !controller) {
    Wh_Log(L"WebView2: controller creation failed, hr=0x%08lX",
           static_cast<unsigned long>(errorCode));
    g_htmlActive = false;
    if (g_wallpaperWnd)
      SetTimer(g_wallpaperWnd, kHtmlRetryTimerId, 30000, nullptr);
    return;
  }
  g_webviewController = controller;

  RECT bounds = {};
  if (g_wallpaperWnd && GetClientRect(g_wallpaperWnd, &bounds))
    g_webviewController->put_Bounds(bounds);
  g_htmlVisible = !g_wallpaperHidden;
  g_webviewController->put_IsVisible(g_htmlVisible ? TRUE : FALSE);
  if (!g_wallpaperHidden) {
    ShowWindow(g_wallpaperWnd, SW_SHOWNOACTIVATE);
    PinBehindTargetWindow();
  }

  ICoreWebView2 *rawWebview = nullptr;
  if (FAILED(g_webviewController->get_CoreWebView2(&rawWebview)) || !rawWebview) {
    Wh_Log(L"WebView2: get_CoreWebView2 failed");
    g_htmlActive = false;
    return;
  }
  g_webview = rawWebview;
  rawWebview->Release();

  ICoreWebView2_3 *rawWv3 = nullptr;
  if (SUCCEEDED(g_webview->QueryInterface(kWvIID_CoreWebView2_3, (void **)&rawWv3))) {
    g_webview3 = rawWv3;
    rawWv3->Release();
  }
  ICoreWebView2_8 *rawWv8 = nullptr;
  if (SUCCEEDED(g_webview->QueryInterface(kWvIID_CoreWebView2_8, (void **)&rawWv8))) {
    g_webview8 = rawWv8;
    rawWv8->Release();
  }

  // Trim everything a wallpaper doesn't need.
  ICoreWebView2Settings *rawSettings = nullptr;
  if (SUCCEEDED(g_webview->get_Settings(&rawSettings)) && rawSettings) {
    rawSettings->put_IsScriptEnabled(TRUE);
    rawSettings->put_IsStatusBarEnabled(FALSE);
    rawSettings->put_AreDevToolsEnabled(FALSE);
    rawSettings->put_AreDefaultContextMenusEnabled(FALSE);
    rawSettings->put_IsZoomControlEnabled(FALSE);
    rawSettings->Release();
  }

  WvEventRegistrationToken token = {};
  g_webview->add_ProcessFailed(new WvProcessFailedHandler(), &token);

  HtmlApplyAudioSettings();

  HRESULT navHr = g_webview->Navigate(g_htmlSource.c_str());
  Wh_Log(L"WebView2: navigating to %s, hr=0x%08lX", g_htmlSource.c_str(),
         static_cast<unsigned long>(navHr));

  g_webviewHwnd = WvFindWebviewHwnd();
  GetWindowRect(g_wallpaperWnd, &g_wallpaperScreenRect);
  WvInstallMouseHook();
  UpdateMouseForwardActive();

  // HTML wallpaper is live: clear the desktop icons out of the way using
  // Windows' own "Show desktop icons" toggle.
  DesktopIconsSetHidden(true);
}

void WvOnProcessFailed(UINT32 failedKind) {
  Wh_Log(L"WebView2: process failed (kind=%u) -- releasing and retrying",
         failedKind);
  if (g_webviewController.Get())
    g_webviewController->Close();
  g_webview8.Reset();
  g_webview3.Reset();
  g_webview.Reset();
  g_webviewController.Reset();
  g_webviewEnv.Reset(); // browser process is gone; recreate from scratch
  g_webviewHwnd = nullptr;
  g_mouseForwardActive = false;
  if (g_wallpaperWnd)
    SetTimer(g_wallpaperWnd, kHtmlRetryTimerId, 5000, nullptr);
}

void HtmlShutdown() {
  if (g_wallpaperWnd)
    KillTimer(g_wallpaperWnd, kHtmlRetryTimerId);
  if (g_mouseHook) {
    UnhookWindowsHookEx(g_mouseHook);
    g_mouseHook = nullptr;
  }
  if (g_webviewController.Get())
    g_webviewController->Close();
  g_webview8.Reset();
  g_webview3.Reset();
  g_webview.Reset();
  g_webviewController.Reset();
  g_webviewEnv.Reset(); // stops the msedgewebview2 processes
  g_webviewHwnd = nullptr;
  g_htmlNavPending = false;
  g_htmlVisible = false;
  g_loadedHtmlSource.clear();
  g_mouseForwardActive = false;
  // HTML wallpaper ended: give the desktop icons back (only if we hid them).
  DesktopIconsSetHidden(false);
  if (g_htmlActive.exchange(false))
    Wh_Log(L"WebView2: HTML wallpaper engine released");
}

// Called from the occlusion timer and the visibility toggle. While the
// desktop is fully covered the whole browser is suspended (TrySuspend),
// which stops rendering, scripts and timers inside the web wallpaper -- no
// cycles are burned on a wallpaper nobody can see.
void HtmlUpdateOcclusion(bool covered) {
  // Treat "wallpaper window hidden" exactly like "desktop covered": the
  // browser must never render into a window nobody can see (that burned the
  // GPU with the wallpaper invisible when the window stayed hidden).
  bool windowHidden = g_wallpaperWnd && !IsWindowVisible(g_wallpaperWnd);
  bool effectiveCovered = covered || windowHidden;
  g_htmlCovered = effectiveCovered;
  UpdateMouseForwardActive();
  if (!g_webviewController.Get())
    return;
  bool wantVisible = !effectiveCovered && !g_wallpaperHidden && !windowHidden;
  if (wantVisible != g_htmlVisible) {
    g_htmlVisible = wantVisible;
    g_webviewController->put_IsVisible(wantVisible ? TRUE : FALSE);
    if (g_webview3.Get()) {
      if (wantVisible) {
        g_webview3->Resume();
      } else {
        g_webview3->TrySuspend(new WvSuspendCompletedHandler());
      }
    }
  }
}

// Called from the 1s z-order tick: keep controller bounds and the cached
// screen rect in sync with the wallpaper window, and re-resolve the
// Chromium child window once it exists.
void HtmlUpdateBounds() {
  if (!g_webviewController.Get()) {
    if (g_htmlActive && !g_webviewHwnd) {
      g_webviewHwnd = WvFindWebviewHwnd();
      UpdateMouseForwardActive();
    }
    return;
  }
  static RECT s_lastClient = {};
  RECT bounds = {};
  if (g_wallpaperWnd && GetClientRect(g_wallpaperWnd, &bounds)) {
    if (memcmp(&bounds, &s_lastClient, sizeof(RECT)) != 0) {
      s_lastClient = bounds;
      g_webviewController->put_Bounds(bounds);
      g_webviewController->NotifyParentWindowPositionChanged();
    }
  }
  GetWindowRect(g_wallpaperWnd, &g_wallpaperScreenRect);
  if (!g_webviewHwnd) {
    g_webviewHwnd = WvFindWebviewHwnd();
    UpdateMouseForwardActive();
  }
}

void HtmlApplyAudioSettings() {
  if (g_webview8.Get())
    g_webview8->put_IsMuted(g_audioMuted.load() ? TRUE : FALSE);
}

void HtmlRestartPlayback() {
  if (g_webview.Get()) {
    g_webview->Reload();
    Wh_Log(L"Restart hotkey: web wallpaper reloaded");
  }
}

// Source loading -- local video files plus local HTML and HTTPS web pages
// ---------------------------------------------------------------------------

bool ResolveVideoSource(std::wstring &outPath) {
  // A configured web page / HTML file takes priority over everything else.
  std::wstring webPage = GetWebPageSetting();
  if (!webPage.empty()) {
    bool remote = _wcsnicmp(webPage.c_str(), L"http://", 7) == 0 ||
                  _wcsnicmp(webPage.c_str(), L"https://", 8) == 0 ||
                  _wcsnicmp(webPage.c_str(), L"file:///", 8) == 0;
    if (remote || PathFileExistsW(webPage.c_str())) {
      outPath = webPage;
      return true;
    }
    Wh_Log(L"Web page source missing or invalid: %s", webPage.c_str());
    return false;
  }
  std::wstring path = GetVideoPathSetting();
  if (path.empty()) {
    // No explicit video file -- resolve from the wallpaper directory
    // playlist (falls back to the current video's own folder).
    if (!EnsurePlaylistForCurrentDirectory()) {
      Wh_Log(L"Video file path missing or invalid: no videoPath and no "
             L"wallpaper directory with videos");
      return false;
    }
    std::wstring stored = ReadStoredPath(L"LastPlaylistFile");
    EnterCriticalSection(&g_pathLock);
    size_t index = 0;
    if (!stored.empty()) {
      for (size_t i = 0; i < g_playlist.size(); ++i) {
        if (_wcsicmp(g_playlist[i].c_str(), stored.c_str()) == 0) {
          index = i;
          break;
        }
      }
    }
    g_playlistIndex = index;
    path = g_playlist[index];
    LeaveCriticalSection(&g_pathLock);
    Wh_Log(L"ResolveVideoSource: using playlist entry %s", path.c_str());
    outPath = path;
    return true;
  }
  if (!PathFileExistsW(path.c_str())) {
    Wh_Log(L"Video file path missing or invalid: %s", path.c_str());
    return false;
  }
  outPath = path;
  return true;
}

// ---------------------------------------------------------------------------
// Wallpaper picker -- thumbnail grid with folder breadcrumbs and search
// (based on Simple Wallpaper Switcher by HHeitlager, MIT license)
// ---------------------------------------------------------------------------

extern HMODULE g_modInstance;

namespace Swp {

constexpr UINT kChooseFolder = 1003;
constexpr UINT kFolderLabelId = 3001;
constexpr UINT kPageLabelId = 3002;
constexpr UINT kSearchEditId = 3003;
// CHANGE THIS URL to the live-wallpaper library you want to recommend.
constexpr PCWSTR kLiveWallpaperLibraryUrl = L"https://github.com/rocksdanister/lively/wiki/Wallpapers";
constexpr UINT kLibraryHintId = 3004;
constexpr UINT kLibraryLinkId = 3005;
constexpr UINT kReloadSettings = WM_APP + 10;
constexpr UINT kHostToggle = WM_APP + 11;
constexpr UINT kImageListReady = WM_APP + 12;
constexpr UINT kThumbnailPageReady = WM_APP + 13;
constexpr UINT kHostChooseFolder = WM_APP + 14;
constexpr UINT_PTR kSearchFilterTimer = 0xB743;
constexpr UINT kSearchFilterDelayMs = 160;
constexpr UINT kFirstTileId = 4000;
constexpr size_t kPageSize = 12;
constexpr size_t kThumbnailCachePages = 3;
constexpr size_t kMaxThumbnailWorkers = 3;
constexpr size_t kGridColumns = 4;
constexpr UINT kThumbnailWidth = 128;
constexpr UINT kThumbnailHeight = 76;
constexpr int kThumbnailCornerDiameter = 16;
constexpr int kSelectedBorderWidth = 3;
constexpr int kBreadcrumbSearchButtonWidth = 30;
constexpr int kBreadcrumbSearchEditWidth = 150;
constexpr int kBreadcrumbSearchEditInset = 5;
constexpr int kSearchTextPadding = 7;
constexpr int kPickerEdgeMargin = 12;
constexpr ULONGLONG kRescanAfterMs = 120000;
constexpr PCWSTR kHostWindowClass = L"LiveVideoWallpaperPickerHost";
constexpr PCWSTR kWindowClass = L"LiveVideoWallpaperPickerWindow";
constexpr PCWSTR kBackdropWindowClass = L"LiveVideoWallpaperPickerBackdrop";

COLORREF g_background = RGB(48, 45, 71);
COLORREF g_surface = RGB(68, 64, 90);
COLORREF g_text = RGB(205, 214, 244);
COLORREF g_muted = RGB(166, 173, 200);
COLORREF g_accent = RGB(207, 161, 255);
std::wstring g_configuredTheme = L"system";
std::wstring g_configuredMaterial = L"solid";
bool g_automaticTheme = false;
std::wstring g_pickerPosition = L"center";
int g_pickerOffsetX = 0;
int g_pickerOffsetY = 0;
HWND g_pickerBackdropWindow = nullptr;

HWND g_hostWindow;
HWND g_pickerWindow;
HWND g_tiles[kPageSize];
HWND g_folderLabel;
HWND g_pageLabel;
HWND g_searchEdit;
HWND g_libraryHint;
HWND g_libraryLink;
HWND g_previousForegroundWindow;
struct BreadcrumbSegment {
    std::wstring label;
    std::wstring folderPath;
    bool isFolder;
};
struct BreadcrumbHitTarget {
    RECT labelRect;
    RECT menuRect;
    RECT hoverRect;
    size_t segmentIndex;
    bool hasMenu;
};
std::vector<BreadcrumbSegment> g_breadcrumbSegments;
std::vector<BreadcrumbHitTarget> g_breadcrumbHitTargets;
int g_openBreadcrumbMenuSegment = -1;
int g_hoverBreadcrumbSegment = -1;
int g_animatedBreadcrumbMenuSegment = -1;
float g_breadcrumbChevronAngle = 0.0f;
float g_breadcrumbChevronTargetAngle = 0.0f;
constexpr UINT_PTR kBreadcrumbMenuDismissTimer = 0xB741;
constexpr UINT_PTR kBreadcrumbChevronAnimationTimer = 0xB742;
bool g_breadcrumbMenuDismissActive = false;
bool g_breadcrumbMenuCursorEntered = false;
POINT g_breadcrumbMenuDismissAnchor{};
HHOOK g_breadcrumbMenuMouseHook = nullptr;
ULONGLONG g_breadcrumbMenuOutsideSince = 0;
int g_suppressedBreadcrumbClickSegment = -1;
ULONGLONG g_suppressBreadcrumbClickUntil = 0;
bool g_pickerCloseAfterBreadcrumbMenu = false;
std::wstring g_folder;
std::wstring g_lastSelectedPath;
std::vector<std::wstring> g_images;
std::vector<size_t> g_visibleImageIndices;
std::wstring g_searchQuery;
std::wstring g_pendingSearchQuery;
RECT g_breadcrumbSearchButtonRect{};
bool g_searchExpanded = false;
bool g_searchButtonHovered = false;
bool g_searchButtonClickHandled = false;
bool g_folderUnavailable;
bool g_imageScanInProgress;
std::atomic<std::uint64_t> g_folderGeneration{0};
struct CachedThumbnailPage {
    size_t page;
    std::vector<HBITMAP> bitmaps;
};
struct PendingThumbnailPage {
    std::uint64_t generation;
    size_t page;
};
std::vector<CachedThumbnailPage> g_thumbnailCache;
std::vector<PendingThumbnailPage> g_pendingThumbnailPages;
std::vector<HANDLE> g_backgroundThreads;
SRWLOCK g_backgroundPostLock = SRWLOCK_INIT;
size_t g_page;
size_t g_viewAnchor;
int g_currentImage = -1;
int g_selectedImage = -1;
HBRUSH g_backgroundBrush;
HBRUSH g_searchBrush;
void HidePickerBackdrop();
void HidePickerWindow(HWND hwnd);
void PositionPickerBackdrop();
void ApplyPickerMaterial(HWND hwnd);
void RefreshPickerAppearance(HWND hwnd);
HFONT g_pickerFont;
HFONT g_loadingFont;
HFONT g_breadcrumbIconFont;
ULONG_PTR g_gdiplusToken;
std::atomic<bool> g_shuttingDown{false};

struct ImageScanJob {
    HWND notifyWindow;
    std::wstring folder;
    std::uint64_t generation;
};

struct ImageScanResult {
    std::uint64_t generation;
    bool folderUnavailable;
    std::vector<std::wstring> images;
};

struct ThumbnailPageJob {
    HWND notifyWindow;
    std::uint64_t generation;
    size_t page;
    std::vector<std::wstring> paths;
    COLORREF fill;
};

struct ThumbnailPageResult {
    std::uint64_t generation;
    size_t page;
    std::vector<HBITMAP> bitmaps;
};

void StartImageScan();
void RefreshList();
void ShowPicker();
void ClearThumbnailCache();
void SetViewAnchor(size_t image);
void ApplyImageIndex(int image);
bool HandlePickerKey(UINT key);
void StepPage(int step);
size_t DisplayImageCount();
void RebuildSearchResults(bool invalidateThumbnailGeneration = true,
                          bool selectFirstResult = false);
void SetSearchExpanded(bool expanded, WCHAR initialCharacter = L'\0');
void UpdateSearchFromEdit();
void ApplyPendingSearch();
void FocusSelectedResult();
LRESULT CALLBACK SearchEditSubclassProc(HWND hwnd, UINT message,
                                        WPARAM wParam, LPARAM lParam,
                                        UINT_PTR subclassId,
                                        DWORD_PTR referenceData);

HANDLE g_uiThread = nullptr;
DWORD g_uiThreadId = 0;
std::atomic<UINT> g_pendingAction{0};
ULONGLONG g_lastScanTick = 0;

std::wstring ReadConfiguredStringSetting(PCWSTR name) {
    PCWSTR setting = Wh_GetStringSetting(name);
    if (!setting) {
        return {};
    }

    std::wstring value(setting);
    Wh_FreeStringSetting(setting);
    return value;
}

struct ThemeColors {
    unsigned background;
    unsigned surface;
    unsigned accent;
    unsigned secondary;
    unsigned text;
    unsigned muted;
};

COLORREF ThemeHexToColor(unsigned hex) {
    return RGB((hex >> 16) & 0xff, (hex >> 8) & 0xff, hex & 0xff);
}

unsigned ColorToThemeHex(COLORREF color) {
    return (static_cast<unsigned>(GetRValue(color)) << 16) |
           (static_cast<unsigned>(GetGValue(color)) << 8) |
           static_cast<unsigned>(GetBValue(color));
}

COLORREF MixThemeColors(COLORREF first, COLORREF second,
                        unsigned secondPercent) {
    const unsigned firstPercent = 100 - secondPercent;
    return RGB((GetRValue(first) * firstPercent +
                GetRValue(second) * secondPercent + 50) / 100,
               (GetGValue(first) * firstPercent +
                GetGValue(second) * secondPercent + 50) / 100,
               (GetBValue(first) * firstPercent +
                GetBValue(second) * secondPercent + 50) / 100);
}

bool IsWindowsLightMode() {
    HKEY key = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,
                      L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                      0, KEY_QUERY_VALUE, &key) != ERROR_SUCCESS) {
        return false;
    }
    DWORD value = 0;
    DWORD valueSize = sizeof(value);
    const LONG result = RegQueryValueExW(
        key, L"AppsUseLightTheme", nullptr, nullptr,
        reinterpret_cast<BYTE*>(&value), &valueSize);
    RegCloseKey(key);
    return result == ERROR_SUCCESS && value != 0;
}

std::wstring GetEffectivePickerTheme() {
    std::wstring theme = g_configuredTheme.empty()
                             ? L"system"
                             : g_configuredTheme;
    if (!g_automaticTheme) {
        return theme;
    }
    const bool light = IsWindowsLightMode();
    if (theme == L"monochrome")
        return light ? L"monochrome-light" : L"monochrome";
    if (theme == L"catppuccin" || theme == L"catppuccin-latte")
        return light ? L"catppuccin-latte" : L"catppuccin";
    if (theme == L"emberveil" || theme == L"emberveil-daybreak")
        return light ? L"emberveil-daybreak" : L"emberveil";
    if (theme == L"dracula" || theme == L"dracula-light")
        return light ? L"dracula-light" : L"dracula";
    if (theme == L"nord" || theme == L"nord-light")
        return light ? L"nord-light" : L"nord";
    if (theme == L"gruvbox" || theme == L"gruvbox-light")
        return light ? L"gruvbox-light" : L"gruvbox";
    if (theme == L"tokyo-night" || theme == L"tokyo-night-day")
        return light ? L"tokyo-night-day" : L"tokyo-night";
    if (theme == L"solarized-dark" || theme == L"solarized-light")
        return light ? L"solarized-light" : L"solarized-dark";
    return theme;
}

ThemeColors GetPickerThemeColors(const std::wstring& theme) {
    if (theme == L"system") {
        const bool light = IsWindowsLightMode();
        const COLORREF accent = GetSysColor(COLOR_HIGHLIGHT);
        return {light ? 0xf3f3f3u : 0x1f1f1fu,
                light ? 0xf9f9f9u : 0x252525u,
                ColorToThemeHex(accent), ColorToThemeHex(accent),
                light ? 0x202020u : 0xf4f4f4u,
                light ? 0x666666u : 0xb8b8b8u};
    }
    if (theme == L"monochrome-light")
        return {0xf2f2f2, 0xf2f2f2, 0x404040, 0x666666, 0x202020, 0x666666};
    if (theme == L"monochrome")
        return {0x202020, 0x202020, 0xd0d0d0, 0xb8b8b8, 0xf4f4f4, 0xb8b8b8};
    if (theme == L"catppuccin")
        return {0x211e32, 0x302d47, 0xcfa1ff, 0x89dceb, 0xcdd6f4, 0xa6adc8};
    if (theme == L"catppuccin-latte")
        return {0xeff1f5, 0xe6e9ef, 0x8839ef, 0x179299, 0x4c4f69, 0x6c6f85};
    if (theme == L"emberveil")
        return {0x171b20, 0x171b20, 0xffbc5e, 0xd9a441, 0xf5e6c8, 0xb8a98a};
    if (theme == L"emberveil-midnight")
        return {0x0a0c0e, 0x0a0c0e, 0xffbc5e, 0xb8a98a, 0xf5e6c8, 0xb8a98a};
    if (theme == L"emberveil-daybreak")
        return {0xfff2d8, 0xfff2d8, 0xb87924, 0x8a642d, 0x1a1f26, 0x8a642d};
    if (theme == L"emerald")
        return {0x102b27, 0x102b27, 0xd4af70, 0xb6c9bd, 0xf3e8cf, 0xb6c9bd};
    if (theme == L"dracula-light")
        return {0xf8f7fc, 0xeae7f2, 0x7545b5, 0xb72f79, 0x292537, 0x655d77};
    if (theme == L"nord-light")
        return {0xeceff4, 0xe5e9f0, 0x3b668b, 0x5e81ac, 0x2e3440, 0x4c566a};
    if (theme == L"gruvbox-light")
        return {0xfbf1c7, 0xebdbb2, 0x9d0006, 0xb57614, 0x3c3836, 0x665c54};
    if (theme == L"tokyo-night-day")
        return {0xe1e2e7, 0xd5d6db, 0x2959aa, 0x7847bd, 0x343b58, 0x61709a};
    if (theme == L"dracula")
        return {0x282a36, 0x44475a, 0xbd93f9, 0xff79c6, 0xf8f8f2, 0xbfbfd0};
    if (theme == L"nord")
        return {0x2e3440, 0x4c566a, 0x88c0d0, 0xa3be8c, 0xeceff4, 0xd8dee9};
    if (theme == L"gruvbox")
        return {0x282828, 0x504945, 0xfabd2f, 0xfe8019, 0xebdbb2, 0xa89984};
    if (theme == L"tokyo-night")
        return {0x1a1b26, 0x414868, 0x7aa2f7, 0xbb9af7, 0xc0caf5, 0xa9b1d6};
    if (theme == L"solarized-light")
        return {0xfdf6e3, 0xeee8d5, 0x268bd2, 0x859900, 0x657b83, 0x586e75};
    if (theme == L"solarized-dark")
        return {0x002b36, 0x073642, 0x268bd2, 0x859900, 0x839496, 0x586e75};
    if (theme == L"rose-pine")
        return {0x191724, 0x403b50, 0xeb6f92, 0xf6c177, 0xe0def4, 0x908caa};
    if (theme == L"everforest")
        return {0x2d353b, 0x475258, 0xa7c080, 0xdbbc7f, 0xd3c6aa, 0x9da9a0};
    if (theme == L"synthwave-84")
        return {0x0e0b1f, 0x1a1038, 0xff2d9c, 0x00e5ff, 0xf8f8ff, 0xb9a6ff};
    if (theme == L"flexoki")
        return {0xfffcf0, 0xdad8ce, 0x205ea6, 0xbc5215, 0x100f0f, 0x6f6e69};
    if (theme == L"kanagawa")
        return {0x1f1f28, 0x54546d, 0x98bb6c, 0xe6c384, 0xdcd7ba, 0xc8c093};
    if (theme == L"ayu")
        return {0x0b0f14, 0x39424c, 0xffb454, 0x59c2ff, 0xe6e1cf, 0xa6a39b};
    return {0x282c34, 0x4b5263, 0x61afef, 0x98c379, 0xabb2bf, 0x9da5b4};
}

void ApplyPickerThemeColors() {
    const ThemeColors colors = GetPickerThemeColors(GetEffectivePickerTheme());
    g_background = ThemeHexToColor(colors.surface);
    g_surface = MixThemeColors(g_background, ThemeHexToColor(colors.text), 12);
    g_accent = ThemeHexToColor(colors.accent);
    g_text = ThemeHexToColor(colors.text);
    g_muted = ThemeHexToColor(colors.muted);
    if (_wcsicmp(g_configuredMaterial.c_str(), L"blur") == 0) {
        // Blur leaves more of the desktop visible than Acrylic. Brighten its
        // labels so they keep contrast over both light and dark content.
        g_text = MixThemeColors(g_text, RGB(255, 255, 255), 45);
        g_muted = MixThemeColors(g_muted, RGB(255, 255, 255), 72);
    }
}

void LoadSettings() {
    g_configuredTheme = ReadConfiguredStringSetting(L"Appearance.Theme");
    if (g_configuredTheme.empty()) {
        g_configuredTheme = L"system";
    }
    g_automaticTheme = Wh_GetIntSetting(L"Appearance.AutomaticTheme") != 0;
    g_configuredMaterial =
        ReadConfiguredStringSetting(L"Appearance.BackgroundMaterial");
    if (g_configuredMaterial.empty()) {
        g_configuredMaterial = L"solid";
    }
    g_pickerPosition = ReadConfiguredStringSetting(L"Picker.Position");
    if (g_pickerPosition.empty()) {
        g_pickerPosition = L"center";
    }
    g_pickerOffsetX = std::clamp(Wh_GetIntSetting(L"Picker.OffsetX"), -1000, 1000);
    g_pickerOffsetY = std::clamp(Wh_GetIntSetting(L"Picker.OffsetY"), -1000, 1000);
}

bool IsWallpaperFile(PCWSTR filename) {
    return IsVideoFileName(filename);
}

std::wstring CurrentWallpaperPath() {
    std::wstring path = GetWebPageSetting();
    if (path.empty()) {
        path = GetVideoPathSetting();
    }
    if (path.empty()) {
        path = ReadStoredPath(L"LastPlaylistFile");
    }
    return path;
}

std::wstring ResolveFolder() {
    std::wstring dir = GetWallpaperDirSetting();
    if (!dir.empty()) {
        return dir;
    }
    const std::wstring current = CurrentWallpaperPath();
    if (current.find(L"://") != std::wstring::npos) {
        return {};
    }
    const size_t slash = current.find_last_of(L"\\/");
    return slash == std::wstring::npos ? std::wstring() : current.substr(0, slash);
}

void ApplyPickedWallpaper(const std::wstring& path) {
    if (path.empty()) {
        return;
    }
    EnterCriticalSection(&g_pathLock);
    g_videoPath = path;
    g_webPage.clear();
    for (size_t i = 0; i < g_playlist.size(); ++i) {
        if (_wcsicmp(g_playlist[i].c_str(), path.c_str()) == 0) {
            g_playlistIndex = i;
            break;
        }
    }
    LeaveCriticalSection(&g_pathLock);
    Wh_SetStringValue(L"LastPickedVideoPath", path.c_str());
    Wh_SetStringValue(L"LastPlaylistFile", path.c_str());
    // The picker can run on a different UI thread from the Media Foundation
    // window. Post to the wallpaper thread as well as the window so a video
    // selection is not lost while the window is being recreated.
    if (!IsHtmlSource(path))
      g_videoTransitionPending = true;
    MarkWallpaperSourceChanged();
    if (g_threadId) {
        PostThreadMessageW(g_threadId, kMsgReloadSource, 0, 0);
    }
    if (g_wallpaperWnd && IsWindow(g_wallpaperWnd)) {
        PostMessageW(g_wallpaperWnd, kMsgReloadSource, 0, 0);
    }
}

void CommitFolderChoice() {
    EnterCriticalSection(&g_pathLock);
    g_wallpaperDir = g_folder;
    LeaveCriticalSection(&g_pathLock);
    Wh_SetStringValue(L"LastWallpaperDir", g_folder.c_str());
    if (g_wallpaperWnd && IsWindow(g_wallpaperWnd)) {
        PostMessageW(g_wallpaperWnd, kMsgPlaylistRefresh, 0, 0);
    }
}

void SyncCurrentImage() {
    g_currentImage = -1;
    const std::wstring current = CurrentWallpaperPath();
    if (current.empty()) {
        return;
    }
    for (size_t i = 0; i < g_images.size(); ++i) {
        if (CompareStringOrdinal(g_images[i].c_str(), -1, current.c_str(), -1,
                                 TRUE) == CSTR_EQUAL) {
            g_currentImage = (int)i;
            return;
        }
    }
}

bool ImagePathLess(const std::wstring& left, const std::wstring& right) {
    // All paths share the selected root, so comparing full paths naturally
    // groups subfolders while preserving numeric filename ordering.
    return StrCmpLogicalW(left.c_str(), right.c_str()) < 0;
}

bool PostBackgroundMessage(HWND window, UINT message, WPARAM wParam,
                           LPARAM lParam) {
    AcquireSRWLockShared(&g_backgroundPostLock);
    const bool posted = !g_shuttingDown.load() && window &&
                        PostMessageW(window, message, wParam, lParam);
    ReleaseSRWLockShared(&g_backgroundPostLock);
    return posted;
}

void ReapBackgroundThreads() {
    for (auto it = g_backgroundThreads.begin();
         it != g_backgroundThreads.end();) {
        if (WaitForSingleObject(*it, 0) == WAIT_OBJECT_0) {
            CloseHandle(*it);
            it = g_backgroundThreads.erase(it);
        } else {
            ++it;
        }
    }
}

bool StartBackgroundThread(LPTHREAD_START_ROUTINE procedure,
                           void* parameter) {
    ReapBackgroundThreads();
    HANDLE thread = CreateThread(nullptr, 0, procedure, parameter, 0, nullptr);
    if (!thread) {
        return false;
    }
    g_backgroundThreads.push_back(thread);
    return true;
}

void WaitForBackgroundThreads() {
    for (HANDLE thread : g_backgroundThreads) {
        WaitForSingleObject(thread, INFINITE);
        CloseHandle(thread);
    }
    g_backgroundThreads.clear();
}

void FreeThumbnailPageResult(ThumbnailPageResult* result) {
    for (HBITMAP bitmap : result->bitmaps) {
        if (bitmap) {
            DeleteObject(bitmap);
        }
    }
    delete result;
}

DWORD WINAPI ImageListThreadProc(void* parameter) {
    std::unique_ptr<ImageScanJob> job((ImageScanJob*)parameter);
    std::unique_ptr<ImageScanResult> result(new ImageScanResult{
        job->generation, false, {}});

    const DWORD rootAttributes = GetFileAttributesW(job->folder.c_str());
    if (rootAttributes == INVALID_FILE_ATTRIBUTES ||
        !(rootAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
        result->folderUnavailable = true;
    } else {
        std::vector<std::wstring> pendingFolders{job->folder};
        bool rootWasReadable = false;
        bool cancelled = false;
        while (!pendingFolders.empty()) {
            if (g_shuttingDown.load() ||
                job->generation != g_folderGeneration.load()) {
                cancelled = true;
                break;
            }

            std::wstring folder = std::move(pendingFolders.back());
            pendingFolders.pop_back();
            std::wstring pattern = folder;
            if (!pattern.empty() && pattern.back() != L'\\' &&
                pattern.back() != L'/') {
                pattern += L'\\';
            }
            pattern += L'*';

            WIN32_FIND_DATAW data{};
            HANDLE find = FindFirstFileExW(
                pattern.c_str(), FindExInfoBasic, &data,
                FindExSearchNameMatch, nullptr, FIND_FIRST_EX_LARGE_FETCH);
            if (find == INVALID_HANDLE_VALUE) {
                if (folder == job->folder) {
                    result->folderUnavailable = true;
                }
                continue;
            }
            if (folder == job->folder) {
                rootWasReadable = true;
            }

            const size_t prefixLength = pattern.size() - 1;
            do {
                if (g_shuttingDown.load() ||
                    job->generation != g_folderGeneration.load()) {
                    cancelled = true;
                    break;
                }
                if (wcscmp(data.cFileName, L".") == 0 ||
                    wcscmp(data.cFileName, L"..") == 0) {
                    continue;
                }

                if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                    if (!(data.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) {
                        std::wstring child = pattern.substr(0, prefixLength);
                        child += data.cFileName;
                        pendingFolders.push_back(std::move(child));
                    }
                    continue;
                }
                if (!IsWallpaperFile(data.cFileName)) {
                    continue;
                }

                std::wstring path = pattern.substr(0, prefixLength);
                path += data.cFileName;
                result->images.push_back(std::move(path));
            } while (FindNextFileW(find, &data));
            FindClose(find);
            if (cancelled) {
                break;
            }
        }
        if (cancelled) {
            return 0;
        }
        if (!rootWasReadable) {
            result->folderUnavailable = true;
        }
        std::sort(result->images.begin(), result->images.end(), ImagePathLess);
    }

    if (g_shuttingDown.load() ||
        job->generation != g_folderGeneration.load()) {
        return 0;
    }

    ImageScanResult* completed = result.release();
    if (!PostBackgroundMessage(job->notifyWindow, kImageListReady, 0,
                               (LPARAM)completed)) {
        delete completed;
    }
    return 0;
}
HBITMAP CreateShellThumbnailBitmap(PCWSTR path, COLORREF fill) {
    ComPtr<IShellItemImageFactory> factory;
    if (FAILED(SHCreateItemFromParsingName(path, nullptr,
                                           IID_IShellItemImageFactory,
                                           (void**)&factory)) ||
        !factory) {
        return nullptr;
    }

    HBITMAP source = nullptr;
    bool isIcon = false;
    SIZE thumbSize{256, 256};
    if (FAILED(factory->GetImage(thumbSize,
                                 SIIGBF_THUMBNAILONLY | SIIGBF_BIGGERSIZEOK,
                                 &source)) ||
        !source) {
        source = nullptr;
        SIZE iconSize{64, 64};
        if (FAILED(factory->GetImage(iconSize, SIIGBF_ICONONLY, &source)) ||
            !source) {
            return nullptr;
        }
        isIcon = true;
    }

    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = (LONG)kThumbnailWidth;
    info.bmiHeader.biHeight = -(LONG)kThumbnailHeight;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* pixels = nullptr;
    HDC screen = GetDC(nullptr);
    HBITMAP bitmap = screen ? CreateDIBSection(screen, &info, DIB_RGB_COLORS,
                                               &pixels, nullptr, 0)
                            : nullptr;
    HDC destination = screen ? CreateCompatibleDC(screen) : nullptr;
    HDC sourceDc = screen ? CreateCompatibleDC(screen) : nullptr;
    if (screen) {
        ReleaseDC(nullptr, screen);
    }
    BITMAP sourceInfo{};
    if (!bitmap || !pixels || !destination || !sourceDc ||
        !GetObjectW(source, sizeof(sourceInfo), &sourceInfo) ||
        sourceInfo.bmWidth <= 0 || sourceInfo.bmHeight <= 0) {
        if (destination) DeleteDC(destination);
        if (sourceDc) DeleteDC(sourceDc);
        if (bitmap) DeleteObject(bitmap);
        DeleteObject(source);
        return nullptr;
    }

    DWORD* dwords = (DWORD*)pixels;
    const DWORD fillPixel = 0xFF000000u | ((DWORD)GetRValue(fill) << 16) |
                            ((DWORD)GetGValue(fill) << 8) | GetBValue(fill);
    std::fill_n(dwords, (size_t)kThumbnailWidth * kThumbnailHeight, fillPixel);

    HGDIOBJ oldDestination = SelectObject(destination, bitmap);
    HGDIOBJ oldSource = SelectObject(sourceDc, source);
    if (isIcon) {
        BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        AlphaBlend(destination,
                   ((int)kThumbnailWidth - sourceInfo.bmWidth) / 2,
                   ((int)kThumbnailHeight - sourceInfo.bmHeight) / 2,
                   sourceInfo.bmWidth, sourceInfo.bmHeight, sourceDc, 0, 0,
                   sourceInfo.bmWidth, sourceInfo.bmHeight, blend);
    } else {
        const double scale = std::max((double)kThumbnailWidth / sourceInfo.bmWidth,
                                      (double)kThumbnailHeight / sourceInfo.bmHeight);
        const int cropWidth = std::max(1, (int)std::lround(kThumbnailWidth / scale));
        const int cropHeight = std::max(1, (int)std::lround(kThumbnailHeight / scale));
        const int cropX = std::max(0, ((int)sourceInfo.bmWidth - cropWidth) / 2);
        const int cropY = std::max(0, ((int)sourceInfo.bmHeight - cropHeight) / 2);
        SetStretchBltMode(destination, HALFTONE);
        SetBrushOrgEx(destination, 0, 0, nullptr);
        StretchBlt(destination, 0, 0, (int)kThumbnailWidth, (int)kThumbnailHeight,
                   sourceDc, cropX, cropY, cropWidth, cropHeight, SRCCOPY);
        GdiFlush();
        for (size_t i = 0; i < (size_t)kThumbnailWidth * kThumbnailHeight; ++i) {
            dwords[i] |= 0xFF000000u;
        }
    }
    SelectObject(sourceDc, oldSource);
    SelectObject(destination, oldDestination);
    DeleteDC(sourceDc);
    DeleteDC(destination);
    DeleteObject(source);
    return bitmap;
}

DWORD WINAPI ThumbnailPageThreadProc(void* parameter) {
    std::unique_ptr<ThumbnailPageJob> job((ThumbnailPageJob*)parameter);
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    std::vector<HBITMAP> bitmaps(kPageSize, nullptr);
    for (size_t slot = 0; slot < job->paths.size() && slot < kPageSize; ++slot) {
        if (g_shuttingDown.load() ||
            job->generation != g_folderGeneration.load()) {
            break;
        }
        if (job->paths[slot].empty()) {
            continue;
        }
        bitmaps[slot] = CreateShellThumbnailBitmap(job->paths[slot].c_str(),
                                                   job->fill);
    }
    if (SUCCEEDED(com)) {
        CoUninitialize();
    }

    ThumbnailPageResult* result = new ThumbnailPageResult{
        job->generation, job->page, std::move(bitmaps)};
    if (!PostBackgroundMessage(job->notifyWindow, kThumbnailPageReady, 0,
                               (LPARAM)result)) {
        FreeThumbnailPageResult(result);
    }
    return 0;
}

std::wstring FolderDisplayName() {
    std::wstring path = g_folder;
    while (path.size() > 3 &&
           (path.back() == L'\\' || path.back() == L'/')) {
        path.pop_back();
    }
    if (path.empty()) {
        return L"Choose a wallpaper folder";
    }
    const PCWSTR name = PathFindFileNameW(path.c_str());
    return name && *name ? std::wstring(name) : path;
}

std::wstring TrimFolderSeparators(std::wstring path) {
    while (path.size() > 3 &&
           (path.back() == L'\\' || path.back() == L'/')) {
        path.pop_back();
    }
    return path;
}

bool IsImageInsideFolder(const std::wstring& imagePath,
                         const std::wstring& folderPath) {
    const std::wstring folder = TrimFolderSeparators(folderPath);
    if (imagePath.size() <= folder.size() ||
        CompareStringOrdinal(imagePath.c_str(), (int)folder.size(),
                             folder.c_str(), (int)folder.size(), TRUE) !=
            CSTR_EQUAL) {
        return false;
    }
    return (!folder.empty() &&
            (folder.back() == L'\\' || folder.back() == L'/')) ||
           imagePath[folder.size()] == L'\\' ||
           imagePath[folder.size()] == L'/';
}

struct FolderOption {
    std::wstring name;
    std::wstring path;
};

std::vector<FolderOption> DirectImageFolders(const std::wstring& folderPath) {
    std::vector<FolderOption> children;
    const std::wstring folder = TrimFolderSeparators(folderPath);
    for (const std::wstring& imagePath : g_images) {
        if (imagePath.size() <= folder.size() ||
            CompareStringOrdinal(imagePath.c_str(), (int)folder.size(),
                                 folder.c_str(), (int)folder.size(), TRUE) !=
                CSTR_EQUAL) {
            continue;
        }
        size_t relativeStart = folder.size();
        if (!folder.empty() && folder.back() != L'\\' &&
            folder.back() != L'/') {
            if (imagePath[relativeStart] != L'\\' &&
                imagePath[relativeStart] != L'/') {
                continue;
            }
            ++relativeStart;
        }
        if (relativeStart >= imagePath.size()) {
            continue;
        }
        const size_t separator = imagePath.find_first_of(L"\\/", relativeStart);
        if (separator == std::wstring::npos || separator == relativeStart) {
            continue;  // This image is directly inside the folder.
        }
        const std::wstring name =
            imagePath.substr(relativeStart, separator - relativeStart);
        const bool alreadyAdded = std::any_of(
            children.begin(), children.end(), [&name](const FolderOption& child) {
                return CompareStringOrdinal(child.name.c_str(), -1,
                                            name.c_str(), -1, TRUE) ==
                       CSTR_EQUAL;
            });
        if (alreadyAdded) {
            continue;
        }
        std::wstring childPath = folder;
        if (!childPath.empty() && childPath.back() != L'\\' &&
            childPath.back() != L'/') {
            childPath += L'\\';
        }
        childPath += name;
        children.push_back({name, std::move(childPath)});
    }
    return children;
}

int FirstImageInFolder(const std::wstring& folderPath) {
    for (size_t i = 0; i < g_images.size(); ++i) {
        if (IsImageInsideFolder(g_images[i], folderPath)) {
            return (int)i;
        }
    }
    return -1;
}

void NavigateToFolder(const std::wstring& folderPath) {
    const int image = FirstImageInFolder(folderPath);
    if (image < 0) {
        return;
    }
    SetViewAnchor((size_t)image);
    g_selectedImage = image;
    g_page = 0;
    RefreshList();
    const size_t slot = 0;
    if (g_tiles[slot]) {
        SetFocus(g_tiles[slot]);
    }
}

void ApplyBreadcrumbMenuCorners() {
    // The native popup menu is a separate window with class #32768.
    // Ask DWM to use rounded corners for it.
    HWND menuWindow = FindWindowW(L"#32768", nullptr);
    if (!menuWindow) {
        return;
    }

    HMODULE dwmApi = LoadLibraryW(L"dwmapi.dll");
    if (!dwmApi) {
        return;
    }

    using DwmSetWindowAttributeFn =
        HRESULT(WINAPI*)(HWND, DWORD, LPCVOID, DWORD);

    auto setWindowAttribute = (DwmSetWindowAttributeFn)GetProcAddress(
        dwmApi, "DwmSetWindowAttribute");

    if (setWindowAttribute) {
        constexpr DWORD kDwmwaWindowCornerPreference = 33;
        constexpr DWORD kDwmwcpRound = 2;
        setWindowAttribute(menuWindow, kDwmwaWindowCornerPreference,
                           &kDwmwcpRound, sizeof(kDwmwcpRound));
    }

    FreeLibrary(dwmApi);
}

Gdiplus::Color ToGdiPlusColor(COLORREF color) {
    return Gdiplus::Color(255, GetRValue(color), GetGValue(color),
                          GetBValue(color));
}

void FillRoundedMenuItem(Gdiplus::Graphics& graphics, const RECT& rect,
                         float radius, COLORREF color) {
    const float x = (float)rect.left;
    const float y = (float)rect.top;
    const float width = (float)(rect.right - rect.left);
    const float height = (float)(rect.bottom - rect.top);

    if (width <= 0 || height <= 0) {
        return;
    }

    const float diameter =
        (radius * 2.0f < (width < height ? width : height))
            ? radius * 2.0f
            : (width < height ? width : height);

    Gdiplus::GraphicsPath path;
    path.AddArc(x, y, diameter, diameter, 180, 90);
    path.AddArc(x + width - diameter, y, diameter, diameter, 270, 90);
    path.AddArc(x + width - diameter, y + height - diameter, diameter,
                diameter, 0, 90);
    path.AddArc(x, y + height - diameter, diameter, diameter, 90, 90);
    path.CloseFigure();

    Gdiplus::SolidBrush brush(ToGdiPlusColor(color));
    graphics.FillPath(&brush, &path);
}

bool MeasureBreadcrumbMenuItem(HWND hwnd, MEASUREITEMSTRUCT* item) {
    if (!item || item->CtlType != ODT_MENU) {
        return false;
    }

    const wchar_t* label =
        (const wchar_t*)(ULONG_PTR)item->itemData;
    if (!label) {
        return false;
    }

    HDC dc = GetDC(hwnd);
    if (!dc) {
        return false;
    }

    HGDIOBJ oldFont =
        g_pickerFont ? SelectObject(dc, g_pickerFont) : nullptr;

    SIZE textSize{};
    GetTextExtentPoint32W(dc, label, (int)wcslen(label), &textSize);

    if (oldFont) {
        SelectObject(dc, oldFont);
    }
    ReleaseDC(hwnd, dc);

    // Reserve an icon gutter so every folder name starts in the same place.
    item->itemWidth = (UINT)((int)textSize.cx + 46);
    const int height = (int)textSize.cy + 14;
    item->itemHeight = (UINT)(height < 29 ? 29 : height);
    return true;
}

WCHAR BreadcrumbMenuItemGlyph(UINT) {
    // Do not use Fluent private-use glyphs: Windows 10 often renders them as
    // empty boxes when the required icon font is unavailable.
    return L'>';
}

bool DrawBreadcrumbMenuItem(const DRAWITEMSTRUCT* item) {
    if (!item || item->CtlType != ODT_MENU) {
        return false;
    }

    ApplyBreadcrumbMenuCorners();

    const wchar_t* label =
        (const wchar_t*)(ULONG_PTR)item->itemData;
    if (!label) {
        return false;
    }

    const bool highlighted =
        (item->itemState & (ODS_SELECTED | ODS_HOTLIGHT)) != 0;

    {
        Gdiplus::Graphics graphics(item->hDC);
        graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);

        // Clear any previous hover fill whenever this row is redrawn.
        Gdiplus::SolidBrush rowBackground(ToGdiPlusColor(g_background));
        graphics.FillRectangle(
            &rowBackground,
            (Gdiplus::REAL)item->rcItem.left,
            (Gdiplus::REAL)item->rcItem.top,
            (Gdiplus::REAL)(item->rcItem.right - item->rcItem.left),
            (Gdiplus::REAL)(item->rcItem.bottom - item->rcItem.top));

        // Leave a small inset so the selected row has visibly rounded corners.
        if (highlighted) {
            RECT highlightRect = item->rcItem;
            highlightRect.left += 4;
            highlightRect.right -= 4;
            highlightRect.top += 2;
            highlightRect.bottom -= 2;

            FillRoundedMenuItem(graphics, highlightRect, 5.0f, g_surface);
        }

        graphics.Flush(Gdiplus::FlushIntentionSync);
    }

    const int saved = SaveDC(item->hDC);
    if (!saved) {
        return true;
    }

    SetBkMode(item->hDC, TRANSPARENT);
    SetTextColor(item->hDC, g_text);

    HGDIOBJ oldFont =
        g_pickerFont ? SelectObject(item->hDC, g_pickerFont) : nullptr;

    // Draw a Fluent glyph in the shared icon gutter.
    if (g_breadcrumbIconFont) {
        HGDIOBJ oldIconFont =
            SelectObject(item->hDC, g_breadcrumbIconFont);
        const WCHAR itemGlyph[] = {BreadcrumbMenuItemGlyph(item->itemID), L'\0'};

        SetTextColor(item->hDC, g_text);
        RECT iconRect{
            item->rcItem.left + 14,
            item->rcItem.top,
            item->rcItem.left + 30,
            item->rcItem.bottom
        };
        DrawTextW(item->hDC, itemGlyph, 1, &iconRect,
                  DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

        if (oldIconFont) {
            SelectObject(item->hDC, oldIconFont);
        }
        SetTextColor(item->hDC, g_text);
    }

    RECT textRect = item->rcItem;
    textRect.left += 34;
    textRect.right -= 10;

    DrawTextW(item->hDC, label, -1, &textRect,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS |
                  DT_NOPREFIX);

    if (oldFont) {
        SelectObject(item->hDC, oldFont);
    }

    RestoreDC(item->hDC, saved);
    return true;
}

void InvalidateBreadcrumbSegment(HWND hwnd, int segmentIndex) {
    if (!hwnd || segmentIndex < 0) {
        return;
    }
    for (const BreadcrumbHitTarget& target : g_breadcrumbHitTargets) {
        if ((int)target.segmentIndex == segmentIndex) {
            RECT dirty = target.hoverRect;
            InflateRect(&dirty, 2, 1);
            RECT client{};
            GetClientRect(hwnd, &client);
            RECT clipped{};
            if (IntersectRect(&clipped, &dirty, &client)) {
                InvalidateRect(hwnd, &clipped, FALSE);
            }
            return;
        }
    }
}

LRESULT CALLBACK BreadcrumbMenuMouseHookProc(int code, WPARAM message,
                                               LPARAM lParam) {
    if (code >= 0 && (message == WM_LBUTTONDOWN ||
                      message == WM_LBUTTONUP)) {
        const auto* mouse = (const MOUSEHOOKSTRUCT*)lParam;
        RECT triggerRect{
            g_breadcrumbMenuDismissAnchor.x - 16,
            g_breadcrumbMenuDismissAnchor.y - 16,
            g_breadcrumbMenuDismissAnchor.x + 16,
            g_breadcrumbMenuDismissAnchor.y + 16};
        const bool cursorAtTrigger =
            mouse && PtInRect(&triggerRect, mouse->pt);

        // TrackPopupMenuEx exits on an outside mouse-down. Keep our thread
        // hook alive until the matching up so that release cannot reopen it.
        if (g_suppressedBreadcrumbClickSegment >= 0 &&
            message == WM_LBUTTONUP) {
            const bool releaseAtTrigger = cursorAtTrigger;
            g_suppressedBreadcrumbClickSegment = -1;
            g_suppressBreadcrumbClickUntil = 0;
            if (g_breadcrumbMenuMouseHook) {
                UnhookWindowsHookEx(g_breadcrumbMenuMouseHook);
                g_breadcrumbMenuMouseHook = nullptr;
            }
            if (releaseAtTrigger) {
                return 1;
            }
        }

        if (cursorAtTrigger && g_breadcrumbMenuDismissActive &&
            g_openBreadcrumbMenuSegment >= 0) {
            g_suppressedBreadcrumbClickSegment =
                g_openBreadcrumbMenuSegment;
            g_suppressBreadcrumbClickUntil = GetTickCount64() + 5000;
            EndMenu();
            if (message == WM_LBUTTONDOWN) {
                // Stop the native menu from dismissing on press and forwarding
                // the same click to the breadcrumb.
                return 1;
            }

            // If the hook first sees the release, consume it here.
            g_suppressedBreadcrumbClickSegment = -1;
            if (g_breadcrumbMenuMouseHook) {
                UnhookWindowsHookEx(g_breadcrumbMenuMouseHook);
                g_breadcrumbMenuMouseHook = nullptr;
            }
            return 1;
        }
    }
    return CallNextHookEx(g_breadcrumbMenuMouseHook, code, message, lParam);
}

void ShowBreadcrumbFolderMenu(size_t segmentIndex, POINT anchor) {
    if (segmentIndex >= g_breadcrumbSegments.size() ||
        !g_breadcrumbSegments[segmentIndex].isFolder) {
        return;
    }

    const std::vector<FolderOption> children =
        DirectImageFolders(g_breadcrumbSegments[segmentIndex].folderPath);
    if (children.empty()) {
        return;
    }

    HMENU menu = CreatePopupMenu();
    if (!menu) {
        return;
    }

    for (size_t i = 0; i < children.size(); ++i) {
        MENUITEMINFOW menuItem{};
        menuItem.cbSize = sizeof(menuItem);
        menuItem.fMask = MIIM_FTYPE | MIIM_ID | MIIM_DATA;
        menuItem.fType = MFT_OWNERDRAW;
        menuItem.wID = (UINT)(i + 1);
        menuItem.dwItemData =
            (ULONG_PTR)children[i].name.c_str();
        InsertMenuItemW(menu, (UINT)i, TRUE, &menuItem);
    }

    MENUINFO menuInfo{};
    menuInfo.cbSize = sizeof(menuInfo);
    menuInfo.fMask = MIM_BACKGROUND;
    menuInfo.hbrBack = g_backgroundBrush;
    SetMenuInfo(menu, &menuInfo);

    g_openBreadcrumbMenuSegment = (int)segmentIndex;
    g_animatedBreadcrumbMenuSegment = (int)segmentIndex;
    g_breadcrumbChevronTargetAngle = 90.0f;
    g_breadcrumbMenuCursorEntered = false;
    SetTimer(g_pickerWindow, kBreadcrumbChevronAnimationTimer, 16, nullptr);
    InvalidateBreadcrumbSegment(g_folderLabel, (int)segmentIndex);
    UpdateWindow(g_folderLabel);

    SetForegroundWindow(g_pickerWindow);

    g_breadcrumbMenuDismissAnchor = anchor;
    g_breadcrumbMenuOutsideSince = 0;
    g_breadcrumbMenuDismissActive = true;
    SetTimer(g_pickerWindow, kBreadcrumbMenuDismissTimer, 16, nullptr);
    g_breadcrumbMenuMouseHook = SetWindowsHookExW(
        WH_MOUSE, BreadcrumbMenuMouseHookProc, nullptr, GetCurrentThreadId());

    const UINT selected = TrackPopupMenuEx(
        menu, TPM_RETURNCMD | TPM_LEFTALIGN | TPM_TOPALIGN | TPM_RIGHTBUTTON,
        anchor.x - 8, anchor.y + 16, g_pickerWindow, nullptr);

    if (g_breadcrumbMenuMouseHook &&
        g_suppressedBreadcrumbClickSegment < 0) {
        UnhookWindowsHookEx(g_breadcrumbMenuMouseHook);
        g_breadcrumbMenuMouseHook = nullptr;
    }
    KillTimer(g_pickerWindow, kBreadcrumbMenuDismissTimer);
    g_breadcrumbMenuDismissActive = false;
    g_breadcrumbMenuOutsideSince = 0;
    g_breadcrumbMenuCursorEntered = false;

    DestroyMenu(menu);
    g_openBreadcrumbMenuSegment = -1;
    g_animatedBreadcrumbMenuSegment = (int)segmentIndex;
    g_breadcrumbChevronTargetAngle = 0.0f;
    SetTimer(g_pickerWindow, kBreadcrumbChevronAnimationTimer, 16, nullptr);
    InvalidateBreadcrumbSegment(g_folderLabel, (int)segmentIndex);
    UpdateWindow(g_folderLabel);

    if (g_pickerCloseAfterBreadcrumbMenu && g_pickerWindow) {
        g_pickerCloseAfterBreadcrumbMenu = false;
        HidePickerWindow(g_pickerWindow);
    }

    if (selected > 0 && selected <= children.size()) {
        NavigateToFolder(children[selected - 1].path);
    }
}

void UpdateFolderLabel() {
    if (!g_folderLabel) {
        return;
    }

    const std::wstring rootName = FolderDisplayName();
    g_hoverBreadcrumbSegment = -1;
    g_breadcrumbSegments.clear();
    g_breadcrumbHitTargets.clear();
    g_breadcrumbSegments.push_back({rootName, g_folder, true});
    if (!g_folder.empty() && g_selectedImage >= 0 &&
        g_selectedImage < (int)g_images.size()) {
        const std::wstring& imagePath = g_images[(size_t)g_selectedImage];
        std::wstring rootPath = TrimFolderSeparators(g_folder);
        size_t relativeStart = std::wstring::npos;
        if (imagePath.size() >= rootPath.size() &&
            CompareStringOrdinal(imagePath.c_str(), (int)rootPath.size(),
                                 rootPath.c_str(), (int)rootPath.size(), TRUE) ==
                CSTR_EQUAL) {
            relativeStart = rootPath.size();
            if (relativeStart < imagePath.size() &&
                (imagePath[relativeStart] == L'\\' ||
                 imagePath[relativeStart] == L'/')) {
                ++relativeStart;
            } else if (relativeStart < imagePath.size() &&
                       (rootPath.empty() ||
                        (rootPath.back() != L'\\' &&
                         rootPath.back() != L'/'))) {
                relativeStart = std::wstring::npos;
            }
        }

        if (relativeStart != std::wstring::npos &&
            relativeStart < imagePath.size()) {
            std::wstring parentPath = rootPath;
            size_t start = relativeStart;
            while (start < imagePath.size()) {
                const size_t separator = imagePath.find_first_of(L"\\/", start);
                const size_t finish = separator == std::wstring::npos
                                          ? imagePath.size()
                                          : separator;
                if (finish > start) {
                    const std::wstring component =
                        imagePath.substr(start, finish - start);
                    if (separator == std::wstring::npos) {
                        g_breadcrumbSegments.push_back({component, L"", false});
                    } else {
                        if (!parentPath.empty() && parentPath.back() != L'\\' &&
                            parentPath.back() != L'/') {
                            parentPath += L'\\';
                        }
                        parentPath += component;
                        g_breadcrumbSegments.push_back(
                            {component, parentPath, true});
                    }
                }
                if (separator == std::wstring::npos) {
                    break;
                }
                start = separator + 1;
            }
        }
    }

    std::wstring accessibleLabel;
    for (const BreadcrumbSegment& segment : g_breadcrumbSegments) {
        if (!accessibleLabel.empty()) {
            accessibleLabel += L" > ";
        }
        accessibleLabel += segment.label;
    }
    SendMessageW(g_folderLabel, WM_SETREDRAW, FALSE, 0);
    SetWindowTextW(g_folderLabel, accessibleLabel.c_str());
    SendMessageW(g_folderLabel, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(g_folderLabel, nullptr, FALSE);
}

size_t DisplayImageCount() {
    return g_visibleImageIndices.size();
}

void RebuildSearchResults(bool invalidateThumbnailGeneration,
                          bool selectFirstResult) {
    g_visibleImageIndices.clear();
    g_visibleImageIndices.reserve(g_images.size());
    for (size_t i = 0; i < g_images.size(); ++i) {
        const WCHAR* filename = PathFindFileNameW(g_images[i].c_str());
        if (g_searchQuery.empty() ||
            StrStrIW(filename, g_searchQuery.c_str())) {
            g_visibleImageIndices.push_back(i);
        }
    }

    if (selectFirstResult) {
        // Start a new search at its first match instead of retaining the
        // previous wallpaper selection, which may be far into the result set.
        g_selectedImage = g_visibleImageIndices.empty()
                              ? -1
                              : (int)g_visibleImageIndices.front();
    } else if (g_selectedImage < 0 ||
        std::find(g_visibleImageIndices.begin(), g_visibleImageIndices.end(),
                  (size_t)g_selectedImage) == g_visibleImageIndices.end()) {
        g_selectedImage = g_visibleImageIndices.empty()
                              ? -1
                              : (int)g_visibleImageIndices.front();
    }
    g_viewAnchor = 0;
    g_page = 0;
    if (g_selectedImage >= 0) {
        const auto selected = std::find(g_visibleImageIndices.begin(),
                                        g_visibleImageIndices.end(),
                                        (size_t)g_selectedImage);
        if (selected != g_visibleImageIndices.end()) {
            g_page = (size_t)std::distance(g_visibleImageIndices.begin(), selected) /
                     kPageSize;
        }
    }
    if (invalidateThumbnailGeneration && !g_imageScanInProgress) {
        ++g_folderGeneration;
    }
    ClearThumbnailCache();
    RefreshList();
}

void SetSearchExpanded(bool expanded, WCHAR initialCharacter) {
    if (!g_searchEdit) {
        return;
    }
    g_searchExpanded = expanded;
    ShowWindow(g_searchEdit, expanded ? SW_SHOW : SW_HIDE);
    if (expanded) {
        if (initialCharacter) {
            SetWindowTextW(g_searchEdit, std::wstring(1, initialCharacter).c_str());
            UpdateSearchFromEdit();
        }
        BringWindowToTop(g_searchEdit);
        SetFocus(g_searchEdit);
        SendMessageW(g_searchEdit, EM_SETSEL, MAXLONG, MAXLONG);
    } else {
        SetWindowTextW(g_searchEdit, L"");
        if (g_pickerWindow) {
            KillTimer(g_pickerWindow, kSearchFilterTimer);
        }
        g_pendingSearchQuery.clear();
        if (!g_searchQuery.empty()) {
            g_searchQuery.clear();
            RebuildSearchResults();
        }
        if (g_tiles[0] && IsWindowVisible(g_tiles[0])) {
            SetFocus(g_tiles[0]);
        } else if (g_pickerWindow) {
            SetFocus(g_pickerWindow);
        }
    }
    if (g_folderLabel) {
        InvalidateRect(g_folderLabel, nullptr, FALSE);
    }
}

void UpdateSearchFromEdit() {
    if (!g_searchEdit) {
        return;
    }
    const int length = GetWindowTextLengthW(g_searchEdit);
    std::wstring query((size_t)length + 1, L'\0');
    GetWindowTextW(g_searchEdit, query.data(), length + 1);
    query.resize((size_t)length);
    g_pendingSearchQuery = std::move(query);
    if (!g_pickerWindow || g_pendingSearchQuery == g_searchQuery) {
        if (g_pickerWindow) {
            KillTimer(g_pickerWindow, kSearchFilterTimer);
        }
        return;
    }
    KillTimer(g_pickerWindow, kSearchFilterTimer);
    if (!SetTimer(g_pickerWindow, kSearchFilterTimer,
                  kSearchFilterDelayMs, nullptr)) {
        ApplyPendingSearch();
    }
}

void ApplyPendingSearch() {
    if (g_pickerWindow) {
        KillTimer(g_pickerWindow, kSearchFilterTimer);
    }
    if (g_pendingSearchQuery != g_searchQuery) {
        const bool selectFirstResult = !g_pendingSearchQuery.empty();
        // Keep the pending value in sync with the active query. Moving from
        // it leaves an empty string behind, which a later keyboard handoff
        // could mistake for a request to clear the search.
        g_searchQuery = g_pendingSearchQuery;
        RebuildSearchResults(true, selectFirstResult);
        if (g_searchEdit && IsWindowVisible(g_searchEdit)) {
            InvalidateRect(g_searchEdit, nullptr, FALSE);
        }
    }
}

LRESULT CALLBACK SearchEditSubclassProc(HWND hwnd, UINT message,
                                        WPARAM wParam, LPARAM lParam,
                                        UINT_PTR subclassId,
                                        DWORD_PTR referenceData) {
    if (message == WM_KEYDOWN) {
        if (wParam == VK_ESCAPE) {
            if (GetWindowTextLengthW(hwnd) > 0) {
                SetWindowTextW(hwnd, L"");
                UpdateSearchFromEdit();
                SendMessageW(hwnd, EM_SETSEL, 0, 0);
            } else {
                PostMessageW(GetAncestor(hwnd, GA_ROOT), WM_CLOSE, 0, 0);
            }
            return 0;
        }
        if (wParam == VK_RETURN) {
            if (GetWindowTextLengthW(hwnd) > 0 || !g_searchQuery.empty()) {
                FocusSelectedResult();
            } else if (g_selectedImage >= 0) {
                ApplyImageIndex(g_selectedImage);
            }
            return 0;
        }
        if (wParam == VK_TAB) {
            FocusSelectedResult();
            return 0;
        }
        if ((wParam == VK_UP || wParam == VK_DOWN) &&
            !(GetKeyState(VK_SHIFT) & 0x8000) &&
            !(GetKeyState(VK_CONTROL) & 0x8000)) {
            FocusSelectedResult();
            return 0;
        }
    }
    if (message == WM_MOUSEWHEEL) {
        StepPage(GET_WHEEL_DELTA_WPARAM(wParam) > 0 ? -1 : 1);
        return 0;
    }
    const LRESULT result =
        DefSubclassProc(hwnd, message, wParam, lParam);
    if (message == WM_CHAR || message == WM_KEYDOWN ||
        message == WM_KEYUP || message == WM_SETTEXT ||
        message == WM_PASTE || message == WM_CUT || message == WM_CLEAR ||
        message == WM_UNDO) {
        // Let normal message processing finish, then repaint without erasing
        // the field or synchronously flashing it.
        InvalidateRect(hwnd, nullptr, FALSE);
    }
    return result;
}

void UpdatePageLabel() {
    if (!g_pageLabel) {
        return;
    }
    const size_t count = DisplayImageCount();
    const size_t pages = (count + kPageSize - 1) / kPageSize;
    std::wstring label;
    if (g_images.empty()) {
        if (g_folder.empty()) {
            label = L"Choose a wallpaper folder to get started.";
        } else if (g_imageScanInProgress) {
            label = L"Scanning wallpaper folder...";
        } else if (g_folderUnavailable) {
            label = L"Folder unavailable or unreadable.";
        } else {
            label = L"No supported wallpapers found.";
        }
    } else if (count == 0 && !g_searchQuery.empty()) {
        label = L"No matching wallpapers.";
    } else {
        label = std::to_wstring(g_page + 1) + L" / " +
                std::to_wstring(pages);
    }
    SetWindowTextW(g_pageLabel, label.c_str());
}

bool IsPageInList(const std::vector<size_t>& pages, size_t page) {
    return std::find(pages.begin(), pages.end(), page) != pages.end();
}

std::vector<size_t> DesiredThumbnailPages() {
    std::vector<size_t> pages;
    const size_t pageCount =
        (DisplayImageCount() + kPageSize - 1) / kPageSize;
    if (!pageCount) {
        return pages;
    }

    pages.push_back(g_page);
    if (pageCount > 1 && kThumbnailCachePages > 1) {
        pages.push_back((g_page + 1) % pageCount);
    }
    if (pageCount > 2 && kThumbnailCachePages > 2) {
        pages.push_back((g_page + pageCount - 1) % pageCount);
    }
    return pages;
}

void DestroyCachedPage(CachedThumbnailPage& page) {
    for (HBITMAP bitmap : page.bitmaps) {
        if (bitmap) {
            DeleteObject(bitmap);
        }
    }
    page.bitmaps.clear();
}

void ClearThumbnailCache() {
    for (CachedThumbnailPage& page : g_thumbnailCache) {
        DestroyCachedPage(page);
    }
    g_thumbnailCache.clear();
}

HBITMAP CachedThumbnail(size_t page, size_t slot) {
    for (const CachedThumbnailPage& cached : g_thumbnailCache) {
        if (cached.page == page && slot < cached.bitmaps.size()) {
            return cached.bitmaps[slot];
        }
    }
    return nullptr;
}

bool HasCachedPage(size_t page) {
    return std::any_of(g_thumbnailCache.begin(), g_thumbnailCache.end(),
                       [page](const CachedThumbnailPage& cached) {
                           return cached.page == page;
                       });
}

bool HasPendingPage(size_t page) {
    return std::any_of(
        g_pendingThumbnailPages.begin(), g_pendingThumbnailPages.end(),
        [page](const PendingThumbnailPage& pending) {
            return pending.generation == g_folderGeneration.load() &&
                   pending.page == page;
        });
}

size_t ImageIndexForPageSlot(size_t page, size_t slot) {
    const size_t count = g_visibleImageIndices.size();
    const size_t displayPosition = page * kPageSize + slot;
    if (!count || displayPosition >= count) {
        return g_images.size();
    }
    return g_visibleImageIndices[(g_viewAnchor + displayPosition) % count];
}

size_t PageForImageIndex(size_t image) {
    if (g_visibleImageIndices.empty()) {
        return 0;
    }
    const auto found = std::find(g_visibleImageIndices.begin(),
                                 g_visibleImageIndices.end(), image);
    if (found == g_visibleImageIndices.end()) return 0;
    const size_t position = (size_t)std::distance(g_visibleImageIndices.begin(), found);
    const size_t count = g_visibleImageIndices.size();
    const size_t anchor = g_viewAnchor % count;
    const size_t offset = position >= anchor ? position - anchor
                                             : count - (anchor - position);
    return offset / kPageSize;
}

size_t SlotForImageIndex(size_t image) {
    if (g_visibleImageIndices.empty()) {
        return 0;
    }
    const auto found = std::find(g_visibleImageIndices.begin(),
                                 g_visibleImageIndices.end(), image);
    if (found == g_visibleImageIndices.end()) return 0;
    const size_t position = (size_t)std::distance(g_visibleImageIndices.begin(), found);
    const size_t count = g_visibleImageIndices.size();
    const size_t anchor = g_viewAnchor % count;
    const size_t offset = position >= anchor ? position - anchor
                                             : count - (anchor - position);
    return offset % kPageSize;
}

void SetViewAnchor(size_t image) {
    if (g_visibleImageIndices.empty()) {
        g_viewAnchor = 0;
        g_page = 0;
        return;
    }
    const auto found = std::find(g_visibleImageIndices.begin(),
                                 g_visibleImageIndices.end(), image);
    if (found == g_visibleImageIndices.end()) {
        g_viewAnchor = 0;
        g_page = 0;
        return;
    }
    const size_t anchor = (size_t)std::distance(g_visibleImageIndices.begin(), found);
    if (anchor != g_viewAnchor) {
        g_viewAnchor = anchor;
        // Cached page numbers now refer to a different sequence of images.
        ++g_folderGeneration;
        ClearThumbnailCache();
    }
    g_page = 0;
}

size_t CurrentGenerationPendingCount() {
    return (size_t)std::count_if(
        g_pendingThumbnailPages.begin(), g_pendingThumbnailPages.end(),
        [](const PendingThumbnailPage& pending) {
            return pending.generation == g_folderGeneration.load();
        });
}

void PruneThumbnailCache(const std::vector<size_t>& desiredPages) {
    for (auto it = g_thumbnailCache.begin(); it != g_thumbnailCache.end();) {
        if (!IsPageInList(desiredPages, it->page)) {
            DestroyCachedPage(*it);
            it = g_thumbnailCache.erase(it);
        } else {
            ++it;
        }
    }
}

bool StartThumbnailPageLoad(size_t page) {
    if (g_visibleImageIndices.empty()) {
        return false;
    }
    std::vector<std::wstring> paths;
    paths.reserve(kPageSize);
    for (size_t slot = 0; slot < kPageSize; ++slot) {
        const size_t image = ImageIndexForPageSlot(page, slot);
        paths.push_back(image < g_images.size() ? g_images[image]
                                                : std::wstring());
    }
    auto* job = new ThumbnailPageJob{g_hostWindow, g_folderGeneration.load(), page,
                                     std::move(paths), g_surface};
    g_pendingThumbnailPages.push_back({g_folderGeneration.load(), page});
    if (!StartBackgroundThread(ThumbnailPageThreadProc, job)) {
        g_pendingThumbnailPages.pop_back();
        delete job;
        return false;
    }
    return true;
}

void ScheduleThumbnailWindow() {
    if (g_imageScanInProgress || g_visibleImageIndices.empty() || !g_hostWindow) {
        return;
    }
    const std::vector<size_t> desiredPages = DesiredThumbnailPages();
    PruneThumbnailCache(desiredPages);
    size_t pending = CurrentGenerationPendingCount();
    for (size_t page : desiredPages) {
        if (HasCachedPage(page) || HasPendingPage(page)) {
            continue;
        }
        if (pending >= kMaxThumbnailWorkers) {
            break;
        }
        if (StartThumbnailPageLoad(page)) {
            ++pending;
        }
    }
}

void RefreshList() {
    if (!g_tiles[0]) {
        return;
    }
    g_page = std::min(g_page, g_visibleImageIndices.empty()
                                  ? size_t(0)
                                  : (g_visibleImageIndices.size() - 1) / kPageSize);
    ScheduleThumbnailWindow();

    for (size_t slot = 0; slot < kPageSize; ++slot) {
        if (g_tiles[slot]) {
            const bool slotHasImage =
                g_page * kPageSize + slot < DisplayImageCount();
            ShowWindow(g_tiles[slot], slotHasImage ? SW_SHOW : SW_HIDE);
            InvalidateRect(g_tiles[slot], nullptr, TRUE);
            if (slotHasImage) {
                UpdateWindow(g_tiles[slot]);
            }
        }
    }
    UpdateFolderLabel();
    UpdatePageLabel();
}

void StartImageScan() {
    const std::uint64_t generation = ++g_folderGeneration;
    g_lastScanTick = GetTickCount64();
    if (g_pickerWindow) {
        KillTimer(g_pickerWindow, kSearchFilterTimer);
    }
    g_images.clear();
    g_visibleImageIndices.clear();
    g_searchQuery.clear();
    g_pendingSearchQuery.clear();
    g_searchExpanded = false;
    if (g_searchEdit) {
        SetWindowTextW(g_searchEdit, L"");
        ShowWindow(g_searchEdit, SW_HIDE);
    }
    g_viewAnchor = 0;
    g_page = 0;
    g_selectedImage = -1;
    g_currentImage = -1;
    g_folderUnavailable = false;
    g_imageScanInProgress = false;
    ClearThumbnailCache();

    if (g_folder.empty()) {
        RefreshList();
        return;
    }

    g_imageScanInProgress = true;
    UpdateFolderLabel();
    UpdatePageLabel();
    RefreshList();

    auto* job = new ImageScanJob{g_hostWindow, g_folder, generation};
    if (!StartBackgroundThread(ImageListThreadProc, job)) {
        delete job;
        g_imageScanInProgress = false;
        g_folderUnavailable = true;
        Wh_Log(L"Could not start wallpaper scan for '%ls'",
               g_folder.c_str());
        UpdatePageLabel();
    }
}

bool PickFolder(HWND owner, std::wstring* result) {
    ComPtr<IFileDialog> dialog;
    bool picked = false;
    if (SUCCEEDED(CoCreateInstance(CLSID_FileOpenDialog, nullptr,
                                   CLSCTX_INPROC_SERVER, IID_IFileDialog,
                                   (void**)&dialog))) {
        DWORD options = 0;
        dialog->GetOptions(&options);
        dialog->SetOptions(options | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM);
        dialog->SetTitle(L"Choose your wallpaper folder");
        ComPtr<IShellItem> item;
        PWSTR path = nullptr;
        if (SUCCEEDED(dialog->Show(owner)) &&
            SUCCEEDED(dialog->GetResult(&item)) &&
            SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &path))) {
            *result = path;
            CoTaskMemFree(path);
            picked = true;
        }
    }
    return picked;
}

class ScopedDpiAwarenessContext {
   public:
    explicit ScopedDpiAwarenessContext(DPI_AWARENESS_CONTEXT context)
        : previous_(SetThreadDpiAwarenessContext(context)) {}

    ~ScopedDpiAwarenessContext() {
        if (previous_) {
            SetThreadDpiAwarenessContext(previous_);
        }
    }

    ScopedDpiAwarenessContext(const ScopedDpiAwarenessContext&) = delete;
    ScopedDpiAwarenessContext& operator=(
        const ScopedDpiAwarenessContext&) = delete;

   private:
    DPI_AWARENESS_CONTEXT previous_;
};

void ApplyImageIndex(int image) {
    if (image < 0 || image >= (int)g_images.size()) {
        return;
    }
    if (g_searchEdit && GetFocus() == g_searchEdit) {
        const size_t slot = SlotForImageIndex((size_t)image);
        if (slot < kPageSize && g_tiles[slot] &&
            IsWindowVisible(g_tiles[slot])) {
            SetFocus(g_tiles[slot]);
        } else if (g_pickerWindow) {
            SetFocus(g_pickerWindow);
        }
    }
    g_selectedImage = image;
    g_lastSelectedPath = g_images[(size_t)image];
    g_currentImage = image;
    UpdateFolderLabel();
    for (HWND tile : g_tiles) {
        if (tile) {
            InvalidateRect(tile, nullptr, FALSE);
        }
    }
    ApplyPickedWallpaper(g_images[(size_t)image]);
}

void StepPage(int step) {
    const int pages = (int)std::max<size_t>(
        1, (DisplayImageCount() + kPageSize - 1) / kPageSize);
    const int page = ((int)g_page + step % pages + pages) % pages;
    if ((size_t)page == g_page) {
        return;
    }
    g_page = (size_t)page;
    g_selectedImage = g_visibleImageIndices.empty()
                          ? -1
                          : (int)ImageIndexForPageSlot(g_page, 0);
    RefreshList();
}

void MoveSelection(int delta) {
    if (g_visibleImageIndices.empty()) {
        return;
    }
    const int count = (int)g_visibleImageIndices.size();
    auto selected = std::find(g_visibleImageIndices.begin(),
                              g_visibleImageIndices.end(),
                              g_selectedImage >= 0
                                  ? (size_t)g_selectedImage
                                  : SIZE_MAX);
    int current = selected == g_visibleImageIndices.end()
                      ? 0
                      : (int)std::distance(g_visibleImageIndices.begin(), selected);
    const int nextPosition = (current + delta % count + count) % count;
    const int next = (int)g_visibleImageIndices[(size_t)nextPosition];
    g_selectedImage = next;
    const size_t page = PageForImageIndex((size_t)next);
    if (page != g_page) {
        g_page = page;
        RefreshList();
    } else {
        for (HWND tile : g_tiles) {
            if (tile) {
                InvalidateRect(tile, nullptr, FALSE);
            }
        }
        UpdateFolderLabel();
    }
    const size_t slot = SlotForImageIndex((size_t)next);
    if (g_tiles[slot]) {
        SetFocus(g_tiles[slot]);
    }
}

void FocusSelectedResult() {
    ApplyPendingSearch();
    if (g_selectedImage < 0) {
        if (g_pickerWindow) {
            SetFocus(g_pickerWindow);
        }
        return;
    }

    const size_t page = PageForImageIndex((size_t)g_selectedImage);
    if (page != g_page) {
        g_page = page;
        RefreshList();
    }
    const size_t slot = SlotForImageIndex((size_t)g_selectedImage);
    if (slot < kPageSize && g_tiles[slot] && IsWindowVisible(g_tiles[slot])) {
        SetFocus(g_tiles[slot]);
    }
}

bool HandlePickerKey(UINT key) {
    switch (key) {
        case VK_LEFT:
            MoveSelection(-1);
            return true;
        case VK_RIGHT:
            MoveSelection(1);
            return true;
        case VK_UP:
            MoveSelection(-(int)kGridColumns);
            return true;
        case VK_DOWN:
            MoveSelection((int)kGridColumns);
            return true;
        case VK_SPACE:
        case VK_RETURN:
            if (g_selectedImage >= 0) {
                ApplyImageIndex(g_selectedImage);
            }
            return true;
        default:
            return false;
    }
}

LRESULT CALLBACK TileSubclassProc(HWND hwnd, UINT message, WPARAM wParam,
                                  LPARAM lParam, UINT_PTR, DWORD_PTR) {
    if (message == WM_MOUSEWHEEL &&
        GetDlgCtrlID(hwnd) >= static_cast<int>(kFirstTileId)) {
        StepPage(GET_WHEEL_DELTA_WPARAM(wParam) > 0 ? -1 : 1);
        return 0;
    }
    if (message == WM_KEYDOWN && wParam == VK_ESCAPE) {
        if (!g_searchQuery.empty()) {
            if (g_searchEdit) SetWindowTextW(g_searchEdit, L"");
            UpdateSearchFromEdit();
        } else {
            PostMessageW(GetAncestor(hwnd, GA_ROOT), WM_CLOSE, 0, 0);
        }
        return 0;
    }
    if (message == WM_KEYDOWN && wParam == VK_TAB &&
        (GetKeyState(VK_SHIFT) & 0x8000) && g_searchEdit &&
        g_searchExpanded) {
        SetFocus(g_searchEdit);
        SendMessageW(g_searchEdit, EM_SETSEL, MAXLONG, MAXLONG);
        return 0;
    }
    if (message == WM_CHAR && wParam >= 0x20 && wParam != 0x7F &&
        wParam != L' ' && !g_searchExpanded) {
        SetSearchExpanded(true, (WCHAR)wParam);
        return 0;
    }
    if (message == WM_KEYDOWN && HandlePickerKey((UINT)wParam)) {
        return 0;
    }
    if (message == WM_KEYUP &&
        (wParam == VK_SPACE || wParam == VK_RETURN)) {
        return 0;
    }
    return DefSubclassProc(hwnd, message, wParam, lParam);
}

LRESULT CALLBACK BreadcrumbSubclassProc(HWND hwnd, UINT message,
                                         WPARAM wParam, LPARAM lParam,
                                         UINT_PTR, DWORD_PTR) {
    if (message == WM_LBUTTONDOWN) {
        const POINT point{(int)(short)LOWORD(lParam),
                          (int)(short)HIWORD(lParam)};
        if (PtInRect(&g_breadcrumbSearchButtonRect, point)) {
            g_searchButtonClickHandled = true;
            SetSearchExpanded(!g_searchExpanded);
            return 0;
        }
    }
    if (message == WM_LBUTTONUP) {
        const POINT point{(int)(short)LOWORD(lParam),
                          (int)(short)HIWORD(lParam)};
        if (g_searchButtonClickHandled) {
            g_searchButtonClickHandled = false;
            return 0;
        }
        if (PtInRect(&g_breadcrumbSearchButtonRect, point)) {
            SetSearchExpanded(true);
            return 0;
        }
        if (g_suppressedBreadcrumbClickSegment >= 0) {
            const ULONGLONG now = GetTickCount64();
            if (now > g_suppressBreadcrumbClickUntil) {
                g_suppressedBreadcrumbClickSegment = -1;
            } else {
                for (const BreadcrumbHitTarget& target :
                     g_breadcrumbHitTargets) {
                    if ((int)target.segmentIndex ==
                            g_suppressedBreadcrumbClickSegment &&
                        target.hasMenu &&
                        PtInRect(&target.menuRect, point)) {
                        // Consume the release from the click that just closed
                        // the popup; it must not be treated as a new click.
                        g_suppressedBreadcrumbClickSegment = -1;
                        return 0;
                    }
                }
            }
        }
        for (const BreadcrumbHitTarget& target : g_breadcrumbHitTargets) {
            if (target.hasMenu && PtInRect(&target.menuRect, point)) {
                if (g_openBreadcrumbMenuSegment ==
                    (int)target.segmentIndex) {
                    // The popup's nested message loop can deliver this click
                    // back to the breadcrumb. End tracking without reopening.
                    EndMenu();
                    return 0;
                }
                POINT anchor = point;
                ClientToScreen(hwnd, &anchor);
                ShowBreadcrumbFolderMenu(target.segmentIndex, anchor);
                return 0;
            }
            if (PtInRect(&target.labelRect, point)) {
                if (target.segmentIndex == 0) {
                    HWND parent = GetParent(hwnd);
                    SendMessageW(parent, WM_COMMAND,
                                 MAKEWPARAM(kChooseFolder, STN_CLICKED),
                                 (LPARAM)hwnd);
                } else {
                    NavigateToFolder(
                        g_breadcrumbSegments[target.segmentIndex].folderPath);
                }
                return 0;
            }
        }
        return 0;
    }
    if (message == WM_MOUSEMOVE) {
        TRACKMOUSEEVENT track{};
        track.cbSize = sizeof(track);
        track.dwFlags = TME_LEAVE;
        track.hwndTrack = hwnd;
        TrackMouseEvent(&track);
        const POINT point{(int)(short)LOWORD(lParam),
                          (int)(short)HIWORD(lParam)};
        const bool searchHovered = PtInRect(&g_breadcrumbSearchButtonRect, point);
        if (searchHovered != g_searchButtonHovered) {
            g_searchButtonHovered = searchHovered;
            InvalidateRect(hwnd, nullptr, FALSE);
        }

        int hoveredSegment = -1;
        for (const BreadcrumbHitTarget& target : g_breadcrumbHitTargets) {
            if (PtInRect(&target.hoverRect, point)) {
                hoveredSegment = (int)target.segmentIndex;
                break;
            }
        }
        if (hoveredSegment != g_hoverBreadcrumbSegment) {
            const int previousSegment = g_hoverBreadcrumbSegment;
            g_hoverBreadcrumbSegment = hoveredSegment;
            InvalidateBreadcrumbSegment(hwnd, previousSegment);
            InvalidateBreadcrumbSegment(hwnd, hoveredSegment);
        }
    } else if (message == WM_MOUSELEAVE) {
        if (g_searchButtonHovered) {
            g_searchButtonHovered = false;
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        if (g_hoverBreadcrumbSegment != -1) {
            const int previousSegment = g_hoverBreadcrumbSegment;
            g_hoverBreadcrumbSegment = -1;
            InvalidateBreadcrumbSegment(hwnd, previousSegment);
        }
    }
    if (message == WM_SETCURSOR && LOWORD(lParam) == HTCLIENT) {
        POINT cursor{};
        GetCursorPos(&cursor);
        ScreenToClient(hwnd, &cursor);
        bool clickable = false;
        clickable = PtInRect(&g_breadcrumbSearchButtonRect, cursor);
        for (const BreadcrumbHitTarget& target : g_breadcrumbHitTargets) {
            if (PtInRect(&target.hoverRect, cursor)) {
                clickable = true;
                break;
            }
        }
        SetCursor(LoadCursorW(nullptr, clickable ? IDC_HAND : IDC_ARROW));
        return TRUE;
    }
    return DefSubclassProc(hwnd, message, wParam, lParam);
}

void PositionPickerWindow(HMONITOR monitor) {
    if (!g_pickerWindow) {
        return;
    }
    // The UI thread uses GDI scaling for the fixed-size picker. Query and
    // position the window in physical screen coordinates.
    ScopedDpiAwarenessContext dpiContext(
        DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    if (!monitor) {
        POINT cursor{};
        GetCursorPos(&cursor);
        monitor = MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST);
    }
    MONITORINFO info{sizeof(info)};
    if (!monitor || !GetMonitorInfoW(monitor, &info)) {
        return;
    }

    UINT dpiX = 96;
    UINT dpiY = 96;
    if (FAILED(GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI,
                                &dpiX, &dpiY))) {
        dpiX = dpiY = 96;
    }
    const int width = MulDiv(560, (int)dpiX, 96);
    const int height = MulDiv(360, (int)dpiY, 96);
    const int horizontalEdgeMargin = MulDiv(kPickerEdgeMargin,
                                            (int)dpiX, 96);
    const int verticalEdgeMargin = MulDiv(kPickerEdgeMargin,
                                          (int)dpiY, 96);

    const RECT& work = info.rcWork;
    const int workWidth = work.right - work.left;
    const int workHeight = work.bottom - work.top;
    const int horizontalMargin =
        std::min(horizontalEdgeMargin,
                 std::max(0, (workWidth - width) / 2));
    const int verticalMargin =
        std::min(verticalEdgeMargin,
                 std::max(0, (workHeight - height) / 2));
    const LONG left = work.left + horizontalMargin;
    const LONG right = std::max<LONG>(
        left, work.right - width - horizontalMargin);
    const LONG top = work.top + verticalMargin;
    const LONG bottom = std::max<LONG>(
        top, work.bottom - height - verticalMargin);

    LONG x = left + std::max<LONG>(0, (right - left) / 2);
    LONG y = top + std::max<LONG>(0, (bottom - top) / 2);
    const bool isLeft = g_pickerPosition == L"top-left" ||
                        g_pickerPosition == L"middle-left" ||
                        g_pickerPosition == L"bottom-left";
    const bool isRight = g_pickerPosition == L"top-right" ||
                         g_pickerPosition == L"middle-right" ||
                         g_pickerPosition == L"bottom-right";
    const bool isTop = g_pickerPosition == L"top-left" ||
                       g_pickerPosition == L"top-center" ||
                       g_pickerPosition == L"top-right";
    const bool isBottom = g_pickerPosition == L"bottom-left" ||
                          g_pickerPosition == L"bottom-center" ||
                          g_pickerPosition == L"bottom-right";
    if (isLeft) {
        x = left;
    } else if (isRight) {
        x = right;
    }
    if (isTop) {
        y = top;
    } else if (isBottom) {
        y = bottom;
    }
    // Middle-left and middle-right already use the vertical center; the
    // three center-column anchors already use the horizontal center.
    x = std::clamp<LONG>(x + g_pickerOffsetX, work.left,
                         std::max<LONG>(work.left, work.right - width));
    y = std::clamp<LONG>(y + g_pickerOffsetY, work.top,
                         std::max<LONG>(work.top, work.bottom - height));
    SetWindowPos(g_pickerWindow, HWND_TOPMOST, (int)x, (int)y, width, height,
                 SWP_NOACTIVATE);
}

void ShowPicker() {
    if (!g_pickerWindow) {
        return;
    }
    if (!g_folder.empty() && !g_imageScanInProgress &&
        (g_images.empty() ||
         GetTickCount64() - g_lastScanTick > kRescanAfterMs)) {
        StartImageScan();
    }
    SyncCurrentImage();
    if (!IsWindowVisible(g_pickerWindow)) {
        HWND foreground = GetForegroundWindow();
        if (foreground && GetAncestor(foreground, GA_ROOT) != g_pickerWindow &&
            foreground != g_pickerBackdropWindow) {
            g_previousForegroundWindow =
                GetAncestor(foreground, GA_ROOT);
        }
        PositionPickerWindow(nullptr);
    }
    const bool currentIsVisible = g_currentImage >= 0 &&
        std::find(g_visibleImageIndices.begin(), g_visibleImageIndices.end(),
                  (size_t)g_currentImage) != g_visibleImageIndices.end();
    if (currentIsVisible) {
        // Reopening returns to the last wallpaper applied through the mod,
        // even if the user browsed to another page before closing the picker.
        g_selectedImage = g_currentImage;
        g_page = PageForImageIndex((size_t)g_currentImage);
        RefreshList();
    } else if (g_selectedImage < 0 ||
               std::find(g_visibleImageIndices.begin(), g_visibleImageIndices.end(),
                         (size_t)g_selectedImage) == g_visibleImageIndices.end()) {
        g_selectedImage = g_visibleImageIndices.empty()
                              ? -1
                              : (int)ImageIndexForPageSlot(g_page, 0);
    }
    const bool usesBackdrop =
        _wcsicmp(g_configuredMaterial.c_str(), L"blur") == 0 ||
        _wcsicmp(g_configuredMaterial.c_str(), L"acrylic") == 0;
    if (!IsWindowVisible(g_pickerWindow)) {
        // AnimateWindow's alpha blend conflicts with the color-keyed layered
        // surface used to reveal the material backdrop. Show it directly.
        if (usesBackdrop ||
            !AnimateWindow(g_pickerWindow, 160, AW_BLEND | AW_ACTIVATE)) {
            ShowWindow(g_pickerWindow, SW_SHOWNORMAL);
        }
    }
    PositionPickerBackdrop();
    SetForegroundWindow(g_pickerWindow);
    if (g_selectedImage >= 0) {
        const size_t slot = SlotForImageIndex((size_t)g_selectedImage);
        if (g_tiles[slot]) {
            SetFocus(g_tiles[slot]);
        }
    }
    // AnimateWindow can show the parent before every owner-drawn child has
    // completed its first paint. Refresh the whole tree once it is visible.
    RedrawWindow(g_pickerWindow, nullptr, nullptr,
                 RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_UPDATENOW);
}

void TogglePicker() {
    if (!g_pickerWindow) {
        return;
    }
    if (IsWindowVisible(g_pickerWindow)) {
        PostMessageW(g_pickerWindow, WM_CLOSE, 0, 0);
    } else {
        ShowPicker();
    }
}

HFONT CreatePickerFont(HWND hwnd) {
    UINT dpi = GetDpiForWindow(hwnd);
    if (!dpi) {
        dpi = 96;
    }
    return CreateFontW(-MulDiv(10, (int)dpi, 72), 0, 0, 0, FW_NORMAL,
                       FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                       OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                       ANTIALIASED_QUALITY, VARIABLE_PITCH | FF_DONTCARE,
                       L"Segoe UI Variable Text");
}

void DrawRotatedBreadcrumbChevron(HDC dc, const RECT& rect,
                                  float angleDegrees) {
    const WCHAR chevron[] = {L'>', L'\0'};
    if (g_breadcrumbIconFont) {
        Gdiplus::Graphics graphics(dc);
        Gdiplus::Font iconFont(dc, g_breadcrumbIconFont);
        if (graphics.GetLastStatus() == Gdiplus::Ok &&
            iconFont.GetLastStatus() == Gdiplus::Ok) {
            graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
            graphics.SetTextRenderingHint(
                Gdiplus::TextRenderingHintAntiAliasGridFit);
            const Gdiplus::REAL width =
                (Gdiplus::REAL)(rect.right - rect.left);
            const Gdiplus::REAL height =
                (Gdiplus::REAL)(rect.bottom - rect.top);
            graphics.TranslateTransform(
                (Gdiplus::REAL)(rect.left + rect.right) / 2.0f,
                (Gdiplus::REAL)(rect.top + rect.bottom) / 2.0f + 1.0f);
            graphics.RotateTransform(angleDegrees);
            Gdiplus::RectF layout(-width / 2.0f, -height / 2.0f,
                                  width, height);
            Gdiplus::StringFormat format;
            format.SetAlignment(Gdiplus::StringAlignmentCenter);
            format.SetLineAlignment(Gdiplus::StringAlignmentCenter);
            Gdiplus::SolidBrush brush(ToGdiPlusColor(g_muted));
            graphics.DrawString(chevron, 1, &iconFont, layout, &format,
                                &brush);
            return;
        }
    }

    const WCHAR fallbackRight[] = {0x203A, L'\0'};
    const WCHAR fallbackDown[] = {0x25BE, L'\0'};
    const WCHAR* fallback = angleDegrees >= 45.0f
                                ? fallbackDown
                                : fallbackRight;
    SetTextColor(dc, g_muted);
    RECT fallbackRect = rect;
    DrawTextW(dc, fallback, 1, &fallbackRect,
              DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
}

bool DrawBreadcrumb(const DRAWITEMSTRUCT* item) {
    if (!item || item->CtlType != ODT_STATIC ||
        item->CtlID != kFolderLabelId) {
        return false;
    }

    HDC targetDc = item->hDC;
    const int bufferWidth = item->rcItem.right - item->rcItem.left;
    const int bufferHeight = item->rcItem.bottom - item->rcItem.top;
    HDC bufferDc = nullptr;
    HBITMAP bufferBitmap = nullptr;
    HGDIOBJ oldBitmap = nullptr;
    HDC dc = targetDc;
    if (bufferWidth > 0 && bufferHeight > 0) {
        bufferDc = CreateCompatibleDC(targetDc);
        if (bufferDc) {
            bufferBitmap = CreateCompatibleBitmap(
                targetDc, bufferWidth, bufferHeight);
            if (bufferBitmap) {
                oldBitmap = SelectObject(bufferDc, bufferBitmap);
                SetViewportOrgEx(bufferDc, -item->rcItem.left,
                                 -item->rcItem.top, nullptr);
                dc = bufferDc;
            } else {
                DeleteDC(bufferDc);
                bufferDc = nullptr;
            }
        }
    }

    g_breadcrumbHitTargets.clear();
    FillRect(dc, &item->rcItem, g_backgroundBrush);
    const int saved = SaveDC(dc);
    if (!saved) {
        if (bufferDc && bufferBitmap) {
            if (oldBitmap) {
                SelectObject(bufferDc, oldBitmap);
            }
            DeleteObject(bufferBitmap);
            DeleteDC(bufferDc);
        }
        return true;
    }
    SetBkMode(dc, TRANSPARENT);
    HGDIOBJ oldFont = g_pickerFont
                          ? SelectObject(dc, g_pickerFont)
                          : nullptr;

    const int left = item->rcItem.left + 1;
    const int right = item->rcItem.right - kBreadcrumbSearchButtonWidth - 1;
    const int itemHeight = item->rcItem.bottom - item->rcItem.top;
    constexpr int separatorGap = 8;
    constexpr int breadcrumbIconGap = 5;
    constexpr int chipHorizontalPadding = 4;
    constexpr int separatorWidth = 16;
    int x = left;

    const WCHAR folderGlyph[] = {L'+', L'\0'};
    const WCHAR pathSeparator[] = L"\\";

    if (g_breadcrumbIconFont && !g_breadcrumbSegments.empty()) {
        HGDIOBJ priorFont = SelectObject(dc, g_breadcrumbIconFont);
        SIZE iconSize{};
        GetTextExtentPoint32W(dc, folderGlyph, 1, &iconSize);
        RECT iconRect{x + chipHorizontalPadding, item->rcItem.top, right,
                      item->rcItem.bottom};
        SetTextColor(dc, g_muted);
        DrawTextW(dc, folderGlyph, 1, &iconRect,
                  DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        if (priorFont) {
            SelectObject(dc, priorFont);
        }
        x += chipHorizontalPadding + (int)iconSize.cx + breadcrumbIconGap;
    }

    for (size_t i = 0; i < g_breadcrumbSegments.size(); ++i) {
        const BreadcrumbSegment& segment = g_breadcrumbSegments[i];
        SIZE textSize{};
        GetTextExtentPoint32W(dc, segment.label.c_str(),
                              (int)segment.label.size(), &textSize);
        if (x >= right) {
            break;
        }

        const int textStart = x;
        const int visibleTextEnd =
            std::min(right, textStart + (int)textSize.cx);
        RECT labelRect{
            (i == 0 ? left : textStart - chipHorizontalPadding) -
                item->rcItem.left,
            0,
            visibleTextEnd - item->rcItem.left,
            itemHeight};
        const bool hasNextSegment = i + 1 < g_breadcrumbSegments.size();
        const bool nextIsFolder =
            hasNextSegment && g_breadcrumbSegments[i + 1].isFolder;
        const bool hasChildren =
            nextIsFolder && segment.isFolder &&
            !DirectImageFolders(segment.folderPath).empty();
        const int separatorStart = textStart + (int)textSize.cx + separatorGap;
        const bool hasMenu = nextIsFolder && hasChildren &&
                             separatorStart + separatorWidth +
                                     chipHorizontalPadding < right;
        RECT menuRect{};
        if (hasMenu) {
            // The chevron button starts right after the label; the gap before
            // its glyph belongs to the same hover and click target.
            menuRect = {
                visibleTextEnd - item->rcItem.left,
                0,
                separatorStart + separatorWidth + chipHorizontalPadding -
                    item->rcItem.left,
                itemHeight};
        } else if (segment.isFolder) {
            labelRect.right += chipHorizontalPadding;
        }

        RECT hoverRect{
            labelRect.left,
            0,
            hasMenu ? menuRect.right : labelRect.right,
            itemHeight};
        const bool chipHovered = segment.isFolder &&
            (g_hoverBreadcrumbSegment == (int)i ||
             g_openBreadcrumbMenuSegment == (int)i ||
             (hasMenu && g_animatedBreadcrumbMenuSegment == (int)i &&
              g_breadcrumbChevronAngle > 0.0f));
        if (chipHovered) {
            RECT paintRect{
                item->rcItem.left + hoverRect.left,
                item->rcItem.top + 2,
                item->rcItem.left + hoverRect.right,
                item->rcItem.bottom - 2};
            Gdiplus::Graphics graphics(dc);
            graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
            FillRoundedMenuItem(graphics, paintRect, 4.0f, g_surface);

            // The root folder glyph belongs to the hovered chip, so paint it
            // after the chip background instead of leaving it outside.
            if (i == 0 && g_breadcrumbIconFont) {
                HGDIOBJ priorFont = SelectObject(dc, g_breadcrumbIconFont);
                RECT iconRect{left + chipHorizontalPadding,
                              item->rcItem.top, right,
                              item->rcItem.bottom};
                SetTextColor(dc, g_muted);
                DrawTextW(dc, folderGlyph, 1, &iconRect,
                          DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
                if (priorFont) {
                    SelectObject(dc, priorFont);
                }
            }
        }

        SetTextColor(dc, g_text);
        RECT textRect{x, item->rcItem.top, right, item->rcItem.bottom};
        DrawTextW(dc, segment.label.c_str(),
                  (int)segment.label.size(), &textRect,
                  DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS |
                      DT_NOPREFIX);
        x += (int)textSize.cx;

        if (hasNextSegment && nextIsFolder) {
            x += separatorGap;
            RECT glyphRect{
                x,
                item->rcItem.top,
                x + separatorWidth,
                item->rcItem.bottom};
            const float angle =
                g_animatedBreadcrumbMenuSegment == (int)i
                    ? g_breadcrumbChevronAngle
                    : 0.0f;
            DrawRotatedBreadcrumbChevron(dc, glyphRect, angle);
            x += separatorWidth + separatorGap;
        } else if (hasNextSegment) {
            // Use the same separator slot before the filename.
            x += separatorGap;
            RECT separatorRect{
                x,
                item->rcItem.top,
                x + separatorWidth,
                item->rcItem.bottom};
            SetTextColor(dc, g_muted);
            DrawTextW(dc, pathSeparator, 1, &separatorRect,
                      DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
            x += separatorWidth + separatorGap;
        }

        if (segment.isFolder) {
            g_breadcrumbHitTargets.push_back(
                {labelRect, menuRect, hoverRect, i, hasMenu});
        }
    }

    const int searchLeft = item->rcItem.right - kBreadcrumbSearchButtonWidth;
    if (g_searchExpanded) {
        RECT searchFieldPaint{
            searchLeft - kBreadcrumbSearchEditWidth,
            item->rcItem.top + 2,
            item->rcItem.right - 1,
            item->rcItem.bottom - 2};
        Gdiplus::Graphics graphics(dc);
        graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        FillRoundedMenuItem(graphics, searchFieldPaint, 6.0f, g_surface);
    }
    g_breadcrumbSearchButtonRect = {
        searchLeft - item->rcItem.left, 0,
        item->rcItem.right - item->rcItem.left, itemHeight};
    RECT searchButtonPaint{searchLeft, item->rcItem.top + 2,
                           item->rcItem.right - 1,
                           item->rcItem.bottom - 2};
    if (!g_searchExpanded && g_searchButtonHovered) {
        Gdiplus::Graphics graphics(dc);
        graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        FillRoundedMenuItem(graphics, searchButtonPaint, 4.0f, g_surface);
    }
    if (g_breadcrumbIconFont) {
        HGDIOBJ priorFont = SelectObject(dc, g_breadcrumbIconFont);
        const WCHAR searchGlyph[] = {L'?', L'\0'};
        RECT searchGlyphRect{searchLeft, item->rcItem.top,
                            item->rcItem.right - 1, item->rcItem.bottom};
        SetTextColor(dc, g_searchButtonHovered || g_searchExpanded
                             ? g_text : g_muted);
        DrawTextW(dc, searchGlyph, 1, &searchGlyphRect,
                  DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        if (priorFont) SelectObject(dc, priorFont);
    }

    if (oldFont) {
        SelectObject(dc, oldFont);
    }
    RestoreDC(dc, saved);
    if (bufferDc && bufferBitmap) {
        BitBlt(targetDc, item->rcItem.left, item->rcItem.top,
               bufferWidth, bufferHeight, bufferDc,
               item->rcItem.left, item->rcItem.top, SRCCOPY);
        if (oldBitmap) {
            SelectObject(bufferDc, oldBitmap);
        }
        DeleteObject(bufferBitmap);
        DeleteDC(bufferDc);
    }
    return true;
}

bool DrawPageLabel(const DRAWITEMSTRUCT* item) {
    if (!item || item->CtlType != ODT_STATIC ||
        item->CtlID != kPageLabelId) {
        return false;
    }

    FillRect(item->hDC, &item->rcItem, g_backgroundBrush);
    const int saved = SaveDC(item->hDC);
    if (!saved) {
        return true;
    }
    SetBkMode(item->hDC, TRANSPARENT);
    SetTextColor(item->hDC, g_muted);
    HGDIOBJ oldFont = g_pickerFont
                          ? SelectObject(item->hDC, g_pickerFont)
                          : nullptr;

    int x = item->rcItem.left;
    const int right = item->rcItem.right;
    const int top = item->rcItem.top;
    const int bottom = item->rcItem.bottom;
    if (g_images.empty() || DisplayImageCount() == 0) {
        WCHAR message[256]{};
        GetWindowTextW(item->hwndItem, message,
                       (int)(sizeof(message) / sizeof(message[0])));
        RECT textRect = item->rcItem;
        DrawTextW(item->hDC, message, -1, &textRect,
                  DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS |
                      DT_NOPREFIX);
    } else {
        auto drawText = [&](const WCHAR* text, int length, int gap) {
            SIZE size{};
            GetTextExtentPoint32W(item->hDC, text, length, &size);
            RECT textRect{x, top, right, bottom};
            DrawTextW(item->hDC, text, length, &textRect,
                      DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
            x += (int)size.cx + gap;
        };
        auto drawIcon = [&](WCHAR glyph, int gap) {
            if (!g_breadcrumbIconFont) {
                return;
            }
            HGDIOBJ priorFont = SelectObject(item->hDC,
                                             g_breadcrumbIconFont);
            const WCHAR text[] = {glyph, L'\0'};
            SIZE size{};
            GetTextExtentPoint32W(item->hDC, text, 1, &size);
            RECT iconRect{x, top, right, bottom};
            DrawTextW(item->hDC, text, 1, &iconRect,
                      DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
            if (priorFont) {
                SelectObject(item->hDC, priorFont);
            }
            x += (int)size.cx + gap;
        };

        const std::wstring pageText =
            std::to_wstring(g_page + 1) + L" / " +
            std::to_wstring((DisplayImageCount() + kPageSize - 1) / kPageSize);
        drawText(pageText.c_str(), (int)pageText.size(), 10);
        const WCHAR separator[] = {0x00B7, L'\0'};
        drawText(separator, 1, 10);

        drawText(L"[Arrows]", 8, 5);
        const WCHAR arrowKeys[] = L"Arrow keys move";
        drawText(arrowKeys,
                 (int)(sizeof(arrowKeys) / sizeof(arrowKeys[0]) - 1), 8);
        drawText(separator, 1, 8);
        drawText(L"[Apply]", 7, 5);
        const WCHAR apply[] = L"Enter/Space applies";
        drawText(apply, (int)(sizeof(apply) / sizeof(apply[0]) - 1), 8);
        drawText(separator, 1, 8);

        const WCHAR scrollPages[] = L"Scroll changes pages";
        drawText(scrollPages,
                 (int)(sizeof(scrollPages) / sizeof(scrollPages[0]) - 1), 0);
    }

    if (oldFont) {
        SelectObject(item->hDC, oldFont);
    }
    RestoreDC(item->hDC, saved);
    return true;
}

bool AddRoundedRectanglePath(Gdiplus::GraphicsPath* path,
                             const Gdiplus::RectF& rect,
                             Gdiplus::REAL radius) {
    if (!path || rect.Width <= 0 || rect.Height <= 0) {
        return false;
    }
    const Gdiplus::REAL diameter = std::min(
        radius * 2.0f, std::min(rect.Width, rect.Height));
    const Gdiplus::REAL cornerRadius = diameter / 2.0f;
    if (cornerRadius <= 0) {
        return false;
    }
    const Gdiplus::REAL right = rect.X + rect.Width;
    const Gdiplus::REAL bottom = rect.Y + rect.Height;
    if (path->AddArc(rect.X, rect.Y, diameter, diameter, 180, 90) !=
            Gdiplus::Ok ||
        path->AddArc(right - diameter, rect.Y, diameter, diameter, 270, 90) !=
            Gdiplus::Ok ||
        path->AddArc(right - diameter, bottom - diameter, diameter, diameter,
                     0, 90) != Gdiplus::Ok ||
        path->AddArc(rect.X, bottom - diameter, diameter, diameter, 90, 90) !=
            Gdiplus::Ok) {
        return false;
    }
    path->CloseFigure();
    return path->GetLastStatus() == Gdiplus::Ok;
}

bool CreateAntialiasedRoundedThumbnail(HBITMAP sourceBitmap,
                                       Gdiplus::Bitmap* roundedBitmap) {
    if (!sourceBitmap || !roundedBitmap) {
        return false;
    }
    Gdiplus::Bitmap source(sourceBitmap, nullptr);
    if (source.GetLastStatus() != Gdiplus::Ok) {
        return false;
    }

    {
        Gdiplus::Graphics content(roundedBitmap);
        if (content.GetLastStatus() != Gdiplus::Ok ||
            content.SetPageUnit(Gdiplus::UnitPixel) != Gdiplus::Ok ||
            content.SetInterpolationMode(
                Gdiplus::InterpolationModeHighQualityBicubic) !=
                Gdiplus::Ok ||
            content.DrawImage(&source,
                              Gdiplus::Rect(0, 0, (INT)kThumbnailWidth,
                                            (INT)kThumbnailHeight),
                              0, 0, (Gdiplus::REAL)source.GetWidth(),
                              (Gdiplus::REAL)source.GetHeight(),
                              Gdiplus::UnitPixel) != Gdiplus::Ok) {
            return false;
        }
    }

    Gdiplus::Bitmap mask(kThumbnailWidth, kThumbnailHeight,
                         PixelFormat32bppARGB);
    if (mask.GetLastStatus() != Gdiplus::Ok) {
        return false;
    }
    {
        Gdiplus::Graphics maskGraphics(&mask);
        if (maskGraphics.GetLastStatus() != Gdiplus::Ok ||
            maskGraphics.SetPageUnit(Gdiplus::UnitPixel) != Gdiplus::Ok ||
            maskGraphics.Clear(Gdiplus::Color(0, 0, 0, 0)) != Gdiplus::Ok ||
            maskGraphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias) !=
                Gdiplus::Ok) {
            return false;
        }
        Gdiplus::GraphicsPath shape;
        if (!AddRoundedRectanglePath(
                &shape,
                Gdiplus::RectF(0.5f, 0.5f,
                               (Gdiplus::REAL)kThumbnailWidth - 1.0f,
                               (Gdiplus::REAL)kThumbnailHeight - 1.0f),
                kThumbnailCornerDiameter / 2.0f)) {
            return false;
        }
        Gdiplus::SolidBrush white(Gdiplus::Color(255, 255, 255, 255));
        if (maskGraphics.FillPath(&white, &shape) != Gdiplus::Ok) {
            return false;
        }
    }

    Gdiplus::Rect lockRect(0, 0, kThumbnailWidth, kThumbnailHeight);
    Gdiplus::BitmapData imageData{};
    Gdiplus::BitmapData maskData{};
    if (roundedBitmap->LockBits(&lockRect,
                                (Gdiplus::ImageLockModeRead | Gdiplus::ImageLockModeWrite),
                                PixelFormat32bppPARGB,
                                &imageData) != Gdiplus::Ok) {
        return false;
    }
    if (mask.LockBits(&lockRect, Gdiplus::ImageLockModeRead,
                      PixelFormat32bppARGB, &maskData) != Gdiplus::Ok) {
        roundedBitmap->UnlockBits(&imageData);
        return false;
    }

    for (int y = 0; y < (int)kThumbnailHeight; ++y) {
        BYTE* imageRow = (BYTE*)imageData.Scan0 + y * imageData.Stride;
        const BYTE* maskRow = (const BYTE*)maskData.Scan0 + y * maskData.Stride;
        for (int x = 0; x < (int)kThumbnailWidth; ++x) {
            const BYTE coverage = maskRow[x * 4 + 3];
            BYTE* pixel = imageRow + x * 4;
            for (int channel = 0; channel < 4; ++channel) {
                pixel[channel] = (BYTE)((pixel[channel] * coverage + 127) / 255);
            }
        }
    }
    mask.UnlockBits(&maskData);
    roundedBitmap->UnlockBits(&imageData);
    return true;
}

bool DrawAntialiasedThumbnail(HDC dc, const RECT& rect, HBITMAP bitmap) {
    Gdiplus::Bitmap rounded(kThumbnailWidth, kThumbnailHeight,
                            PixelFormat32bppPARGB);
    if (rounded.GetLastStatus() != Gdiplus::Ok ||
        !CreateAntialiasedRoundedThumbnail(bitmap, &rounded)) {
        return false;
    }
    Gdiplus::Graphics graphics(dc);
    if (graphics.GetLastStatus() != Gdiplus::Ok ||
        graphics.SetPageUnit(Gdiplus::UnitPixel) != Gdiplus::Ok ||
        graphics.SetInterpolationMode(
            Gdiplus::InterpolationModeHighQualityBicubic) != Gdiplus::Ok) {
        return false;
    }
    return graphics.DrawImage(
               &rounded,
               Gdiplus::RectF((Gdiplus::REAL)rect.left,
                              (Gdiplus::REAL)rect.top,
                              (Gdiplus::REAL)(rect.right - rect.left),
                              (Gdiplus::REAL)(rect.bottom - rect.top)),
               0, 0, (Gdiplus::REAL)kThumbnailWidth,
               (Gdiplus::REAL)kThumbnailHeight,
               Gdiplus::UnitPixel) == Gdiplus::Ok;
}

bool DrawAntialiasedTileBorder(HDC dc, const RECT& rect, COLORREF color,
                               int borderWidth) {
    Gdiplus::Graphics graphics(dc);
    if (graphics.GetLastStatus() != Gdiplus::Ok ||
        graphics.SetPageUnit(Gdiplus::UnitPixel) != Gdiplus::Ok ||
        graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias) !=
            Gdiplus::Ok ||
        graphics.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf) !=
            Gdiplus::Ok) {
        return false;
    }
    const Gdiplus::REAL inset = borderWidth / 2.0f;
    Gdiplus::RectF border(
        (Gdiplus::REAL)rect.left + inset,
        (Gdiplus::REAL)rect.top + inset,
        (Gdiplus::REAL)(rect.right - rect.left) - borderWidth,
        (Gdiplus::REAL)(rect.bottom - rect.top) - borderWidth);
    Gdiplus::GraphicsPath path;
    if (!AddRoundedRectanglePath(
            &path, border,
            std::max(1.0f, kThumbnailCornerDiameter / 2.0f - inset))) {
        return false;
    }
    Gdiplus::Pen pen(
        Gdiplus::Color(255, GetRValue(color), GetGValue(color),
                       GetBValue(color)),
        (Gdiplus::REAL)borderWidth);
    return graphics.DrawPath(&pen, &path) == Gdiplus::Ok;
}

bool DrawBlurClippedThumbnail(HDC targetDc, const RECT& rect,
                              HBITMAP thumbnail) {
    if (!targetDc || !thumbnail) {
        return false;
    }
    BITMAP bitmapInfo{};
    if (!GetObjectW(thumbnail, sizeof(bitmapInfo), &bitmapInfo) ||
        bitmapInfo.bmWidth <= 0 || bitmapInfo.bmHeight <= 0) {
        return false;
    }
    HDC sourceDc = CreateCompatibleDC(targetDc);
    if (!sourceDc) {
        return false;
    }
    HGDIOBJ oldBitmap = SelectObject(sourceDc, thumbnail);
    const int savedDc = SaveDC(targetDc);
    bool drawn = false;
    if (savedDc) {
        HRGN rounded = CreateRoundRectRgn(
            rect.left, rect.top, rect.right, rect.bottom,
            kThumbnailCornerDiameter, kThumbnailCornerDiameter);
        if (rounded) {
            SelectClipRgn(targetDc, rounded);
            SetStretchBltMode(targetDc, HALFTONE);
            SetBrushOrgEx(targetDc, 0, 0, nullptr);
            drawn = StretchBlt(
                targetDc, rect.left, rect.top,
                rect.right - rect.left, rect.bottom - rect.top,
                sourceDc, 0, 0, bitmapInfo.bmWidth, bitmapInfo.bmHeight,
                SRCCOPY) != FALSE;
            DeleteObject(rounded);
        }
        RestoreDC(targetDc, savedDc);
    }
    SelectObject(sourceDc, oldBitmap);
    DeleteDC(sourceDc);
    return drawn;
}

bool DrawTileButton(const DRAWITEMSTRUCT* item) {
    if (!item || item->CtlType != ODT_BUTTON ||
        item->CtlID < kFirstTileId ||
        item->CtlID >= kFirstTileId + kPageSize) {
        return false;
    }
    const size_t slot = item->CtlID - kFirstTileId;
    const size_t index = ImageIndexForPageSlot(g_page, slot);
    FillRect(item->hDC, &item->rcItem, g_backgroundBrush);
    if (index >= g_images.size()) {
        return true;
    }
    HBITMAP thumbnail = CachedThumbnail(g_page, slot);
    if (!thumbnail && HasPendingPage(g_page)) {
        HGDIOBJ oldFont = g_loadingFont
                              ? SelectObject(item->hDC, g_loadingFont)
                              : nullptr;
        const int oldMode = SetBkMode(item->hDC, TRANSPARENT);
        const COLORREF oldColor = SetTextColor(item->hDC, g_muted);
        const WCHAR loadingGlyph[] = {L'.', L'\0'};
        RECT glyphRect = item->rcItem;
        DrawTextW(item->hDC, loadingGlyph, -1, &glyphRect,
                  DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        SetTextColor(item->hDC, oldColor);
        SetBkMode(item->hDC, oldMode);
        if (oldFont) {
            SelectObject(item->hDC, oldFont);
        }
    }
    bool antialiasedImageDrawn = false;
    const bool blurMaterial =
        _wcsicmp(g_configuredMaterial.c_str(), L"blur") == 0;
    if (thumbnail && blurMaterial) {
        // Avoid antialiased pixels matted against the color-key background.
        // The rounded clip keeps these thumbnail corners clean over Blur.
        antialiasedImageDrawn = DrawBlurClippedThumbnail(
            item->hDC, item->rcItem, thumbnail);
    } else if (thumbnail && g_gdiplusToken) {
        antialiasedImageDrawn = DrawAntialiasedThumbnail(
            item->hDC, item->rcItem, thumbnail);
    }
    if (thumbnail && !antialiasedImageDrawn) {
        BITMAP bitmapInfo{};
        if (GetObjectW(thumbnail, sizeof(bitmapInfo), &bitmapInfo) &&
            bitmapInfo.bmWidth > 0 && bitmapInfo.bmHeight > 0) {
            HDC sourceDc = CreateCompatibleDC(item->hDC);
            if (sourceDc) {
                HGDIOBJ oldBitmap = SelectObject(sourceDc, thumbnail);
                const int savedDc = SaveDC(item->hDC);
                if (savedDc) {
                    HRGN rounded = CreateRoundRectRgn(
                        item->rcItem.left, item->rcItem.top,
                        item->rcItem.right + 1, item->rcItem.bottom + 1,
                        kThumbnailCornerDiameter,
                        kThumbnailCornerDiameter);
                    if (rounded) {
                        SelectClipRgn(item->hDC, rounded);
                        const double scale = std::max(
                            (double)kThumbnailWidth / bitmapInfo.bmWidth,
                            (double)kThumbnailHeight / bitmapInfo.bmHeight);
                        const int cropWidth = std::max(
                            1, (int)std::lround(kThumbnailWidth / scale));
                        const int cropHeight = std::max(
                            1, (int)std::lround(kThumbnailHeight / scale));
                        const int cropX = (int)std::max(
                            0L, (bitmapInfo.bmWidth - cropWidth) / 2);
                        const int cropY = (int)std::max(
                            0L, (bitmapInfo.bmHeight - cropHeight) / 2);
                        SetStretchBltMode(item->hDC, HALFTONE);
                        SetBrushOrgEx(item->hDC, 0, 0, nullptr);
                        if (bitmapInfo.bmBitsPixel == 32) {
                            BLENDFUNCTION blend{AC_SRC_OVER, 0, 255,
                                                AC_SRC_ALPHA};
                            AlphaBlend(item->hDC, item->rcItem.left,
                                       item->rcItem.top, kThumbnailWidth,
                                       kThumbnailHeight, sourceDc, cropX,
                                       cropY, cropWidth, cropHeight, blend);
                        } else {
                            StretchBlt(item->hDC, item->rcItem.left,
                                       item->rcItem.top, kThumbnailWidth,
                                       kThumbnailHeight, sourceDc, cropX,
                                       cropY, cropWidth, cropHeight, SRCCOPY);
                        }
                        DeleteObject(rounded);
                    }
                    RestoreDC(item->hDC, savedDc);
                }
                SelectObject(sourceDc, oldBitmap);
                DeleteDC(sourceDc);
            }
        }
    }
    const bool selected = (int)index == g_selectedImage;
    if (selected || (item->itemState & ODS_HOTLIGHT)) {
        const COLORREF color = selected ? g_accent : g_muted;
        const int borderWidth = selected ? kSelectedBorderWidth : 1;
        const bool antialiasedBorderDrawn =
            g_gdiplusToken && DrawAntialiasedTileBorder(
                                  item->hDC, item->rcItem, color, borderWidth);
        if (!antialiasedBorderDrawn) {
            HPEN pen = CreatePen(PS_SOLID, borderWidth, color);
            HGDIOBJ oldPen = SelectObject(item->hDC, pen);
            HGDIOBJ oldBrush = SelectObject(
                item->hDC, GetStockObject(NULL_BRUSH));
            RECT border = item->rcItem;
            InflateRect(&border, -(borderWidth / 2), -(borderWidth / 2));
            RoundRect(item->hDC, border.left, border.top,
                      border.right, border.bottom,
                      kThumbnailCornerDiameter, kThumbnailCornerDiameter);
            SelectObject(item->hDC, oldBrush);
            SelectObject(item->hDC, oldPen);
            DeleteObject(pen);
        }
    }
    if (item->itemState & ODS_FOCUS) {
        RECT focus = item->rcItem;
        InflateRect(&focus, -4, -4);
        DrawFocusRect(item->hDC, &focus);
    }
    return true;
}

void StylePickerWindow(HWND hwnd) {
    const BOOL dark = TRUE;
    const DWORD corner = 2;  // DWMWCP_ROUNDSMALL
    DwmSetWindowAttribute(hwnd, 20, &dark, sizeof(dark));
    DwmSetWindowAttribute(hwnd, 19, &dark, sizeof(dark));
    DwmSetWindowAttribute(hwnd, 33, &corner, sizeof(corner));
    SetWindowTheme(hwnd, L"DarkMode_Explorer", nullptr);
}

struct PickerAccentPolicy {
    int state;
    int flags;
    DWORD gradientColor;
    int animationId;
};

struct PickerWindowCompositionAttributeData {
    int attribute;
    PVOID data;
    SIZE_T sizeOfData;
};

using SetWindowCompositionAttributeFn =
    BOOL(WINAPI*)(HWND, PickerWindowCompositionAttributeData*);

bool ConfigurePickerBackdrop(HWND hwnd) {
    if (!hwnd) {
        return false;
    }
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    auto setComposition = user32
        ? reinterpret_cast<SetWindowCompositionAttributeFn>(
              GetProcAddress(user32, "SetWindowCompositionAttribute"))
        : nullptr;
    if (!setComposition) {
        return false;
    }

    const bool acrylic = _wcsicmp(g_configuredMaterial.c_str(), L"acrylic") == 0;
    PickerAccentPolicy policy{};
    policy.state = acrylic ? 4 : 3;
    // Keep the legacy Blur state untinted. Its gradient flag renders black
    // on current Windows builds.
    policy.flags = 0;
    // Keep the theme surface visible over desktop colors. Blur needs a
    // stronger tint to blend antialiased thumbnail edges with the base color.
    const DWORD tintOpacity = acrylic ? 192 : 208;
    policy.gradientColor = (tintOpacity << 24) |
                           (static_cast<DWORD>(g_background) & 0x00ffffffu);
    PickerWindowCompositionAttributeData data{19, &policy, sizeof(policy)};
    return setComposition(hwnd, &data) != FALSE;
}

LRESULT CALLBACK PickerBackdropProc(HWND hwnd, UINT message, WPARAM wParam,
                                    LPARAM lParam) {
    switch (message) {
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT paint{};
            BeginPaint(hwnd, &paint);
            EndPaint(hwnd, &paint);
            return 0;
        }
        case WM_CLOSE:
            ShowWindow(hwnd, SW_HIDE);
            return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

void HidePickerBackdrop() {
    if (g_pickerBackdropWindow) {
        ShowWindow(g_pickerBackdropWindow, SW_HIDE);
    }
}

void HidePickerWindow(HWND hwnd) {
    if (!hwnd) {
        return;
    }
    const bool usesBackdrop =
        _wcsicmp(g_configuredMaterial.c_str(), L"blur") == 0 ||
        _wcsicmp(g_configuredMaterial.c_str(), L"acrylic") == 0;
    const bool wasForeground = GetForegroundWindow() == hwnd;
    if (GetFocus() == g_searchEdit) {
        SetFocus(hwnd);
    }
    KillTimer(hwnd, kSearchFilterTimer);
    const bool hadActiveSearch = !g_searchQuery.empty();
    g_searchExpanded = false;
    g_searchQuery.clear();
    g_pendingSearchQuery.clear();
    if (g_searchEdit) {
        SetWindowTextW(g_searchEdit, L"");
        ShowWindow(g_searchEdit, SW_HIDE);
    }
    if (hadActiveSearch) {
        RebuildSearchResults();
    }
    if (g_folderLabel) {
        InvalidateRect(g_folderLabel, nullptr, FALSE);
    }
    if (usesBackdrop || !AnimateWindow(hwnd, 130, AW_BLEND | AW_HIDE)) {
        ShowWindow(hwnd, SW_HIDE);
    }
    HidePickerBackdrop();
    if (wasForeground && g_previousForegroundWindow &&
        IsWindow(g_previousForegroundWindow)) {
        SetForegroundWindow(g_previousForegroundWindow);
    }
}

void SetPickerRoundRegion(HWND window, bool rounded, int diameter) {
    if (!window) {
        return;
    }
    if (!rounded) {
        SetWindowRgn(window, nullptr, TRUE);
        return;
    }
    RECT bounds{};
    if (!GetWindowRect(window, &bounds)) {
        return;
    }
    const int width = bounds.right - bounds.left;
    const int height = bounds.bottom - bounds.top;
    if (width <= 0 || height <= 0) {
        return;
    }
    HRGN region = CreateRoundRectRgn(0, 0, width, height,
                                     diameter, diameter);
    if (region && !SetWindowRgn(window, region, TRUE)) {
        DeleteObject(region);
    }
    const DWORD roundedCorners = 2;  // DWMWCP_ROUNDSMALL
    DwmSetWindowAttribute(window, 33, &roundedCorners,
                          sizeof(roundedCorners));
}

void PositionPickerBackdrop() {
    if (!g_pickerWindow || !g_pickerBackdropWindow ||
        !IsWindowVisible(g_pickerWindow)) {
        HidePickerBackdrop();
        return;
    }
    RECT bounds{};
    if (!GetWindowRect(g_pickerWindow, &bounds)) {
        HidePickerBackdrop();
        return;
    }
    const int width = bounds.right - bounds.left;
    const int height = bounds.bottom - bounds.top;
    if (width <= 0 || height <= 0) {
        HidePickerBackdrop();
        return;
    }
    // Size and clip the backdrop before showing it. Showing first briefly
    // exposes its rectangular popup surface during material changes.
    SetWindowPos(g_pickerBackdropWindow, g_pickerWindow,
                 bounds.left, bounds.top, width, height,
                 SWP_NOACTIVATE);
    SetPickerRoundRegion(g_pickerBackdropWindow, true, 18);
    ShowWindow(g_pickerBackdropWindow, SW_SHOWNOACTIVATE);
}

void SetPickerColorKey(HWND window, bool enabled) {
    if (!window) {
        return;
    }
    const LONG_PTR style = GetWindowLongPtrW(window, GWL_EXSTYLE);
    if (enabled) {
        if (!(style & WS_EX_LAYERED)) {
            SetWindowLongPtrW(window, GWL_EXSTYLE,
                              style | WS_EX_LAYERED);
            SetWindowPos(window, nullptr, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
                             SWP_NOACTIVATE | SWP_FRAMECHANGED);
        }
        SetLayeredWindowAttributes(window, g_background, 0, LWA_COLORKEY);
    } else if (style & WS_EX_LAYERED) {
        SetLayeredWindowAttributes(window, 0, 255, LWA_ALPHA);
        SetWindowLongPtrW(window, GWL_EXSTYLE,
                          style & ~static_cast<LONG_PTR>(WS_EX_LAYERED));
        SetWindowPos(window, nullptr, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
                         SWP_NOACTIVATE | SWP_FRAMECHANGED);
    }
}

void RedrawPickerChildren() {
    const auto redraw = [](HWND child) {
        if (child) {
            RedrawWindow(child, nullptr, nullptr,
                         RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
        }
    };
    redraw(g_folderLabel);
    redraw(g_searchEdit);
    redraw(g_pageLabel);
    for (HWND tile : g_tiles) {
        redraw(tile);
    }
}

void ApplyPickerMaterial(HWND hwnd) {
    if (!hwnd) {
        return;
    }
    const bool wantsBackdrop =
        _wcsicmp(g_configuredMaterial.c_str(), L"blur") == 0 ||
        _wcsicmp(g_configuredMaterial.c_str(), L"acrylic") == 0;
    const bool canUseBackdrop =
        wantsBackdrop && g_pickerBackdropWindow &&
        ConfigurePickerBackdrop(g_pickerBackdropWindow);
    if (!canUseBackdrop) {
        HidePickerBackdrop();
        SetPickerColorKey(hwnd, false);
        RedrawPickerChildren();
        // Keep native DWM corner rendering for Solid. A window region can
        // force the corners on unsupported systems, but its binary edge loses
        // the antialiasing of DWM's native rounded corners.
        SetPickerRoundRegion(hwnd, false, 0);
        SetPickerRoundRegion(g_pickerBackdropWindow, false, 0);
        return;
    }

    // Reveal the backdrop through color-key transparency, then apply the
    // matching clip region. Applying the region after the layered-style change
    // avoids Windows retaining the previous rectangular shape.
    SetPickerColorKey(hwnd, true);
    SetPickerRoundRegion(hwnd, true, 18);
    PositionPickerBackdrop();
    RedrawPickerChildren();
}

void RefreshPickerAppearance(HWND hwnd) {
    ApplyPickerThemeColors();
    if (g_backgroundBrush) {
        DeleteObject(g_backgroundBrush);
    }
    g_backgroundBrush = CreateSolidBrush(g_background);
    if (g_searchBrush) {
        DeleteObject(g_searchBrush);
    }
    g_searchBrush = CreateSolidBrush(g_surface);
    ApplyPickerMaterial(hwnd);
    if (hwnd) {
        RedrawWindow(hwnd, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN |
                         RDW_UPDATENOW);
    }
}

LRESULT CALLBACK PickerProc(HWND hwnd, UINT message, WPARAM wParam,
                             LPARAM lParam) {
    switch (message) {
        case WM_CREATE: {
            Gdiplus::GdiplusStartupInput startupInput;
            if (Gdiplus::GdiplusStartup(&g_gdiplusToken, &startupInput,
                                        nullptr) != Gdiplus::Ok) {
                g_gdiplusToken = 0;
            }
            g_pickerFont = CreatePickerFont(hwnd);
            UINT dpi = GetDpiForWindow(hwnd);
            if (!dpi) dpi = 96;
            g_loadingFont = CreateFontW(
                -MulDiv(18, (int)dpi, 72), 0, 0, 0, FW_NORMAL,
                FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                ANTIALIASED_QUALITY, VARIABLE_PITCH | FF_DONTCARE,
                L"Segoe UI");
            g_breadcrumbIconFont = CreateFontW(
                -MulDiv(9, (int)dpi, 72), 0, 0, 0, FW_NORMAL,
                FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                ANTIALIASED_QUALITY, VARIABLE_PITCH | FF_DONTCARE,
                L"Segoe UI");
            g_folderLabel = CreateWindowExW(0, L"STATIC", L"",
                WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS |
                    SS_OWNERDRAW | SS_NOTIFY,
                16, 13, 528, 33, hwnd,
                (HMENU)(INT_PTR)kFolderLabelId, nullptr, nullptr);
            if (g_folderLabel && g_pickerFont) {
                SendMessageW(g_folderLabel, WM_SETFONT,
                             (WPARAM)g_pickerFont, TRUE);
            }
            if (g_folderLabel) {
                SetWindowSubclass(g_folderLabel, BreadcrumbSubclassProc, 3,
                                  (DWORD_PTR)hwnd);
            }
            g_searchEdit = CreateWindowExW(
                0, L"EDIT", L"",
                WS_CHILD | WS_TABSTOP | WS_CLIPSIBLINGS |
                    ES_AUTOHSCROLL | ES_LEFT |
                    ES_NOHIDESEL,
                16 + 528 - kBreadcrumbSearchButtonWidth -
                    kBreadcrumbSearchEditWidth + kBreadcrumbSearchEditInset,
                20, kBreadcrumbSearchEditWidth - kBreadcrumbSearchEditInset - 5,
                24, hwnd,
                (HMENU)(INT_PTR)kSearchEditId, GetModuleHandleW(nullptr),
                nullptr);
            if (g_searchEdit) {
                if (g_pickerFont) {
                    SendMessageW(g_searchEdit, WM_SETFONT,
                                 (WPARAM)g_pickerFont, TRUE);
                }
                SendMessageW(g_searchEdit, EM_SETCUEBANNER, TRUE,
                             (LPARAM)L"Search wallpapers");
                SendMessageW(g_searchEdit, EM_SETMARGINS,
                             EC_LEFTMARGIN | EC_RIGHTMARGIN,
                             MAKELONG(kSearchTextPadding,
                                      kSearchTextPadding));
                SetWindowTheme(g_searchEdit, L"", L"");
                SetWindowSubclass(g_searchEdit, SearchEditSubclassProc, 4,
                                  (DWORD_PTR)hwnd);
                ShowWindow(g_searchEdit, SW_HIDE);
            }
            g_breadcrumbSearchButtonRect = {498, 0, 528, 33};
            for (size_t slot = 0; slot < kPageSize; ++slot) {
                const int x = 14 + (int)(slot % kGridColumns) * 132;
                const int y = 59 + (int)(slot / kGridColumns) * 82;
                g_tiles[slot] = CreateWindowExW(0, L"BUTTON", L"",
                    WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, x, y, kThumbnailWidth,
                    kThumbnailHeight, hwnd,
                    (HMENU)(INT_PTR)(kFirstTileId + slot),
                    GetModuleHandleW(nullptr), nullptr);
                if (g_tiles[slot]) {
                    SetWindowSubclass(g_tiles[slot], TileSubclassProc, 1,
                                      (DWORD_PTR)hwnd);
                }
            }
            g_pageLabel = CreateWindowExW(0, L"STATIC", L"1 / 1",
                WS_CHILD | WS_VISIBLE | SS_OWNERDRAW, 16, 323, 528, 24,
                hwnd, (HMENU)(INT_PTR)kPageLabelId, nullptr, nullptr);
            if (g_pageLabel && g_pickerFont) {
                SendMessageW(g_pageLabel, WM_SETFONT,
                             (WPARAM)g_pickerFont, TRUE);
            }
            // CHANGE THIS COPY to customize the recommendation shown beside the link.
            g_libraryHint = CreateWindowExW(0, L"STATIC", L"Need more live wallpapers?",
                WS_CHILD | WS_VISIBLE, 16, 350, 160, 20, hwnd,
                (HMENU)(INT_PTR)kLibraryHintId, nullptr, nullptr);
            g_libraryLink = CreateWindowExW(0, L"STATIC", L"Browse a live wallpaper library",
                WS_CHILD | WS_VISIBLE | SS_NOTIFY, 176, 350, 250, 20, hwnd,
                (HMENU)(INT_PTR)kLibraryLinkId, nullptr, nullptr);
            if (g_libraryHint) SendMessageW(g_libraryHint, WM_SETFONT, (WPARAM)g_pickerFont, TRUE);
            if (g_libraryLink) SendMessageW(g_libraryLink, WM_SETFONT, (WPARAM)g_pickerFont, TRUE);
            UpdateFolderLabel();
            RefreshList();
            return 0;
        }
        case WM_COMMAND:
            if (LOWORD(wParam) == kSearchEditId &&
                HIWORD(wParam) == EN_CHANGE) {
                UpdateSearchFromEdit();
                return 0;
            }
            if (LOWORD(wParam) == kLibraryLinkId && HIWORD(wParam) == STN_CLICKED) {
                ShellExecuteW(hwnd, L"open", kLiveWallpaperLibraryUrl, nullptr, nullptr, SW_SHOWNORMAL);
                return 0;
            }
            switch (LOWORD(wParam)) {
                case kChooseFolder: {
                    std::wstring folder;
                    if (PickFolder(hwnd, &folder)) {
                        g_folder = std::move(folder);
                        g_page = 0;
                        g_currentImage = -1;
                        CommitFolderChoice();
                        StartImageScan();
                    }
                    return 0;
                }
            }
            if (LOWORD(wParam) >= kFirstTileId &&
                LOWORD(wParam) < kFirstTileId + kPageSize) {
                const size_t slot = LOWORD(wParam) - kFirstTileId;
                const size_t image = ImageIndexForPageSlot(g_page, slot);
                if (image < g_images.size()) {
                    SetFocus(g_tiles[slot]);
                    ApplyImageIndex((int)image);
                }
                return 0;
            }
            break;
        case WM_MEASUREITEM:
            if (MeasureBreadcrumbMenuItem(
                    hwnd, (MEASUREITEMSTRUCT*)lParam)) {
                return TRUE;
            }
            break;
        case WM_DRAWITEM: {
            const DRAWITEMSTRUCT* item = (const DRAWITEMSTRUCT*)lParam;
            if (item && item->CtlType == ODT_MENU) {
                return DrawBreadcrumbMenuItem(item) ? TRUE : FALSE;
            }
            if (DrawPageLabel(item)) {
                return TRUE;
            }
            if (DrawBreadcrumb(item)) {
                return TRUE;
            }
            if (DrawTileButton(item)) {
                return TRUE;
            }
            break;
        }
        case WM_CTLCOLORSTATIC: {
            const UINT id = GetDlgCtrlID((HWND)lParam);
            SetTextColor((HDC)wParam, id == kLibraryLinkId ? g_accent
                         : id == kFolderLabelId ? g_text : g_muted);
            SetBkMode((HDC)wParam, TRANSPARENT);
            return (LRESULT)g_backgroundBrush;
        }
        case WM_CTLCOLOREDIT:
            SetTextColor((HDC)wParam, g_text);
            SetBkColor((HDC)wParam, g_surface);
            return (LRESULT)g_searchBrush;
        case WM_ERASEBKGND: {
            RECT client{};
            GetClientRect(hwnd, &client);
            FillRect((HDC)wParam, &client, g_backgroundBrush);
                        return 1;
        }
        case WM_WINDOWPOSCHANGED: {
            const LRESULT result =
                DefWindowProcW(hwnd, message, wParam, lParam);
            PositionPickerBackdrop();
            return result;
        }
        case WM_SHOWWINDOW:
            if (wParam) {
                PositionPickerBackdrop();
            } else {
                HidePickerBackdrop();
            }
            return 0;
        case WM_THEMECHANGED:
        case WM_SYSCOLORCHANGE:
            if (g_configuredTheme == L"system" || g_automaticTheme) {
                RefreshPickerAppearance(hwnd);
            }
            return 0;
        case WM_SETTINGCHANGE:
            if (g_configuredTheme == L"system" || g_automaticTheme) {
                RefreshPickerAppearance(hwnd);
            }
            break;
        case WM_TIMER:
            if (wParam == kSearchFilterTimer) {
                ApplyPendingSearch();
                return 0;
            }
            if (wParam == kBreadcrumbChevronAnimationTimer) {
                constexpr float animationStep = 12.0f;
                if (g_breadcrumbChevronAngle <
                    g_breadcrumbChevronTargetAngle) {
                    g_breadcrumbChevronAngle = std::min(
                        g_breadcrumbChevronAngle + animationStep,
                        g_breadcrumbChevronTargetAngle);
                } else if (g_breadcrumbChevronAngle >
                           g_breadcrumbChevronTargetAngle) {
                    g_breadcrumbChevronAngle = std::max(
                        g_breadcrumbChevronAngle - animationStep,
                        g_breadcrumbChevronTargetAngle);
                }
                if (g_folderLabel) {
                    InvalidateBreadcrumbSegment(
                        g_folderLabel, g_animatedBreadcrumbMenuSegment);
                    UpdateWindow(g_folderLabel);
                }
                if (g_breadcrumbChevronAngle ==
                    g_breadcrumbChevronTargetAngle) {
                    if (g_breadcrumbChevronTargetAngle == 0.0f &&
                        g_openBreadcrumbMenuSegment < 0) {
                        g_animatedBreadcrumbMenuSegment = -1;
                    }
                    KillTimer(hwnd, kBreadcrumbChevronAnimationTimer);
                }
                return 0;
            }
            if (wParam == kBreadcrumbMenuDismissTimer &&
                g_breadcrumbMenuDismissActive) {
                HWND menuWindow = FindWindowW(L"#32768", nullptr);
                RECT menuRect{};
                POINT cursor{};

                if (menuWindow && GetWindowRect(menuWindow, &menuRect) &&
                    GetCursorPos(&cursor)) {
                    InflateRect(&menuRect, 6, 6);

                    RECT triggerRect{
                        g_breadcrumbMenuDismissAnchor.x - 16,
                        g_breadcrumbMenuDismissAnchor.y - 16,
                        g_breadcrumbMenuDismissAnchor.x + 16,
                        g_breadcrumbMenuDismissAnchor.y + 16
                    };

                    const bool cursorInMenu = PtInRect(&menuRect, cursor) != 0;
                    const bool cursorAtTrigger =
                        PtInRect(&triggerRect, cursor) != 0;
                    if (cursorInMenu) {
                        g_breadcrumbMenuCursorEntered = true;
                        g_breadcrumbMenuOutsideSince = 0;
                    } else if (cursorAtTrigger) {
                        // Wait for the click's mouse-up hook to toggle closed.
                        // Closing on mouse-down lets that click's release be
                        // delivered to the breadcrumb as a second open click.
                        g_breadcrumbMenuOutsideSince = 0;
                    } else {
                        const ULONGLONG now = GetTickCount64();
                        if (!g_breadcrumbMenuOutsideSince) {
                            g_breadcrumbMenuOutsideSince = now;
                        } else if (now - g_breadcrumbMenuOutsideSince >= 180) {
                            EndMenu();
                        }
                    }
                }
                return 0;
            }
            break;
        case WM_MOUSEWHEEL:
            StepPage(GET_WHEEL_DELTA_WPARAM(wParam) > 0 ? -1 : 1);
            return 0;
        case WM_KEYDOWN:
            if (wParam == VK_ESCAPE) {
                PostMessageW(hwnd, WM_CLOSE, 0, 0);
                return 0;
            }
            if (HandlePickerKey((UINT)wParam)) {
                return 0;
            }
            break;
        case WM_KEYUP:
            if (wParam == VK_SPACE || wParam == VK_RETURN) {
                return 0;
            }
            break;
        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE) {
                HWND activated = (HWND)lParam;
                if (!activated ||
                    GetAncestor(activated, GA_ROOTOWNER) != hwnd) {
                    PostMessageW(hwnd, WM_CLOSE, 0, 0);
                }
            }
            return 0;
        case WM_CLOSE:
            // TrackPopupMenuEx runs its own loop; end it before hiding the
            // picker so its native popup cannot remain stranded onscreen.
            if (g_breadcrumbMenuDismissActive) {
                g_pickerCloseAfterBreadcrumbMenu = true;
                EndMenu();
                return 0;
            }
            HidePickerWindow(hwnd);
            return 0;
        case WM_DESTROY:
            if (g_breadcrumbMenuDismissActive) {
                EndMenu();
            }
            if (g_pickerBackdropWindow) {
                DestroyWindow(g_pickerBackdropWindow);
                g_pickerBackdropWindow = nullptr;
            }
            KillTimer(hwnd, kBreadcrumbMenuDismissTimer);
            KillTimer(hwnd, kBreadcrumbChevronAnimationTimer);
            KillTimer(hwnd, kSearchFilterTimer);
            for (HWND tile : g_tiles) {
                if (tile) {
                    RemoveWindowSubclass(tile, TileSubclassProc, 1);
                }
            }
            if (g_folderLabel) {
                RemoveWindowSubclass(g_folderLabel, BreadcrumbSubclassProc, 3);
                g_folderLabel = nullptr;
            }
            if (g_searchEdit) {
                RemoveWindowSubclass(g_searchEdit, SearchEditSubclassProc, 4);
                g_searchEdit = nullptr;
            }
            if (g_breadcrumbMenuMouseHook) {
                UnhookWindowsHookEx(g_breadcrumbMenuMouseHook);
                g_breadcrumbMenuMouseHook = nullptr;
            }
            ClearThumbnailCache();
            if (g_pickerFont) {
                DeleteObject(g_pickerFont);
                g_pickerFont = nullptr;
            }
            if (g_loadingFont) {
                DeleteObject(g_loadingFont);
                g_loadingFont = nullptr;
            }
            if (g_breadcrumbIconFont) {
                DeleteObject(g_breadcrumbIconFont);
                g_breadcrumbIconFont = nullptr;
            }
            if (g_gdiplusToken) {
                Gdiplus::GdiplusShutdown(g_gdiplusToken);
                g_gdiplusToken = 0;
            }
            g_pickerWindow = nullptr;
            return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

void StopBackgroundPosting() {
    AcquireSRWLockExclusive(&g_backgroundPostLock);
    g_shuttingDown.store(true);
    ReleaseSRWLockExclusive(&g_backgroundPostLock);
}

void FreeQueuedBackgroundResults(HWND window) {
    MSG queued{};
    while (PeekMessageW(&queued, window, kImageListReady,
                        kThumbnailPageReady, PM_REMOVE)) {
        if (queued.message == kImageListReady) {
            delete (ImageScanResult*)queued.lParam;
        } else if (queued.message == kThumbnailPageReady) {
            FreeThumbnailPageResult((ThumbnailPageResult*)queued.lParam);
        }
    }
}

LRESULT CALLBACK HostProc(HWND hwnd, UINT message, WPARAM wParam,
                          LPARAM lParam) {
    switch (message) {
        case kImageListReady: {
            std::unique_ptr<ImageScanResult> result(
                (ImageScanResult*)lParam);
            if (result->generation == g_folderGeneration.load()) {
                g_imageScanInProgress = false;
                g_folderUnavailable = result->folderUnavailable;
                g_images = std::move(result->images);
                g_page = 0;
                SyncCurrentImage();
                g_selectedImage = g_currentImage >= 0
                                      ? g_currentImage
                                      : (g_images.empty() ? -1 : 0);
                RebuildSearchResults(false);
            }
            return 0;
        }
        case kThumbnailPageReady: {
            std::unique_ptr<ThumbnailPageResult> result(
                (ThumbnailPageResult*)lParam);
            g_pendingThumbnailPages.erase(
                std::remove_if(
                    g_pendingThumbnailPages.begin(),
                    g_pendingThumbnailPages.end(),
                    [&](const PendingThumbnailPage& pending) {
                        return pending.generation == result->generation &&
                               pending.page == result->page;
                    }),
                g_pendingThumbnailPages.end());

            const std::vector<size_t> desired = DesiredThumbnailPages();
            if (result->generation == g_folderGeneration.load() &&
                IsPageInList(desired, result->page)) {
                for (auto it = g_thumbnailCache.begin();
                     it != g_thumbnailCache.end(); ++it) {
                    if (it->page == result->page) {
                        DestroyCachedPage(*it);
                        g_thumbnailCache.erase(it);
                        break;
                    }
                }
                g_thumbnailCache.push_back(
                    {result->page, std::move(result->bitmaps)});
                RefreshList();
            } else {
                FreeThumbnailPageResult(result.release());
                ScheduleThumbnailWindow();
            }
            return 0;
        }
        case kReloadSettings: {
            LoadSettings();
            RefreshPickerAppearance(g_pickerWindow);
            if (g_pickerWindow && IsWindowVisible(g_pickerWindow)) {
                PositionPickerWindow(nullptr);
            }
            const std::wstring folder = ResolveFolder();
            if (folder != g_folder) {
                g_folder = folder;
                StartImageScan();
            }
            return 0;
        }
        case kHostToggle:
            TogglePicker();
            return 0;
        case kHostChooseFolder:
            ShowPicker();
            if (g_pickerWindow) {
                PostMessageW(g_pickerWindow, WM_COMMAND,
                             MAKEWPARAM(kChooseFolder, 0), 0);
            }
            return 0;
        case WM_DESTROY:
            StopBackgroundPosting();
            if (g_pickerWindow) {
                DestroyWindow(g_pickerWindow);
            }
            FreeQueuedBackgroundResults(hwnd);
            g_hostWindow = nullptr;
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

DWORD WINAPI UiThreadProc(void*) {
    if (!SetThreadDpiAwarenessContext(
            DPI_AWARENESS_CONTEXT_UNAWARE_GDISCALED)) {
        SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_UNAWARE);
    }
    const HRESULT ole = OleInitialize(nullptr);

    INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_LISTVIEW_CLASSES};
    InitCommonControlsEx(&controls);
    LoadSettings();
    g_folder = ResolveFolder();
    ApplyPickerThemeColors();
    g_backgroundBrush = CreateSolidBrush(g_background);
    g_searchBrush = CreateSolidBrush(g_surface);

    WNDCLASSEXW hostClass{sizeof(hostClass)};
    hostClass.lpfnWndProc = HostProc;
    hostClass.hInstance = g_modInstance;
    hostClass.lpszClassName = kHostWindowClass;
    RegisterClassExW(&hostClass);

    WNDCLASSEXW pickerClass{sizeof(pickerClass)};
    pickerClass.lpfnWndProc = PickerProc;
    pickerClass.style = CS_DROPSHADOW;
    pickerClass.hInstance = g_modInstance;
    pickerClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    pickerClass.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    pickerClass.lpszClassName = kWindowClass;
    RegisterClassExW(&pickerClass);

    WNDCLASSEXW backdropClass{sizeof(backdropClass)};
    backdropClass.lpfnWndProc = PickerBackdropProc;
    backdropClass.hInstance = g_modInstance;
    backdropClass.lpszClassName = kBackdropWindowClass;
    RegisterClassExW(&backdropClass);

    g_hostWindow = CreateWindowExW(WS_EX_TOOLWINDOW, kHostWindowClass, L"",
                                   WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
                                   g_modInstance, nullptr);
    if (g_hostWindow) {
        g_pickerWindow = CreateWindowExW(
            WS_EX_TOOLWINDOW, kWindowClass, L"Live Video Wallpaper",
            WS_POPUP | WS_CLIPCHILDREN, CW_USEDEFAULT, CW_USEDEFAULT, 560, 390,
            nullptr, nullptr, g_modInstance, nullptr);
        if (g_pickerWindow) {
            g_pickerBackdropWindow = CreateWindowExW(
                WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
                kBackdropWindowClass, L"", WS_POPUP, CW_USEDEFAULT,
                CW_USEDEFAULT, 1, 1, nullptr, nullptr, g_modInstance, nullptr);
            if (g_pickerBackdropWindow) {
                const COLORREF noBorder = 0xfffffffeu;
                DwmSetWindowAttribute(
                    g_pickerBackdropWindow,
                    static_cast<DWMWINDOWATTRIBUTE>(34),
                    &noBorder, sizeof(noBorder));
            }
            StylePickerWindow(g_pickerWindow);
            ApplyPickerMaterial(g_pickerWindow);
        }
        const UINT pending = g_pendingAction.exchange(0);
        if (pending) {
            PostMessageW(g_hostWindow, pending, 0, 0);
        }
    }

    MSG message{};
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    if (g_hostWindow) {
        DestroyWindow(g_hostWindow);
        g_hostWindow = nullptr;
    }
    WaitForBackgroundThreads();
    if (g_backgroundBrush) {
        DeleteObject(g_backgroundBrush);
        g_backgroundBrush = nullptr;
    }
    if (g_searchBrush) {
        DeleteObject(g_searchBrush);
        g_searchBrush = nullptr;
    }
    UnregisterClassW(kBackdropWindowClass, g_modInstance);
    UnregisterClassW(kWindowClass, g_modInstance);
    UnregisterClassW(kHostWindowClass, g_modInstance);
    if (SUCCEEDED(ole)) {
        OleUninitialize();
    }
    return 0;
}

BOOL CALLBACK ClosePickerDialog(HWND hwnd, LPARAM) {
    wchar_t className[32];
    if (GetClassNameW(hwnd, className, ARRAYSIZE(className)) &&
        wcscmp(className, L"#32770") == 0) {
        PostMessageW(hwnd, WM_CLOSE, 0, 0);
    }
    return TRUE;
}

void Request(UINT hostMessage) {
    if (g_shuttingDown.load()) {
        return;
    }
    if (g_hostWindow && IsWindow(g_hostWindow)) {
        PostMessageW(g_hostWindow, hostMessage, 0, 0);
        return;
    }
    g_pendingAction = hostMessage;
    if (!g_uiThread) {
        g_uiThread = CreateThread(nullptr, 0, UiThreadProc, nullptr, 0,
                                  &g_uiThreadId);
        if (!g_uiThread) {
            Wh_Log(L"Could not start the wallpaper picker thread");
        }
    }
}

}  // namespace Swp

void Swp::OpenPicker() {
    if (g_modernPicker.load()) {
        FastWallpaperBackend::OpenModernPicker();
    } else {
        Request(kHostToggle);
    }
}

void Swp::OpenFolderChooser() { Request(kHostChooseFolder); }

void Swp::SettingsChanged() {
    if (g_hostWindow) {
        PostMessageW(g_hostWindow, kReloadSettings, 0, 0);
    }
}

void Swp::Shutdown() {
    StopBackgroundPosting();
    if (g_hostWindow) {
        PostMessageW(g_hostWindow, WM_CLOSE, 0, 0);
    }
    if (g_uiThread) {
        while (WaitForSingleObject(g_uiThread, 100) == WAIT_TIMEOUT) {
            EnumThreadWindows(g_uiThreadId, ClosePickerDialog, 0);
            PostThreadMessageW(g_uiThreadId, WM_QUIT, 0, 0);
        }
        CloseHandle(g_uiThread);
        g_uiThread = nullptr;
    }
}

// Set by every *explicit* user-driven source change (file picker, context
// menu, playlist hotkeys, settings change). Wallpaper-thread only.
static bool g_wallpaperSourceChanged = true;

void MarkWallpaperSourceChanged() { g_wallpaperSourceChanged = true; }

void ReloadWallpaperSource() {
  Profiler::RecordEvent(L"Reload");
  // Bottom-up guarantee against the "switched back to the old video
  // wallpaper" bug: ANY reload that isn't an explicit user switch (device
  // loss, retry timers, engine recovery while covered, process-failure
  // retries...) has no business resolving a NEW source while an HTML
  // wallpaper is remembered. Re-load the exactly same HTML instead. The
  // video recovery paths stay untouched while the video is the active
  // wallpaper because HtmlShutdown() then empties the memory below.
  if (!g_wallpaperSourceChanged && !g_loadedHtmlSource.empty()) {
    Wh_Log(L"ReloadWallpaperSource: non-explicit reload while an HTML "
           L"wallpaper is remembered -- re-loading the same HTML");
    HtmlLoadSource(g_loadedHtmlSource);
    return;
  }
  g_wallpaperSourceChanged = false;
  std::wstring path;
  if (!ResolveVideoSource(path)) {
    g_sourceRetryAttempts++;
    Wh_Log(L"ReloadWallpaperSource: could not resolve a video source (attempt %d/30)",
           g_sourceRetryAttempts);
    if (g_wallpaperWnd && IsWindowVisible(g_wallpaperWnd)) {
      ShowWindow(g_wallpaperWnd, SW_HIDE);
    }
    if (g_wallpaperWnd && g_sourceRetryAttempts < 30) {
      SetTimer(g_wallpaperWnd, kSourceRetryTimerId, 2000, nullptr);
    } else if (g_wallpaperWnd) {
      KillTimer(g_wallpaperWnd, kSourceRetryTimerId);
    }
    return;
  }
  if (IsHtmlSource(path)) {
    // HTML/URL wallpaper: release the whole video pipeline and let the
    // lazy WebView2 engine take over (it runs in its own process).
    KillTimer(g_wallpaperWnd, kSourceRetryTimerId);
    g_sourceRetryAttempts = 0;
    g_player.Shutdown();
    // Erase the last video frame that stays baked on the window surface
    // under the WebView layer: paint the window solid black BEFORE the
    // web view appears. Same happens via WM_PAINT thereafter because the
    // paint path now fills black.
    if (g_wallpaperWnd && IsWindow(g_wallpaperWnd)) {
      InvalidateRect(g_wallpaperWnd, nullptr, TRUE);
      UpdateWindow(g_wallpaperWnd);
    }
    HtmlLoadSource(path);
    return;
  }
  const bool animateVideoSwitch = g_videoTransitionPending.exchange(false);
  HtmlShutdown();
  if (animateVideoSwitch && g_player.loaded)
    BeginVideoTransition();
  if (!g_player.Load(path)) {
    DestroyVideoTransitionWindow();
    g_sourceRetryAttempts++;
    Wh_Log(L"ReloadWallpaperSource: player load/recover failed (attempt %d/30)", g_sourceRetryAttempts);
    if (g_wallpaperWnd && IsWindowVisible(g_wallpaperWnd)) {
      ShowWindow(g_wallpaperWnd, SW_HIDE);
    }
    if (g_wallpaperWnd && g_sourceRetryAttempts < 30) {
      SetTimer(g_wallpaperWnd, kSourceRetryTimerId, 2000, nullptr);
    }
    return;
  }
  g_sourceRetryAttempts = 0;
  if (g_wallpaperWnd) {
    KillTimer(g_wallpaperWnd, kSourceRetryTimerId);
  }
}

// ---------------------------------------------------------------------------
// Explorer context menu: "Set as wallpaper"
//
// The enableContextMenu setting registers a static shell verb under
// HKCU\Software\Classes\SystemFileAssociations\<ext>\shell\ for every
// supported file type (per-user, no admin rights, nothing under HKCR).
// Choosing it makes Explorer run wscript.exe with a tiny helper script
// written by this mod; the script only drops the picked file path into
// %LOCALAPPDATA%\LiveVideoWallpaper\request.txt, which the wallpaper thread
// picks up on a timer and applies exactly like the file picker does. The
// entries are removed when the setting is disabled or the mod unloads.
// ---------------------------------------------------------------------------

static const PCWSTR kContextMenuVerb = L"LiveVideoWallpaper.SetAsWallpaper";
static const PCWSTR kContextMenuLabel = L"Set as wallpaper";
static bool g_contextMenuRegistered = false;   // lifecycle thread only
std::atomic<bool> g_contextMenuEnabled{false}; // read by the wallpaper thread

std::wstring GetContextMenuDataDirectory() {
  PWSTR localAppData = nullptr;
  if (FAILED(SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr,
                                  &localAppData)) ||
      !localAppData) {
    return {};
  }
  std::wstring dir = localAppData;
  dir += L"\\LiveVideoWallpaper";
  CoTaskMemFree(localAppData);
  return dir;
}

// The script the context-menu verb runs. wscript.exe is a GUI-subsystem host
// (no console window flash), starts in a fraction of a second, and is present
// on every supported Windows build. The content is pure ASCII, so a plain
// byte write avoids any CRT code-page surprises.
bool WriteContextMenuHelperScript() {
  static const char kScript[] = R"VBS(Option Explicit
Dim fso, shell, dir, path, tmpFile, requestFile, file
On Error Resume Next
If WScript.Arguments.Count = 0 Then WScript.Quit 1
path = WScript.Arguments(0)
If Len(path) = 0 Then WScript.Quit 1
Set shell = CreateObject("WScript.Shell")
Set fso = CreateObject("Scripting.FileSystemObject")
dir = shell.ExpandEnvironmentStrings("%LOCALAPPDATA%") & "\LiveVideoWallpaper"
If Not fso.FolderExists(dir) Then
  fso.CreateFolder dir
End If
tmpFile = fso.BuildPath(dir, "request.tmp")
requestFile = fso.BuildPath(dir, "request.txt")
If Err.Number <> 0 Then WScript.Quit 1
Err.Clear
fso.DeleteFile tmpFile, True
Err.Clear
Set file = fso.CreateTextFile(tmpFile, True, True)
If Err.Number <> 0 Then WScript.Quit 1
file.Write path
file.Close
If Err.Number <> 0 Then WScript.Quit 1
Err.Clear
fso.DeleteFile requestFile, True
Err.Clear
fso.MoveFile tmpFile, requestFile
WScript.Quit 0)VBS";

  std::wstring dir = GetContextMenuDataDirectory();
  if (dir.empty()) {
    Wh_Log(L"Context menu: could not resolve the LocalAppData path");
    return false;
  }
  CreateDirectoryW(dir.c_str(), nullptr); // ERROR_ALREADY_EXISTS is not fatal
  std::wstring scriptPath = dir + L"\\set-wallpaper.vbs";
  HANDLE file = CreateFileW(scriptPath.c_str(), GENERIC_WRITE, 0, nullptr,
                            CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (file == INVALID_HANDLE_VALUE) {
    Wh_Log(L"Context menu: could not write %s, error=%lu", scriptPath.c_str(),
           GetLastError());
    return false;
  }
  DWORD totalBytes = (DWORD)(ARRAYSIZE(kScript) - 1);
  DWORD written = 0;
  BOOL ok = WriteFile(file, kScript, totalBytes, &written, nullptr);
  CloseHandle(file);
  if (!ok || written != totalBytes) {
    DeleteFileW(scriptPath.c_str());
    Wh_Log(L"Context menu: short write into %s", scriptPath.c_str());
    return false;
  }
  return true;
}

bool RegisterContextMenuEntry() {
  if (!WriteContextMenuHelperScript()) {
    return false;
  }

  // The command is a plain REG_SZ containing literal absolute paths, so %1
  // stays reserved for the shell's own "clicked file" substitution and no
  // environment expansion can ever reinterpret it.
  wchar_t systemDir[MAX_PATH] = {};
  UINT systemDirLen = GetSystemDirectoryW(systemDir, ARRAYSIZE(systemDir));
  std::wstring dir = GetContextMenuDataDirectory();
  if (!systemDirLen || dir.empty()) {
    Wh_Log(L"Context menu: could not build the helper command line");
    return false;
  }
  std::wstring command;
  command += L'"';
  command += systemDir;
  command += L"\\wscript.exe\" \"";
  command += dir;
  command += L"\\set-wallpaper.vbs\" \"%1\"";

  bool ok = true;
  for (PCWSTR ext : kWallpaperExtensions) {
    std::wstring verbKey =
        std::wstring(L"Software\\Classes\\SystemFileAssociations\\") + ext +
        L"\\shell\\" + kContextMenuVerb;
    HKEY verbKeyHandle = nullptr;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, verbKey.c_str(), 0, nullptr,
                        REG_OPTION_NON_VOLATILE, KEY_WRITE, nullptr,
                        &verbKeyHandle, nullptr) != ERROR_SUCCESS) {
      Wh_Log(L"Context menu: could not create %s, error=%lu", verbKey.c_str(),
             GetLastError());
      ok = false;
      continue;
    }
    bool entryOk =
        RegSetValueExW(verbKeyHandle, nullptr, 0, REG_SZ,
                       (const BYTE *)kContextMenuLabel,
                       (DWORD)((lstrlenW(kContextMenuLabel) + 1) *
                               sizeof(wchar_t))) == ERROR_SUCCESS;
    HKEY commandKeyHandle = nullptr;
    if (entryOk &&
        RegCreateKeyExW(verbKeyHandle, L"command", 0, nullptr,
                        REG_OPTION_NON_VOLATILE, KEY_WRITE, nullptr,
                        &commandKeyHandle, nullptr) == ERROR_SUCCESS) {
      entryOk = RegSetValueExW(commandKeyHandle, nullptr, 0, REG_SZ,
                               (const BYTE *)command.c_str(),
                               (DWORD)((command.size() + 1) *
                                       sizeof(wchar_t))) == ERROR_SUCCESS;
      RegCloseKey(commandKeyHandle);
    }
    RegCloseKey(verbKeyHandle);
    if (!entryOk) {
      Wh_Log(L"Context menu: could not populate %s, error=%lu",
             verbKey.c_str(), GetLastError());
      ok = false;
    }
  }
  return ok;
}

void UnregisterContextMenuEntries() {
  for (PCWSTR ext : kWallpaperExtensions) {
    std::wstring verbKey =
        std::wstring(L"Software\\Classes\\SystemFileAssociations\\") + ext +
        L"\\shell\\" + kContextMenuVerb;
    RegDeleteTreeW(HKEY_CURRENT_USER, verbKey.c_str());
  }
}

// Applies the enableContextMenu setting. Safe to call from Wh_ModInit,
// Wh_ModSettingsChanged and Wh_ModUninit: Windhawk serializes the
// lifecycle callbacks, so the plain g_contextMenuRegistered flag is never
// touched from two threads at once.
void UpdateContextMenuRegistration() {
  bool enable = Wh_GetIntSetting(L"enableContextMenu") != 0;
  if (enable == g_contextMenuRegistered &&
      enable == g_contextMenuEnabled.load(std::memory_order_relaxed)) {
    return;
  }
  if (enable) {
    if (!RegisterContextMenuEntry()) {
      g_contextMenuEnabled = false;
      return;
    }
    g_contextMenuRegistered = true;
  } else {
    if (g_contextMenuRegistered) {
      UnregisterContextMenuEntries();
    }
    g_contextMenuRegistered = false;
  }
  g_contextMenuEnabled = enable;
  Wh_Log(L"Context menu entry %s",
         enable ? L"registered" : L"unregistered");
}

// Called from the wallpaper thread's timer. Consumes request.txt and applies
// the picked file like the file picker does, except that an in-memory web
// page override is dropped (a right-click request is an explicit user
// intention, so the clicked file must take effect).
void CheckContextMenuRequestFile() {
  if (!g_contextMenuEnabled.load(std::memory_order_relaxed))
    return;
  if (!g_wallpaperWnd || !IsWindow(g_wallpaperWnd))
    return;
  if (WaitForSingleObject(g_shutdownEvent, 0) == WAIT_OBJECT_0)
    return;

  static const std::wstring s_requestFile = [] {
    std::wstring dir = GetContextMenuDataDirectory();
    return dir.empty() ? std::wstring() : dir + L"\\request.txt";
  }();
  if (s_requestFile.empty())
    return;

  if (GetFileAttributesW(s_requestFile.c_str()) == INVALID_FILE_ATTRIBUTES)
    return; // nothing queued -- the overwhelmingly common case

  HANDLE file = CreateFileW(
      s_requestFile.c_str(), GENERIC_READ,
      FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
      OPEN_EXISTING, 0, nullptr);
  if (file == INVALID_HANDLE_VALUE)
    return; // still being written -- retry on the next tick

  BYTE raw[8192] = {};
  DWORD readBytes = 0;
  BOOL readOk = ReadFile(file, raw, sizeof(raw) - 2, &readBytes, nullptr);
  CloseHandle(file);
  if (!readOk || readBytes == 0)
    return;

  // The helper writes UTF-16LE with a BOM; tolerate plain-ANSI text too.
  std::wstring requestedPath;
  if (readBytes >= 2 && raw[0] == 0xFF && raw[1] == 0xFE &&
      (readBytes & 1) == 0) {
    for (DWORD i = 2; i + 1 < readBytes; i += 2) {
      requestedPath.push_back(
          (wchar_t)(raw[i] | ((unsigned)raw[i + 1] << 8)));
    }
  } else {
    for (DWORD i = 0; i < readBytes; ++i) {
      requestedPath.push_back((wchar_t)raw[i]);
    }
  }

  auto isRequestPadChar = [](wchar_t ch) {
    return ch == L'\r' || ch == L'\n' || ch == L' ' || ch == L'\t';
  };
  while (!requestedPath.empty() && isRequestPadChar(requestedPath.back()))
    requestedPath.pop_back();
  while (!requestedPath.empty() && isRequestPadChar(requestedPath.front()))
    requestedPath.erase(requestedPath.begin());
  if (requestedPath.size() >= 2 && requestedPath.front() == L'"' &&
      requestedPath.back() == L'"') {
    requestedPath.erase(requestedPath.begin());
    requestedPath.pop_back();
  }

  if (requestedPath.empty()) {
    DeleteFileW(s_requestFile.c_str());
    return;
  }

  DWORD attributes = GetFileAttributesW(requestedPath.c_str());
  if (attributes == INVALID_FILE_ATTRIBUTES ||
      (attributes & FILE_ATTRIBUTE_DIRECTORY) ||
      !IsVideoFileName(requestedPath.c_str())) {
    Wh_Log(L"Context menu request ignored (missing or unsupported file): %s",
           requestedPath.c_str());
    DeleteFileW(s_requestFile.c_str());
    return;
  }

  // Consume the request. A second request written in the tiny window between
  // reading and deleting could be lost; with a 500 ms polling cadence that
  // race is effectively unreachable, and re-clicking the menu entry always
  // recovers.
  DeleteFileW(s_requestFile.c_str());

  Wh_Log(L"Context menu: setting wallpaper to %s", requestedPath.c_str());
  EnterCriticalSection(&g_pathLock);
  g_videoPath = requestedPath;
  g_webPage.clear();
  LeaveCriticalSection(&g_pathLock);
  Wh_SetStringValue(L"LastPickedVideoPath", requestedPath.c_str());
  g_videoTransitionPending = true;
  MarkWallpaperSourceChanged();
  ReloadWallpaperSource();
}

// ---------------------------------------------------------------------------
// Mod lifecycle
// ---------------------------------------------------------------------------

HANDLE g_thread = nullptr;
DWORD g_threadId = 0;
HANDLE g_messageQueueReadyEvent = nullptr;
HMODULE g_modInstance = nullptr;
bool g_mfStarted = false;
bool g_comInitialized = false;
void RegisterConfiguredHotkeys() {
  if (!g_wallpaperWnd || !IsWindow(g_wallpaperWnd))
    return;
  for (const auto &def : kHotkeyDefs)
    UnregisterHotKey(g_wallpaperWnd, def.id);
  for (const auto &def : kHotkeyDefs) {
    PCWSTR raw = Wh_GetStringSetting(def.settingName);
    std::wstring combo = raw ? raw : L"";
    if (raw)
      Wh_FreeStringSetting(raw);

    UINT mods = 0, vk = 0;
    HotkeyParseResult result = ParseHotkeyString(combo.c_str(), &mods, &vk);
    if (result == HotkeyDisabled)
      continue;
    if (result == HotkeyInvalid) {
      Wh_Log(L"Hotkey setting '%s' ('%s') is invalid -- use combinations "
             L"like Ctrl+Shift+G",
             def.settingName, combo.c_str());
      continue;
    }
    if (!RegisterHotKey(g_wallpaperWnd, def.id, mods | MOD_NOREPEAT, vk)) {
      Wh_Log(L"Hotkey '%s' (%s) is unavailable -- already in use by another "
             L"app",
             combo.c_str(), def.actionName);
    } else {
      Wh_Log(L"Registered hotkey '%s' for %s", combo.c_str(), def.actionName);
    }
  }
}

DWORD WINAPI WallpaperThreadProc(LPVOID) {
  MSG startupMsg;
  PeekMessageW(&startupMsg, nullptr, 0, 0, PM_NOREMOVE);
  SetEvent(g_messageQueueReadyEvent);

  HRESULT comHr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
  g_comInitialized = SUCCEEDED(comHr);
  if (!g_comInitialized) {
    Wh_Log(L"WallpaperThreadProc: CoInitializeEx failed, hr=0x%08lX",
           (unsigned long)comHr);
  }

  HRESULT mfHr = MFStartup(MF_VERSION, MFSTARTUP_FULL);
  g_mfStarted = SUCCEEDED(mfHr);
  if (!g_mfStarted) {
    Wh_Log(L"WallpaperThreadProc: MFStartup failed, hr=0x%08lX",
           (unsigned long)mfHr);
    if (g_comInitialized)
      CoUninitialize();
    return 1;
  }

  HWND progman = nullptr;
  for (;;) {
    if (WaitForSingleObject(g_shutdownEvent, 0) == WAIT_OBJECT_0)
      break;
    HWND shellWindow = GetShellWindow();
    if (shellWindow) {
      DWORD shellPid = 0;
      GetWindowThreadProcessId(shellWindow, &shellPid);
      if (shellPid != GetCurrentProcessId()) {
        Wh_Log(L"WallpaperThreadProc: this Explorer process does not own the desktop");
        progman = nullptr;
        break;
      }
    }
    progman = FindWindowW(L"Progman", nullptr);
    if (progman && shellWindow)
      break;
    progman = nullptr;
    if (WaitForSingleObject(g_shutdownEvent, 500) == WAIT_OBJECT_0)
      break;
  }
  if (!progman) {
    Wh_Log(L"WallpaperThreadProc: desktop is unavailable");
    MFShutdown();
    if (g_comInitialized)
      CoUninitialize();
    return 0;
  }

  HWND classicWorkerW = progman ? TryFindClassicWorkerWWithRetries(progman) : nullptr;
  if (WaitForSingleObject(g_shutdownEvent, 0) == WAIT_OBJECT_0) {
    MFShutdown();
    if (g_comInitialized)
      CoUninitialize();
    return 0;
  }
  g_topLevelMode = (classicWorkerW == nullptr);

  WNDCLASSW wc = {};
  wc.lpfnWndProc = WallpaperWndProc;
  wc.hInstance = g_modInstance;
  wc.lpszClassName = kWindowClassName;
  wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
  if (!RegisterClassW(&wc)) {
    Wh_Log(L"WallpaperThreadProc: failed to register window class, error=%lu",
           GetLastError());
    MFShutdown();
    if (g_comInitialized)
      CoUninitialize();
    return 1;
  }

  int x, y, width, height;
  HWND parentWnd = nullptr;
  DWORD style, exStyle;

  if (g_topLevelMode) {
    Wh_Log(
        L"WallpaperThreadProc: no classic sibling WorkerW -- using independent "
        L"top-level window pinned to the bottom of the Z order");
    RECT vr;
    GetVirtualScreenRect(vr);
    x = vr.left;
    y = vr.top;
    width = vr.right - vr.left;
    height = vr.bottom - vr.top;
    parentWnd = nullptr;
    style = WS_POPUP | WS_CLIPSIBLINGS;
    exStyle = WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT;
  } else {
    Wh_Log(
        L"WallpaperThreadProc: using classic child-of-WorkerW mode, host=0x%p",
        classicWorkerW);
    RECT hostClient = {};
    GetClientRect(classicWorkerW, &hostClient);
    x = 0;
    y = 0;
    width = hostClient.right - hostClient.left;
    height = hostClient.bottom - hostClient.top;
    if (width <= 0 || height <= 0) {
      width = GetSystemMetrics(SM_CXVIRTUALSCREEN);
      height = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    }
    parentWnd = classicWorkerW;
    style = WS_CHILD | WS_CLIPSIBLINGS | WS_DISABLED;
    exStyle = WS_EX_TRANSPARENT | WS_EX_NOACTIVATE;
  }

  g_wallpaperWnd = CreateWindowExW(
      exStyle, kWindowClassName, L"VideoWallpaperEngine", style, x, y, width,
      height, parentWnd, nullptr, g_modInstance, nullptr);

  if (!g_wallpaperWnd) {
    Wh_Log(L"WallpaperThreadProc: failed to create wallpaper window, error=%lu",
           GetLastError());
    UnregisterClassW(kWindowClassName, g_modInstance);
    MFShutdown();
    if (g_comInitialized)
      CoUninitialize();
    return 1;
  }

  if (g_topLevelMode) {
    SetWindowPos(g_wallpaperWnd, HWND_BOTTOM, x, y, width, height,
                 SWP_NOACTIVATE | SWP_HIDEWINDOW);
  } else {
    SetWindowPos(g_wallpaperWnd, nullptr, 0, 0, width, height,
                 SWP_NOZORDER | SWP_NOACTIVATE | SWP_HIDEWINDOW);
    SetWindowPos(g_wallpaperWnd, HWND_BOTTOM, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
  }
  SetTimer(g_wallpaperWnd, kZOrderTimerId, 1000, nullptr);

  if (!g_player.InitD3DAndSwapChain(g_wallpaperWnd, width, height) ||
      !g_player.InitMediaEngine(g_wallpaperWnd)) {
    Wh_Log(L"WallpaperThreadProc: video player init failed");
    if (g_wallpaperWnd && IsWindowVisible(g_wallpaperWnd)) {
      ShowWindow(g_wallpaperWnd, SW_HIDE);
    }
  }

  SetTimer(g_wallpaperWnd, kRenderTimerId, VideoPlayer::GetMonitorRefreshIntervalMs(), nullptr);
  SetTimer(g_wallpaperWnd, kOcclusionTimerId, g_occlusionIntervalMs.load(), nullptr);
  SetTimer(g_wallpaperWnd, kContextMenuRequestTimerId, 500, nullptr);
  WTSRegisterSessionNotification(g_wallpaperWnd, NOTIFY_FOR_THIS_SESSION);
  CheckBatteryState();

  if (!g_hWinEventHook) {
    g_hWinEventHook = SetWinEventHook(
        EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_MINIMIZEEND,
        nullptr, WinEventProc, 0, 0,
        WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
  }

  // Optional: start hidden (and paused) until the hide/show hotkey is used.
  if (!g_showOnStartup.load()) {
    g_wallpaperHidden = true;
    Wh_Log(L"ShowOnStartup disabled -- wallpaper starts hidden and paused");
  }

  RegisterConfiguredHotkeys();
  UpdateAutoCycleTimer();

  ReloadWallpaperSource();

  if (WaitForSingleObject(g_shutdownEvent, 0) == WAIT_OBJECT_0)
    PostQuitMessage(0);

  MSG msg;
  while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
    if (msg.message == kMsgReloadSource) {
      g_sourceRetryAttempts = 0;
      MarkWallpaperSourceChanged();
      ReloadWallpaperSource();
      continue;
    }
    if (msg.message == kMsgPlaylistRefresh) {
      MarkWallpaperSourceChanged();
      RefreshPlaylistFromSettings();
      continue;
    }
    if (msg.message == kMsgUpdateSettings) {
      RegisterConfiguredHotkeys();
      UpdateAutoCycleTimer();
      MarkWallpaperSourceChanged();
      HtmlApplyAudioSettings();
      // If the user turned icon-hiding off while HTML is playing, restore
      // the icons right away.
      if (!g_htmlHidesIcons.load() && g_desktopIconsHiddenByHtml)
        DesktopIconsSetHidden(false);
      if (g_wallpaperWnd) {
        SetTimer(g_wallpaperWnd, kOcclusionTimerId, g_occlusionIntervalMs.load(), nullptr);
      }
      if (g_player.engine.Get()) {
        g_player.engine->SetMuted(g_audioMuted.load() ? TRUE : FALSE);
        g_player.engine->SetVolume(static_cast<double>(g_audioVolume.load()) / 100.0);
      }
      g_player.UpdatePlaybackState();
      continue;
    }
    TranslateMessage(&msg);
    DispatchMessageW(&msg);
  }

  Wh_Log(L"WallpaperThreadProc: message loop exiting");

  DestroyVideoTransitionWindow();
  g_player.Shutdown();
  HtmlShutdown();

  if (g_wallpaperWnd) {
    if (g_hWinEventHook) {
      UnhookWinEvent(g_hWinEventHook);
      g_hWinEventHook = nullptr;
    }
    WTSUnRegisterSessionNotification(g_wallpaperWnd);
    for (const auto &def : kHotkeyDefs)
      UnregisterHotKey(g_wallpaperWnd, def.id);
    DestroyWindow(g_wallpaperWnd);
    g_wallpaperWnd = nullptr;
  }
  UnregisterClassW(kWindowClassName, g_modInstance);

  if (g_mfStarted)
    MFShutdown();
  if (g_comInitialized)
    CoUninitialize();

  return 0;
}

namespace FastWallpaperBackend {
BOOL Init();
void SettingsChanged();
void Shutdown();
} // namespace FastWallpaperBackend

BOOL Wh_ModInit() {
  Wh_Log(L"Init");
  if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<LPCWSTR>(&Wh_ModInit),
                           &g_modInstance)) {
    return FALSE;
  }
  InitializeCriticalSection(&g_pathLock);
  LoadSettings(nullptr, nullptr);

  g_shutdownEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
  g_messageQueueReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
  if (!g_shutdownEvent || !g_messageQueueReadyEvent) {
    if (g_shutdownEvent) CloseHandle(g_shutdownEvent);
    if (g_messageQueueReadyEvent) CloseHandle(g_messageQueueReadyEvent);
    DeleteCriticalSection(&g_pathLock);
    return FALSE;
  }
  g_thread =
      CreateThread(nullptr, 0, WallpaperThreadProc, nullptr, 0, &g_threadId);
  if (!g_thread) {
    Wh_Log(L"Failed to create wallpaper thread, error=%lu", GetLastError());
    CloseHandle(g_shutdownEvent);
    CloseHandle(g_messageQueueReadyEvent);
    DeleteCriticalSection(&g_pathLock);
    return FALSE;
  }

  // Only after the thread exists, so Wh_ModUninit always gets a chance to
  // remove the context menu entries if registration below succeeds.
  UpdateContextMenuRegistration();
  return TRUE;
}

void Wh_ModUninit() {
  Wh_Log(L"Uninit");
  SetEvent(g_shutdownEvent);
  if (g_thread) {
    WaitForSingleObject(g_messageQueueReadyEvent, INFINITE);
    PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
    WaitForSingleObject(g_thread, INFINITE);
    CloseHandle(g_thread);
    g_thread = nullptr;
  }

  // Keep WebView2Loader.dll loaded for the lifetime of Explorer. WebView2
  // creation is asynchronous, and unloading the loader while a completion
  // callback is still outstanding is not safe.

  Swp::Shutdown();
  FastWallpaperBackend::Shutdown();

  // Context menu entries belong to this mod load only: remove them again so
  // there is always a live consumer behind the menu item.
  UnregisterContextMenuEntries();
  g_contextMenuRegistered = false;
  g_contextMenuEnabled = false;

  // Safety net: if the wallpaper thread exited abnormally (without running
  // HtmlShutdown), make sure desktop icons hidden for an HTML wallpaper are
  // restored. No-op otherwise.
  DesktopIconsSetHidden(false);

  CloseHandle(g_messageQueueReadyEvent);
  CloseHandle(g_shutdownEvent);
  DeleteCriticalSection(&g_pathLock);
}

void Wh_ModSettingsChanged() {
  const bool wasModern = g_modernPicker.load();
  Wh_Log(L"SettingsChanged");
  std::wstring oldDir;
  std::wstring oldPage;
  std::wstring oldPath = LoadSettings(&oldDir, &oldPage);
  if (wasModern && !g_modernPicker.load()) {
    FastWallpaperBackend::CloseModernPicker();
  } else if (!wasModern && g_modernPicker.load()) {
    FastWallpaperBackend::StartModernUi();
  }
  if (wasModern || g_modernPicker.load()) {
    FastWallpaperBackend::SettingsChanged();
  }
  std::wstring newPath = GetVideoPathSetting();
  std::wstring newDir = GetWallpaperDirSetting();
  std::wstring newPage = GetWebPageSetting();
  if (g_threadId) {
    bool pathChanged = newPath != oldPath;
    bool dirChanged = newDir != oldDir;
    bool pageChanged = newPage != oldPage;
    if (pathChanged || pageChanged) {
      if (pathChanged && !newPath.empty() && !IsHtmlSource(newPath))
        g_videoTransitionPending = true;
      PostThreadMessageW(g_threadId, kMsgReloadSource, 0, 0);
    }
    if (dirChanged)
      PostThreadMessageW(g_threadId, kMsgPlaylistRefresh, 0, 0);
    if (!pathChanged && !dirChanged && !pageChanged)
      PostThreadMessageW(g_threadId, kMsgUpdateSettings, 0, 0);
  }

  // Pick up enableContextMenu toggles immediately (registers or removes the
  // Explorer 'Set as wallpaper' entries).
  UpdateContextMenuRegistration();
  Swp::SettingsChanged();
}

// ============================================================================
// Embedded image-wallpaper backend (adapted from the supplied Fast Wallpaper
// Switcher source). It is namespaced so both backends can coexist in one mod.
// ============================================================================
namespace FastWallpaperBackend {
// CHANGE THIS URL to customize the recommendation shown in the image picker.
constexpr PCWSTR kFastLibraryUrl = L"https://github.com/rocksdanister/lively/wiki/Wallpapers";
using Microsoft::WRL::ComPtr;
// ---------------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------------

// The Modern picker lists videos only (no pictures / HTML).
constexpr PCWSTR kWallpaperTypes[] = {L".mp4", L".m4v", L".mov",
                                      L".wmv", L".webm", L".avi", L".mkv"};
constexpr size_t kWallpaperMax = 1000;

constexpr UINT WM_APP_RELOAD = WM_APP + 1;
constexpr UINT WM_APP_PICKFOLDER = WM_APP + 2;
constexpr UINT WM_APP_THUMB = WM_APP + 3;
constexpr UINT WM_APP_PICKSUBJECT = WM_APP + 4;
// Message of the Desktop Clock Widget mod (same explorer.exe process): "the
// wallpaper was just changed, switch your layout now". Ignored if that mod
// isn't loaded.
constexpr UINT kClockWallpaperNow = WM_APP + 2;
constexpr UINT WM_APP_STEPDONE = WM_APP + 5;
constexpr UINT WM_APP_OPENPICKER = WM_APP + 6;

// Windows showing a new wallpaper: looked at this often, for this long at
// most; without a look, the transition's window goes after a moment.
constexpr DWORD kWallpaperSampleMs = 25;
constexpr double kWallpaperShownSeconds = 1.5;
constexpr DWORD kWallpaperShownFallbackMs = 250;
// How long the finished picture stays over the desktop while Windows brings
// the new wallpaper in underneath (it is visible to recordings too).
// Minimum time the finished picture stays over the desktop while Windows
// brings the new wallpaper in underneath. The audio visualizer (a child of the
// desktop) can only show once the picture is gone, so keep this short.
// How long the finished picture still covers the clock widget after the
// animation ends (the clock then shows above the still picture).
constexpr double kWidgetRevealDelaySeconds = 0.20;
// How long the finished picture stays over the desktop. The audio visualizer
// can only show once it is gone, so this is also the visualizer's delay.
// Keep it at least as long as the clock delay above.
constexpr double kWallpaperHoldSeconds = 0.80;
// Extra hold per MB of the new picture file (big pictures decode slower).
constexpr double kWallpaperHoldPerMB = 0.04;
// The hold never goes beyond this.
constexpr double kWallpaperHoldMaxSeconds = 2.0;

enum class Transition { Fade, Circle, Slide, Zoom, Ink, Slash, Whip, Glitch, Warp, Burn, Freeze, Dust, Count };
constexpr PCWSTR kTransitionNames[] = {L"Fade", L"Circle", L"Slide", L"Zoom",
                                       L"Ink",  L"Slash",  L"Whip",  L"Glitch",
                                       L"Warp", L"Burn", L"Freeze", L"Dust"};
// Transitions that use the remembered subject cutout (U / Del in the picker).
inline bool UsesSubject(int t) {
    return t == (int)Transition::Ink || t == (int)Transition::Dust;
}

enum class PickerStyle { Strip, Fan, Slant, Cards, Coverflow, Deck, Flow, Liquid, Hex, Spiral, Fisheye, Tunnel, Count };
constexpr PCWSTR kPickerStyleNames[] = {L"Strip", L"Fan",  L"Slant",
                                        L"Cards", L"Coverflow", L"Deck", L"Flow", L"Liquid",
                                        L"Hex", L"Spiral", L"Fisheye",
                                        L"Tunnel"};
// The styles that fill the whole screen (H cycles these, S the others).
constexpr bool IsFullStyle(int style) {
    return style >= (int)PickerStyle::Hex && style < (int)PickerStyle::Count;
}

std::atomic<bool> g_unloading{false};
std::atomic<int> g_threads{0};  // every worker thread of the mod
std::atomic<int> g_busy{0};     // transitions running
std::atomic<unsigned> g_carouselGeneration{0};
// Ink look (percent), read by the transition threads.
std::atomic<int> g_inkLine{60};
std::atomic<int> g_inkGlow{50};
std::atomic<int> g_inkRibbon{70};
std::atomic<int> g_whipLight{0};  // Whip backdrop: 0 dark, 1 beige
std::atomic<int> g_whipSpin{2};   // Whip spin, in half turns

HANDLE g_mutex = nullptr;
HANDLE g_thread = nullptr;
HANDLE g_stop = nullptr;
HANDLE g_events[4] = {};  // picker, next, prev, random
volatile HWND g_hwnd = nullptr;
std::atomic<bool> g_openPickerPending{false};
std::wstring g_lastPath;
std::wstring g_pendingWallpaper;  // (main thread only) waits for the subject dialog
// A next / previous / random pressed while a transition was still running
// (main thread only): it runs when the transition ends instead of being lost.
bool g_stepPending = false;
int g_pendingStep = 0;
// Hotkeys registered right now (main thread only), and the retries left for
// the ones that weren't (the system may not be ready at startup).
bool g_hotkeyOk[4] = {};
int g_hotkeyRetries = 0;
constexpr UINT_PTR kHotkeyRetryTimer = 1;

struct Config {
    std::wstring folder;
    int transition = 1;
    int pickerStyle = 0;  // 0 strip, 1 fan
    int durationMs = 700;
    int inkMs = 2400;
    int inkDropsMs = 1800;
    int slashMs = 1200;
    int whipMs = 1500;
    int glitchMs = 1100;
    int warpMs = 1300;
    int burnMs = 2200;
    int freezeMs = 2400;
    int dustMs = 2600;
    int monitors = 0;  // 0 cursor, 1 primary, 2 all
    bool ambient = true;
    std::wstring hotkeys[4];
};
Config g_cfg;  // (main thread only)

// Actions: the events' order, and the hotkeys' ids (+ 1).
enum Action { ActionPicker = 0, ActionNext = 1, ActionPrev = 2, ActionRandom = 3 };

// ---------------------------------------------------------------------------
// Small helpers
// ---------------------------------------------------------------------------

double NowSeconds() {
    static const LARGE_INTEGER freq = [] {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        return f;
    }();
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart / (double)freq.QuadPart;
}

void WaitForFrame() {
    if (FAILED(DwmFlush())) {
        Sleep(8);
    }
}

std::wstring GetSettingString(PCWSTR name) {
    PCWSTR value = Wh_GetStringSetting(name);
    std::wstring result = value ? value : L"";
    Wh_FreeStringSetting(value);
    return result;
}

std::wstring GetStoredString(PCWSTR key) {
    wchar_t buffer[MAX_PATH * 2];
    buffer[0] = 0;
    Wh_GetStringValue(key, buffer, ARRAYSIZE(buffer));
    return buffer;
}

// ---------------------------------------------------------------------------
// Hotkeys: "Ctrl+Alt+Shift+Right"
// ---------------------------------------------------------------------------

bool ParseHotkey(const std::wstring& text, UINT* mods, UINT* vk) {
    *mods = 0;
    *vk = 0;
    size_t start = 0;
    while (start <= text.size()) {
        size_t end = text.find(L'+', start);
        if (end == std::wstring::npos) {
            end = text.size();
        }
        std::wstring token = text.substr(start, end - start);
        start = end + 1;
        // trim + lower
        while (!token.empty() && iswspace(token.front())) token.erase(0, 1);
        while (!token.empty() && iswspace(token.back())) token.pop_back();
        for (auto& ch : token) ch = (wchar_t)towlower(ch);
        if (token.empty()) {
            continue;
        }
        if (token == L"ctrl" || token == L"control") {
            *mods |= MOD_CONTROL;
        } else if (token == L"alt") {
            *mods |= MOD_ALT;
        } else if (token == L"shift") {
            *mods |= MOD_SHIFT;
        } else if (token == L"win" || token == L"windows" ||
                   token == L"super") {
            *mods |= MOD_WIN;
        } else if (token.size() == 1 &&
                   ((token[0] >= L'a' && token[0] <= L'z') ||
                    (token[0] >= L'0' && token[0] <= L'9'))) {
            *vk = (UINT)towupper(token[0]);
        } else if (token[0] == L'f' && token.size() >= 2 &&
                   iswdigit(token[1])) {
            int n = _wtoi(token.c_str() + 1);
            if (n >= 1 && n <= 24) {
                *vk = VK_F1 + n - 1;
            }
        } else if (token == L"left") {
            *vk = VK_LEFT;
        } else if (token == L"right") {
            *vk = VK_RIGHT;
        } else if (token == L"up") {
            *vk = VK_UP;
        } else if (token == L"down") {
            *vk = VK_DOWN;
        } else if (token == L"space") {
            *vk = VK_SPACE;
        } else if (token == L"enter" || token == L"return") {
            *vk = VK_RETURN;
        } else if (token == L"tab") {
            *vk = VK_TAB;
        } else if (token == L"home") {
            *vk = VK_HOME;
        } else if (token == L"end") {
            *vk = VK_END;
        } else if (token == L"pageup") {
            *vk = VK_PRIOR;
        } else if (token == L"pagedown") {
            *vk = VK_NEXT;
        } else if (token == L"insert") {
            *vk = VK_INSERT;
        } else if (token == L"delete") {
            *vk = VK_DELETE;
        }
    }
    return *vk != 0;
}

// Registers the hotkeys that aren't registered yet. Returns how many failed.
int TryRegisterHotkeys(bool log) {
    int failed = 0;
    for (int i = 0; i < 4; i++) {
        UINT mods, vk;
        if (g_hotkeyOk[i] || g_cfg.hotkeys[i].empty() ||
            !ParseHotkey(g_cfg.hotkeys[i], &mods, &vk)) {
            continue;
        }
        if (RegisterHotKey(g_hwnd, i + 1, mods | MOD_NOREPEAT, vk)) {
            g_hotkeyOk[i] = true;
        } else {
            failed++;
            if (log) {
                Wh_Log(L"Could not register hotkey \"%s\" (already used by "
                       L"another program?)",
                       g_cfg.hotkeys[i].c_str());
            }
        }
    }
    return failed;
}

void RegisterHotkeys() {
    KillTimer(g_hwnd, kHotkeyRetryTimer);
    for (int i = 0; i < 4; i++) {
        UnregisterHotKey(g_hwnd, i + 1);
        g_hotkeyOk[i] = false;
    }
    if (TryRegisterHotkeys(true) > 0) {
        // Try again every 3 s for a minute (e.g. the system wasn't ready).
        g_hotkeyRetries = 20;
        SetTimer(g_hwnd, kHotkeyRetryTimer, 3000, nullptr);
    }
}

// ---------------------------------------------------------------------------
// Config
// ---------------------------------------------------------------------------

void LoadConfig() {
    g_cfg.folder = GetStoredString(L"pickedFolder");
    // The Modern picker only lists videos; its source folder is always the
    // live wallpaper directory (set in OpenModernPicker). The image transition,
    // duration and picker style options were removed, so fixed defaults apply.
    g_cfg.transition = 1;
    g_cfg.pickerStyle = 0;
    g_cfg.durationMs = 700;
    g_cfg.inkMs = std::clamp(Wh_GetIntSetting(L"inkDuration"), 300, 10000);
    g_cfg.inkDropsMs =
        std::clamp(Wh_GetIntSetting(L"inkDropsDuration"), 300, 10000);
    g_cfg.slashMs = std::clamp(Wh_GetIntSetting(L"slashDuration"), 300, 10000);
    g_cfg.whipMs = std::clamp(Wh_GetIntSetting(L"whipDuration"), 300, 10000);
    g_cfg.glitchMs = std::clamp(Wh_GetIntSetting(L"glitchDuration"), 300, 10000);
    g_cfg.warpMs = std::clamp(Wh_GetIntSetting(L"warpDuration"), 300, 10000);
    g_cfg.burnMs = std::clamp(Wh_GetIntSetting(L"burnDuration"), 300, 10000);
    g_cfg.freezeMs = std::clamp(Wh_GetIntSetting(L"freezeDuration"), 300, 10000);
    g_cfg.dustMs = std::clamp(Wh_GetIntSetting(L"dustDuration"), 300, 10000);
    g_whipLight = GetSettingString(L"whipBackdrop") == L"beige" ? 1 : 0;
    g_whipSpin = std::clamp(
        (_wtoi(GetSettingString(L"whipSpin").c_str()) + 90) / 180, 1, 8);
    g_inkLine = std::clamp(Wh_GetIntSetting(L"inkLineWidth"), 10, 300);
    g_inkGlow = std::clamp(Wh_GetIntSetting(L"inkGlow"), 0, 300);
    g_inkRibbon = std::clamp(Wh_GetIntSetting(L"inkRibbonWidth"), 20, 300);
    g_cfg.monitors = 0;
    g_cfg.ambient = false;  // no blurred wallpaper glow behind full-screen styles
    // The Modern picker shares the live wallpaper engine's hotkeys (open picker
    // / next / previous / random) and does not register a second set of its own.
}

// ---------------------------------------------------------------------------
// The pictures in a folder, sorted as Explorer sorts them
// ---------------------------------------------------------------------------

std::vector<std::wstring> ListWallpapersUncached(const std::wstring& folder);

// (main thread only) The last list, reused while the folder is unchanged (its
// last-write time moves when pictures are added, removed or renamed).
std::wstring g_listFolder;
FILETIME g_listStamp{};
std::vector<std::wstring> g_listCache;
bool g_listValid = false;

std::vector<std::wstring> ListWallpapers(const std::wstring& folder) {
    WIN32_FILE_ATTRIBUTE_DATA attr{};
    const bool known =
        !folder.empty() &&
        GetFileAttributesEx(folder.c_str(), GetFileExInfoStandard, &attr);
    if (known && g_listValid &&
        _wcsicmp(g_listFolder.c_str(), folder.c_str()) == 0 &&
        CompareFileTime(&g_listStamp, &attr.ftLastWriteTime) == 0) {
        return g_listCache;
    }
    std::vector<std::wstring> paths = ListWallpapersUncached(folder);
    g_listValid = known;
    if (known) {
        g_listFolder = folder;
        g_listStamp = attr.ftLastWriteTime;
        g_listCache = paths;
    }
    return paths;
}

std::vector<std::wstring> ListWallpapersUncached(const std::wstring& folder) {
    std::vector<std::wstring> paths;
    if (folder.empty()) {
        return paths;
    }
    const std::wstring base =
        folder.back() == L'\\' ? folder : folder + L"\\";
    WIN32_FIND_DATA data;
    HANDLE find = FindFirstFileEx((base + L"*").c_str(), FindExInfoBasic,
                                  &data, FindExSearchNameMatch, nullptr,
                                  FIND_FIRST_EX_LARGE_FETCH);
    if (find == INVALID_HANDLE_VALUE) {
        return paths;
    }
    do {
        if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            continue;
        }
        PCWSTR extension = PathFindExtension(data.cFileName);
        for (PCWSTR type : kWallpaperTypes) {
            if (_wcsicmp(extension, type) == 0) {
                paths.push_back(base + data.cFileName);
                break;
            }
        }
    } while (paths.size() < kWallpaperMax && FindNextFile(find, &data));
    FindClose(find);
    std::sort(paths.begin(), paths.end(),
              [](const std::wstring& a, const std::wstring& b) {
                  return StrCmpLogicalW(a.c_str(), b.c_str()) < 0;
              });
    return paths;
}

// ---------------------------------------------------------------------------
// Windows' wallpaper of a monitor
// ---------------------------------------------------------------------------

bool MonitorIdFor(IDesktopWallpaper* wallpaper,
                  const RECT& monitor,
                  std::wstring* id) {
    UINT count = 0;
    wallpaper->GetMonitorDevicePathCount(&count);
    for (UINT i = 0; i < count; i++) {
        PWSTR path = nullptr;
        RECT rect{};
        if (SUCCEEDED(wallpaper->GetMonitorDevicePathAt(i, &path)) && path) {
            if (SUCCEEDED(wallpaper->GetMonitorRECT(path, &rect)) &&
                EqualRect(&rect, &monitor)) {
                *id = path;
                CoTaskMemFree(path);
                return true;
            }
            CoTaskMemFree(path);
        }
    }
    return false;
}

void SetMonitorWallpaper(const RECT& monitor, PCWSTR path) {
    ComPtr<IDesktopWallpaper> wallpaper;
    if (FAILED(CoCreateInstance(CLSID_DesktopWallpaper, nullptr, CLSCTX_ALL,
                                IID_PPV_ARGS(wallpaper.GetAddressOf())))) {
        return;
    }
    std::wstring id;
    if (MonitorIdFor(wallpaper.Get(), monitor, &id)) {
        wallpaper->SetWallpaper(id.c_str(), path);
        return;
    }
    // (Not matched: with a single monitor it's that one; otherwise the
    // others' wallpapers stay as they are.)
    UINT count = 0;
    wallpaper->GetMonitorDevicePathCount(&count);
    if (count == 1) {
        wallpaper->SetWallpaper(nullptr, path);
    }
}

std::wstring CurrentWallpaperPath(const RECT& monitor) {
    std::wstring result;
    ComPtr<IDesktopWallpaper> wallpaper;
    if (FAILED(CoCreateInstance(CLSID_DesktopWallpaper, nullptr, CLSCTX_ALL,
                                IID_PPV_ARGS(wallpaper.GetAddressOf())))) {
        return result;
    }
    std::wstring id;
    const bool found = MonitorIdFor(wallpaper.Get(), monitor, &id);
    PWSTR path = nullptr;
    if (SUCCEEDED(wallpaper->GetWallpaper(found ? id.c_str() : nullptr,
                                          &path)) &&
        path) {
        result = path;
        CoTaskMemFree(path);
    }
    return result;
}

// ---------------------------------------------------------------------------
// The picture as Windows will show it on a monitor of `size`
// ---------------------------------------------------------------------------

// What part of the scaled picture is shown (and so how big it is on the
// monitor): cut to the monitor if bigger, whole if smaller.
WICRect WallpaperCut(UINT scaledWidth, UINT scaledHeight, SIZE size) {
    const UINT w = std::min<UINT>(scaledWidth, (UINT)size.cx);
    const UINT h = std::min<UINT>(scaledHeight, (UINT)size.cy);
    WICRect rect;
    rect.X = (INT)((scaledWidth - w) / 2);
    rect.Y = (INT)((scaledHeight - h) / 2);
    rect.Width = (INT)w;
    rect.Height = (INT)h;
    return rect;
}

// The picture as Windows will show it on a monitor of `size`, by its
// wallpaper position: cut to fill it ("Fill"; "Span" too), whole inside it
// ("Fit"), stretched, or at its own size in the middle ("Center", "Tile");
// turned as the photo says (its EXIF orientation). `place` gets where it
// goes on the monitor.
ComPtr<IWICBitmapSource> LoadWallpaperPicture(
    IWICImagingFactory* wic,
    PCWSTR path,
    SIZE size,
    DESKTOP_WALLPAPER_POSITION position,
    D2D1_RECT_F* place) {
    ComPtr<IWICBitmapDecoder> decoder;
    ComPtr<IWICBitmapFrameDecode> frame;
    if (FAILED(wic->CreateDecoderFromFilename(path, nullptr, GENERIC_READ,
                                              WICDecodeMetadataCacheOnDemand,
                                              decoder.GetAddressOf())) ||
        FAILED(decoder->GetFrame(0, frame.GetAddressOf()))) {
        return nullptr;
    }
    ComPtr<IWICBitmapSource> source;
    frame.As(&source);
    // Turned as the camera says (JPEG's EXIF orientation).
    ComPtr<IWICMetadataQueryReader> metadata;
    PROPVARIANT value;
    PropVariantInit(&value);
    if (SUCCEEDED(frame->GetMetadataQueryReader(metadata.GetAddressOf())) &&
        SUCCEEDED(metadata->GetMetadataByName(L"/app1/ifd/{ushort=274}",
                                              &value)) &&
        value.vt == VT_UI2) {
        const WICBitmapTransformOptions turn =
            value.uiVal == 3   ? WICBitmapTransformRotate180
            : value.uiVal == 6 ? WICBitmapTransformRotate90
            : value.uiVal == 8 ? WICBitmapTransformRotate270
                               : WICBitmapTransformRotate0;
        ComPtr<IWICBitmapFlipRotator> rotator;
        if (turn != WICBitmapTransformRotate0 &&
            SUCCEEDED(wic->CreateBitmapFlipRotator(rotator.GetAddressOf())) &&
            SUCCEEDED(rotator->Initialize(source.Get(), turn))) {
            ComPtr<IWICBitmapSource> rotated;
            rotator.As(&rotated);
            source = rotated;
        }
    }
    PropVariantClear(&value);
    UINT width = 0, height = 0;
    if (!source || FAILED(source->GetSize(&width, &height)) || !width ||
        !height) {
        return nullptr;
    }
    const double fill = std::max((double)size.cx / width,
                                 (double)size.cy / height);
    const double fit = std::min((double)size.cx / width,
                                (double)size.cy / height);
    UINT scaledWidth = width, scaledHeight = height;
    switch (position) {
        case DWPOS_FIT:
            scaledWidth = std::max<UINT>(1, (UINT)std::lround(width * fit));
            scaledHeight = std::max<UINT>(1, (UINT)std::lround(height * fit));
            break;
        case DWPOS_STRETCH:
            scaledWidth = size.cx;
            scaledHeight = size.cy;
            break;
        case DWPOS_CENTER:
        case DWPOS_TILE:
            break;
        default:
            scaledWidth =
                std::max<UINT>(size.cx, (UINT)std::ceil(width * fill));
            scaledHeight =
                std::max<UINT>(size.cy, (UINT)std::ceil(height * fill));
            break;
    }
    const WICRect crop = WallpaperCut(scaledWidth, scaledHeight, size);
    const UINT shownWidth = crop.Width;
    const UINT shownHeight = crop.Height;
    ComPtr<IWICBitmapScaler> scaler;
    ComPtr<IWICBitmapClipper> clipper;
    ComPtr<IWICFormatConverter> converter;
    if (FAILED(wic->CreateBitmapScaler(scaler.GetAddressOf())) ||
        FAILED(scaler->Initialize(source.Get(), scaledWidth, scaledHeight,
                                  WICBitmapInterpolationModeFant)) ||
        FAILED(wic->CreateBitmapClipper(clipper.GetAddressOf())) ||
        FAILED(clipper->Initialize(scaler.Get(), &crop)) ||
        FAILED(wic->CreateFormatConverter(converter.GetAddressOf())) ||
        FAILED(converter->Initialize(clipper.Get(),
                                     GUID_WICPixelFormat32bppPBGRA,
                                     WICBitmapDitherTypeNone, nullptr, 0,
                                     WICBitmapPaletteTypeMedianCut))) {
        return nullptr;
    }
    const float left = (size.cx - (float)shownWidth) / 2;
    const float top = (size.cy - (float)shownHeight) / 2;
    *place = {left, top, left + shownWidth, top + shownHeight};
    ComPtr<IWICBitmapSource> result;
    converter.As(&result);
    return result;
}

// ---------------------------------------------------------------------------
// A layered window's canvas: a Direct2D DC render target on a DIB section
// ---------------------------------------------------------------------------

struct LayeredCanvas {
    ComPtr<ID2D1DCRenderTarget> target;
    HDC dc = nullptr;
    HBITMAP dib = nullptr;
    HGDIOBJ oldBitmap = nullptr;
    SIZE size{};

    bool Create(ID2D1Factory* factory) {
        const D2D1_RENDER_TARGET_PROPERTIES props =
            D2D1::RenderTargetProperties(
                D2D1_RENDER_TARGET_TYPE_DEFAULT,
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                  D2D1_ALPHA_MODE_PREMULTIPLIED),
                0, 0, D2D1_RENDER_TARGET_USAGE_GDI_COMPATIBLE);
        if (FAILED(factory->CreateDCRenderTarget(&props,
                                                 target.GetAddressOf()))) {
            return false;
        }
        HDC screen = GetDC(nullptr);
        dc = CreateCompatibleDC(screen);
        ReleaseDC(nullptr, screen);
        return dc != nullptr;
    }

    bool Begin(SIZE wanted) {
        if (!dc || !target) {
            return false;
        }
        if (!dib || wanted.cx != size.cx || wanted.cy != size.cy) {
            if (dib) {
                SelectObject(dc, oldBitmap);
                DeleteObject(dib);
                dib = nullptr;
            }
            BITMAPINFO info{};
            info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            info.bmiHeader.biWidth = wanted.cx;
            info.bmiHeader.biHeight = -wanted.cy;
            info.bmiHeader.biPlanes = 1;
            info.bmiHeader.biBitCount = 32;
            info.bmiHeader.biCompression = BI_RGB;
            void* bits = nullptr;
            dib = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, nullptr,
                                   0);
            if (!dib) {
                return false;
            }
            oldBitmap = SelectObject(dc, dib);
            size = wanted;
        }
        const RECT rect{0, 0, wanted.cx, wanted.cy};
        if (FAILED(target->BindDC(dc, &rect))) {
            return false;
        }
        target->BeginDraw();
        target->Clear(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f));
        return true;
    }

    // Ends the drawing without showing it.
    void Finish() { target->EndDraw(); }

    // Ends the drawing and shows it as the window's picture.
    void End(HWND window, POINT position, BYTE alpha) {
        target->EndDraw();
        SIZE sz = size;
        POINT source{0, 0};
        BLENDFUNCTION blend{AC_SRC_OVER, 0, alpha, AC_SRC_ALPHA};
        UpdateLayeredWindow(window, nullptr, &position, &sz, dc, &source, 0,
                            &blend, ULW_ALPHA);
    }

    void Destroy() {
        target.Reset();
        if (dib) {
            SelectObject(dc, oldBitmap);
            DeleteObject(dib);
            dib = nullptr;
        }
        if (dc) {
            DeleteDC(dc);
            dc = nullptr;
        }
    }
};

// ---------------------------------------------------------------------------
// Looking at the screen, to know when Windows shows the new wallpaper
// ---------------------------------------------------------------------------

// What's on the monitor's screen, shrunk to a few pixels (a window excluded
// from captures isn't in it): to see when Windows shows a new wallpaper.
constexpr int kScreenSampleWidth = 48;
constexpr int kScreenSampleHeight = 27;

std::vector<DWORD> SampleScreen(const RECT& monitor) {
    std::vector<DWORD> pixels;
    HDC screen = GetDC(nullptr);
    HDC dc = screen ? CreateCompatibleDC(screen) : nullptr;
    BITMAPINFO info{};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), kScreenSampleWidth,
                      -kScreenSampleHeight, 1, 32, BI_RGB};
    void* bits = nullptr;
    HBITMAP bitmap = dc ? CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits,
                                           nullptr, 0)
                        : nullptr;
    if (bitmap) {
        HGDIOBJ old = SelectObject(dc, bitmap);
        SetStretchBltMode(dc, HALFTONE);
        if (StretchBlt(dc, 0, 0, kScreenSampleWidth, kScreenSampleHeight,
                       screen, monitor.left, monitor.top,
                       monitor.right - monitor.left,
                       monitor.bottom - monitor.top, SRCCOPY)) {
            GdiFlush();
            pixels.assign((const DWORD*)bits,
                          (const DWORD*)bits +
                              kScreenSampleWidth * kScreenSampleHeight);
        }
        SelectObject(dc, old);
        DeleteObject(bitmap);
    }
    if (dc) {
        DeleteDC(dc);
    }
    if (screen) {
        ReleaseDC(nullptr, screen);
    }
    return pixels;
}

// Whether two pixels differ by more than `threshold` in a color.
bool PixelDiffers(DWORD a, DWORD b, int threshold) {
    for (int shift : {0, 8, 16}) {
        if (std::abs((int)((a >> shift) & 0xFF) - (int)((b >> shift) & 0xFF)) >
            threshold) {
            return true;
        }
    }
    return false;
}

// How many of two samples' pixels differ by more than `threshold` in a
// color.
int SampleChanges(const std::vector<DWORD>& a,
                  const std::vector<DWORD>& b,
                  int threshold) {
    int changes = 0;
    for (size_t i = 0; i < a.size() && i < b.size(); i++) {
        changes += PixelDiffers(a[i], b[i], threshold);
    }
    return changes;
}

// Whether the screen (`now`) shows the new picture as the transition's
// window showed it (`wanted`), at the pixels where it differs from the old
// wallpaper (`places`): all of them but a few (a video or a moving window
// there). In between, Windows is still bringing it in (its own fade and
// zoom).
bool SampleShows(const std::vector<DWORD>& now,
                 const std::vector<DWORD>& wanted,
                 const std::vector<size_t>& places) {
    size_t off = 0;
    for (size_t i : places) {
        if (i >= now.size() || i >= wanted.size() ||
            PixelDiffers(now[i], wanted[i], 40)) {
            off++;
        }
    }
    return off * 10 <= places.size();
}

// ---------------------------------------------------------------------------
// The ink transition. With a subject (a cut-out PNG): a thin glowing pencil
// outline of it, a thick marker stroke along the outline (the new picture),
// then the new picture bleeds inward and outward with a ragged edge. Without
// one: ink drops pop up, swell with rough edges and merge.
//
// Every pixel gets a "reveal time" (0..kInkT) once, up front. A frame then
// only touches the pixels whose time is near "now" (they are bucketed by
// time), so even big monitors stay smooth.
// ---------------------------------------------------------------------------

constexpr int kInkT = 1023;      // reveal times go 0..kInkT
constexpr int kInkFeather = 3;   // soft edge of the reveal, in those units
// Subject mode only:
constexpr int kInkWetTrail = 48;           // how long fresh ink stays darker behind the front
constexpr float kInkSubjectDone = 0.64f;   // the subject is fully filled in by this share of the time
constexpr float kInkOutsideStart = 0.46f;  // the background starts flooding here (a beat after the subject)
constexpr int kDx8[8] = {-1, -1, 0, 1, 1, 1, 0, -1};  // clockwise from West
constexpr int kDy8[8] = {0, -1, -1, -1, 0, 1, 1, 1};

struct InkLine {
    std::vector<D2D1_POINT_2F> pts;  // the outline, smoothed
};

float InkHash(int x, int y, unsigned seed) {
    unsigned h = (unsigned)x * 374761393u + (unsigned)y * 668265263u +
                 seed * 2246822519u;
    h = (h ^ (h >> 13)) * 1274126177u;
    h ^= h >> 16;
    return (float)(h & 0xFFFFFF) / 16777215.0f;
}

float InkValueNoise(float x, float y, unsigned seed) {
    const int xi = (int)std::floor(x);
    const int yi = (int)std::floor(y);
    const float fx = x - xi;
    const float fy = y - yi;
    const float sx = fx * fx * (3 - 2 * fx);
    const float sy = fy * fy * (3 - 2 * fy);
    const float a = InkHash(xi, yi, seed);
    const float b = InkHash(xi + 1, yi, seed);
    const float c = InkHash(xi, yi + 1, seed);
    const float d = InkHash(xi + 1, yi + 1, seed);
    const float top = a + (b - a) * sx;
    const float bottom = c + (d - c) * sx;
    return top + (bottom - top) * sy;
}

// Folds a coordinate back and forth inside 0..limit (a noise that never runs
// out, without a seam).
float InkMirror(float v, float limit) {
    float t = std::fmod(v, 2 * limit);
    if (t < 0) {
        t += 2 * limit;
    }
    return t < limit ? t : 2 * limit - t;
}

// A smooth, many-scale noise (-1..1) kept on a coarse grid (4 px a cell).
struct InkNoise {
    static constexpr int kCell = 4;
    int gw = 0, gh = 0;
    std::vector<float> grid;

    void Build(SIZE size, unsigned seed) {
        gw = size.cx / kCell + 2;
        gh = size.cy / kCell + 2;
        grid.assign((size_t)gw * gh, 0.0f);
        float lo = 1e9f, hi = -1e9f;
        for (int gy = 0; gy < gh; gy++) {
            for (int gx = 0; gx < gw; gx++) {
                const float px = (float)(gx * kCell);
                const float py = (float)(gy * kCell);
                float sum = 0, norm = 0, amp = 0.5f, scale = 1.0f / 120.0f;
                for (int o = 0; o < 4; o++) {
                    sum += amp * InkValueNoise(px * scale + o * 17.3f,
                                               py * scale + o * 9.1f,
                                               seed + o * 101u);
                    norm += amp;
                    amp *= 0.55f;
                    scale *= 2.5f;
                }
                const float v = sum / norm;
                grid[(size_t)gy * gw + gx] = v;
                lo = std::min(lo, v);
                hi = std::max(hi, v);
            }
        }
        const float span = std::max(hi - lo, 1e-4f);
        for (float& v : grid) {
            v = (v - lo) / span * 2 - 1;
        }
    }

    float At(float x, float y) const {
        const float fx = std::clamp(x / kCell, 0.0f, (float)(gw - 1) - 0.001f);
        const float fy = std::clamp(y / kCell, 0.0f, (float)(gh - 1) - 0.001f);
        const int ix = (int)fx;
        const int iy = (int)fy;
        const float tx = fx - ix;
        const float ty = fy - iy;
        const float* r0 = &grid[(size_t)iy * gw + ix];
        const float* r1 = r0 + gw;
        const float a = r0[0] + (r0[1] - r0[0]) * tx;
        const float b = r1[0] + (r1[1] - r1[0]) * tx;
        return a + (b - a) * ty;
    }
};

// Distance to the nearest seed (d == 0), carrying that seed's value `u`
// along (two-pass chamfer).
void InkChamfer(int W, int H, std::vector<float>& d, std::vector<float>& u) {
    const float kDiag = 1.4142f;
    auto relax = [&](size_t i, int nx, int ny, float cost) {
        if (nx < 0 || nx >= W || ny < 0 || ny >= H) {
            return;
        }
        const size_t j = (size_t)ny * W + nx;
        const float c = d[j] + cost;
        if (c < d[i]) {
            d[i] = c;
            u[i] = u[j];
        }
    };
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            const size_t i = (size_t)y * W + x;
            relax(i, x - 1, y, 1);
            relax(i, x, y - 1, 1);
            relax(i, x - 1, y - 1, kDiag);
            relax(i, x + 1, y - 1, kDiag);
        }
    }
    for (int y = H - 1; y >= 0; y--) {
        for (int x = W - 1; x >= 0; x--) {
            const size_t i = (size_t)y * W + x;
            relax(i, x + 1, y, 1);
            relax(i, x, y + 1, 1);
            relax(i, x + 1, y + 1, kDiag);
            relax(i, x - 1, y + 1, kDiag);
        }
    }
}

// Subject mode: finds the outline(s) of the cut-out (`mask`: 1 = subject),
// and gives every pixel its reveal time:
//   0.05..0.36  the marker ribbon along the outline, following the pencil
//   0.36..0.97  the bleed, inward and outward, at the same speed, with a
//               ragged edge
bool InkBuildSubject(const std::vector<uint8_t>& mask,
                     SIZE size,
                     const InkNoise& noise,
                     std::vector<uint16_t>* T,
                     std::vector<InkLine>* lines) {
    const int W = size.cx, H = size.cy;
    const size_t N = (size_t)W * H;
    auto at = [&](int x, int y) { return mask[(size_t)y * W + x] != 0; };
    auto fg = [&](int x, int y) {
        return x >= 0 && x < W && y >= 0 && y < H && at(x, y);
    };

    // Outline pixels: subject pixels with a background pixel next to them (the
    // screen's edge doesn't count).
    std::vector<float> ad((size_t)N, 1e9f), uu((size_t)N, 0.0f);
    size_t seeds = 0;
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            if (!at(x, y)) {
                continue;
            }
            const bool edge = (x > 0 && !at(x - 1, y)) ||
                              (x < W - 1 && !at(x + 1, y)) ||
                              (y > 0 && !at(x, y - 1)) ||
                              (y < H - 1 && !at(x, y + 1));
            if (edge) {
                ad[(size_t)y * W + x] = 0;
                seeds++;
            }
        }
    }
    if (!seeds) {
        return false;
    }

    // Follow each outline around (Moore-neighbour tracing), cutting it where
    // it runs along the screen's border.
    std::vector<uint8_t> visited(N, 0);
    std::vector<std::vector<POINT>> runs;
    std::vector<POINT> trace, run;
    const size_t cap = (size_t)(W + H) * 8;
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            const size_t i = (size_t)y * W + x;
            if (ad[i] != 0 || visited[i]) {
                continue;
            }
            int b = -1;
            for (int dir : {0, 2, 4, 6}) {
                if (!fg(x + kDx8[dir], y + kDy8[dir])) {
                    b = dir;
                    break;
                }
            }
            if (b < 0) {
                continue;
            }
            trace.clear();
            int cx = x, cy = y;
            trace.push_back({cx, cy});
            visited[i] = 1;
            for (size_t step = 0; step < cap; step++) {
                bool moved = false;
                for (int k = 1; k <= 8; k++) {
                    const int dir = (b + k) & 7;
                    const int nx = cx + kDx8[dir];
                    const int ny = cy + kDy8[dir];
                    if (!fg(nx, ny)) {
                        continue;
                    }
                    const int pd = (dir + 7) & 7;
                    const int bx = cx + kDx8[pd];
                    const int by = cy + kDy8[pd];
                    cx = nx;
                    cy = ny;
                    for (int j = 0; j < 8; j++) {
                        if (cx + kDx8[j] == bx && cy + kDy8[j] == by) {
                            b = j;
                            break;
                        }
                    }
                    moved = true;
                    break;
                }
                if (!moved || (cx == x && cy == y)) {
                    break;
                }
                trace.push_back({cx, cy});
                visited[(size_t)cy * W + cx] = 1;
            }
            run.clear();
            for (const POINT& p : trace) {
                if (p.x == 0 || p.y == 0 || p.x == W - 1 || p.y == H - 1) {
                    if (run.size() >= 40) {
                        runs.push_back(run);
                    }
                    run.clear();
                } else {
                    run.push_back(p);
                }
            }
            if (run.size() >= 40) {
                runs.push_back(run);
            }
        }
    }
    if (runs.empty()) {
        return false;
    }
    std::sort(runs.begin(), runs.end(),
              [](const auto& a, const auto& b) { return a.size() > b.size(); });
    if (runs.size() > 16) {
        runs.resize(16);
    }

    // Each outline: where along it (0..1) every pixel of it is (for the
    // ribbon's timing), and a smoothed, thinned copy to draw as the pencil.
    for (const auto& r : runs) {
        const int n = (int)r.size();
        for (int k = 0; k < n; k++) {
            const size_t i = (size_t)r[k].y * W + r[k].x;
            if (ad[i] == 0) {
                uu[i] = (float)k / (float)(n - 1);
            }
        }
        InkLine line;
        auto smooth = [&](int k) {
            float sx = 0, sy = 0;
            int c = 0;
            for (int o = -4; o <= 4; o++) {
                const int j = k + o;
                if (j < 0 || j >= n) {
                    continue;
                }
                sx += (float)r[j].x;
                sy += (float)r[j].y;
                c++;
            }
            return D2D1::Point2F(sx / c + 0.5f, sy / c + 0.5f);
        };
        for (int k = 0; k < n; k += 3) {
            line.pts.push_back(smooth(k));
        }
        if ((n - 1) % 3 != 0) {
            line.pts.push_back(smooth(n - 1));
        }
        lines->push_back(std::move(line));
    }

    InkChamfer(W, H, ad, uu);
    float maxAd = 1;
    for (float a : ad) {
        if (a < 1e8f) {
            maxAd = std::max(maxAd, a);
        }
    }

    const float minDim = (float)std::min(W, H);
    const float halfW = std::max(
        2.0f, std::max(9.0f, 0.016f * minDim) * (g_inkRibbon / 100.0f));  // marker half width
    // How deep the subject is (its widest distance from the outline), so it
    // always fills in over the same stretch of time, big or small.
    float maxIn = 1;
    for (size_t i = 0; i < N; i++) {
        if (mask[i] && ad[i] < 1e8f) {
            maxIn = std::max(maxIn, ad[i]);
        }
    }
    const float span = std::max(1.0f, maxAd - halfW);
    const float spanIn = std::max(1.0f, maxIn - halfW);
    T->assign(N, 0);
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            const size_t i = (size_t)y * W + x;
            const float a = ad[i];
            const float n = noise.At((float)x, (float)y);
            const float edge = halfW * (1.0f + 0.45f * n);  // ragged ribbon
            float tm;
            if (a <= edge) {
                tm = 0.05f + 0.27f * uu[i] + 0.04f * (a / edge);
            } else {
                const float eff = a + n * (8.0f + 0.16f * a);  // ragged bleed
                if (mask[i]) {
                    // Inside the subject: floods from the outline inward,
                    // fast at first, slowing toward the middle.
                    const float k =
                        std::clamp((eff - halfW) / spanIn, 0.0f, 1.0f);
                    const float e = 1.0f - (1.0f - k) * (1.0f - k);
                    tm = 0.34f + (kInkSubjectDone - 0.34f) * e;
                } else {
                    // Outside: after a short beat, spreads over the rest.
                    const float k =
                        std::clamp((eff - halfW) / span, 0.0f, 1.0f);
                    tm = kInkOutsideStart + (0.97f - kInkOutsideStart) * k;
                }
            }
            (*T)[i] = (uint16_t)std::clamp((int)std::lround(tm * kInkT), 0,
                                           kInkT);
        }
    }
    return true;
}

// No-subject mode: 5-8 drops pop up (a few moments apart) and swell with a
// rough edge; where they meet, the nearest one wins, so they merge.
void InkBuildSplatter(SIZE size,
                      const InkNoise& noise,
                      std::vector<uint16_t>* T) {
    const int W = size.cx, H = size.cy;
    const size_t N = (size_t)W * H;
    const float Wf = (float)W, Hf = (float)H;
    const float minDim = std::min(Wf, Hf);
    const float diag = std::hypot(Wf, Hf);
    std::mt19937 rng{std::random_device{}()};
    auto rnd = [&](float lo, float hi) {
        return lo + (hi - lo) * ((rng() & 0xFFFFFF) / 16777215.0f);
    };
    struct Drop {
        float x, y, r0, delay, speed, ox, oy;
    };
    std::vector<Drop> drops;
    const int count = 5 + (int)(rng() % 4);
    for (int i = 0; i < count; i++) {
        Drop d{};
        for (int tries = 0; tries < 30; tries++) {
            d.x = rnd(0.08f * Wf, 0.92f * Wf);
            d.y = rnd(0.10f * Hf, 0.90f * Hf);
            bool ok = true;
            for (const Drop& o : drops) {
                if (std::hypot(o.x - d.x, o.y - d.y) < 0.16f * diag) {
                    ok = false;
                    break;
                }
            }
            if (ok) {
                break;
            }
        }
        d.r0 = rnd(0.014f, 0.032f) * minDim;
        d.delay = i == 0 ? 0.0f : rnd(0.0f, 0.20f) * 0.35f * diag;
        d.speed = rnd(0.75f, 1.3f);
        d.ox = rnd(0.0f, 2 * Wf);
        d.oy = rnd(0.0f, 2 * Hf);
        drops.push_back(d);
    }
    std::vector<float> raw(N);
    float maxRaw = 1;
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            float best = 1e30f;
            for (const Drop& d : drops) {
                const float dx = (float)x - d.x;
                const float dy = (float)y - d.y;
                const float dist = std::sqrt(dx * dx + dy * dy);
                const float n = noise.At(InkMirror((float)x + d.ox, Wf),
                                         InkMirror((float)y + d.oy, Hf));
                const float eff = dist + n * (0.5f * d.r0 + 0.2f * dist);
                const float v =
                    d.delay + std::max(0.0f, eff - d.r0) / d.speed;
                best = std::min(best, v);
            }
            raw[(size_t)y * W + x] = best;
            maxRaw = std::max(maxRaw, best);
        }
    }
    T->assign(N, 0);
    for (size_t i = 0; i < N; i++) {
        (*T)[i] = (uint16_t)std::clamp(
            (int)std::lround(raw[i] / maxRaw * 0.97f * kInkT), 0, kInkT);
    }
}

// Darkens (and cools) an opaque pixel by w = 0..255: fresh, wet ink.
inline uint32_t InkWet(uint32_t s, unsigned w) {
    const unsigned r = (((s >> 16) & 255u) * (256u - ((w * 78u) >> 8))) >> 8;
    const unsigned g = (((s >> 8) & 255u) * (256u - ((w * 68u) >> 8))) >> 8;
    const unsigned b = ((s & 255u) * (256u - ((w * 36u) >> 8))) >> 8;
    return 0xFF000000u | (r << 16) | (g << 8) | b;
}

struct InkAnim {
    SIZE size{};
    bool subject = false;
    std::vector<uint32_t> src;     // the new picture on the monitor (opaque)
    std::vector<uint32_t> frame;   // what is shown now (premultiplied)
    std::vector<uint32_t> order;   // pixels sorted by reveal time
    std::vector<uint32_t> bstart;  // where each reveal time starts in `order`
    std::vector<InkLine> lines;
    uint8_t alphaLut[2 * kInkFeather + 1] = {};
    uint8_t rimLut[2 * kInkFeather + 1] = {};
    uint8_t wetLut[kInkWetTrail + 1] = {};
    int lastP = -kInkFeather - 1;
    ID2D1Factory* factory = nullptr;
    ComPtr<ID2D1Bitmap> reveal;
    ComPtr<ID2D1StrokeStyle> stroke;

    // The heavy part (no drawing): the picture's pixels, the subject's
    // outline and every pixel's reveal time.
    bool Prepare(IWICImagingFactory* wic,
                 IWICBitmapSource* picture,
                 const D2D1_RECT_F& pictureRect,
                 SIZE monitorSize,
                 COLORREF background,
                 DESKTOP_WALLPAPER_POSITION position,
                 const std::wstring& subjectPath) {
        size = monitorSize;
        const int W = size.cx, H = size.cy;
        if (W <= 0 || H <= 0 || !picture) {
            return false;
        }
        const size_t N = (size_t)W * H;
        UINT pw = 0, ph = 0;
        if (FAILED(picture->GetSize(&pw, &ph)) || !pw || !ph) {
            return false;
        }
        std::vector<uint32_t> px((size_t)pw * ph);
        if (FAILED(picture->CopyPixels(nullptr, pw * 4,
                                       (UINT)(px.size() * 4),
                                       (BYTE*)px.data()))) {
            return false;
        }
        const uint32_t bg = 0xFF000000u | ((uint32_t)GetRValue(background) << 16) |
                            ((uint32_t)GetGValue(background) << 8) |
                            (uint32_t)GetBValue(background);
        src.assign(N, bg);
        const int ox = (int)std::floor(pictureRect.left);
        const int oy = (int)std::floor(pictureRect.top);
        for (int y = 0; y < (int)ph; y++) {
            const int dy = y + oy;
            if (dy < 0 || dy >= H) {
                continue;
            }
            for (int x = 0; x < (int)pw; x++) {
                const int dx = x + ox;
                if (dx >= 0 && dx < W) {
                    src[(size_t)dy * W + dx] = px[(size_t)y * pw + x] | 0xFF000000u;
                }
            }
        }
        px.clear();
        px.shrink_to_fit();

        InkNoise noise;
        noise.Build(size, std::random_device{}());
        std::vector<uint16_t> T;
        subject = false;
        if (!subjectPath.empty()) {
            D2D1_RECT_F place{};
            ComPtr<IWICBitmapSource> pic = LoadWallpaperPicture(
                wic, subjectPath.c_str(), size, position, &place);
            UINT sw = 0, sh = 0;
            if (pic && SUCCEEDED(pic->GetSize(&sw, &sh)) && sw && sh) {
                std::vector<uint32_t> sp((size_t)sw * sh);
                if (SUCCEEDED(pic->CopyPixels(nullptr, sw * 4,
                                              (UINT)(sp.size() * 4),
                                              (BYTE*)sp.data()))) {
                    std::vector<uint8_t> mask(N, 0);
                    const int sx0 = (int)std::floor(place.left);
                    const int sy0 = (int)std::floor(place.top);
                    size_t covered = 0;
                    for (int y = 0; y < (int)sh; y++) {
                        const int dy = y + sy0;
                        if (dy < 0 || dy >= H) {
                            continue;
                        }
                        for (int x = 0; x < (int)sw; x++) {
                            const int dx = x + sx0;
                            if (dx >= 0 && dx < W &&
                                (sp[(size_t)y * sw + x] >> 24) >= 128) {
                                mask[(size_t)dy * W + dx] = 1;
                                covered++;
                            }
                        }
                    }
                    // (A picture with no transparency, or almost nothing in
                    // it, has no subject to outline.)
                    if (covered > N / 500 && covered < N * 97 / 100) {
                        subject = InkBuildSubject(mask, size, noise, &T, &lines);
                    }
                }
            }
        }
        if (!subject) {
            lines.clear();
            InkBuildSplatter(size, noise, &T);
        }

        // Pixels sorted by reveal time.
        bstart.assign(kInkT + 2, 0);
        for (size_t i = 0; i < N; i++) {
            bstart[T[i] + 1]++;
        }
        for (int v = 0; v <= kInkT; v++) {
            bstart[v + 1] += bstart[v];
        }
        order.resize(N);
        std::vector<uint32_t> next(bstart.begin(), bstart.begin() + kInkT + 1);
        for (size_t i = 0; i < N; i++) {
            order[next[T[i]]++] = (uint32_t)i;
        }
        // The soft edge, and a faint bright rim on it (wet ink).
        for (int d = -kInkFeather; d <= kInkFeather; d++) {
            const float s = (d + kInkFeather) / (2.0f * kInkFeather);
            const float e = s * s * (3 - 2 * s);
            alphaLut[d + kInkFeather] = (uint8_t)std::lround(e * 255);
            rimLut[d + kInkFeather] = (uint8_t)std::lround(4 * e * (1 - e) * 46);
        }
        for (int d = 0; d <= kInkWetTrail; d++) {
            const float q = 1.0f - (float)d / (float)kInkWetTrail;
            wetLut[d] = (uint8_t)std::lround(255.0f * q * q);
        }
        frame.assign(N, 0);
        lastP = -kInkFeather - 1;
        return true;
    }

    // Needs the render target (call between its Begin and Finish).
    bool CreateResources(ID2D1DCRenderTarget* target, ID2D1Factory* f) {
        factory = f;
        target->SetDpi(96.0f, 96.0f);  // (1 unit = 1 pixel)
        if (FAILED(target->CreateBitmap(
                D2D1::SizeU((UINT32)size.cx, (UINT32)size.cy), nullptr, 0,
                D2D1::BitmapProperties(
                    D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                      D2D1_ALPHA_MODE_PREMULTIPLIED),
                    96.0f, 96.0f),
                reveal.GetAddressOf()))) {
            return false;
        }
        factory->CreateStrokeStyle(
            D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND,
                                        D2D1_CAP_STYLE_ROUND,
                                        D2D1_CAP_STYLE_ROUND,
                                        D2D1_LINE_JOIN_ROUND),
            nullptr, 0, stroke.GetAddressOf());
        return true;
    }

    void Release() {
        reveal.Reset();
        stroke.Reset();
        factory = nullptr;
    }

    // The pencil: each outline is drawn from its start to its end (fast), as
    // a thin white line with a soft icy glow and a bright pen tip; it fades
    // away once the ink is bleeding.
    void DrawSketch(ID2D1DCRenderTarget* target, float t) {
        const float x = std::clamp(t / 0.20f, 0.0f, 1.0f);
        const float f = 1 - (1 - x) * (1 - x);
        const float fade =
            t < 0.38f ? 1.0f : std::max(0.0f, 1 - (t - 0.38f) / 0.16f);
        if (f <= 0 || fade <= 0 || !factory) {
            return;
        }
        ComPtr<ID2D1SolidColorBrush> brush;
        target->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1),
                                      brush.GetAddressOf());
        if (!brush) {
            return;
        }
        const float sc = std::max(1.0f, size.cy / 1080.0f);
        const float lineK = g_inkLine / 100.0f;
        const float glowK = g_inkGlow / 100.0f;
        // A flash of glow when the marker closes the outline.
        const float pz = (t - 0.34f) / 0.05f;
        const float pulse = std::exp(-pz * pz);
        const float widths[3] = {11 * sc * lineK * (1.0f + 0.6f * pulse),
                                 5.5f * sc * lineK * (1.0f + 0.4f * pulse),
                                 std::max(0.8f, 1.8f * sc * lineK)};
        const float alphas[3] = {
            std::min(1.0f, 0.10f * glowK * (1.0f + 2.0f * pulse)),
            std::min(1.0f, 0.22f * glowK * (1.0f + 1.6f * pulse)),
            std::min(1.0f, 0.95f * (0.5f + 0.5f * glowK))};
        for (const InkLine& line : lines) {
            const int n = (int)line.pts.size();
            const int count = std::clamp((int)(f * (n - 1)) + 1, 2, n);
            ComPtr<ID2D1PathGeometry> geometry;
            ComPtr<ID2D1GeometrySink> sink;
            if (FAILED(factory->CreatePathGeometry(geometry.GetAddressOf())) ||
                FAILED(geometry->Open(sink.GetAddressOf()))) {
                continue;
            }
            sink->BeginFigure(line.pts[0], D2D1_FIGURE_BEGIN_HOLLOW);
            sink->AddLines(line.pts.data() + 1, (UINT32)(count - 1));
            sink->EndFigure(D2D1_FIGURE_END_OPEN);
            sink->Close();
            for (int k = 0; k < 3; k++) {
                brush->SetColor(k < 2 ? D2D1::ColorF(0.62f, 0.86f, 1.0f,
                                                     alphas[k] * fade)
                                      : D2D1::ColorF(1, 1, 1, alphas[k] * fade));
                target->DrawGeometry(geometry.Get(), brush.Get(), widths[k],
                                     stroke.Get());
            }
            if (f < 1) {
                const D2D1_POINT_2F head = line.pts[count - 1];
                brush->SetColor(D2D1::ColorF(0.62f, 0.86f, 1.0f,
                                             std::min(1.0f, 0.35f * glowK) * fade));
                target->FillEllipse(
                    D2D1::Ellipse(head, 8 * sc * lineK, 8 * sc * lineK),
                    brush.Get());
                brush->SetColor(D2D1::ColorF(1, 1, 1, alphas[2] * fade));
                target->FillEllipse(
                    D2D1::Ellipse(head, std::max(1.2f, 3 * sc * lineK),
                                  std::max(1.2f, 3 * sc * lineK)),
                    brush.Get());
            }
        }
    }

    // t: 0..1 through the transition. Draws into the (already begun) target.
    void Draw(ID2D1DCRenderTarget* target, double time) {
        if (!reveal) {
            return;
        }
        const float t = (float)std::clamp(time, 0.0, 1.0);
        // (The drops slow down as they merge; the subject's phases are linear.)
        const float prog = subject ? t : 1 - std::pow(1 - t, 1.15f);
        const int P = (int)std::lround(prog * (kInkT + 2 * kInkFeather)) -
                      kInkFeather;
        // Subject mode: pixels just behind the front are redrawn each frame
        // a bit darker (wet ink) and settle to their real colours. The wet
        // look is gone by the end.
        const int trail = subject ? kInkWetTrail : 0;
        const float wetFade =
            1.0f - std::clamp((t - 0.90f) / 0.10f, 0.0f, 1.0f);
        const int lo = std::max(0, lastP - kInkFeather - trail);
        const int hi = std::min(kInkT, P + kInkFeather);
        for (int tv = lo; tv <= hi; tv++) {
            const int diff = std::clamp(P - tv, -kInkFeather, kInkFeather);
            const unsigned a = alphaLut[diff + kInkFeather];
            const unsigned rim = rimLut[diff + kInkFeather];
            unsigned wet = 0;
            if (trail > 0) {
                const int behind = std::clamp(P - tv, 0, kInkWetTrail);
                wet = (unsigned)(wetLut[behind] * wetFade);
            }
            for (uint32_t k = bstart[tv]; k < bstart[tv + 1]; k++) {
                const uint32_t idx = order[k];
                uint32_t s = src[idx];
                if (wet) {
                    s = InkWet(s, wet);
                }
                if (a == 255 && rim == 0) {
                    frame[idx] = s;
                    continue;
                }
                auto mix = [&](unsigned c) {
                    return std::min(255u, (c * a + 127) / 255 + rim);
                };
                frame[idx] = (std::min(255u, a + rim) << 24) |
                             (mix((s >> 16) & 255) << 16) |
                             (mix((s >> 8) & 255) << 8) | mix(s & 255);
            }
        }
        lastP = P;
        reveal->CopyFromMemory(nullptr, frame.data(), (UINT32)size.cx * 4);
        target->DrawBitmap(reveal.Get(),
                           D2D1::RectF(0, 0, (float)size.cx, (float)size.cy),
                           1.0f, D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
        if (subject) {
            DrawSketch(target, t);
        }
    }
};

// ---------------------------------------------------------------------------
// The slash transition: the wallpaper is cut into tilted strips. In a quick
// wave each strip comes forward, turns 180 degrees about its own axis (old
// picture on the front, new one on the back, swapped when it is edge-on),
// then drops flat. Perspective is done on the CPU: every screen pixel is
// mapped back to a point on a strip (closed form), so the turn is exact.
// ---------------------------------------------------------------------------

constexpr int kSlashStrips = 6;
constexpr float kSlashTiltDeg = 20.0f;    // lean of the cuts from vertical
constexpr double kSlashStagger = 0.085;   // start delay between neighbours
constexpr float kSlashLift = 0.10f;       // how far a strip comes forward
constexpr float kSlashGap = 0.16f;        // how much a lifted strip narrows
constexpr float kSlashShade = 0.50f;      // darkness when edge-on
constexpr uint32_t kSlashVoid = 0xFF07080Au;  // the near-black behind

// Blend of two opaque/premultiplied pixels, t = 0..256 (two channels a time).
inline uint32_t SlashLerp(uint32_t a, uint32_t b, uint32_t t) {
    const uint32_t rb = (((a & 0x00FF00FFu) * (256 - t) +
                          (b & 0x00FF00FFu) * t) >> 8) & 0x00FF00FFu;
    const uint32_t ag = (((a >> 8) & 0x00FF00FFu) * (256 - t) +
                         ((b >> 8) & 0x00FF00FFu) * t) & 0xFF00FF00u;
    return rb | ag;
}

// Darkens an opaque pixel, sh = 0..256.
inline uint32_t SlashShadeColor(uint32_t c, uint32_t sh) {
    const uint32_t rb = (((c & 0x00FF00FFu) * sh) >> 8) & 0x00FF00FFu;
    const uint32_t g = ((((c >> 8) & 0xFFu) * sh) >> 8) & 0xFFu;
    return 0xFF000000u | rb | (g << 8);
}

// Bilinear sample at (x, y), in pixel-centre coordinates.
inline uint32_t SlashSample(const uint32_t* img, int W, int H, float x,
                            float y) {
    x -= 0.5f;
    y -= 0.5f;
    int x0 = (int)std::floor(x);
    int y0 = (int)std::floor(y);
    const uint32_t fx = (uint32_t)((x - (float)x0) * 256.0f);
    const uint32_t fy = (uint32_t)((y - (float)y0) * 256.0f);
    const int x1 = std::clamp(x0 + 1, 0, W - 1);
    const int y1 = std::clamp(y0 + 1, 0, H - 1);
    x0 = std::clamp(x0, 0, W - 1);
    y0 = std::clamp(y0, 0, H - 1);
    const uint32_t* r0 = img + (size_t)y0 * W;
    const uint32_t* r1 = img + (size_t)y1 * W;
    return SlashLerp(SlashLerp(r0[x0], r0[x1], fx),
                     SlashLerp(r1[x0], r1[x1], fx), fy);
}

struct SlashAnim {
    SIZE size{};
    std::vector<uint32_t> oldPx, newPx, frame;  // opaque, monitor-sized
    float F = 1;        // camera distance
    float half = 0;     // half the screen's extent across the strips
    float stripW = 0;
    float cosP = 1, sinP = 0;  // the strips' across-direction n = (cosP, sinP)
    ComPtr<ID2D1Bitmap> reveal;

    // A picture placed on the monitor (what Windows would show), opaque.
    static bool Compose(IWICBitmapSource* picture,
                        const D2D1_RECT_F& rect,
                        SIZE size,
                        uint32_t bg,
                        std::vector<uint32_t>* out) {
        const int W = size.cx, H = size.cy;
        out->assign((size_t)W * H, bg);
        if (!picture) {
            return true;
        }
        UINT pw = 0, ph = 0;
        if (FAILED(picture->GetSize(&pw, &ph)) || !pw || !ph) {
            return false;
        }
        std::vector<uint32_t> px((size_t)pw * ph);
        if (FAILED(picture->CopyPixels(nullptr, pw * 4, (UINT)(px.size() * 4),
                                       (BYTE*)px.data()))) {
            return false;
        }
        const int ox = (int)std::floor(rect.left);
        const int oy = (int)std::floor(rect.top);
        for (int y = 0; y < (int)ph; y++) {
            const int dy = y + oy;
            if (dy < 0 || dy >= H) {
                continue;
            }
            for (int x = 0; x < (int)pw; x++) {
                const int dx = x + ox;
                if (dx >= 0 && dx < W) {
                    (*out)[(size_t)dy * W + dx] =
                        px[(size_t)y * pw + x] | 0xFF000000u;
                }
            }
        }
        return true;
    }

    bool Prepare(IWICBitmapSource* newPicture,
                 const D2D1_RECT_F& newRect,
                 IWICBitmapSource* oldPicture,
                 const D2D1_RECT_F& oldRect,
                 SIZE monitorSize,
                 COLORREF background) {
        size = monitorSize;
        const int W = size.cx, H = size.cy;
        if (W <= 0 || H <= 0 || !newPicture) {
            return false;
        }
        const uint32_t bg = 0xFF000000u |
                            ((uint32_t)GetRValue(background) << 16) |
                            ((uint32_t)GetGValue(background) << 8) |
                            (uint32_t)GetBValue(background);
        if (!Compose(newPicture, newRect, size, bg, &newPx)) {
            return false;
        }
        // (No readable old picture = the plain background colour.)
        Compose(oldPicture, oldRect, size, bg, &oldPx);
        if (oldPx.size() != newPx.size()) {
            oldPx.assign(newPx.size(), bg);
        }
        frame.assign(newPx.size(), kSlashVoid);
        const float phi = kSlashTiltDeg * 3.14159265f / 180.0f;
        cosP = std::cos(phi);
        sinP = std::sin(phi);
        half = 0.5f * ((float)W * cosP + (float)H * sinP);
        stripW = 2 * half / kSlashStrips;
        F = 1.7f * (float)std::min(W, H);
        return true;
    }

    // Needs the render target (call between its Begin and Finish).
    bool CreateResources(ID2D1DCRenderTarget* target) {
        target->SetDpi(96.0f, 96.0f);  // (1 unit = 1 pixel)
        return SUCCEEDED(target->CreateBitmap(
            D2D1::SizeU((UINT32)size.cx, (UINT32)size.cy), nullptr, 0,
            D2D1::BitmapProperties(
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                  D2D1_ALPHA_MODE_PREMULTIPLIED),
                96.0f, 96.0f),
            reveal.GetAddressOf()));
    }

    void Release() {
        reveal.Reset();
        oldPx.clear();
        oldPx.shrink_to_fit();
        newPx.clear();
        newPx.shrink_to_fit();
        frame.clear();
        frame.shrink_to_fit();
    }

    // A strip lying flat (before it starts: the old picture; after: the new).
    void DrawFlat(int k, bool useNew) {
        const int W = size.cx, H = size.cy;
        const float Cx = W * 0.5f, Cy = H * 0.5f;
        const float a = -half + (k + 0.5f) * stripW;
        const float hw = stripW * 0.5f + 1.5f;  // (a little overlap: no seams)
        const uint32_t* src = (useNew ? newPx : oldPx).data();
        for (int y = 0; y < H; y++) {
            const float base = (y + 0.5f - Cy) * sinP;
            const int x0 = std::max(
                0, (int)std::floor((a - hw - 1 - base) / cosP + Cx - 0.5f));
            const int x1 = std::min(
                W - 1, (int)std::ceil((a + hw + 1 - base) / cosP + Cx - 0.5f));
            uint32_t* row = frame.data() + (size_t)y * W;
            const uint32_t* srow = src + (size_t)y * W;
            for (int x = x0; x <= x1; x++) {
                const float q = (x + 0.5f - Cx) * cosP + base;
                const float cov = 0.5f + hw - std::fabs(q - a);
                if (cov <= 0) {
                    continue;
                }
                row[x] = cov >= 1.0f
                             ? srow[x]
                             : SlashLerp(row[x], srow[x],
                                         (uint32_t)(cov * 256.0f));
            }
        }
    }

    // A strip in the air: lifted by liftN (0..1), turned by theta (0..pi).
    // Coordinates are measured from the screen's centre C: n = (cosP, sinP)
    // across the strips, d = (-sinP, cosP) along them. The strip's axis is at
    // n-offset `a`; a point of it at distance u from the axis, after the turn
    // and the perspective, lands at
    //   q = F (a + u cos) / (F - L - u sin)
    // which is solved for u from the pixel's q.
    void DrawLifted(int k, float liftN, float theta) {
        const int W = size.cx, H = size.cy;
        const float Cx = W * 0.5f, Cy = H * 0.5f;
        const float a = -half + (k + 0.5f) * stripW;
        const float hwBase = stripW * 0.5f;
        const float hw = hwBase * (1.0f - kSlashGap * liftN);
        const float L = liftN * kSlashLift * F;
        const float c = std::cos(theta), sn = std::sin(theta);
        // Which face looks at the camera (and how fast the picture moves).
        const float K = c * (F - L) + sn * a;
        const bool back = K < 0;
        const float absK = std::max(std::fabs(K), 1e-3f);
        const float shadeBase = 1.0f - kSlashShade * sn;
        auto qAt = [&](float u) {
            return F * (a + u * c) / (F - L - u * sn);
        };
        const float q1 = qAt(-hw), q2 = qAt(hw);
        const float qmin = std::min(q1, q2) - 2;
        const float qmax = std::max(q1, q2) + 2;
        const uint32_t* src = (back ? newPx : oldPx).data();
        const float nx = cosP, ny = sinP, dx = -sinP, dy = cosP;
        for (int y = 0; y < H; y++) {
            const float ys = y + 0.5f - Cy;
            const float base = ys * sinP;
            const int x0 = std::max(
                0, (int)std::floor((qmin - base) / cosP + Cx - 0.5f));
            const int x1 = std::min(
                W - 1, (int)std::ceil((qmax - base) / cosP + Cx - 0.5f));
            uint32_t* row = frame.data() + (size_t)y * W;
            for (int x = x0; x <= x1; x++) {
                const float xs = x + 0.5f - Cx;
                const float q = xs * cosP + base;
                const float qd = -xs * sinP + ys * cosP;
                const float den = F * c + q * sn;
                if (std::fabs(den) < 1e-3f) {
                    continue;
                }
                const float u = (q * (F - L) - F * a) / den;
                const float au = std::fabs(u);
                const float zd = F - L - u * sn;  // distance to the camera
                if (au > hw + 3 || zd < 1.0f) {
                    continue;
                }
                // Soft edge, in screen pixels.
                const float cov = 0.5f + (hw - au) * (F * absK / (zd * zd));
                if (cov <= 0) {
                    continue;
                }
                // Back to the flat strip: along it, and across (the back is
                // seen mirrored, so it reads the other way: not mirrored).
                const float tAlong = qd * (zd / F);
                const float off = back ? a - u : a + u;
                const float sx = Cx + tAlong * dx + off * nx;
                const float sy = Cy + tAlong * dy + off * ny;
                if (sx < 0 || sx >= W || sy < 0 || sy >= H) {
                    continue;
                }
                uint32_t col = SlashSample(src, W, H, sx, sy);
                const float sh = std::clamp(
                    shadeBase + 0.14f * (u / hwBase) * sn, 0.15f, 1.0f);
                const uint32_t sh256 = (uint32_t)(sh * 256.0f);
                if (sh256 < 256) {
                    col = SlashShadeColor(col, sh256);
                }
                row[x] = cov >= 1.0f
                             ? col
                             : SlashLerp(row[x], col, (uint32_t)(cov * 256.0f));
            }
        }
    }

    // time: 0..1 through the transition. Draws into the (already begun)
    // target.
    void Draw(ID2D1DCRenderTarget* target, double time) {
        if (!reveal || frame.empty()) {
            return;
        }
        auto clamp01 = [](double v) { return std::clamp(v, 0.0, 1.0); };
        auto easeOut = [](double x) {
            const double y = 1 - x;
            return 1 - y * y * y;
        };
        auto easeInOut = [](double x) {
            return x < 0.5 ? 4 * x * x * x : 1 - std::pow(-2 * x + 2, 3) / 2;
        };
        const double t = clamp01(time);
        struct Pose {
            int k;
            float lift, theta;
            bool idle, newFace;
        };
        Pose poses[kSlashStrips];
        const double span = 1.0 - (kSlashStrips - 1) * kSlashStagger;
        for (int k = 0; k < kSlashStrips; k++) {
            // Each strip's own 0..1: lift, then the turn, then the drop.
            const double tau = clamp01((t - k * kSlashStagger) / span);
            const double up = easeOut(clamp01(tau / 0.25));
            const double flip = easeInOut(clamp01((tau - 0.14) / 0.58));
            const double drop = easeOut(clamp01((tau - 0.72) / 0.28));
            poses[k] = {k, (float)(up * (1 - drop)),
                        (float)(3.14159265 * flip), tau <= 0 || tau >= 1,
                        tau >= 1};
        }
        // The ones nearest the camera last.
        std::stable_sort(poses, poses + kSlashStrips,
                         [](const Pose& a, const Pose& b) {
                             return a.lift < b.lift;
                         });
        std::fill(frame.begin(), frame.end(), kSlashVoid);
        for (const Pose& p : poses) {
            if (p.idle) {
                DrawFlat(p.k, p.newFace);
            } else {
                DrawLifted(p.k, p.lift, p.theta);
            }
        }
        reveal->CopyFromMemory(nullptr, frame.data(), (UINT32)size.cx * 4);
        target->DrawBitmap(reveal.Get(),
                           D2D1::RectF(0, 0, (float)size.cx, (float)size.cy),
                           1.0f,
                           D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
    }
};

// ---------------------------------------------------------------------------
// The whip transition: the wallpaper (a plane) pulls back, tilts and slices
// into 10 vertical strips with gaps and a stepped up / down stagger; then the
// whole plane whip-spins 540 degrees about its own vertical axis in strong
// perspective (old picture on the front faces, new one on the back faces),
// and finally straightens, closes the gaps and locks into the new picture.
//
// Every screen pixel is mapped back onto a strip by a ray / plane
// intersection (closed form, one division), so the perspective is exact.
// Rows are split between a few worker threads.
// ---------------------------------------------------------------------------

constexpr int kWhipStrips = 10;
constexpr float kWhipTiltDeg = -9.0f;  // roll of the pulled-back plane
constexpr float kWhipPull = 0.22f;     // pull back (share of camera distance)
constexpr float kWhipGap = 0.10f;      // spread between strips (share of width)
constexpr float kWhipStep = 0.055f;    // up / down stagger (share of height)
constexpr float kWhipShade = 0.45f;    // darkness when a strip is edge-on
constexpr double kWhipSpin = 3.14159265358979 * 2;  // 360 degrees
constexpr double kWhipSpinFrom = 0.17;    // the spin's window (share of time)
constexpr double kWhipSpinTo = 0.80;
constexpr double kWhipSpinStagger = 0.0028;  // delay between neighbours
constexpr uint32_t kWhipDark = 0xFF0A0B0Eu;
constexpr uint32_t kWhipLight = 0xFFE6DDCCu;

struct WhipStripState {
    float c = 1, sn = 0;     // cos / sin of the strip's spin
    float xc = 0;            // centre of the strip in the flat picture
    float dk = 0;            // its up / down step
    float shade = 1;         // 1 = facing the camera
    float zc = 0;            // depth of its centre (painter's order)
    bool frontNew = false;   // its front face already shows the new picture
    float cx[4] = {}, cy[4] = {};  // corners on the screen (from the centre)
    float ymin = 0, ymax = 0;
    bool wide = false;       // a corner is too close to the camera
};

struct WhipFrame {
    WhipStripState st[kWhipStrips];
    int order[kWhipStrips] = {};
    float F = 1, M0 = 1, cosR = 1, sinR = 0, g = 0, ov = 0;
};

struct WhipAnim;
DWORD WINAPI WhipWorker(LPVOID parameter);

struct WhipJob {
    WhipAnim* self;
    int y0, y1;
    const WhipFrame* frame;
};

struct WhipAnim {
    SIZE size{};
    std::vector<uint32_t> oldPx, newPx, frame;
    uint32_t voidColor = kWhipDark;
    float F = 1;
    ComPtr<ID2D1Bitmap> reveal;

    bool Prepare(IWICBitmapSource* newPicture,
                 const D2D1_RECT_F& newRect,
                 IWICBitmapSource* oldPicture,
                 const D2D1_RECT_F& oldRect,
                 SIZE monitorSize,
                 COLORREF background) {
        size = monitorSize;
        const int W = size.cx, H = size.cy;
        if (W <= 0 || H <= 0 || !newPicture) {
            return false;
        }
        const uint32_t bg = 0xFF000000u |
                            ((uint32_t)GetRValue(background) << 16) |
                            ((uint32_t)GetGValue(background) << 8) |
                            (uint32_t)GetBValue(background);
        if (!SlashAnim::Compose(newPicture, newRect, size, bg, &newPx)) {
            return false;
        }
        // (No readable old picture = the plain background colour.)
        SlashAnim::Compose(oldPicture, oldRect, size, bg, &oldPx);
        if (oldPx.size() != newPx.size()) {
            oldPx.assign(newPx.size(), bg);
        }
        voidColor = g_whipLight ? kWhipLight : kWhipDark;
        frame.assign(newPx.size(), voidColor);
        F = 0.9f * (float)W;  // camera distance: strong perspective
        return true;
    }

    // Needs the render target (call between its Begin and Finish).
    bool CreateResources(ID2D1DCRenderTarget* target) {
        target->SetDpi(96.0f, 96.0f);  // (1 unit = 1 pixel)
        return SUCCEEDED(target->CreateBitmap(
            D2D1::SizeU((UINT32)size.cx, (UINT32)size.cy), nullptr, 0,
            D2D1::BitmapProperties(
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                  D2D1_ALPHA_MODE_PREMULTIPLIED),
                96.0f, 96.0f),
            reveal.GetAddressOf()));
    }

    void Release() {
        reveal.Reset();
        oldPx.clear();
        oldPx.shrink_to_fit();
        newPx.clear();
        newPx.shrink_to_fit();
        frame.clear();
        frame.shrink_to_fit();
    }

    // Draws the rows y0..y1 (the backdrop, then the strips far to near).
    // A strip at spin phi is the plane point (u cos, v, -u sin), turned about
    // the screen's z by the roll and pushed back by `pb`. A ray through a
    // pixel hits it at parameter m (closed form), which gives the point's
    // place u, v on the strip.
    void RenderRows(int y0, int y1, const WhipFrame& f) {
        const int W = size.cx, H = size.cy;
        const float Cx = W * 0.5f, Cy = H * 0.5f;
        const float w = (float)W / kWhipStrips;
        const float hw = w * 0.5f + f.ov;
        const float hh = H * 0.5f + f.ov;
        for (int y = y0; y < y1; y++) {
            std::fill(frame.begin() + (size_t)y * W,
                      frame.begin() + (size_t)(y + 1) * W, voidColor);
        }
        for (int oi = 0; oi < kWhipStrips; oi++) {
            const WhipStripState& s = f.st[f.order[oi]];
            const bool back = s.c <= 0;
            const uint32_t* src = (back || s.frontNew ? newPx : oldPx).data();
            const float cAbs = std::max(std::fabs(s.c), 0.05f);
            for (int y = y0; y < y1; y++) {
                const float sy = y + 0.5f - Cy;
                int xa = 0, xb = W - 1;
                if (!s.wide) {
                    if (sy < s.ymin - 2 || sy > s.ymax + 2) {
                        continue;
                    }
                    const float se =
                        std::clamp(sy, s.ymin, s.ymax - 0.001f);
                    float lo = 1e9f, hi = -1e9f;
                    for (int e = 0; e < 4; e++) {
                        const float ax = s.cx[e], ay = s.cy[e];
                        const float bx = s.cx[(e + 1) & 3];
                        const float by = s.cy[(e + 1) & 3];
                        if ((ay <= se && by > se) || (by <= se && ay > se)) {
                            const float xx = ax + (bx - ax) * (se - ay) /
                                                     (by - ay);
                            lo = std::min(lo, xx);
                            hi = std::max(hi, xx);
                        }
                    }
                    if (lo > hi) {
                        continue;
                    }
                    xa = std::max(0, (int)std::floor(lo + Cx - 0.5f) - 2);
                    xb = std::min(W - 1, (int)std::ceil(hi + Cx - 0.5f) + 2);
                }
                uint32_t* row = frame.data() + (size_t)y * W;
                for (int x = xa; x <= xb; x++) {
                    const float sx = x + 0.5f - Cx;
                    const float ax = sx * f.cosR + sy * f.sinR;
                    const float ay = -sx * f.sinR + sy * f.cosR;
                    const float den = f.F * s.c - ax * s.sn;
                    if (std::fabs(den) < 1e-3f) {
                        continue;
                    }
                    const float m = f.M0 * s.c / den;
                    if (m < 0.1f) {
                        continue;  // behind the camera, or edge-on
                    }
                    const float Qx = m * ax;
                    const float Qy = m * ay;
                    const float Qz = f.M0 - m * f.F;
                    const float u = Qx * s.c - Qz * s.sn;
                    const float lx = u - s.xc * f.g;  // along the picture
                    const float ly = Qy - s.dk;       // down the picture
                    const float ex = std::fabs(lx - s.xc);
                    const float ey = std::fabs(ly);
                    // Soft edges, in screen pixels (a turned strip is
                    // narrower on the screen by its cos).
                    const float covX = 0.5f + (hw - ex) * cAbs / m;
                    const float covY = 0.5f + (hh - ey) / m;
                    const float cov = std::min(covX, covY);
                    if (cov <= 0) {
                        continue;
                    }
                    // The back is seen from behind: it reads mirrored the
                    // other way, so the new picture is not mirrored.
                    const float tx = std::clamp(back ? Cx - lx : Cx + lx,
                                                0.0f, W - 0.001f);
                    const float ty = std::clamp(Cy + ly, 0.0f, H - 0.001f);
                    uint32_t col = SlashSample(src, W, H, tx, ty);
                    const float depthDim =
                        std::clamp(1.0f - 0.18f * (m - 1.0f), 0.7f, 1.0f);
                    const uint32_t sh256 =
                        (uint32_t)(std::clamp(s.shade * depthDim, 0.0f, 1.0f) *
                                   256.0f);
                    if (sh256 < 256) {
                        col = SlashShadeColor(col, sh256);
                    }
                    row[x] = cov >= 1.0f
                                 ? col
                                 : SlashLerp(row[x], col,
                                             (uint32_t)(cov * 256.0f));
                }
            }
        }
    }

    // time: 0..1 through the transition. Draws into the (already begun)
    // target.
    void Draw(ID2D1DCRenderTarget* target, double time) {
        if (!reveal || frame.empty()) {
            return;
        }
        const int W = size.cx, H = size.cy;
        auto clamp01 = [](double v) { return std::clamp(v, 0.0, 1.0); };
        auto easeOut = [](double x) {
            const double y = 1 - x;
            return 1 - y * y * y;
        };
        auto easeInOut = [](double x) {
            return x < 0.5 ? 4 * x * x * x : 1 - std::pow(-2 * x + 2, 3) / 2;
        };
        const double t = clamp01(time);
        if (t <= 0.0) {
            frame = oldPx;
        } else if (t >= 1.0) {
            frame = newPx;
        } else {
            WhipFrame fr;
            const float pi = 3.14159265f;
            // How far "open" the plane is: pulled back, tilted, spread out,
            // stepped. It opens first, and closes with the landing.
            const double open = easeInOut(clamp01(t / 0.22));
            const double land = easeOut(clamp01((t - 0.70) / 0.30));
            const float o = (float)(open * (1.0 - land));
            const float pb = o * kWhipPull * F;
            const float rho = o * kWhipTiltDeg * pi / 180.0f;
            fr.F = F;
            fr.M0 = F + pb;
            fr.cosR = std::cos(rho);
            fr.sinR = std::sin(rho);
            fr.g = o * kWhipGap;
            fr.ov = 1.5f * (1.0f - o);  // (a little overlap when closed)
            const float amp = o * kWhipStep * (float)H;
            const float w = (float)W / kWhipStrips;
            static const float pat[kWhipStrips] = {0.6f,  -0.8f, 0.3f, -0.5f,
                                                   0.9f,  -0.4f, 0.7f, -0.9f,
                                                   0.2f,  -0.6f};
            const int cxs[4] = {-1, 1, 1, -1};
            const int cys[4] = {-1, -1, 1, 1};
            for (int k = 0; k < kWhipStrips; k++) {
                WhipStripState& s = fr.st[k];
                // Each strip spins a little after its left neighbour.
                const double s0 = kWhipSpinFrom + k * kWhipSpinStagger;
                const double s1 =
                    kWhipSpinTo - (kWhipStrips - 1 - k) * kWhipSpinStagger;
                const int halfTurns = g_whipSpin;
                const double spin = 3.14159265358979 * halfTurns;
                const double phi =
                    spin * easeInOut(clamp01((t - s0) / (s1 - s0)));
                s.c = (float)std::cos(phi);
                s.sn = (float)std::sin(phi);
                // After the half turn the front shows the new picture, so
                // the turn ends on it.
                s.frontNew = phi >= 3.14159265358979;
                s.xc = -W * 0.5f + (k + 0.5f) * w;
                s.dk = amp * pat[k];
                s.shade = 1.0f - kWhipShade * std::fabs(s.sn);
                s.zc = -s.xc * (1.0f + fr.g) * s.sn - pb;
                s.ymin = 1e9f;
                s.ymax = -1e9f;
                for (int e = 0; e < 4; e++) {
                    const float lx = s.xc + cxs[e] * w * 0.5f;
                    const float ly = cys[e] * H * 0.5f;
                    const float u = lx + s.xc * fr.g;
                    const float v = ly + s.dk;
                    const float x1 = u * s.c;
                    const float z1 = -u * s.sn - pb;
                    const float X = x1 * fr.cosR - v * fr.sinR;
                    const float Y = x1 * fr.sinR + v * fr.cosR;
                    const float zd = F - z1;
                    if (zd < 0.1f * F) {
                        s.wide = true;
                        continue;
                    }
                    s.cx[e] = X * F / zd;
                    s.cy[e] = Y * F / zd;
                    s.ymin = std::min(s.ymin, s.cy[e]);
                    s.ymax = std::max(s.ymax, s.cy[e]);
                }
                fr.order[k] = k;
            }
            // Far strips first.
            std::sort(fr.order, fr.order + kWhipStrips, [&](int a, int b) {
                return fr.st[a].zc < fr.st[b].zc;
            });
            // Rows are split between a few threads (they don't overlap).
            int n = (int)std::min<DWORD>(
                4, std::max<DWORD>(1,
                                   GetActiveProcessorCount(ALL_PROCESSOR_GROUPS)));
            if (H < 240) {
                n = 1;
            }
            const int band = (H + n - 1) / n;
            WhipJob jobs[4];
            HANDLE threads[4];
            int started = 0;
            for (int i = 1; i < n; i++) {
                const int y0 = i * band;
                const int y1 = std::min(H, (i + 1) * band);
                if (y0 >= y1) {
                    break;
                }
                jobs[i] = {this, y0, y1, &fr};
                HANDLE th =
                    CreateThread(nullptr, 0, WhipWorker, &jobs[i], 0, nullptr);
                if (th) {
                    threads[started++] = th;
                } else {
                    RenderRows(y0, y1, fr);
                }
            }
            RenderRows(0, std::min(H, band), fr);
            if (started) {
                WaitForMultipleObjects((DWORD)started, threads, TRUE,
                                       INFINITE);
                for (int i = 0; i < started; i++) {
                    CloseHandle(threads[i]);
                }
            }
        }
        reveal->CopyFromMemory(nullptr, frame.data(), (UINT32)size.cx * 4);
        target->DrawBitmap(reveal.Get(),
                           D2D1::RectF(0, 0, (float)size.cx, (float)size.cy),
                           1.0f,
                           D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
    }
};

DWORD WINAPI WhipWorker(LPVOID parameter) {
    auto* job = (WhipJob*)parameter;
    job->self->RenderRows(job->y0, job->y1, *job->frame);
    return 0;
}

// ---------------------------------------------------------------------------
// The glitch transition: a band sweeps left to right. Behind it the new
// wallpaper is clean, ahead of it the old one is. Inside the band the picture
// is torn into random horizontal strips that shift sideways; pixels are
// stretched into streaks (pixel-sort look), the colour channels are split and
// the old / new pictures are chopped together in blocks. The pattern re-rolls
// about 36 times during the transition, so it flickers.
// ---------------------------------------------------------------------------

struct GlitchAnim {
    SIZE size{};
    std::vector<uint32_t> oldPx, newPx, frame;  // opaque, monitor-sized
    std::vector<int> rowStrip;                  // row -> strip
    std::vector<float> stripJit;                // per strip, -1..1
    int stripCount = 0;
    unsigned seed = 0;
    ComPtr<ID2D1Bitmap> reveal;

    bool Prepare(IWICBitmapSource* newPicture,
                 const D2D1_RECT_F& newRect,
                 IWICBitmapSource* oldPicture,
                 const D2D1_RECT_F& oldRect,
                 SIZE monitorSize,
                 COLORREF background) {
        size = monitorSize;
        const int W = size.cx, H = size.cy;
        if (W <= 0 || H <= 0 || !newPicture) {
            return false;
        }
        const uint32_t bg = 0xFF000000u |
                            ((uint32_t)GetRValue(background) << 16) |
                            ((uint32_t)GetGValue(background) << 8) |
                            (uint32_t)GetBValue(background);
        if (!SlashAnim::Compose(newPicture, newRect, size, bg, &newPx)) {
            return false;
        }
        // (No readable old picture = the plain background colour.)
        SlashAnim::Compose(oldPicture, oldRect, size, bg, &oldPx);
        if (oldPx.size() != newPx.size()) {
            oldPx.assign(newPx.size(), bg);
        }
        frame.assign(newPx.size(), bg);

        // Random horizontal strips (a few rows to a few dozen rows tall).
        std::mt19937 rng{std::random_device{}()};
        seed = rng();
        rowStrip.assign((size_t)H, 0);
        stripJit.clear();
        const int maxH = std::max(6, H / 24);
        int y = 0;
        while (y < H) {
            const int h = 2 + (int)(rng() % (unsigned)maxH);
            const int idx = (int)stripJit.size();
            stripJit.push_back(((rng() & 0xFFFF) / 65535.0f) * 2.0f - 1.0f);
            for (int k = 0; k < h && y < H; k++, y++) {
                rowStrip[(size_t)y] = idx;
            }
        }
        stripCount = (int)stripJit.size();
        return true;
    }

    // Needs the render target (call between its Begin and Finish).
    bool CreateResources(ID2D1DCRenderTarget* target) {
        target->SetDpi(96.0f, 96.0f);  // (1 unit = 1 pixel)
        return SUCCEEDED(target->CreateBitmap(
            D2D1::SizeU((UINT32)size.cx, (UINT32)size.cy), nullptr, 0,
            D2D1::BitmapProperties(
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                  D2D1_ALPHA_MODE_PREMULTIPLIED),
                96.0f, 96.0f),
            reveal.GetAddressOf()));
    }

    void Release() {
        reveal.Reset();
        oldPx.clear();
        oldPx.shrink_to_fit();
        newPx.clear();
        newPx.shrink_to_fit();
        frame.clear();
        frame.shrink_to_fit();
        rowStrip.clear();
        rowStrip.shrink_to_fit();
        stripJit.clear();
        stripJit.shrink_to_fit();
    }

    // time: 0..1 through the transition. Draws into the (already begun)
    // target.
    void Draw(ID2D1DCRenderTarget* target, double time) {
        if (!reveal || frame.empty()) {
            return;
        }
        const int W = size.cx, H = size.cy;
        const double t = std::clamp(time, 0.0, 1.0);
        if (t <= 0.0) {
            frame = oldPx;
        } else if (t >= 1.0) {
            frame = newPx;
        } else {
            const float e = (float)(0.5 - 0.5 * std::cos(3.14159265358979 * t));
            const float bandW = std::max(120.0f, W * 0.28f);
            const float sc = std::max(1.0f, H / 1080.0f);
            // The front runs from off the left edge to off the right edge
            // (extra room for the per-strip jitter, so it starts and ends
            // clean).
            const float X = -1.6f * bandW + e * ((float)W + 3.2f * bandW);
            const int tq = (int)(t * 36.0);

            // This moment's parameters of every strip.
            std::vector<float> ox(stripCount), split(stripCount);
            std::vector<int> len(stripCount);
            std::vector<uint8_t> streak(stripCount);
            for (int i = 0; i < stripCount; i++) {
                ox[i] = (InkHash(i, tq, seed) - 0.5f) * 2.0f;
                len[i] = std::max(
                    4, (int)((14.0f + InkHash(i, tq, seed + 7) * 90.0f) * sc));
                streak[i] = InkHash(i, tq, seed + 13) > 0.45f ? 1 : 0;
                split[i] = (4.0f + InkHash(i, tq, seed + 23) * 14.0f) * sc;
            }
            const int selW = std::max(8, (int)(24.0f * sc));

            for (int y = 0; y < H; y++) {
                const int si = rowStrip[(size_t)y];
                const float Xs = X + stripJit[si] * bandW * 0.6f;
                const int xl = std::clamp((int)std::ceil(Xs - bandW), 0, W);
                const int xr = std::clamp((int)std::ceil(Xs), xl, W);
                uint32_t* row = frame.data() + (size_t)y * W;
                const uint32_t* oRow = oldPx.data() + (size_t)y * W;
                const uint32_t* nRow = newPx.data() + (size_t)y * W;
                // Behind the band: clean new. Ahead of it: clean old.
                if (xl > 0) {
                    memcpy(row, nRow, (size_t)xl * 4);
                }
                if (xr < W) {
                    memcpy(row + xr, oRow + xr, (size_t)(W - xr) * 4);
                }
                // In the band: the glitch.
                const bool doStreak = streak[si] != 0;
                const int L = len[si];
                const int sp = (int)split[si];
                for (int x = xl; x < xr; x++) {
                    const float u = std::clamp((Xs - x) / bandW, 0.0f, 1.0f);
                    const float env = std::sin(3.14159265f * u);
                    const bool useNew =
                        InkHash(x / selW, si, seed + 31 + (unsigned)tq) < u;
                    const uint32_t* s = useNew ? nRow : oRow;
                    int sx = doStreak ? (x / L) * L : x;
                    sx += (int)(ox[si] * bandW * 0.35f * env);
                    const int sr = std::clamp(sx - sp, 0, W - 1);
                    const int sg = std::clamp(sx, 0, W - 1);
                    const int sb = std::clamp(sx + sp, 0, W - 1);
                    uint32_t col = 0xFF000000u | (s[sr] & 0x00FF0000u) |
                                   (s[sg] & 0x0000FF00u) | (s[sb] & 0x000000FFu);
                    if (y & 1) {
                        col = SlashShadeColor(col, 232);  // faint scanlines
                    }
                    row[x] = col;
                }
            }
        }
        reveal->CopyFromMemory(nullptr, frame.data(), (UINT32)size.cx * 4);
        target->DrawBitmap(reveal.Get(),
                           D2D1::RectF(0, 0, (float)size.cx, (float)size.cy),
                           1.0f,
                           D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
    }
};

// ---------------------------------------------------------------------------
// The hyperspace warp transition: the old wallpaper zooms toward the camera,
// getting more and more radial streaks (a radial blur toward the middle) and
// brighter; at the peak a white-blue flash hides the swap; the new wallpaper
// then drops out of the warp, its zoom and streaks easing back to a sharp
// picture.
//
// Every output pixel averages a few samples along the ray toward the middle
// of the screen. Rows are split between a few worker threads.
// ---------------------------------------------------------------------------

struct WarpParams {
    bool useNew = false;
    float z = 1.0f;      // zoom (>= 1: the picture is magnified about the middle)
    float bl = 0.0f;     // streak length (0..0.6 of the way to the middle)
    float glow = 0.0f;   // brightness boost (0..1)
    float flash = 0.0f;  // white-blue flash (0..1)
    int n = 3;           // samples per pixel
};

struct WarpAnim;
DWORD WINAPI WarpWorker(LPVOID parameter);

struct WarpJob {
    WarpAnim* self;
    int y0, y1;
    const WarpParams* params;
};

struct WarpAnim {
    static constexpr float kMaxZoom = 2.6f;
    static constexpr double kFlashHalfWidth = 0.14;  // share of the time

    SIZE size{};
    std::vector<uint32_t> oldPx, newPx, frame;  // opaque, monitor-sized
    ComPtr<ID2D1Bitmap> reveal;

    bool Prepare(IWICBitmapSource* newPicture,
                 const D2D1_RECT_F& newRect,
                 IWICBitmapSource* oldPicture,
                 const D2D1_RECT_F& oldRect,
                 SIZE monitorSize,
                 COLORREF background) {
        size = monitorSize;
        const int W = size.cx, H = size.cy;
        if (W <= 0 || H <= 0 || !newPicture) {
            return false;
        }
        const uint32_t bg = 0xFF000000u |
                            ((uint32_t)GetRValue(background) << 16) |
                            ((uint32_t)GetGValue(background) << 8) |
                            (uint32_t)GetBValue(background);
        if (!SlashAnim::Compose(newPicture, newRect, size, bg, &newPx)) {
            return false;
        }
        // (No readable old picture = the plain background colour.)
        SlashAnim::Compose(oldPicture, oldRect, size, bg, &oldPx);
        if (oldPx.size() != newPx.size()) {
            oldPx.assign(newPx.size(), bg);
        }
        frame.assign(newPx.size(), bg);
        return true;
    }

    // Needs the render target (call between its Begin and Finish).
    bool CreateResources(ID2D1DCRenderTarget* target) {
        target->SetDpi(96.0f, 96.0f);  // (1 unit = 1 pixel)
        return SUCCEEDED(target->CreateBitmap(
            D2D1::SizeU((UINT32)size.cx, (UINT32)size.cy), nullptr, 0,
            D2D1::BitmapProperties(
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                  D2D1_ALPHA_MODE_PREMULTIPLIED),
                96.0f, 96.0f),
            reveal.GetAddressOf()));
    }

    void Release() {
        reveal.Reset();
        oldPx.clear();
        oldPx.shrink_to_fit();
        newPx.clear();
        newPx.shrink_to_fit();
        frame.clear();
        frame.shrink_to_fit();
    }

    // Draws the rows y0..y1.
    void RenderRows(int y0, int y1, const WarpParams& p) {
        const int W = size.cx, H = size.cy;
        const float cx = W * 0.5f, cy = H * 0.5f;
        const float invRmax = 1.0f / std::max(1.0f, std::hypot(cx, cy));
        const uint32_t* src = (p.useNew ? newPx : oldPx).data();
        const float invZ = 1.0f / p.z;
        const int n = std::max(1, p.n);
        const float invN = 1.0f / (float)n;
        const float invN1 = n > 1 ? 1.0f / (float)(n - 1) : 0.0f;
        const int glow256 = 256;
        for (int y = y0; y < y1; y++) {
            uint32_t* row = frame.data() + (size_t)y * W;
            const float dy = y + 0.5f - cy;
            for (int x = 0; x < W; x++) {
                const float dx = x + 0.5f - cx;
                int r = 0, g = 0, b = 0;
                for (int i = 0; i < n; i++) {
                    const float sf = invZ * (1.0f - p.bl * (float)i * invN1);
                    const int sx = std::clamp((int)(cx + dx * sf), 0, W - 1);
                    const int sy = std::clamp((int)(cy + dy * sf), 0, H - 1);
                    const uint32_t c = src[(size_t)sy * W + sx];
                    r += (int)((c >> 16) & 255);
                    g += (int)((c >> 8) & 255);
                    b += (int)(c & 255);
                }
                int R = (int)(r * invN), G = (int)(g * invN),
                    B = (int)(b * invN);
                if (glow256 > 256) {
                    R = std::min(255, (R * glow256) >> 8);
                    G = std::min(255, (G * glow256) >> 8);
                    B = std::min(255, (B * glow256) >> 8);
                }
                if (p.flash > 0.0f) {
                    // Brightest in the middle, still strong at the edges.
                    const float rr =
                        std::sqrt(dx * dx + dy * dy) * invRmax;
                    const float w = std::clamp(
                        p.flash * (0.75f + 0.25f * (1.0f - rr)), 0.0f, 1.0f);
                    const int wi = (int)(w * 256.0f);
                    R += ((6 - R) * wi) / 256;
                    G += ((8 - G) * wi) / 256;
                    B += ((18 - B) * wi) / 256;
                }
                row[x] = 0xFF000000u | ((uint32_t)R << 16) |
                         ((uint32_t)G << 8) | (uint32_t)B;
            }
        }
    }

    // time: 0..1 through the transition. Draws into the (already begun)
    // target.
    void Draw(ID2D1DCRenderTarget* target, double time) {
        if (!reveal || frame.empty()) {
            return;
        }
        const int H = size.cy;
        const double t = std::clamp(time, 0.0, 1.0);
        if (t <= 0.0) {
            frame = oldPx;
        } else if (t >= 1.0) {
            frame = newPx;
        } else {
            WarpParams p;
            float b;
            if (t < 0.5) {
                // Old wallpaper: the zoom and the streaks speed up.
                const float u = (float)(t / 0.5);
                p.useNew = false;
                p.z = 1.0f + (kMaxZoom - 1.0f) * u * u * u;
                b = u * u;
            } else {
                // New wallpaper: out of the warp, slowing down.
                const float w = 1.0f - (float)((t - 0.5) / 0.5);
                p.useNew = true;
                p.z = 1.0f + (kMaxZoom - 1.0f) * w * w * w;
                b = w * w;
            }
            p.bl = b * 0.6f;
            p.glow = b;
            p.n = 3 + (int)(b * 13.0f);
            const double d = std::fabs(t - 0.5) / kFlashHalfWidth;
            p.flash = d < 1.0 ? (float)std::pow(1.0 - d, 1.5) : 0.0f;

            if (p.z <= 1.002f && p.bl <= 0.002f && p.flash <= 0.002f) {
                // (Nothing to do to the picture: a plain copy.)
                frame = p.useNew ? newPx : oldPx;
            } else {
                // Rows are split between a few threads (they don't overlap).
                int n = (int)std::min<DWORD>(
                    4, std::max<DWORD>(
                           1, GetActiveProcessorCount(ALL_PROCESSOR_GROUPS)));
                if (H < 240) {
                    n = 1;
                }
                const int band = (H + n - 1) / n;
                WarpJob jobs[4];
                HANDLE threads[4];
                int started = 0;
                for (int i = 1; i < n; i++) {
                    const int y0 = i * band;
                    const int y1 = std::min(H, (i + 1) * band);
                    if (y0 >= y1) {
                        break;
                    }
                    jobs[i] = {this, y0, y1, &p};
                    HANDLE th = CreateThread(nullptr, 0, WarpWorker, &jobs[i],
                                             0, nullptr);
                    if (th) {
                        threads[started++] = th;
                    } else {
                        RenderRows(y0, y1, p);
                    }
                }
                RenderRows(0, std::min(H, band), p);
                if (started) {
                    WaitForMultipleObjects((DWORD)started, threads, TRUE,
                                           INFINITE);
                    for (int i = 0; i < started; i++) {
                        CloseHandle(threads[i]);
                    }
                }
            }
        }
        reveal->CopyFromMemory(nullptr, frame.data(), (UINT32)size.cx * 4);
        target->DrawBitmap(reveal.Get(),
                           D2D1::RectF(0, 0, (float)size.cx, (float)size.cy),
                           1.0f,
                           D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
    }
};

DWORD WINAPI WarpWorker(LPVOID parameter) {
    auto* job = (WarpJob*)parameter;
    job->self->RenderRows(job->y0, job->y1, *job->params);
    return 0;
}

// ---------------------------------------------------------------------------
// The burn transition: a fire starts where you pressed (and in a couple of
// other places a moment later) and eats the old wallpaper like paper. Just
// ahead of the fire the paper browns and chars black; the edge itself glows
// white-hot down to deep red, flickering; behind it the new wallpaper is lit
// warm by the flames, ember specks glow and die on it, and sparks fly up.
//
// Like Ink, every pixel gets a burn-arrival time once, up front, and a frame
// only touches the pixels near "now" (they are bucketed by time).
// ---------------------------------------------------------------------------

constexpr int kBurnT = 2047;  // burn-arrival times go 0..kBurnT

struct BurnLut {
    float hole = 0;    // 0..1: how much of the pixel is burnt away
    float scorch = 0;  // paper side: browning
    float charw = 0;   // paper side: black char
    float rim = 0;     // paper side: glow of the burning edge
    float spill = 0;   // hole side: firelight on the new picture
    float life = 0;    // hole side: how alive the ember specks still are
};

struct BurnSpark {
    float x = 0, y = 0, vx = 0, vy = 0, age = 0, life = 1, size = 1, phase = 0;
};

struct BurnAnim {
    SIZE size{};
    double lengthSeconds = 1.0;
    double lastT = 0;
    float sc = 1;
    int lead = 0, trail = 0;  // buckets: paper side / hole side of the front
    int lastP = 0;
    std::vector<uint32_t> oldPx, newPx, frame;  // opaque, monitor-sized
    std::vector<uint32_t> order;   // pixels sorted by burn time
    std::vector<uint32_t> bstart;  // where each burn time starts in `order`
    std::vector<uint8_t> nz;       // smooth noise per pixel (flicker phase)
    std::vector<uint8_t> grain;    // blocky random per pixel (ember specks)
    std::vector<BurnLut> lut;
    std::vector<BurnSpark> sparks;
    uint32_t pal[256] = {};        // fire colours: black ... white-hot
    float flick[256] = {};
    std::mt19937 rng{std::random_device{}()};
    ComPtr<ID2D1Bitmap> reveal;

    static uint32_t Pack(float R, float G, float B) {
        return 0xFF000000u |
               ((uint32_t)std::clamp((int)R, 0, 255) << 16) |
               ((uint32_t)std::clamp((int)G, 0, 255) << 8) |
               (uint32_t)std::clamp((int)B, 0, 255);
    }

    void AddFire(float& R, float& G, float& B, float x) const {
        if (x <= 0.02f) {
            return;
        }
        const uint32_t c = pal[std::clamp((int)(x * (255.0f / 1.2f)), 0, 255)];
        R += (float)((c >> 16) & 255);
        G += (float)((c >> 8) & 255);
        B += (float)(c & 255);
    }

    // A pixel of the old paper, `s` buckets ahead of the fire.
    uint32_t Paper(uint32_t o, const BurnLut& L, float f) const {
        float R = (float)((o >> 16) & 255);
        float G = (float)((o >> 8) & 255);
        float B = (float)(o & 255);
        const float w = L.scorch;
        if (w > 0.002f) {
            R *= 1.0f - 0.55f * w;
            G *= 1.0f - 0.75f * w;
            B *= 1.0f - 0.92f * w;
        }
        const float c = L.charw;
        if (c > 0.002f) {
            R += (14.0f - R) * c;
            G += (10.0f - G) * c;
            B += (8.0f - B) * c;
        }
        AddFire(R, G, B, L.rim * f);
        return Pack(R, G, B);
    }

    // A pixel of the new wallpaper, behind the fire.
    uint32_t Hole(uint32_t n, uint8_t g, const BurnLut& L, float f) const {
        float R = (float)((n >> 16) & 255);
        float G = (float)((n >> 8) & 255);
        float B = (float)(n & 255);
        const float sp = L.spill;
        if (sp > 0.004f) {
            const float lift = 1.0f + 0.35f * sp;
            R *= lift;
            G *= lift;
            B *= lift;
        }
        float x = 1.05f * sp * f;
        if (g >= 240 && L.life > 0.0f) {
            const float str = (float)(g - 240) * (1.0f / 15.0f);
            const float l2 = L.life * L.life;
            x += 0.95f * str * (str > 0.5f ? l2 : l2 * l2) *
                 (0.55f + 0.7f * f);
        }
        AddFire(R, G, B, x);
        return Pack(R, G, B);
    }

    // The heavy part (no drawing): both pictures' pixels, every pixel's burn
    // time, and the look-up tables.
    bool Prepare(IWICBitmapSource* newPicture,
                 const D2D1_RECT_F& newRect,
                 IWICBitmapSource* oldPicture,
                 const D2D1_RECT_F& oldRect,
                 SIZE monitorSize,
                 COLORREF background,
                 POINT ignition,
                 double seconds) {
        size = monitorSize;
        lengthSeconds = std::max(0.2, seconds);
        const int W = size.cx, H = size.cy;
        if (W <= 0 || H <= 0 || !newPicture) {
            return false;
        }
        const size_t N = (size_t)W * H;
        const uint32_t bg = 0xFF000000u |
                            ((uint32_t)GetRValue(background) << 16) |
                            ((uint32_t)GetGValue(background) << 8) |
                            (uint32_t)GetBValue(background);
        if (!SlashAnim::Compose(newPicture, newRect, size, bg, &newPx)) {
            return false;
        }
        // (No readable old picture = the plain background colour.)
        SlashAnim::Compose(oldPicture, oldRect, size, bg, &oldPx);
        if (oldPx.size() != newPx.size()) {
            oldPx.assign(newPx.size(), bg);
        }
        frame = oldPx;
        sc = std::max(1.0f, H / 1080.0f);

        auto rnd = [&](float a, float b) {
            return a + (b - a) * ((rng() & 0xFFFFFF) / 16777215.0f);
        };
        const float Wf = (float)W, Hf = (float)H;
        const float diag = std::hypot(Wf, Hf);

        // The fires: the first where you pressed, the others a bit later.
        struct Fire {
            float x, y, delay, speed;
        };
        std::vector<Fire> fires;
        fires.push_back({std::clamp((float)ignition.x, 0.0f, Wf),
                         std::clamp((float)ignition.y, 0.0f, Hf), 0.0f, 1.0f});
        const int extra = 2 + (int)(rng() % 2);
        for (int i = 0; i < extra; i++) {
            fires.push_back({rnd(0.1f * Wf, 0.9f * Wf),
                             rnd(0.15f * Hf, 0.95f * Hf),
                             rnd(0.05f, 0.14f) * diag, rnd(0.8f, 1.1f)});
        }

        InkNoise noise;
        const unsigned seed0 = (unsigned)rng();
        noise.Build(size, seed0);
        const int cell = std::max(2, (int)std::lround(3 * sc));
        const float amp0 = 22.0f * sc;
        std::vector<float> raw(N);
        nz.assign(N, 0);
        grain.assign(N, 0);
        float maxRaw = 1.0f;
        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                const size_t i = (size_t)y * W + x;
                const float n = noise.At((float)x, (float)y);  // -1..1
                float best = 1e30f;
                for (const Fire& f : fires) {
                    const float dx = (float)x - f.x;
                    float dy = (float)y - f.y;
                    dy *= dy < 0 ? 0.82f : 1.12f;  // fire climbs faster than it sinks
                    best = std::min(best,
                                    f.delay + std::sqrt(dx * dx + dy * dy) / f.speed);
                }
                float v = best + n * (amp0 + 0.09f * best);  // ragged fingers
                v += (InkHash(x, y, seed0) - 0.5f) * 3.0f * sc;  // paper fibres
                v = std::max(v, 0.0f);
                raw[i] = v;
                maxRaw = std::max(maxRaw, v);
                nz[i] = (uint8_t)std::clamp((int)((n * 0.5f + 0.5f) * 255.0f),
                                            0, 255);
                grain[i] = (uint8_t)std::clamp(
                    (int)(InkHash(x / cell, y / cell, seed0 + 77u) * 255.0f), 0,
                    255);
            }
        }
        const float bk = (float)kBurnT / maxRaw;  // buckets per pixel
        std::vector<uint16_t> T(N);
        for (size_t i = 0; i < N; i++) {
            T[i] = (uint16_t)std::clamp((int)std::lround(raw[i] * bk), 0,
                                        kBurnT);
        }
        raw.clear();
        raw.shrink_to_fit();

        // Pixels sorted by burn time.
        bstart.assign(kBurnT + 2, 0);
        for (size_t i = 0; i < N; i++) {
            bstart[T[i] + 1]++;
        }
        for (int v = 0; v <= kBurnT; v++) {
            bstart[v + 1] += bstart[v];
        }
        order.resize(N);
        std::vector<uint32_t> next(bstart.begin(), bstart.begin() + kBurnT + 1);
        for (size_t i = 0; i < N; i++) {
            order[next[T[i]]++] = (uint32_t)i;
        }

        // How the look changes with the distance to the front (in buckets;
        // positive = still paper, negative = already burnt away).
        auto sstep = [](float e0, float e1, float v) {
            const float t = std::clamp((v - e0) / (e1 - e0), 0.0f, 1.0f);
            return t * t * (3 - 2 * t);
        };
        const float featherB = std::max(1.0f, 1.3f * bk);
        const float rimB = std::max(1.5f, 7.0f * sc * bk);
        const float charB = std::max(4.0f, 24.0f * sc * bk);
        const float scorchB = std::max(8.0f, 80.0f * sc * bk);
        const float spillB = std::max(2.0f, 9.0f * sc * bk);
        const float lifeB = 0.20f * (float)kBurnT;
        lead = (int)std::ceil(scorchB + featherB) + 2;
        trail = (int)std::ceil(std::max(lifeB, 6.0f * spillB)) + 2;
        lut.assign((size_t)(lead + trail + 1), BurnLut{});
        for (int s = -trail; s <= lead; s++) {
            BurnLut& L = lut[(size_t)(s + trail)];
            const float sf = (float)s;
            const float h =
                std::clamp((featherB - sf) / (2 * featherB), 0.0f, 1.0f);
            L.hole = h * h * (3 - 2 * h);
            const float sp = std::max(sf, 0.0f);
            L.scorch = std::pow(1.0f - sstep(0.0f, scorchB, sp), 1.4f);
            L.charw = 1.0f - sstep(0.3f * charB, charB, sp);
            L.rim = 1.25f * std::exp(-sp / rimB);
            const float d = std::max(-sf, 0.0f);
            L.spill = std::exp(-d / spillB);
            L.life = std::clamp(1.0f - d / lifeB, 0.0f, 1.0f);
        }

        // Fire colours, from black through red and orange to white-hot.
        struct Stop {
            float x, r, g, b;
        };
        const Stop stops[] = {{0.00f, 0, 0, 0},       {0.22f, 95, 10, 0},
                              {0.45f, 215, 55, 4},    {0.70f, 255, 135, 20},
                              {0.92f, 255, 205, 80},  {1.20f, 255, 246, 205}};
        for (int i = 0; i < 256; i++) {
            const float x = i / 255.0f * 1.20f;
            int j = 0;
            while (j < 4 && x > stops[j + 1].x) {
                j++;
            }
            const float f = std::clamp(
                (x - stops[j].x) / (stops[j + 1].x - stops[j].x), 0.0f, 1.0f);
            const int r = (int)(stops[j].r + (stops[j + 1].r - stops[j].r) * f);
            const int g = (int)(stops[j].g + (stops[j + 1].g - stops[j].g) * f);
            const int b = (int)(stops[j].b + (stops[j + 1].b - stops[j].b) * f);
            pal[i] = ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b;
        }
        // Flame flicker: a few waves of different speeds added together.
        for (int i = 0; i < 256; i++) {
            const float a = i * (2.0f * 3.14159265f / 256.0f);
            flick[i] = 0.78f + 0.16f * std::sin(a) +
                       0.09f * std::sin(3 * a + 1.1f) +
                       0.06f * std::sin(7 * a + 2.3f);
        }
        sparks.clear();
        lastT = 0;
        lastP = -lead - trail - 4;
        return true;
    }

    // Needs the render target (call between its Begin and Finish).
    bool CreateResources(ID2D1DCRenderTarget* target) {
        target->SetDpi(96.0f, 96.0f);  // (1 unit = 1 pixel)
        return SUCCEEDED(target->CreateBitmap(
            D2D1::SizeU((UINT32)size.cx, (UINT32)size.cy), nullptr, 0,
            D2D1::BitmapProperties(
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                  D2D1_ALPHA_MODE_PREMULTIPLIED),
                96.0f, 96.0f),
            reveal.GetAddressOf()));
    }

    void Release() {
        reveal.Reset();
        oldPx.clear();
        oldPx.shrink_to_fit();
        newPx.clear();
        newPx.shrink_to_fit();
        frame.clear();
        frame.shrink_to_fit();
        order.clear();
        order.shrink_to_fit();
        nz.clear();
        nz.shrink_to_fit();
        grain.clear();
        grain.shrink_to_fit();
        sparks.clear();
    }

    // time: 0..1 through the transition. Draws into the (already begun)
    // target.
    void Draw(ID2D1DCRenderTarget* target, double time) {
        if (!reveal || frame.empty() || bstart.empty()) {
            return;
        }
        const int W = size.cx;
        const double t = std::clamp(time, 0.0, 1.0);
        const double dt = std::clamp((t - lastT) * lengthSeconds, 0.0, 0.05);
        lastT = t;
        if (t >= 1.0) {
            frame = newPx;
            sparks.clear();
        } else {
            // The front: slow to catch, then it runs; the last stretch of
            // time is the embers dying out.
            const double prog = std::pow(t, 1.2);
            const int P = (int)std::lround(
                -(double)lead + prog * (double)(kBurnT + lead + trail));
            const int tick = (int)(t * lengthSeconds * 540.0);
            const int lo = std::max(0, lastP - trail - 1);
            const int hi = std::min(kBurnT, P + lead);
            for (int tv = lo; tv <= hi; tv++) {
                const int s = tv - P;
                const uint32_t k0 = bstart[tv], k1 = bstart[tv + 1];
                if (s < -trail) {
                    // Done burning: the clean new picture.
                    for (uint32_t k = k0; k < k1; k++) {
                        const uint32_t idx = order[k];
                        frame[idx] = newPx[idx];
                    }
                    continue;
                }
                const BurnLut& L = lut[(size_t)(s + trail)];
                for (uint32_t k = k0; k < k1; k++) {
                    const uint32_t idx = order[k];
                    const float f = flick[(nz[idx] + tick) & 255];
                    uint32_t col;
                    if (L.hole >= 0.999f) {
                        col = Hole(newPx[idx], grain[idx], L, f);
                    } else if (L.hole <= 0.001f) {
                        col = Paper(oldPx[idx], L, f);
                    } else {
                        col = SlashLerp(Paper(oldPx[idx], L, f),
                                        Hole(newPx[idx], grain[idx], L, f),
                                        (uint32_t)(L.hole * 256.0f));
                    }
                    frame[idx] = col;
                }
            }
            lastP = P;

            // Sparks leave the burning edge and float up.
            auto rnd = [&](float a, float b) {
                return a + (b - a) * ((rng() & 0xFFFFFF) / 16777215.0f);
            };
            if (P >= 0 && P <= kBurnT && dt > 0.0) {
                const uint32_t cnt = bstart[P + 1] - bstart[P];
                if (cnt > 0) {
                    const float want = std::min(
                        30.0f, (float)cnt * 0.010f * (float)(dt * 60.0));
                    int n = (int)want;
                    if ((rng() & 0xFFFF) / 65535.0f < want - (float)n) {
                        n++;
                    }
                    for (int i = 0; i < n && sparks.size() < 700; i++) {
                        const uint32_t idx = order[bstart[P] + rng() % cnt];
                        BurnSpark sp;
                        sp.x = (float)(idx % (uint32_t)W);
                        sp.y = (float)(idx / (uint32_t)W);
                        sp.vx = rnd(-70.0f, 70.0f) * sc;
                        sp.vy = -rnd(50.0f, 260.0f) * sc;
                        sp.life = rnd(0.45f, 1.1f);
                        sp.size = rnd(1.1f, 2.6f) * sc;
                        sp.phase = rnd(0.0f, 6.28f);
                        sparks.push_back(sp);
                    }
                }
            }
            for (BurnSpark& sp : sparks) {
                sp.age += (float)dt;
                sp.vx += std::sin(sp.age * 9.0f + sp.phase) * 260.0f * sc *
                         (float)dt;  // flutter
                sp.vy -= 40.0f * sc * (float)dt;  // the heat lifts it
                sp.x += sp.vx * (float)dt;
                sp.y += sp.vy * (float)dt;
            }
            sparks.erase(std::remove_if(sparks.begin(), sparks.end(),
                                        [](const BurnSpark& s) {
                                            return s.age >= s.life;
                                        }),
                         sparks.end());
        }
        reveal->CopyFromMemory(nullptr, frame.data(), (UINT32)size.cx * 4);
        target->DrawBitmap(reveal.Get(),
                           D2D1::RectF(0, 0, (float)size.cx, (float)size.cy),
                           1.0f,
                           D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
        if (t < 1.0 && !sparks.empty()) {
            ComPtr<ID2D1SolidColorBrush> brush;
            target->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1),
                                          brush.GetAddressOf());
            if (brush) {
                const float u =
                    (float)std::clamp((t - 0.90) / 0.10, 0.0, 1.0);
                const float endFade = 1.0f - u * u * (3 - 2 * u);
                for (const BurnSpark& sp : sparks) {
                    const float p = sp.age / sp.life;
                    const float a = std::pow(1.0f - p, 1.3f) * endFade;
                    if (a <= 0.01f) {
                        continue;
                    }
                    // Yellow-white at first, cooling to orange, then red.
                    const float cr = std::clamp(1.0f - 0.35f * p, 0.0f, 1.0f);
                    const float cg = std::clamp(0.95f - 0.75f * p, 0.0f, 1.0f);
                    const float cb = std::clamp(0.55f - 0.55f * p, 0.0f, 1.0f);
                    const float rad = sp.size * (1.0f - 0.45f * p);
                    const D2D1_POINT_2F c = D2D1::Point2F(sp.x, sp.y);
                    brush->SetColor(D2D1::ColorF(1.0f, 0.45f, 0.08f, 0.10f * a));
                    target->FillEllipse(D2D1::Ellipse(c, rad * 3.2f, rad * 3.2f),
                                        brush.Get());
                    brush->SetColor(D2D1::ColorF(1.0f, 0.55f, 0.12f, 0.55f * a));
                    target->DrawLine(
                        c,
                        D2D1::Point2F(sp.x - sp.vx * 0.035f,
                                      sp.y - sp.vy * 0.035f),
                        brush.Get(), rad * 1.3f);
                    brush->SetColor(D2D1::ColorF(cr, cg, cb, 0.95f * a));
                    target->FillEllipse(D2D1::Ellipse(c, rad, rad), brush.Get());
                }
            }
        }
    }
};

// ---------------------------------------------------------------------------
// The freeze transition: frost starts where you pressed (and in a couple of
// other places a moment later) and spreads as a six-armed crystal. Ahead of
// it, crystal flecks of frost creep over the old wallpaper; at the front a
// cold bright line; behind it the new wallpaper sits under milky frosted glass
// that thaws away in uneven patches with shiny edges. Glints twinkle on the
// frost and ice dust drifts down.
//
// Like Burn and Ink, every pixel gets an arrival time once, up front, and a
// frame only touches the pixels near "now" (rows of them split between a few
// threads).
// ---------------------------------------------------------------------------

// Box-blurs `count` lines of `len` pixels (rows, or columns), the edges
// repeating. Used by FrostBlur.
void FrostBlurLines(const uint32_t* in,
                    uint32_t* out,
                    int count,
                    int len,
                    size_t elemStep,
                    size_t lineStep,
                    int r) {
    const int win = 2 * r + 1;
    for (int l = 0; l < count; l++) {
        const uint32_t* a = in + (size_t)l * lineStep;
        uint32_t* b = out + (size_t)l * lineStep;
        int sr = 0, sg = 0, sb = 0;
        for (int i = -r; i <= r; i++) {
            const uint32_t c = a[(size_t)std::clamp(i, 0, len - 1) * elemStep];
            sr += (int)((c >> 16) & 255);
            sg += (int)((c >> 8) & 255);
            sb += (int)(c & 255);
        }
        for (int x = 0; x < len; x++) {
            b[(size_t)x * elemStep] = 0xFF000000u |
                                      ((uint32_t)(sr / win) << 16) |
                                      ((uint32_t)(sg / win) << 8) |
                                      (uint32_t)(sb / win);
            const uint32_t add =
                a[(size_t)std::clamp(x + r + 1, 0, len - 1) * elemStep];
            const uint32_t rem =
                a[(size_t)std::clamp(x - r, 0, len - 1) * elemStep];
            sr += (int)((add >> 16) & 255) - (int)((rem >> 16) & 255);
            sg += (int)((add >> 8) & 255) - (int)((rem >> 8) & 255);
            sb += (int)(add & 255) - (int)(rem & 255);
        }
    }
}

// A blurred copy of a monitor-sized picture: shrunk 4x, box-blurred twice,
// then scaled back up smoothly (much cheaper than blurring at full size).
void FrostBlur(const std::vector<uint32_t>& src,
               int W,
               int H,
               int radius,
               std::vector<uint32_t>* out) {
    constexpr int ds = 4;
    const int w = std::max(1, (W + ds - 1) / ds);
    const int h = std::max(1, (H + ds - 1) / ds);
    std::vector<uint32_t> a((size_t)w * h), b((size_t)w * h);
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            int sr = 0, sg = 0, sb = 0, n = 0;
            for (int yy = y * ds; yy < std::min(H, y * ds + ds); yy++) {
                for (int xx = x * ds; xx < std::min(W, x * ds + ds); xx++) {
                    const uint32_t c = src[(size_t)yy * W + xx];
                    sr += (int)((c >> 16) & 255);
                    sg += (int)((c >> 8) & 255);
                    sb += (int)(c & 255);
                    n++;
                }
            }
            n = std::max(n, 1);
            a[(size_t)y * w + x] = 0xFF000000u | ((uint32_t)(sr / n) << 16) |
                                   ((uint32_t)(sg / n) << 8) |
                                   (uint32_t)(sb / n);
        }
    }
    const int r = std::max(1, radius / ds);
    for (int pass = 0; pass < 2; pass++) {
        FrostBlurLines(a.data(), b.data(), h, w, 1, (size_t)w, r);  // rows
        FrostBlurLines(b.data(), a.data(), w, h, (size_t)w, 1, r);  // columns
    }
    out->resize((size_t)W * H);
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            (*out)[(size_t)y * W + x] = SlashSample(
                a.data(), w, h, (x + 0.5f) / ds, (y + 0.5f) / ds);
        }
    }
}

constexpr int kFreezeT = 2047;  // arrival times go 0..kFreezeT

struct FreezeLut {
    float hole = 0;  // 0..1: how much of the pixel is past the front
    float xl = 0;    // ahead of the front: 0 at it ... 1 where the frost starts
    float xd = 0;    // behind the front: 0 at it ... 1 where it has thawed
    float rim = 0;   // cold glow around the front
    float core = 0;  // its bright thin line
};

struct IceSpark {
    float x = 0, y = 0, vx = 0, vy = 0, age = 0, life = 1, size = 1, phase = 0;
};

struct FreezeAnim;
DWORD WINAPI FreezeWorker(LPVOID parameter);

struct FreezeJob {
    FreezeAnim* self;
    int tvLo, tvHi, P, tick;
};

struct FreezeAnim {
    SIZE size{};
    double lengthSeconds = 1.0;
    double lastT = 0;
    float sc = 1;
    int lead = 0, trail = 0;  // buckets: ahead of the front / behind it
    int lastP = 0;
    std::vector<uint32_t> oldPx, newPx, oldFrost, newFrost, frame;
    std::vector<uint32_t> order;   // pixels sorted by arrival time
    std::vector<uint32_t> bstart;  // where each arrival time starts in `order`
    std::vector<uint8_t> nz;       // smooth noise per pixel (thaw patches)
    std::vector<uint8_t> grain;    // blocky random per pixel (flecks, glints)
    std::vector<FreezeLut> lut;
    std::vector<IceSpark> sparks;
    float twinkle[256] = {};
    std::mt19937 rng{std::random_device{}()};
    ComPtr<ID2D1Bitmap> reveal;

    static uint32_t Pack(float R, float G, float B) {
        return 0xFF000000u |
               ((uint32_t)std::clamp((int)R, 0, 255) << 16) |
               ((uint32_t)std::clamp((int)G, 0, 255) << 8) |
               (uint32_t)std::clamp((int)B, 0, 255);
    }

    static float Sstep(float e0, float e1, float v) {
        const float t = std::clamp((v - e0) / (e1 - e0), 0.0f, 1.0f);
        return t * t * (3 - 2 * t);
    }

    // One side of the front: the picture, frosted by F (0 = clear, 1 = solid
    // frost), with a shine on the frost's edges and twinkling glints.
    uint32_t Frost(uint32_t clean,
                   uint32_t frosted,
                   float F,
                   uint8_t g,
                   uint8_t nzv,
                   int tick) const {
        if (F <= 0.002f) {
            return clean;
        }
        const uint32_t col =
            F >= 0.998f ? frosted
                        : SlashLerp(clean, frosted, (uint32_t)(F * 256.0f));
        const float e = 4.0f * F * (1.0f - F);
        const bool glint = g >= 244 && F > 0.35f;
        if (e < 0.03f && !glint) {
            return col;
        }
        float R = (float)((col >> 16) & 255);
        float G = (float)((col >> 8) & 255);
        float B = (float)(col & 255);
        R += 55.0f * e;
        G += 85.0f * e;
        B += 105.0f * e;
        if (glint) {
            const float k =
                170.0f * F *
                twinkle[(tick + (int)g * 37 + (int)nzv * 11) & 255];
            R += k;
            G += k;
            B += k;
        }
        return Pack(R, G, B);
    }

    uint32_t Shade(uint32_t idx, const FreezeLut& L, int tick) const {
        const uint8_t nzv = nz[idx];
        const uint8_t g = grain[idx];
        const float nzf = nzv * (1.0f / 255.0f);
        const float gf = g * (1.0f / 255.0f);
        uint32_t a = 0, b = 0;
        if (L.hole < 0.999f) {
            // The old wallpaper, flecks of frost creeping in.
            const float thr = 0.15f + 0.73f * 0.5f * (nzf + gf);
            const float F = 1.0f - Sstep(thr - 0.12f, thr + 0.12f, L.xl);
            a = Frost(oldPx[idx], oldFrost[idx], F, g, nzv, tick);
        }
        if (L.hole > 0.001f) {
            // The new wallpaper, thawing in patches.
            const float thr = 0.12f + 0.72f * (0.8f * nzf + 0.2f * gf);
            const float F = 1.0f - Sstep(thr - 0.12f, thr + 0.12f, L.xd);
            b = Frost(newPx[idx], newFrost[idx], F, g, nzv, tick);
        }
        uint32_t col =
            L.hole >= 0.999f ? b
            : L.hole <= 0.001f
                ? a
                : SlashLerp(a, b, (uint32_t)(L.hole * 256.0f));
        if (L.rim > 0.02f) {
            // The cold bright line along the front.
            float R = (float)((col >> 16) & 255);
            float G = (float)((col >> 8) & 255);
            float B = (float)(col & 255);
            R += 40.0f * L.rim + 90.0f * L.core;
            G += 95.0f * L.rim + 100.0f * L.core;
            B += 120.0f * L.rim + 110.0f * L.core;
            col = Pack(R, G, B);
        }
        return col;
    }

    // Updates the pixels of the burn-times tvLo..tvHi (different threads get
    // different ones).
    void Process(int tvLo, int tvHi, int P, int tick) {
        for (int tv = tvLo; tv <= tvHi; tv++) {
            const int s = tv - P;
            const uint32_t k0 = bstart[tv], k1 = bstart[tv + 1];
            if (s < -trail) {
                // Thawed: the clean new picture.
                for (uint32_t k = k0; k < k1; k++) {
                    const uint32_t idx = order[k];
                    frame[idx] = newPx[idx];
                }
                continue;
            }
            const FreezeLut& L = lut[(size_t)(s + trail)];
            for (uint32_t k = k0; k < k1; k++) {
                const uint32_t idx = order[k];
                frame[idx] = Shade(idx, L, tick);
            }
        }
    }

    // The heavy part (no drawing): both pictures and their frosted copies,
    // every pixel's arrival time, and the look-up tables.
    bool Prepare(IWICBitmapSource* newPicture,
                 const D2D1_RECT_F& newRect,
                 IWICBitmapSource* oldPicture,
                 const D2D1_RECT_F& oldRect,
                 SIZE monitorSize,
                 COLORREF background,
                 POINT ignition,
                 double seconds) {
        size = monitorSize;
        lengthSeconds = std::max(0.2, seconds);
        const int W = size.cx, H = size.cy;
        if (W <= 0 || H <= 0 || !newPicture) {
            return false;
        }
        const size_t N = (size_t)W * H;
        const uint32_t bg = 0xFF000000u |
                            ((uint32_t)GetRValue(background) << 16) |
                            ((uint32_t)GetGValue(background) << 8) |
                            (uint32_t)GetBValue(background);
        if (!SlashAnim::Compose(newPicture, newRect, size, bg, &newPx)) {
            return false;
        }
        // (No readable old picture = the plain background colour.)
        SlashAnim::Compose(oldPicture, oldRect, size, bg, &oldPx);
        if (oldPx.size() != newPx.size()) {
            oldPx.assign(newPx.size(), bg);
        }
        frame = oldPx;
        sc = std::max(1.0f, H / 1080.0f);

        // Frosted glass copies of both pictures: blurred, washed with ice blue.
        const int blurR = (int)std::lround(16 * sc);
        FrostBlur(oldPx, W, H, blurR, &oldFrost);
        FrostBlur(newPx, W, H, blurR, &newFrost);
        for (std::vector<uint32_t>* v : {&oldFrost, &newFrost}) {
            for (uint32_t& c : *v) {
                c = Pack((float)((c >> 16) & 255) * 0.58f + 86.0f,
                         (float)((c >> 8) & 255) * 0.58f + 97.0f,
                         (float)(c & 255) * 0.58f + 105.0f);
            }
        }

        auto rnd = [&](float a, float b) {
            return a + (b - a) * ((rng() & 0xFFFFFF) / 16777215.0f);
        };
        const float Wf = (float)W, Hf = (float)H;
        const float diag = std::hypot(Wf, Hf);

        // The crystals: the first where you pressed, the others a bit later.
        // Each grows faster along six arms (turned by its own angle).
        struct Crystal {
            float x, y, delay, speed, cs, sn;
        };
        std::vector<Crystal> crystals;
        auto addCrystal = [&](float x, float y, float delay, float speed) {
            const float a = rnd(0.0f, 1.0472f);
            crystals.push_back({x, y, delay, speed, std::cos(a), std::sin(a)});
        };
        addCrystal(std::clamp((float)ignition.x, 0.0f, Wf),
                   std::clamp((float)ignition.y, 0.0f, Hf), 0.0f, 1.0f);
        const int extra = 1 + (int)(rng() % 2);
        for (int i = 0; i < extra; i++) {
            addCrystal(rnd(0.1f * Wf, 0.9f * Wf), rnd(0.1f * Hf, 0.9f * Hf),
                       rnd(0.05f, 0.12f) * diag, rnd(0.85f, 1.1f));
        }

        InkNoise noise;
        const unsigned seed0 = (unsigned)rng();
        noise.Build(size, seed0);
        const int cell = std::max(2, (int)std::lround(3 * sc));
        const float amp0 = 20.0f * sc;
        std::vector<float> raw(N);
        nz.assign(N, 0);
        grain.assign(N, 0);
        float maxRaw = 1.0f;
        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                const size_t i = (size_t)y * W + x;
                const float n = noise.At((float)x, (float)y);  // -1..1
                float best = 1e30f;
                for (const Crystal& c : crystals) {
                    const float dx = (float)x - c.x;
                    const float dy = (float)y - c.y;
                    const float dist = std::sqrt(dx * dx + dy * dy);
                    float arms = 1.0f;
                    if (dist > 1.0f) {
                        // cos(6 * angle) from cos(angle): six arms.
                        const float cc = (dx * c.cs + dy * c.sn) / dist;
                        const float c2 = cc * cc, c4 = c2 * c2;
                        const float cos6 =
                            32.0f * c4 * c2 - 48.0f * c4 + 18.0f * c2 - 1.0f;
                        const float p = 0.5f + 0.5f * cos6;
                        arms = 1.0f + 0.5f * p * p * p;
                    }
                    best = std::min(best, c.delay + dist / (c.speed * arms));
                }
                float v = best + n * (amp0 + 0.07f * best);  // feathery edge
                v += (InkHash(x, y, seed0) - 0.5f) * 2.0f * sc;
                v = std::max(v, 0.0f);
                raw[i] = v;
                maxRaw = std::max(maxRaw, v);
                nz[i] = (uint8_t)std::clamp(
                    (int)((0.5f + 0.5f * std::clamp(n * 2.2f, -1.0f, 1.0f)) *
                          255.0f),
                    0, 255);
                grain[i] = (uint8_t)std::clamp(
                    (int)(InkHash(x / cell, y / cell, seed0 + 77u) * 255.0f), 0,
                    255);
            }
        }
        const float bk = (float)kFreezeT / maxRaw;  // buckets per pixel
        std::vector<uint16_t> T(N);
        for (size_t i = 0; i < N; i++) {
            T[i] = (uint16_t)std::clamp((int)std::lround(raw[i] * bk), 0,
                                        kFreezeT);
        }
        raw.clear();
        raw.shrink_to_fit();

        // Pixels sorted by arrival time.
        bstart.assign(kFreezeT + 2, 0);
        for (size_t i = 0; i < N; i++) {
            bstart[T[i] + 1]++;
        }
        for (int v = 0; v <= kFreezeT; v++) {
            bstart[v + 1] += bstart[v];
        }
        order.resize(N);
        std::vector<uint32_t> next(bstart.begin(),
                                   bstart.begin() + kFreezeT + 1);
        for (size_t i = 0; i < N; i++) {
            order[next[T[i]]++] = (uint32_t)i;
        }

        // How the look changes with the distance to the front (in buckets;
        // positive = still ahead of it, negative = behind it).
        const float featherB = std::max(1.0f, 1.3f * bk);
        const float rimB = std::max(1.5f, 5.0f * sc * bk);
        const float leadB = std::max(8.0f, 90.0f * sc * bk);
        const float trailB = 0.34f * (float)kFreezeT;
        lead = (int)std::ceil(leadB + featherB) + 2;
        trail = (int)std::ceil(trailB) + 2;
        lut.assign((size_t)(lead + trail + 1), FreezeLut{});
        for (int s = -trail; s <= lead; s++) {
            FreezeLut& L = lut[(size_t)(s + trail)];
            const float sf = (float)s;
            const float h =
                std::clamp((featherB - sf) / (2 * featherB), 0.0f, 1.0f);
            L.hole = h * h * (3 - 2 * h);
            L.xl = std::clamp(std::max(sf, 0.0f) / leadB, 0.0f, 1.0f);
            L.xd = std::clamp(std::max(-sf, 0.0f) / trailB, 0.0f, 1.0f);
            const float a = std::fabs(sf);
            L.rim = std::exp(-a / rimB);
            L.core = std::exp(-a / (0.35f * rimB));
        }
        // Glint twinkle: short bright pulses.
        for (int i = 0; i < 256; i++) {
            const float s = std::sin(i * (2.0f * 3.14159265f / 256.0f) * 2.0f);
            twinkle[i] = s > 0.0f ? std::pow(s, 6.0f) : 0.0f;
        }
        sparks.clear();
        lastT = 0;
        lastP = -lead - trail - 4;
        return true;
    }

    // Needs the render target (call between its Begin and Finish).
    bool CreateResources(ID2D1DCRenderTarget* target) {
        target->SetDpi(96.0f, 96.0f);  // (1 unit = 1 pixel)
        return SUCCEEDED(target->CreateBitmap(
            D2D1::SizeU((UINT32)size.cx, (UINT32)size.cy), nullptr, 0,
            D2D1::BitmapProperties(
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                  D2D1_ALPHA_MODE_PREMULTIPLIED),
                96.0f, 96.0f),
            reveal.GetAddressOf()));
    }

    void Release() {
        reveal.Reset();
        oldPx.clear();
        oldPx.shrink_to_fit();
        newPx.clear();
        newPx.shrink_to_fit();
        oldFrost.clear();
        oldFrost.shrink_to_fit();
        newFrost.clear();
        newFrost.shrink_to_fit();
        frame.clear();
        frame.shrink_to_fit();
        order.clear();
        order.shrink_to_fit();
        nz.clear();
        nz.shrink_to_fit();
        grain.clear();
        grain.shrink_to_fit();
        sparks.clear();
    }

    // time: 0..1 through the transition. Draws into the (already begun)
    // target.
    void Draw(ID2D1DCRenderTarget* target, double time) {
        if (!reveal || frame.empty() || bstart.empty()) {
            return;
        }
        const int W = size.cx;
        const double t = std::clamp(time, 0.0, 1.0);
        const double dt = std::clamp((t - lastT) * lengthSeconds, 0.0, 0.05);
        lastT = t;
        if (t >= 1.0) {
            frame = newPx;
            sparks.clear();
        } else {
            // The frost runs fast at first; the thaw is the slow last part.
            const double prog = 1.0 - std::pow(1.0 - t, 1.6);
            const int P = (int)std::lround(
                -(double)lead + prog * (double)(kFreezeT + lead + trail));
            const int tick = (int)(t * lengthSeconds * 540.0);
            const int lo = std::max(0, lastP - trail - 1);
            const int hi = std::min(kFreezeT, P + lead);
            if (lo <= hi) {
                // The rows of work are split between a few threads (by the
                // number of pixels, they don't overlap).
                const uint32_t pxLo = bstart[lo], pxHi = bstart[hi + 1];
                int n = (int)std::min<DWORD>(
                    4, std::max<DWORD>(
                           1, GetActiveProcessorCount(ALL_PROCESSOR_GROUPS)));
                if (pxHi - pxLo < 80000) {
                    n = 1;
                }
                int cut[5] = {lo, hi + 1, hi + 1, hi + 1, hi + 1};
                for (int i = 1; i < n; i++) {
                    const uint32_t want =
                        pxLo + (uint32_t)((uint64_t)(pxHi - pxLo) * i / n);
                    const auto it = std::lower_bound(
                        bstart.begin() + lo, bstart.begin() + hi + 2, want);
                    cut[i] = std::clamp((int)(it - bstart.begin()), cut[i - 1],
                                        hi + 1);
                }
                cut[n] = hi + 1;
                FreezeJob jobs[4];
                HANDLE threads[4];
                int started = 0;
                for (int i = 1; i < n; i++) {
                    if (cut[i] >= cut[i + 1]) {
                        continue;
                    }
                    jobs[i] = {this, cut[i], cut[i + 1] - 1, P, tick};
                    HANDLE th = CreateThread(nullptr, 0, FreezeWorker, &jobs[i],
                                             0, nullptr);
                    if (th) {
                        threads[started++] = th;
                    } else {
                        Process(cut[i], cut[i + 1] - 1, P, tick);
                    }
                }
                Process(cut[0], cut[1] - 1, P, tick);
                if (started) {
                    WaitForMultipleObjects((DWORD)started, threads, TRUE,
                                           INFINITE);
                    for (int i = 0; i < started; i++) {
                        CloseHandle(threads[i]);
                    }
                }
            }
            lastP = P;

            // Ice dust leaves the front and drifts down.
            auto rnd = [&](float a, float b) {
                return a + (b - a) * ((rng() & 0xFFFFFF) / 16777215.0f);
            };
            if (P >= 0 && P <= kFreezeT && dt > 0.0) {
                const uint32_t cnt = bstart[P + 1] - bstart[P];
                if (cnt > 0) {
                    const float want = std::min(
                        22.0f, (float)cnt * 0.007f * (float)(dt * 60.0));
                    int n = (int)want;
                    if ((rng() & 0xFFFF) / 65535.0f < want - (float)n) {
                        n++;
                    }
                    for (int i = 0; i < n && sparks.size() < 500; i++) {
                        const uint32_t idx = order[bstart[P] + rng() % cnt];
                        IceSpark sp;
                        sp.x = (float)(idx % (uint32_t)W);
                        sp.y = (float)(idx / (uint32_t)W);
                        sp.vx = rnd(-25.0f, 25.0f) * sc;
                        sp.vy = rnd(-20.0f, 40.0f) * sc;
                        sp.life = rnd(0.5f, 1.2f);
                        sp.size = rnd(1.2f, 2.8f) * sc;
                        sp.phase = rnd(0.0f, 6.28f);
                        sparks.push_back(sp);
                    }
                }
            }
            for (IceSpark& sp : sparks) {
                sp.age += (float)dt;
                sp.vx += std::sin(sp.age * 5.0f + sp.phase) * 30.0f * sc *
                         (float)dt;  // sways
                sp.vy += 20.0f * sc * (float)dt;  // sinks
                sp.x += sp.vx * (float)dt;
                sp.y += sp.vy * (float)dt;
            }
            sparks.erase(std::remove_if(sparks.begin(), sparks.end(),
                                        [](const IceSpark& s) {
                                            return s.age >= s.life;
                                        }),
                         sparks.end());
        }
        reveal->CopyFromMemory(nullptr, frame.data(), (UINT32)size.cx * 4);
        target->DrawBitmap(reveal.Get(),
                           D2D1::RectF(0, 0, (float)size.cx, (float)size.cy),
                           1.0f,
                           D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
        if (t < 1.0 && !sparks.empty()) {
            ComPtr<ID2D1SolidColorBrush> brush;
            target->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1),
                                          brush.GetAddressOf());
            if (brush) {
                const float u =
                    (float)std::clamp((t - 0.90) / 0.10, 0.0, 1.0);
                const float endFade = 1.0f - u * u * (3 - 2 * u);
                for (const IceSpark& sp : sparks) {
                    const float p = sp.age / sp.life;
                    const float tw =
                        0.55f + 0.45f * std::sin(sp.age * 28.0f + sp.phase);
                    const float a =
                        std::pow(1.0f - p, 0.8f) * tw * endFade;
                    if (a <= 0.01f) {
                        continue;
                    }
                    const float rad = sp.size * (1.0f - 0.3f * p);
                    const D2D1_POINT_2F c = D2D1::Point2F(sp.x, sp.y);
                    brush->SetColor(D2D1::ColorF(0.55f, 0.82f, 1.0f, 0.10f * a));
                    target->FillEllipse(D2D1::Ellipse(c, rad * 3.0f, rad * 3.0f),
                                        brush.Get());
                    // A four-point glint.
                    brush->SetColor(D2D1::ColorF(0.85f, 0.95f, 1.0f, 0.8f * a));
                    const float arm = rad * 2.6f;
                    const float wd = std::max(1.0f, rad * 0.5f);
                    target->DrawLine(D2D1::Point2F(sp.x - arm, sp.y),
                                     D2D1::Point2F(sp.x + arm, sp.y),
                                     brush.Get(), wd);
                    target->DrawLine(D2D1::Point2F(sp.x, sp.y - arm),
                                     D2D1::Point2F(sp.x, sp.y + arm),
                                     brush.Get(), wd);
                    brush->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.95f * a));
                    target->FillEllipse(
                        D2D1::Ellipse(c, rad * 0.9f, rad * 0.9f), brush.Get());
                }
            }
        }
    }
};

DWORD WINAPI FreezeWorker(LPVOID parameter) {
    auto* job = (FreezeJob*)parameter;
    job->self->Process(job->tvLo, job->tvHi, job->P, job->tick);
    return 0;
}

// ---------------------------------------------------------------------------
// The dust transition. The old wallpaper crumbles into thousands of its own
// grains that the wind carries away; the new wallpaper is left behind.
// Without a subject the crumbling is a wind-swept wave. With a subject (the
// cut-out PNG Ink uses) it starts on the subject's outline: the subject
// appears first, then the crumbling spreads outward over the rest.
//
// Like Ink / Burn, every pixel gets an arrival time once, up front, and a
// frame only touches the pixels near "now". The grains are drawn straight
// into the frame's pixels.
// ---------------------------------------------------------------------------

constexpr int kDustT = 2047;                 // arrival times go 0..kDustT
constexpr int kDustFeather = 4;              // soft edge of each pixel's change
constexpr double kDustFront = 0.68;          // share of the time the crumbling takes
constexpr size_t kDustMaxParticles = 160000;

struct DustParticle {
    float x, y, vx, vy, age, life, phase;
    uint32_t color;
    int size;
};

struct DustAnim {
    SIZE size{};
    double lengthSeconds = 1.0;
    double lastT = 0;
    float sc = 1;
    bool subject = false;
    int lastP = -kDustFeather - 1;
    int spawnP = -1;
    int step = 16;  // one pixel in `step` of the crumbling edge becomes a grain
    std::vector<uint32_t> oldPx, newPx, frame, shown;
    std::vector<uint32_t> order;   // pixels sorted by arrival time
    std::vector<uint32_t> bstart;  // where each arrival time starts in `order`
    std::vector<DustParticle> parts;
    uint16_t alphaLut[2 * kDustFeather + 1] = {};
    uint8_t rimLut[2 * kDustFeather + 1] = {};
    std::mt19937 rng{std::random_device{}()};
    ComPtr<ID2D1Bitmap> reveal;

    // The heavy part (no drawing): both pictures, the subject's outline and
    // every pixel's arrival time.
    bool Prepare(IWICImagingFactory* wic,
                 IWICBitmapSource* newPicture,
                 const D2D1_RECT_F& newRect,
                 IWICBitmapSource* oldPicture,
                 const D2D1_RECT_F& oldRect,
                 SIZE monitorSize,
                 COLORREF background,
                 DESKTOP_WALLPAPER_POSITION position,
                 const std::wstring& subjectPath,
                 double seconds) {
        size = monitorSize;
        lengthSeconds = std::max(0.2, seconds);
        const int W = size.cx, H = size.cy;
        if (W <= 0 || H <= 0 || !newPicture) {
            return false;
        }
        const size_t N = (size_t)W * H;
        const uint32_t bg = 0xFF000000u |
                            ((uint32_t)GetRValue(background) << 16) |
                            ((uint32_t)GetGValue(background) << 8) |
                            (uint32_t)GetBValue(background);
        if (!SlashAnim::Compose(newPicture, newRect, size, bg, &newPx)) {
            return false;
        }
        // (No readable old picture = the plain background colour.)
        SlashAnim::Compose(oldPicture, oldRect, size, bg, &oldPx);
        if (oldPx.size() != newPx.size()) {
            oldPx.assign(newPx.size(), bg);
        }
        frame = oldPx;
        shown = oldPx;
        sc = std::max(1.0f, H / 1080.0f);
        const float minDim = (float)std::min(W, H);
        const unsigned seed0 = (unsigned)rng();
        InkNoise noise;
        noise.Build(size, seed0);
        std::vector<float> raw(N, 0.0f);  // arrival time, in pixels

        // The subject's cutout (the same one Ink uses).
        std::vector<uint8_t> mask;
        subject = false;
        if (!subjectPath.empty()) {
            D2D1_RECT_F place{};
            ComPtr<IWICBitmapSource> pic = LoadWallpaperPicture(
                wic, subjectPath.c_str(), size, position, &place);
            UINT sw = 0, sh = 0;
            size_t covered = 0;
            if (pic && SUCCEEDED(pic->GetSize(&sw, &sh)) && sw && sh) {
                std::vector<uint32_t> sp((size_t)sw * sh);
                if (SUCCEEDED(pic->CopyPixels(nullptr, sw * 4,
                                              (UINT)(sp.size() * 4),
                                              (BYTE*)sp.data()))) {
                    mask.assign(N, 0);
                    const int sx0 = (int)std::floor(place.left);
                    const int sy0 = (int)std::floor(place.top);
                    for (int y = 0; y < (int)sh; y++) {
                        const int dy = y + sy0;
                        if (dy < 0 || dy >= H) {
                            continue;
                        }
                        for (int x = 0; x < (int)sw; x++) {
                            const int dx = x + sx0;
                            if (dx >= 0 && dx < W &&
                                (sp[(size_t)y * sw + x] >> 24) >= 128) {
                                mask[(size_t)dy * W + dx] = 1;
                                covered++;
                            }
                        }
                    }
                }
            }
            // (A picture with no transparency, or almost nothing in it, has
            // no subject.)
            subject = !mask.empty() && covered > N / 500 &&
                      covered < N * 97 / 100;
        }

        if (subject) {
            // Distance to the outline. The inside goes faster, so the subject
            // is complete well before the rest of the picture.
            std::vector<float> d(N, 1e9f), u(N, 0.0f);
            size_t seeds = 0;
            for (int y = 0; y < H; y++) {
                for (int x = 0; x < W; x++) {
                    const size_t i = (size_t)y * W + x;
                    if (!mask[i]) {
                        continue;
                    }
                    const bool edge = (x > 0 && !mask[i - 1]) ||
                                      (x < W - 1 && !mask[i + 1]) ||
                                      (y > 0 && !mask[i - W]) ||
                                      (y < H - 1 && !mask[i + W]);
                    if (edge) {
                        d[i] = 0;
                        seeds++;
                    }
                }
            }
            if (!seeds) {
                subject = false;
            } else {
                InkChamfer(W, H, d, u);
                for (size_t i = 0; i < N; i++) {
                    raw[i] = mask[i] ? d[i] * 0.55f : d[i];
                }
            }
        }
        mask.clear();
        mask.shrink_to_fit();

        if (!subject) {
            // A wave across the screen, tilted a little, going with the wind.
            const float ang = -0.32f;
            const float dx = std::cos(ang), dy = std::sin(ang);
            const float projMin = std::min(
                {0.0f, (float)W * dx, (float)H * dy, (float)W * dx + (float)H * dy});
            for (int y = 0; y < H; y++) {
                for (int x = 0; x < W; x++) {
                    raw[(size_t)y * W + x] =
                        (float)x * dx + (float)y * dy - projMin;
                }
            }
        }

        // Ragged, clumpy, grainy edge: big noise, patches of ~20 px, and
        // blocky grain, spread over a wide crumbling band.
        const float ampBase = (subject ? 9.0f : 26.0f) * sc;
        const float bandW = (subject ? 0.075f : 0.13f) * minDim;
        const float patchScale = 20.0f * sc;
        const int cell = std::max(2, (int)std::lround(2.2f * sc));
        float maxRaw = 1.0f;
        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                const size_t i = (size_t)y * W + x;
                const float e = raw[i];
                const float n = noise.At((float)x, (float)y);  // -1..1
                const float patch =
                    InkValueNoise((float)x / patchScale + 5.3f,
                                  (float)y / patchScale + 1.7f, seed0 + 11u) -
                    0.5f;
                const float grain =
                    InkHash(x / cell, y / cell, seed0 + 7u) - 0.5f;
                float v = e + 0.75f * bandW + n * (ampBase + 0.08f * e) +
                          (0.55f * grain + 0.95f * patch) * bandW;
                v = std::max(v, 0.0f);
                raw[i] = v;
                maxRaw = std::max(maxRaw, v);
            }
        }
        std::vector<uint16_t> T(N);
        const float bk = (float)kDustT / maxRaw;
        for (size_t i = 0; i < N; i++) {
            T[i] = (uint16_t)std::clamp((int)std::lround(raw[i] * bk), 0,
                                        kDustT);
        }
        raw.clear();
        raw.shrink_to_fit();

        // Pixels sorted by arrival time.
        bstart.assign(kDustT + 2, 0);
        for (size_t i = 0; i < N; i++) {
            bstart[T[i] + 1]++;
        }
        for (int v = 0; v <= kDustT; v++) {
            bstart[v + 1] += bstart[v];
        }
        order.resize(N);
        std::vector<uint32_t> next(bstart.begin(), bstart.begin() + kDustT + 1);
        for (size_t i = 0; i < N; i++) {
            order[next[T[i]]++] = (uint32_t)i;
        }

        // The soft edge of a pixel's change, and a faint glint on it.
        for (int dd = -kDustFeather; dd <= kDustFeather; dd++) {
            const float s = (dd + kDustFeather) / (2.0f * kDustFeather);
            const float e = s * s * (3 - 2 * s);
            alphaLut[dd + kDustFeather] = (uint16_t)std::lround(e * 256.0f);
            rimLut[dd + kDustFeather] =
                (uint8_t)std::lround(4.0f * e * (1.0f - e) * 34.0f);
        }
        step = std::max(1, (int)(N / 150000));
        parts.clear();
        lastT = 0;
        lastP = -kDustFeather - 1;
        spawnP = -1;
        return true;
    }

    // Needs the render target (call between its Begin and Finish).
    bool CreateResources(ID2D1DCRenderTarget* target) {
        target->SetDpi(96.0f, 96.0f);  // (1 unit = 1 pixel)
        return SUCCEEDED(target->CreateBitmap(
            D2D1::SizeU((UINT32)size.cx, (UINT32)size.cy), nullptr, 0,
            D2D1::BitmapProperties(
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                  D2D1_ALPHA_MODE_PREMULTIPLIED),
                96.0f, 96.0f),
            reveal.GetAddressOf()));
    }

    void Release() {
        reveal.Reset();
        oldPx.clear();
        oldPx.shrink_to_fit();
        newPx.clear();
        newPx.shrink_to_fit();
        frame.clear();
        frame.shrink_to_fit();
        shown.clear();
        shown.shrink_to_fit();
        order.clear();
        order.shrink_to_fit();
        parts.clear();
        parts.shrink_to_fit();
    }

    // time: 0..1 through the transition. Draws into the (already begun)
    // target.
    void Draw(ID2D1DCRenderTarget* target, double time) {
        if (!reveal || frame.empty() || bstart.empty()) {
            return;
        }
        const int W = size.cx, H = size.cy;
        const double t = std::clamp(time, 0.0, 1.0);
        const double dt = std::clamp((t - lastT) * lengthSeconds, 0.0, 0.05);
        lastT = t;
        if (t >= 1.0) {
            shown = newPx;
            parts.clear();
        } else {
            // The crumbling runs for the first part of the time; the rest is
            // the last grains blowing away.
            const double x = std::clamp(t / kDustFront, 0.0, 1.0);
            const double prog = x * x * (3 - 2 * x);
            const int P = (int)std::lround(
                            prog * (double)(kDustT + 2 * kDustFeather)) -
                          kDustFeather;
            const int lo = std::max(0, lastP - kDustFeather);
            const int hi = std::min(kDustT, P + kDustFeather);
            for (int tv = lo; tv <= hi; tv++) {
                const int diff =
                    std::clamp(P - tv, -kDustFeather, kDustFeather);
                const uint32_t a = alphaLut[diff + kDustFeather];
                const uint32_t rim = rimLut[diff + kDustFeather];
                for (uint32_t k = bstart[tv]; k < bstart[tv + 1]; k++) {
                    const uint32_t idx = order[k];
                    uint32_t c = a >= 256 ? newPx[idx]
                                 : a == 0 ? oldPx[idx]
                                          : SlashLerp(oldPx[idx], newPx[idx], a);
                    if (rim) {
                        const uint32_t r =
                            std::min<uint32_t>(255, ((c >> 16) & 255) + rim);
                        const uint32_t g =
                            std::min<uint32_t>(255, ((c >> 8) & 255) + rim);
                        const uint32_t b =
                            std::min<uint32_t>(255, (c & 255) + rim);
                        c = 0xFF000000u | (r << 16) | (g << 8) | b;
                    }
                    frame[idx] = c;
                }
            }
            lastP = P;

            // Grains leave the crumbling edge (the old pixel's own colour).
            auto rnd = [&](float a, float b) {
                return a + (b - a) * ((rng() & 0xFFFFFF) / 16777215.0f);
            };
            if (dt > 0.0) {
                const float remain = (float)((1.0 - t) * lengthSeconds);
                const int upTo = std::min(kDustT, P);
                for (int tv = std::max(0, spawnP + 1); tv <= upTo; tv++) {
                    const uint32_t k0 = bstart[tv], k1 = bstart[tv + 1];
                    if (k1 <= k0) {
                        continue;
                    }
                    for (uint32_t k = k0 + (uint32_t)(rng() % (unsigned)step);
                         k < k1; k += (uint32_t)step) {
                        if (parts.size() >= kDustMaxParticles) {
                            break;
                        }
                        const uint32_t idx = order[k];
                        DustParticle p{};
                        p.x = (float)(idx % (uint32_t)W);
                        p.y = (float)(idx / (uint32_t)W);
                        const float speed = rnd(140.0f, 540.0f) * sc;
                        p.vx = 0.949f * speed + rnd(-40.0f, 40.0f) * sc;
                        p.vy = -0.314f * speed + rnd(-90.0f, 50.0f) * sc;
                        p.age = 0;
                        p.life = std::min(rnd(0.55f, 1.25f),
                                          std::max(0.15f, remain * 0.97f));
                        p.phase = rnd(0.0f, 6.28f);
                        p.color = oldPx[idx];
                        p.size = std::clamp(
                            (int)std::lround(rnd(1.3f, 2.9f) * sc), 1, 6);
                        parts.push_back(p);
                    }
                }
                spawnP = std::max(spawnP, upTo);
            }

            // Move the grains: they start slowly, then the wind takes them.
            size_t keep = 0;
            for (size_t i = 0; i < parts.size(); i++) {
                DustParticle p = parts[i];
                p.age += (float)dt;
                if (p.age >= p.life) {
                    continue;
                }
                const float ramp = std::min(1.0f, p.age * 3.5f);
                p.x += p.vx * ramp * (float)dt;
                p.y += (p.vy * ramp +
                        std::sin(p.age * 7.0f + p.phase) * 40.0f * sc) *
                       (float)dt;
                parts[keep++] = p;
            }
            parts.resize(keep);

            // The frame, plus the grains on top of it.
            shown = frame;
            for (const DustParticle& p : parts) {
                const float q = p.age / p.life;
                const uint32_t a256 = (uint32_t)((1.0f - q * q) * 256.0f);
                if (a256 < 6) {
                    continue;
                }
                const int x0 = (int)p.x, y0 = (int)p.y;
                const uint32_t col = p.color | 0xFF000000u;
                for (int yy = std::max(0, y0); yy < std::min(H, y0 + p.size);
                     yy++) {
                    uint32_t* row = shown.data() + (size_t)yy * W;
                    for (int xx = std::max(0, x0);
                         xx < std::min(W, x0 + p.size); xx++) {
                        row[xx] = SlashLerp(row[xx], col, a256);
                    }
                }
            }
        }
        reveal->CopyFromMemory(nullptr, shown.data(), (UINT32)size.cx * 4);
        target->DrawBitmap(reveal.Get(),
                           D2D1::RectF(0, 0, (float)size.cx, (float)size.cy),
                           1.0f,
                           D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
    }
};

// ---------------------------------------------------------------------------
// Video-to-video Fast Wallpaper Changer transition adapter
// ---------------------------------------------------------------------------
// The photo backend above already contains the complete transition library.
// This adapter gives that same library two WIC frames captured from the D3D11
// video swap chain: the outgoing frame is captured before SetSource(), and the
// incoming frame is captured after the first successful presentation. The
// animation therefore never treats a video file as a photo and never blocks
// Media Foundation while it is opening the next source.
static void PlaceTransitionWindow(HWND window, bool coverWidgets);

struct VideoTransitionState {
    HWND window = nullptr;
    SIZE size{};
    POINT position{};
    bool waitingForFrame = false;
    DWORD startTick = 0;
    int mode = (int)Transition::Circle;
    int durationMs = 650;
    ComPtr<IWICBitmap> oldFrame;
    ComPtr<IWICBitmap> newFrame;
    ComPtr<ID2D1Factory> factory;
    LayeredCanvas canvas;
    ComPtr<ID2D1Bitmap> oldBitmap;
    ComPtr<ID2D1Bitmap> newBitmap;
    SlashAnim slash;
    WhipAnim whip;
    GlitchAnim glitch;
    WarpAnim warp;
    BurnAnim burn;
    FreezeAnim freeze;
    DustAnim dust;
    InkAnim ink;
    bool specializedReady = false;

    void ResetAnimation() {
        slash.Release();
        whip.Release();
        glitch.Release();
        warp.Release();
        burn.Release();
        freeze.Release();
        dust.Release();
        ink.Release();
        oldBitmap.Reset();
        newBitmap.Reset();
        newFrame.Reset();
        oldFrame.Reset();
        canvas.Destroy();
        factory.Reset();
        specializedReady = false;
    }
};

static VideoTransitionState g_videoTransition;

static void PositionVideoTransitionWindow() {
    if (!g_videoTransition.window || !g_wallpaperWnd)
        return;
    RECT r{};
    if (GetWindowRect(g_wallpaperWnd, &r)) {
        g_videoTransition.position = {r.left, r.top};
        g_videoTransition.size = {r.right - r.left, r.bottom - r.top};
        SetWindowPos(g_videoTransition.window, HWND_TOP, r.left, r.top,
                     g_videoTransition.size.cx, g_videoTransition.size.cy,
                     SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
}

static void DestroyVideoTransitionRenderer() {
    if (g_wallpaperWnd)
        KillTimer(g_wallpaperWnd, kVideoTransitionTimerId);
    if (g_videoTransition.window) {
        DestroyWindow(g_videoTransition.window);
        g_videoTransition.window = nullptr;
    }
    g_videoTransition.waitingForFrame = false;
    g_videoTransition.startTick = 0;
    g_videoTransition.ResetAnimation();
}

static void DrawVideoTransitionFrame(double t) {
    auto& v = g_videoTransition;
    if (!v.window || !v.canvas.Begin(v.size))
        return;
    ID2D1DCRenderTarget* target = v.canvas.target.Get();
    const float w = (float)v.size.cx, h = (float)v.size.cy;
    const D2D1_RECT_F full{0, 0, w, h};
    const float k = (float)(t < 0.5 ? 4 * t * t * t
                                   : 1 - std::pow(-2 * t + 2, 3) / 2);
    auto draw = [&](ID2D1Bitmap* bitmap, float opacity, float x = 0.0f) {
        if (bitmap)
            target->DrawBitmap(bitmap, {x, 0, x + w, h}, opacity,
                               D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
    };
    switch ((Transition)v.mode) {
    case Transition::Circle: {
        ComPtr<ID2D1EllipseGeometry> circle;
        ComPtr<ID2D1Layer> layer;
        const D2D1_POINT_2F center{w / 2.0f, h / 2.0f};
        const float reach = std::hypot((std::max)(center.x, w - center.x),
                                       (std::max)(center.y, h - center.y));
        if (SUCCEEDED(v.factory->CreateEllipseGeometry(
                D2D1::Ellipse(center, reach * k, reach * k),
                circle.GetAddressOf())) &&
            SUCCEEDED(target->CreateLayer(nullptr, layer.GetAddressOf()))) {
            target->PushLayer(D2D1::LayerParameters(full, circle.Get()),
                              layer.Get());
            draw(v.newBitmap.Get(), 1.0f);
            target->PopLayer();
        }
        break;
    }
    case Transition::Slide:
        draw(v.oldBitmap.Get(), 1.0f, -w * k);
        draw(v.newBitmap.Get(), 1.0f, w * (1.0f - k));
        break;
    case Transition::Zoom:
        draw(v.oldBitmap.Get(), 1.0f - k);
        target->SetTransform(D2D1::Matrix3x2F::Scale(
            1.12f - 0.12f * k, 1.12f - 0.12f * k,
            D2D1::Point2F(w / 2, h / 2)));
        draw(v.newBitmap.Get(), k);
        target->SetTransform(D2D1::Matrix3x2F::Identity());
        break;
    case Transition::Slash:
        if (v.specializedReady) v.slash.Draw(target, t); else goto fade;
        break;
    case Transition::Whip:
        if (v.specializedReady) v.whip.Draw(target, t); else goto fade;
        break;
    case Transition::Glitch:
        if (v.specializedReady) v.glitch.Draw(target, t); else goto fade;
        break;
    case Transition::Warp:
        if (v.specializedReady) v.warp.Draw(target, t); else goto fade;
        break;
    case Transition::Burn:
        if (v.specializedReady) v.burn.Draw(target, t); else goto fade;
        break;
    case Transition::Freeze:
        if (v.specializedReady) v.freeze.Draw(target, t); else goto fade;
        break;
    case Transition::Dust:
        if (v.specializedReady) v.dust.Draw(target, t); else goto fade;
        break;
    case Transition::Ink:
        if (v.specializedReady) v.ink.Draw(target, t); else goto fade;
        break;
    default:
    fade:
        draw(v.oldBitmap.Get(), 1.0f - k);
        draw(v.newBitmap.Get(), k);
        break;
    }
    v.canvas.End(v.window, v.position, 255);
}

static void PrepareVideoTransitionAnimation() {
    auto& v = g_videoTransition;
    if (!v.oldFrame || !v.newFrame ||
        FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                                 v.factory.GetAddressOf())) ||
        !v.canvas.Create(v.factory.Get()) || !v.canvas.Begin(v.size)) {
        return;
    }
    v.canvas.target->CreateBitmapFromWicBitmap(v.oldFrame.Get(), nullptr,
                                               v.oldBitmap.GetAddressOf());
    v.canvas.target->CreateBitmapFromWicBitmap(v.newFrame.Get(), nullptr,
                                               v.newBitmap.GetAddressOf());
    v.canvas.Finish();
    const D2D1_RECT_F rect{0, 0, (float)v.size.cx, (float)v.size.cy};
    const COLORREF black = RGB(0, 0, 0);
    bool ready = false;
    switch ((Transition)v.mode) {
    case Transition::Slash:
        ready = v.slash.Prepare(v.newFrame.Get(), rect, v.oldFrame.Get(),
                                rect, v.size, black) &&
                v.slash.CreateResources(v.canvas.target.Get());
        break;
    case Transition::Whip:
        ready = v.whip.Prepare(v.newFrame.Get(), rect, v.oldFrame.Get(),
                               rect, v.size, black) &&
                v.whip.CreateResources(v.canvas.target.Get());
        break;
    case Transition::Glitch:
        ready = v.glitch.Prepare(v.newFrame.Get(), rect, v.oldFrame.Get(),
                                 rect, v.size, black) &&
                v.glitch.CreateResources(v.canvas.target.Get());
        break;
    case Transition::Warp:
        ready = v.warp.Prepare(v.newFrame.Get(), rect, v.oldFrame.Get(),
                               rect, v.size, black) &&
                v.warp.CreateResources(v.canvas.target.Get());
        break;
    case Transition::Burn:
        ready = v.burn.Prepare(v.newFrame.Get(), rect, v.oldFrame.Get(), rect,
                               v.size, black,
                               POINT{v.size.cx / 2, v.size.cy / 2},
                               v.durationMs / 1000.0) &&
                v.burn.CreateResources(v.canvas.target.Get());
        break;
    case Transition::Freeze:
        ready = v.freeze.Prepare(v.newFrame.Get(), rect, v.oldFrame.Get(),
                                 rect, v.size, black,
                                 POINT{v.size.cx / 2, v.size.cy / 2},
                                 v.durationMs / 1000.0) &&
                v.freeze.CreateResources(v.canvas.target.Get());
        break;
    case Transition::Dust:
        ready = v.dust.Prepare(nullptr, v.newFrame.Get(), rect,
                               v.oldFrame.Get(), rect, v.size, black,
                               DWPOS_FILL, L"", v.durationMs / 1000.0) &&
                v.dust.CreateResources(v.canvas.target.Get());
        break;
    default:
        break;
    }
    v.specializedReady = ready;
}

static void BeginVideoTransitionRenderer() {
    DestroyVideoTransitionRenderer();
    if (g_videoTransitionMs.load() <= 0 || !g_wallpaperWnd)
        return;
    g_videoTransition.oldFrame = g_player.CaptureFrame();
    if (!g_videoTransition.oldFrame)
        return;
    g_videoTransition.mode = std::clamp(g_videoTransitionMode.load(), 0,
                                        (int)Transition::Dust);
    g_videoTransition.durationMs = (std::max)(1, g_videoTransitionMs.load());
    g_videoTransition.window = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        L"STATIC", nullptr, WS_POPUP, 0, 0, 1, 1, nullptr, nullptr,
        g_modInstance, nullptr);
    if (!g_videoTransition.window)
        return;
    PositionVideoTransitionWindow();
    SetLayeredWindowAttributes(g_videoTransition.window, 0, 255, LWA_ALPHA);
    ShowWindow(g_videoTransition.window, SW_SHOWNOACTIVATE);
    PlaceTransitionWindow(g_videoTransition.window, true);
    g_videoTransition.waitingForFrame = true;
    SetTimer(g_wallpaperWnd, kVideoTransitionTimerId, 16, nullptr);
}

static void VideoTransitionOnFirstFrameRenderer() {
    auto& v = g_videoTransition;
    if (!v.window || !v.waitingForFrame)
        return;
    v.newFrame = g_player.CaptureFrame();
    if (!v.newFrame) {
        DestroyVideoTransitionRenderer();
        return;
    }
    PrepareVideoTransitionAnimation();
    v.waitingForFrame = false;
    v.startTick = GetTickCount();
    DrawVideoTransitionFrame(0.0);
}

static void VideoTransitionTickRenderer() {
    auto& v = g_videoTransition;
    if (!v.window)
        return;
    PositionVideoTransitionWindow();
    if (v.waitingForFrame || !v.startTick)
        return;
    const DWORD elapsed = GetTickCount() - v.startTick;
    const double t = std::clamp((double)elapsed / v.durationMs, 0.0, 1.0);
    DrawVideoTransitionFrame(t);
    if (t >= 1.0)
        DestroyVideoTransitionRenderer();
}

struct WallpaperChange {
    std::wstring path;
    RECT monitor;
    Transition transition;
    // Where a circle grows from (on the screen).
    POINT origin;
    double seconds;
    // Ink transition: the cut-out of the subject (empty = ink drops).
    std::wstring subject;
};

// ---- Z-order helpers: put the transition above the clock widget and the YASB bar ----

// True if window `a` is higher in the z-order than window `b`.
static bool ZIsAbove(HWND a, HWND b) {
    int guard = 0;
    for (HWND w = GetWindow(a, GW_HWNDNEXT); w && guard < 2000;
         w = GetWindow(w, GW_HWNDNEXT), guard++) {
        if (w == b) {
            return true;
        }
    }
    return false;
}

// Puts `window` directly above the clock widget and the bar, but still under
// normal app windows. Safe to call every few frames: it does nothing if the
// position is already right.
static void PlaceTransitionBase(HWND window, bool coverWidgets = true) {
    HWND progman = FindWindow(L"Progman", nullptr);
    if (!progman) {
        SetWindowPos(window, HWND_BOTTOM, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        return;
    }
    auto isTopmost = [](HWND w) {
        return w && (GetWindowLongPtr(w, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
    };

    // Only the clock widget is covered. The YASB bar is not looked for at
    // all, so it always stays above the transition. The transition is never
    // topmost, so it also stays under every app window.
    // While animating, the transition covers the clock widget. After the
    // animation (coverWidgets = false) it sits right above the desktop, under
    // the clock and every other widget, so they show again at once.
    HWND clock = coverWidgets ? FindWindow(L"WhDesktopClock_Clock", nullptr)
                              : nullptr;
    if (clock && (!IsWindowVisible(clock) || isTopmost(clock))) {
        clock = nullptr;
    }
    HWND target = clock ? clock : progman;  // no clock: just above the desktop

    HWND prev = GetWindow(target, GW_HWNDPREV);
    if (prev == window) {
        return;  // already directly above the target
    }
    if (!prev || isTopmost(prev)) {
        SetWindowPos(window, HWND_TOP, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    } else {
        // Insert right below `prev`, which is right above the target.
        SetWindowPos(window, prev, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
}

struct BarList {
    HWND self;
    HWND bars[8];
    int count;
};

// Collects every visible YASB bar window (one per monitor).
static BOOL CALLBACK CollectBarsProc(HWND w, LPARAM lp) {
    BarList* list = (BarList*)lp;
    if (w == list->self || !IsWindowVisible(w) || list->count >= 8) {
        return TRUE;
    }
    wchar_t title[128]{};
    GetWindowText(w, title, ARRAYSIZE(title));
    for (wchar_t* p = title; *p; p++) {
        *p = (wchar_t)towlower(*p);
    }
    if (wcsstr(title, L"yasb")) {
        RECT r{};
        GetWindowRect(w, &r);
        if (r.right - r.left > 400 && r.bottom - r.top < 200) {
            list->bars[list->count++] = w;
        }
    }
    return TRUE;
}

// Places the transition over the desktop and the clock widget, then makes
// sure the YASB bar(s) are above it (but still under app windows).
static void PlaceTransitionWindow(HWND window, bool coverWidgets = true) {
    PlaceTransitionBase(window, coverWidgets);

    BarList list{window, {}, 0};
    EnumWindows(CollectBarsProc, (LPARAM)&list);
    for (int i = 0; i < list.count; i++) {
        HWND bar = list.bars[i];
        if (GetWindowLongPtr(bar, GWL_EXSTYLE) & WS_EX_TOPMOST) {
            continue;  // a topmost bar is already above the transition
        }
        if (!ZIsAbove(window, bar)) {
            continue;  // the bar is already above the transition
        }
        // Put the bar directly above the transition.
        HWND prev = GetWindow(window, GW_HWNDPREV);
        if (!prev || (GetWindowLongPtr(prev, GWL_EXSTYLE) & WS_EX_TOPMOST)) {
            SetWindowPos(bar, HWND_TOP, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        } else {
            SetWindowPos(bar, prev, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        }
    }
}

DWORD WINAPI WallpaperChangeThreadProc(LPVOID parameter) {
    std::unique_ptr<WallpaperChange> change((WallpaperChange*)parameter);
    // (In the monitor's real pixels.)
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    // How Windows places its wallpaper, and the color around a smaller one.
    DESKTOP_WALLPAPER_POSITION wallpaperPosition = DWPOS_FILL;
    COLORREF backgroundColor = 0;
    {
        ComPtr<IDesktopWallpaper> wallpaper;
        if (SUCCEEDED(CoCreateInstance(CLSID_DesktopWallpaper, nullptr,
                                       CLSCTX_ALL,
                                       IID_PPV_ARGS(wallpaper.GetAddressOf())))) {
            wallpaper->GetPosition(&wallpaperPosition);
            wallpaper->GetBackgroundColor(&backgroundColor);
        }
    }
    D2D1_RECT_F pictureRect{};
    const SIZE size{change->monitor.right - change->monitor.left,
                    change->monitor.bottom - change->monitor.top};
    const double length = change->seconds;
    ComPtr<IWICImagingFactory> wic;
    ComPtr<ID2D1Factory> factory;
    ComPtr<IWICBitmapSource> picture;
    LayeredCanvas canvas;
    HWND window = nullptr;
    if (length > 0 &&
        SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                                   CLSCTX_INPROC_SERVER,
                                   IID_PPV_ARGS(wic.GetAddressOf()))) &&
        SUCCEEDED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                                    factory.GetAddressOf())) &&
        canvas.Create(factory.Get()) &&
        (picture = LoadWallpaperPicture(wic.Get(), change->path.c_str(), size,
                                        wallpaperPosition, &pictureRect))) {
        // It doesn't take the mouse, and stays under the apps' windows,
        // just above the desktop.
        window = CreateWindowEx(WS_EX_LAYERED | WS_EX_TRANSPARENT |
                                    WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                                L"STATIC", nullptr, WS_POPUP, 0, 0, 0, 0,
                                nullptr, nullptr, nullptr, nullptr);
    }
    // The ink transition works its pixels out first (a moment; the window
    // isn't shown yet).
    InkAnim ink;
    bool inkReady = false;
    if (window && change->transition == Transition::Ink) {
        try {
            inkReady = ink.Prepare(wic.Get(), picture.Get(), pictureRect,
                                   size, backgroundColor, wallpaperPosition,
                                   change->subject);
        } catch (...) {
            inkReady = false;
            ink = InkAnim();  // let go of the big arrays
        }
    }
    // The slash transition needs the old wallpaper too (what's on the
    // screen now), laid out the way Windows shows it.
    SlashAnim slash;
    bool slashReady = false;
    if (window && change->transition == Transition::Slash) {
        try {
            D2D1_RECT_F oldRect{};
            ComPtr<IWICBitmapSource> oldPicture;
            const std::wstring oldPath = CurrentWallpaperPath(change->monitor);
            if (!oldPath.empty()) {
                oldPicture = LoadWallpaperPicture(wic.Get(), oldPath.c_str(),
                                                  size, wallpaperPosition,
                                                  &oldRect);
            }
            slashReady = slash.Prepare(picture.Get(), pictureRect,
                                       oldPicture.Get(), oldRect, size,
                                       backgroundColor);
        } catch (...) {
            slashReady = false;
            slash = SlashAnim();  // let go of the big arrays
        }
    }
    // The whip transition needs the old wallpaper too, like Slash.
    WhipAnim whip;
    bool whipReady = false;
    if (window && change->transition == Transition::Whip) {
        try {
            D2D1_RECT_F oldRect{};
            ComPtr<IWICBitmapSource> oldPicture;
            const std::wstring oldPath = CurrentWallpaperPath(change->monitor);
            if (!oldPath.empty()) {
                oldPicture = LoadWallpaperPicture(wic.Get(), oldPath.c_str(),
                                                  size, wallpaperPosition,
                                                  &oldRect);
            }
            whipReady = whip.Prepare(picture.Get(), pictureRect,
                                     oldPicture.Get(), oldRect, size,
                                     backgroundColor);
        } catch (...) {
            whipReady = false;
            whip = WhipAnim();  // let go of the big arrays
        }
    }
    // The glitch transition needs the old wallpaper too, like Slash and Whip.
    GlitchAnim glitch;
    bool glitchReady = false;
    if (window && change->transition == Transition::Glitch) {
        try {
            D2D1_RECT_F oldRect{};
            ComPtr<IWICBitmapSource> oldPicture;
            const std::wstring oldPath = CurrentWallpaperPath(change->monitor);
            if (!oldPath.empty()) {
                oldPicture = LoadWallpaperPicture(wic.Get(), oldPath.c_str(),
                                                  size, wallpaperPosition,
                                                  &oldRect);
            }
            glitchReady = glitch.Prepare(picture.Get(), pictureRect,
                                         oldPicture.Get(), oldRect, size,
                                         backgroundColor);
        } catch (...) {
            glitchReady = false;
            glitch = GlitchAnim();  // let go of the big arrays
        }
    }
    // The freeze transition needs the old wallpaper too, like Slash and Whip.
    FreezeAnim freeze;
    bool freezeReady = false;
    if (window && change->transition == Transition::Freeze) {
        try {
            D2D1_RECT_F oldRect{};
            ComPtr<IWICBitmapSource> oldPicture;
            const std::wstring oldPath = CurrentWallpaperPath(change->monitor);
            if (!oldPath.empty()) {
                oldPicture = LoadWallpaperPicture(wic.Get(), oldPath.c_str(),
                                                  size, wallpaperPosition,
                                                  &oldRect);
            }
            // Where the frost starts, on this monitor (the mouse, or the
            // middle when it comes from the picker).
            const POINT ignition{change->origin.x - change->monitor.left,
                                 change->origin.y - change->monitor.top};
            freezeReady = freeze.Prepare(picture.Get(), pictureRect,
                                         oldPicture.Get(), oldRect, size,
                                         backgroundColor, ignition, length);
        } catch (...) {
            freezeReady = false;
            freeze = FreezeAnim();  // let go of the big arrays
        }
    }
    // The dust transition needs the old wallpaper too, and the subject.
    DustAnim dust;
    bool dustReady = false;
    if (window && change->transition == Transition::Dust) {
        try {
            D2D1_RECT_F oldRect{};
            ComPtr<IWICBitmapSource> oldPicture;
            const std::wstring oldPath = CurrentWallpaperPath(change->monitor);
            if (!oldPath.empty()) {
                oldPicture = LoadWallpaperPicture(wic.Get(), oldPath.c_str(),
                                                  size, wallpaperPosition,
                                                  &oldRect);
            }
            dustReady = dust.Prepare(wic.Get(), picture.Get(), pictureRect,
                                     oldPicture.Get(), oldRect, size,
                                     backgroundColor, wallpaperPosition,
                                     change->subject, length);
        } catch (...) {
            dustReady = false;
            dust = DustAnim();  // let go of the big arrays
        }
    }
    // The burn transition needs the old wallpaper too, like Slash and Whip.
    BurnAnim burn;
    bool burnReady = false;
    if (window && change->transition == Transition::Burn) {
        try {
            D2D1_RECT_F oldRect{};
            ComPtr<IWICBitmapSource> oldPicture;
            const std::wstring oldPath = CurrentWallpaperPath(change->monitor);
            if (!oldPath.empty()) {
                oldPicture = LoadWallpaperPicture(wic.Get(), oldPath.c_str(),
                                                  size, wallpaperPosition,
                                                  &oldRect);
            }
            // Where the fire starts, on this monitor (the mouse, or the
            // middle when it comes from the picker).
            const POINT ignition{change->origin.x - change->monitor.left,
                                 change->origin.y - change->monitor.top};
            burnReady = burn.Prepare(picture.Get(), pictureRect,
                                     oldPicture.Get(), oldRect, size,
                                     backgroundColor, ignition, length);
        } catch (...) {
            burnReady = false;
            burn = BurnAnim();  // let go of the big arrays
        }
    }
    // The warp transition needs the old wallpaper too, like Slash and Whip.
    WarpAnim warp;
    bool warpReady = false;
    if (window && change->transition == Transition::Warp) {
        try {
            D2D1_RECT_F oldRect{};
            ComPtr<IWICBitmapSource> oldPicture;
            const std::wstring oldPath = CurrentWallpaperPath(change->monitor);
            if (!oldPath.empty()) {
                oldPicture = LoadWallpaperPicture(wic.Get(), oldPath.c_str(),
                                                  size, wallpaperPosition,
                                                  &oldRect);
            }
            warpReady = warp.Prepare(picture.Get(), pictureRect,
                                     oldPicture.Get(), oldRect, size,
                                     backgroundColor);
        } catch (...) {
            warpReady = false;
            warp = WarpAnim();  // let go of the big arrays
        }
    }
    ComPtr<ID2D1Bitmap> bitmap;
    if (window && canvas.Begin(size)) {
        canvas.target->CreateBitmapFromWicBitmap(picture.Get(), nullptr,
                                                 bitmap.GetAddressOf());
        if (inkReady) {
            inkReady = ink.CreateResources(canvas.target.Get(), factory.Get());
        }
        if (slashReady) {
            slashReady = slash.CreateResources(canvas.target.Get());
        }
        if (whipReady) {
            whipReady = whip.CreateResources(canvas.target.Get());
        }
        if (glitchReady) {
            glitchReady = glitch.CreateResources(canvas.target.Get());
        }
        if (warpReady) {
            warpReady = warp.CreateResources(canvas.target.Get());
        }
        if (burnReady) {
            burnReady = burn.CreateResources(canvas.target.Get());
        }
        if (freezeReady) {
            freezeReady = freeze.CreateResources(canvas.target.Get());
        }
        if (dustReady) {
            dustReady = dust.CreateResources(canvas.target.Get());
        }
        canvas.Finish();
    }
    if (change->transition == Transition::Ink && !inkReady) {
        change->transition = Transition::Circle;  // (it couldn't start)
    }
    if (change->transition == Transition::Slash && !slashReady) {
        change->transition = Transition::Circle;  // (it couldn't start)
    }
    if (change->transition == Transition::Whip && !whipReady) {
        change->transition = Transition::Circle;  // (it couldn't start)
    }
    if (change->transition == Transition::Glitch && !glitchReady) {
        change->transition = Transition::Circle;  // (it couldn't start)
    }
    if (change->transition == Transition::Freeze && !freezeReady) {
        change->transition = Transition::Circle;  // (it couldn't start)
    }
    if (change->transition == Transition::Dust && !dustReady) {
        change->transition = Transition::Circle;  // (it couldn't start)
    }
    if (change->transition == Transition::Burn && !burnReady) {
        change->transition = Transition::Circle;  // (it couldn't start)
    }
    if (change->transition == Transition::Warp && !warpReady) {
        change->transition = Transition::Circle;  // (it couldn't start)
    }
    const POINT position{change->monitor.left, change->monitor.top};
    // Placed above the desktop, the clock widget and the YASB bar, but still
    // under normal app windows (see PlaceTransitionWindow).
    bool coverWidgets = true;
    auto placeOverDesktop = [window, &coverWidgets]() {
        PlaceTransitionWindow(window, coverWidgets);
    };
    if (window && bitmap) {
        // Not a full-screen app to the taskbar (it covers the whole
        // monitor): a taskbar left showing the desktop stopped being on top
        // during the transition (explorer's "NonRudeHWND" mark).
        SetProp(window, L"NonRudeHWND", (HANDLE)TRUE);
        placeOverDesktop();
        const float w = (float)size.cx;
        const float h = (float)size.cy;
        const D2D1_POINT_2F origin{
            (float)(change->origin.x - change->monitor.left),
            (float)(change->origin.y - change->monitor.top)};
        const float reach = std::hypot(std::max(origin.x, w - origin.x),
                                       std::max(origin.y, h - origin.y));
        const double start = NowSeconds();
        bool shown = false;
        int frameCount = 0;
        for (;;) {
            const double t =
                std::clamp((NowSeconds() - start) / length, 0.0, 1.0);
            const float k = (float)(t < 0.5 ? 4 * t * t * t
                                            : 1 - std::pow(-2 * t + 2, 3) / 2);
            if (!canvas.Begin(size)) {
                break;
            }
            ID2D1DCRenderTarget* target = canvas.target.Get();
            const D2D1_RECT_F full{0, 0, w, h};
            // The background color around a smaller picture, then it (`x`
            // to the right).
            ComPtr<ID2D1SolidColorBrush> fillBrush;
            target->CreateSolidColorBrush(
                D2D1::ColorF(GetRValue(backgroundColor) / 255.0f,
                             GetGValue(backgroundColor) / 255.0f,
                             GetBValue(backgroundColor) / 255.0f, 1),
                fillBrush.GetAddressOf());
            auto drawPicture = [&](float x, float opacity) {
                if (fillBrush) {
                    fillBrush->SetOpacity(opacity);
                    target->FillRectangle({x, 0, x + w, h}, fillBrush.Get());
                }
                target->DrawBitmap(bitmap.Get(),
                                   {pictureRect.left + x, pictureRect.top,
                                    pictureRect.right + x, pictureRect.bottom},
                                   opacity,
                                   D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            };
            switch (change->transition) {
                case Transition::Circle: {
                    ComPtr<ID2D1EllipseGeometry> circle;
                    factory->CreateEllipseGeometry(
                        D2D1::Ellipse(origin, reach * k, reach * k),
                        circle.GetAddressOf());
                    ComPtr<ID2D1Layer> layer;
                    if (circle &&
                        SUCCEEDED(target->CreateLayer(nullptr,
                                                      layer.GetAddressOf()))) {
                        target->PushLayer(
                            D2D1::LayerParameters(full, circle.Get()),
                            layer.Get());
                        drawPicture(0, 1);
                        target->PopLayer();
                    }
                    break;
                }
                case Transition::Slide: {
                    drawPicture((1 - k) * w, 0.4f + 0.6f * k);
                    break;
                }
                case Transition::Zoom: {
                    target->SetTransform(D2D1::Matrix3x2F::Scale(
                        1.12f - 0.12f * k, 1.12f - 0.12f * k,
                        D2D1::Point2F(w / 2, h / 2)));
                    drawPicture(0, k);
                    target->SetTransform(D2D1::Matrix3x2F::Identity());
                    break;
                }
                case Transition::Ink:
                    ink.Draw(target, t);
                    break;
                case Transition::Slash:
                    slash.Draw(target, t);
                    break;
                case Transition::Whip:
                    whip.Draw(target, t);
                    break;
                case Transition::Glitch:
                    glitch.Draw(target, t);
                    break;
                case Transition::Warp:
                    warp.Draw(target, t);
                    break;
                case Transition::Burn:
                    burn.Draw(target, t);
                    break;
                case Transition::Freeze:
                    freeze.Draw(target, t);
                    break;
                case Transition::Dust:
                    dust.Draw(target, t);
                    break;
                default:
                    drawPicture(0, k);
                    break;
            }
            canvas.End(window, position, 255);
            if (!shown) {
                ShowWindow(window, SW_SHOWNOACTIVATE);
                placeOverDesktop();
                shown = true;
            } else if (++frameCount % 10 == 0) {
                placeOverDesktop();  // the bar may have re-raised itself
            }
            if (t >= 1 || g_unloading) {
                break;
            }
            WaitForFrame();
        }
    }
    // (The window is no longer hidden from captures: it stays visible, to the
    // screen and to recordings alike, until Windows has surely shown the new
    // wallpaper under it.)
    const std::vector<DWORD> wanted;
    const bool sampled = false;
    const std::vector<DWORD> before;
    // The animation is over: the finished picture stays as a still image
    // UNDER the clock / visualizer, so they come back right now while
    // Windows loads the real wallpaper beneath.
    // The clock stays covered for a moment (see kWidgetRevealDelaySeconds).
    const double animationEnd = NowSeconds();
    const double setStart = animationEnd;
    SetMonitorWallpaper(change->monitor, change->path.c_str());
    const double setTook = NowSeconds() - setStart;
    // How long to keep the still picture: the minimum, plus a bit for big
    // files, plus extra if Windows was slow to take the new wallpaper.
    double holdSeconds = kWallpaperHoldSeconds;
    {
        WIN32_FILE_ATTRIBUTE_DATA fileAttr{};
        if (GetFileAttributesEx(change->path.c_str(), GetFileExInfoStandard,
                                &fileAttr)) {
            const double mb =
                (double)(((unsigned long long)fileAttr.nFileSizeHigh << 32) |
                         fileAttr.nFileSizeLow) /
                (1024.0 * 1024.0);
            holdSeconds += mb * kWallpaperHoldPerMB;
        }
    }
    holdSeconds += std::max(0.0, setTook - 0.05) * 4.0;
    // Probe how busy the compositor is: a few frames right after the change.
    // On a loaded system they are slow, and Windows is also slow to finish
    // showing the new wallpaper, so the picture must stay up longer.
    {
        const double probeStart = NowSeconds();
        for (int i = 0; i < 6 && !g_unloading; i++) {
            WaitForFrame();
        }
        const double perFrame = (NowSeconds() - probeStart) / 6.0;
        holdSeconds += std::max(0.0, perFrame - 0.020) * 60.0;
    }
    holdSeconds = std::min(holdSeconds, kWallpaperHoldMaxSeconds);
    Wh_Log(L"Wallpaper hold %.2f s (SetWallpaper took %.3f s)", holdSeconds,
           setTook);
    // Tell the Desktop Clock Widget mod (if loaded) to switch its layout now,
    // while the transition still covers the screen.
    if (HWND clockCtrl = FindWindow(L"WhDesktopClock_Ctrl", nullptr)) {
        PostMessage(clockCtrl, kClockWallpaperNow, 0, 0);
    }
    if (window) {
        // It stays until Windows shows the new one under it as it does (its
        // own fade and zoom done: the desktop's pixels look like it and
        // hold still), not over the old one; then it fades away. With
        // nothing of the desktop showing (or the same picture), it goes at
        // once; after a while at most, and at once when the mod is
        // unloading.
        const int pixels = kScreenSampleWidth * kScreenSampleHeight;
        std::vector<size_t> places;
        if (before.size() == wanted.size()) {
            for (size_t i = 0; i < before.size(); i++) {
                if (PixelDiffers(before[i], wanted[i], 24)) {
                    places.push_back(i);
                }
            }
        }
        const double since = NowSeconds();
        std::vector<DWORD> last = before;
        int still = 0;
        while (!places.empty() && !g_unloading &&
               NowSeconds() - since < kWallpaperShownSeconds && still < 1) {
            Sleep(kWallpaperSampleMs);
            std::vector<DWORD> now = SampleScreen(change->monitor);
            if (now.size() != before.size()) {
                break;
            }
            // (A fade moves a few levels a look: "still" is almost none.)
            still = SampleShows(now, wanted, places) &&
                            SampleChanges(now, last, 4) <= pixels / 50
                        ? still + 1
                        : 0;
            last = std::move(now);
        }
        // Keep the finished picture on screen until Windows has surely
        // finished its own fade underneath (stops early if the mod unloads).
        if (IsWindowVisible(window) && !g_unloading) {
            // Waits in short slices (ends at once on unload) and keeps the
            // still picture under the widgets.
            const double holdEnd = NowSeconds() + holdSeconds;
            while (!g_unloading) {
                const double left = holdEnd - NowSeconds();
                if (left <= 0) {
                    break;
                }
                if (WaitForSingleObject(
                        g_stop, (DWORD)(std::min(left, 0.03) * 1000) + 1) ==
                    WAIT_OBJECT_0) {
                    break;
                }
                if (coverWidgets &&
                    NowSeconds() - animationEnd >= kWidgetRevealDelaySeconds) {
                    coverWidgets = false;  // the clock shows now
                }
                placeOverDesktop();
            }
        }
        // Once more just before the window leaves, in case Windows hadn't
        // reported the new picture yet the first time.
        if (HWND clockCtrl = FindWindow(L"WhDesktopClock_Ctrl", nullptr)) {
            PostMessage(clockCtrl, kClockWallpaperNow, 0, 0);
        }
        if (sampled) {
            SetWindowDisplayAffinity(window, WDA_NONE);
        }
        for (int step = 7; step >= 0; step--) {
            BLENDFUNCTION blend{AC_SRC_OVER, 0, (BYTE)(step * 255 / 7),
                                AC_SRC_ALPHA};
            UpdateLayeredWindow(window, nullptr, nullptr, nullptr, nullptr,
                                nullptr, 0, &blend, ULW_ALPHA);
            if (!g_unloading) {
                WaitForFrame();
            }
        }
        RemoveProp(window, L"NonRudeHWND");
        DestroyWindow(window);
    }
    ink.Release();
    slash.Release();
    whip.Release();
    glitch.Release();
    warp.Release();
    burn.Release();
    freeze.Release();
    dust.Release();
    bitmap.Reset();
    canvas.Destroy();
    factory.Reset();
    picture.Reset();
    wic.Reset();
    if (SUCCEEDED(com)) {
        CoUninitialize();
    }
    g_busy--;
    // Tell the main thread, so a press made meanwhile can run now.
    if (!g_unloading && g_hwnd) {
        PostMessage(g_hwnd, WM_APP_STEPDONE, 0, 0);
    }
    g_threads--;
    return 0;
}

// ---------------------------------------------------------------------------
// Which monitors, and starting a change
// ---------------------------------------------------------------------------

BOOL CALLBACK CollectTargetMonitor(HMONITOR monitor, HDC, LPRECT, LPARAM param) {
    MONITORINFO info{sizeof(info)};
    if (GetMonitorInfo(monitor, &info)) {
        static_cast<std::vector<RECT>*>(reinterpret_cast<void*>(param))
            ->push_back(info.rcMonitor);
    }
    return TRUE;
}

std::vector<RECT> TargetMonitors(POINT cursor) {
    std::vector<RECT> monitors;
    auto add = [&](HMONITOR monitor) {
        MONITORINFO info{sizeof(info)};
        if (GetMonitorInfo(monitor, &info)) {
            monitors.push_back(info.rcMonitor);
        }
    };
    if (g_cfg.monitors == 2) {
        EnumDisplayMonitors(nullptr, nullptr,
                            static_cast<MONITORENUMPROC>(CollectTargetMonitor),
                            reinterpret_cast<LPARAM>(&monitors));
    } else if (g_cfg.monitors == 1) {
        add(MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY));
    } else {
        add(MonitorFromPoint(cursor, MONITOR_DEFAULTTOPRIMARY));
    }
    return monitors;
}

// The ink transition's subjects (a cut-out PNG per wallpaper), remembered by
// the wallpaper's path.
std::wstring InkSubjectKey(const std::wstring& wallpaper) {
    unsigned long long h = 1469598103934665603ull;
    for (wchar_t ch : wallpaper) {
        h ^= (unsigned long long)towlower(ch);
        h *= 1099511628211ull;
    }
    static const wchar_t* hex = L"0123456789abcdef";
    std::wstring key = L"subject_";
    for (int shift = 60; shift >= 0; shift -= 4) {
        key += hex[(h >> shift) & 15];
    }
    return key;
}

std::wstring InkSubjectFor(const std::wstring& wallpaper) {
    std::wstring subject = GetStoredString(InkSubjectKey(wallpaper).c_str());
    if (!subject.empty() && !PathFileExists(subject.c_str())) {
        subject.clear();
    }
    return subject;
}

// A picture of the folder comes in as the wallpaper, with the transition
// chosen (one at a time). `fromCenter`: a circle grows from the middle of
// the monitor (from the picker), not from the mouse. `subject`: for the ink
// transition, the cut-out of the picture's subject (empty = ink drops).
void ApplyWallpaper(const std::wstring& path,
                    bool fromCenter,
                    const std::wstring& subject = L"") {
    const std::wstring ext = PathFindExtension(path.c_str());
    const bool isVideoOrHtml =
        _wcsicmp(ext.c_str(), L".mp4") == 0 ||
        _wcsicmp(ext.c_str(), L".m4v") == 0 ||
        _wcsicmp(ext.c_str(), L".mov") == 0 ||
        _wcsicmp(ext.c_str(), L".wmv") == 0 ||
        _wcsicmp(ext.c_str(), L".webm") == 0 ||
        _wcsicmp(ext.c_str(), L".avi") == 0 ||
        _wcsicmp(ext.c_str(), L".mkv") == 0 ||
        _wcsicmp(ext.c_str(), L".html") == 0 ||
        _wcsicmp(ext.c_str(), L".htm") == 0;
    if (isVideoOrHtml) {
        ::Swp::ApplyPickedWallpaper(path);
        return;
    }
    if (g_busy > 0 || g_unloading) {
        return;
    }
    const double seconds =
        g_cfg.durationMs <= 0 ? 0.0
        : g_cfg.transition == (int)Transition::Ink
            ? (subject.empty() ? g_cfg.inkDropsMs : g_cfg.inkMs) / 1000.0
        : g_cfg.transition == (int)Transition::Slash
            ? g_cfg.slashMs / 1000.0
        : g_cfg.transition == (int)Transition::Whip
            ? g_cfg.whipMs / 1000.0
        : g_cfg.transition == (int)Transition::Glitch
            ? g_cfg.glitchMs / 1000.0
        : g_cfg.transition == (int)Transition::Warp
            ? g_cfg.warpMs / 1000.0
        : g_cfg.transition == (int)Transition::Burn
            ? g_cfg.burnMs / 1000.0
            : g_cfg.transition == (int)Transition::Freeze
            ? g_cfg.freezeMs / 1000.0
            : g_cfg.transition == (int)Transition::Dust
            ? g_cfg.dustMs / 1000.0
            : g_cfg.durationMs / 1000.0;
    POINT cursor{};
    GetCursorPos(&cursor);
    for (const RECT& monitor : TargetMonitors(cursor)) {
        POINT origin = !fromCenter && PtInRect(&monitor, cursor)
                           ? cursor
                           : POINT{(monitor.left + monitor.right) / 2,
                                   (monitor.top + monitor.bottom) / 2};
        auto* change = new WallpaperChange{path,
                                           monitor,
                                           (Transition)g_cfg.transition,
                                           origin,
                                           seconds,
                                           subject};
        g_busy++;
        g_threads++;
        HANDLE thread = CreateThread(nullptr, 0, WallpaperChangeThreadProc,
                                     change, 0, nullptr);
        if (thread) {
            CloseHandle(thread);
        } else {
            g_busy--;
            g_threads--;
            delete change;
        }
    }
    g_lastPath = path;
    Wh_SetStringValue(L"lastPath", path.c_str());
}

int IndexOfPath(const std::vector<std::wstring>& paths,
                const std::wstring& path) {
    if (path.empty()) {
        return -1;
    }
    for (size_t i = 0; i < paths.size(); i++) {
        if (_wcsicmp(paths[i].c_str(), path.c_str()) == 0) {
            return (int)i;
        }
    }
    return -1;
}

void OpenPanel();

// step: +1 next, -1 previous, 0 random.
void StepWallpaper(int step) {
    if (g_busy > 0) {
        // A transition is still running: remember this press (the last one
        // wins) and do it when that transition ends.
        g_pendingStep = step;
        g_stepPending = true;
        return;
    }
    g_stepPending = false;
    const std::vector<std::wstring> paths = ListWallpapers(g_cfg.folder);
    if (paths.empty()) {
        // No pictures there (or no folder chosen yet): the picker asks for
        // a folder.
        OpenPanel();
        return;
    }
    POINT cursor{};
    GetCursorPos(&cursor);
    const std::vector<RECT> monitors = TargetMonitors(cursor);
    int current = -1;
    if (!monitors.empty()) {
        current = IndexOfPath(paths, CurrentWallpaperPath(monitors[0]));
    }
    if (current < 0) {
        current = IndexOfPath(paths, g_lastPath);
    }
    const int count = (int)paths.size();
    int index;
    if (step == 0) {
        static std::mt19937 rng{std::random_device{}()};
        index = (int)(rng() % (unsigned)count);
        if (count > 1 && index == current) {
            index = (index + 1 + (int)(rng() % (unsigned)(count - 1))) % count;
        }
    } else {
        index = current < 0 ? (step > 0 ? 0 : count - 1)
                            : ((current + step) % count + count) % count;
    }
    ApplyWallpaper(paths[index], false,
                   UsesSubject(g_cfg.transition)
                       ? InkSubjectFor(paths[index])
                       : std::wstring());
}

// ---------------------------------------------------------------------------
// The picker: a strip of the folder's pictures in the middle of the screen,
// the chosen one big (the preview). A layered window (per-pixel alpha), just
// the strip's height.
// ---------------------------------------------------------------------------

struct ThumbJob {
    HWND hwnd;
    std::vector<std::pair<int, std::wstring>> items;  // (index, path)
    SIZE size;
    unsigned generation;
    bool slow = false;  // hex grid: spread the pictures out
};

struct ThumbResult {
    unsigned generation;
    int index;
    HBITMAP bitmap;
};

struct CarouselItem {
    ComPtr<ID2D1Bitmap> bitmap;
    ComPtr<ID2D1Bitmap> hexBmp;  // the picture cut to the hexagon (once)
    ComPtr<ID2D1Bitmap> spBmp;   // the picture cut to a circle (spiral)
    ComPtr<ID2D1Bitmap> spMip;   // a smaller copy for the small circles
    std::wstring badge;          // the name shown in the hex's pill
    ComPtr<ID2D1Bitmap> fishBmp, fishMip;  // rounded tile (full / half size)
    ComPtr<ID2D1Bitmap> tunBmp, tunMip;    // tunnel frame (full / half size)
    std::vector<uint32_t> ambPx;  // blurred, darkened backdrop pixels
    ComPtr<ID2D1Bitmap> lqR, lqG, lqB;  // liquid: one colour channel each (RGB split)
    char state = 0;  // 0 not asked, 1 being read, 2 read (or failed)
};

struct CarouselState {
    HWND hwnd = nullptr;
    LayeredCanvas canvas;
    ComPtr<ID2D1Factory> d2d;
    ComPtr<IDWriteFactory> dwrite;
    ComPtr<IWICImagingFactory> wic;
    ComPtr<IDWriteTextFormat> labelFormat;
    ComPtr<IDWriteTextFormat> hintFormat;
    std::vector<std::wstring> paths;
    std::vector<CarouselItem> items;
    RECT monitor{};
    POINT position{};
    SIZE size{};
    // The big (middle) and the smaller pictures' sizes, the gap, where the
    // pictures' middle is.
    float scale = 1, bigW = 0, bigH = 0, smallW = 0, smallH = 0, gap = 0,
          centerY = 0;
    // Past the ends it goes around (with enough pictures to not repeat on
    // the screen).
    bool wrap = false;
    // The place of the middle picture (moving to `target`), as a position
    // in the (endless, if it wraps) row.
    double scroll = 0;
    int target = 0;
    double lastTick = 0, openStart = 0;
    bool timer = false;
    unsigned generation = 0;
    // The fan layout: card size, circle radius, where the middle card rests,
    // where the name goes under it.
    float fanW = 0, fanH = 0, fanRadius = 0, fanCenterY = 0, fanLabelY = 0;
    // Below 1 while opening (cards rise and spread out).
    float spread = 1;
    // 0 = strip ... 1 = fan; moves to mixTarget (smooth style change).
    double styleMix = 0, mixTarget = 0;
    // The slant style: 0 = not, 1 = fully (moves to slantTarget).
    double slantMix = 0, slantTarget = 0;
    // The coverflow style: 0 = not, 1 = fully (moves to cfTarget). The middle
    // card's size, its middle line (the horizon) and where the name goes.
    double cfMix = 0, cfTarget = 0;
    float cvW = 0, cvH = 0, cvCy = 0, cvLabelY = 0;
    // The deck style: 0 = not, 1 = fully (moves to dkTarget). The middle
    // card's size, its middle line and where the name goes.
    double dkMix = 0, dkTarget = 0;
    // The flow style: 0 = not, 1 = fully (moves to flTarget).
    double flMix = 0, flTarget = 0;
    float dkW = 0, dkH = 0, dkCy = 0, dkLabelY = 0;
    // How much the narrow-side layout leans: 1 = Slant, 0 = Cards.
    double leanMix = 0, leanTarget = 0;
    // The hexagon style: a honeycomb grid (pointy-top hexagons, odd rows
    // shifted by half a hexagon) over the whole monitor. `hex` is true while
    // the grid is what's shown (the window is then as big as the monitor).
    bool hex = false;
    // Flat-top honeycomb: vertical columns of `hexPerCol` hexagons, odd
    // columns shifted down by half a pitch. Picture i is in column
    // i / hexPerCol, slot i % hexPerCol.
    int hexCols = 1, hexPerCol = 3;
    float hexW = 0, hexH = 0, hexR = 0, hexPitchX = 0, hexPitchY = 0,
          hexTop = 0, hexLabelY = 0;
    double hexScroll = 0;        // the column that sits at the screen's middle
    double hexScrollTarget = 0;  // (smooth, inertial scroll moves to this)
    bool hexWheel = false;       // the last scroll came from the wheel
    double hexClock = 0;         // seconds since the grid appeared (pop-in stagger)
    bool hexDrag = false, hexDragMoved = false;
    float hexDragX = 0;
    double hexDragScroll = 0;
    std::vector<float> hexAmt;   // per picture: 0 dark ... 1 selected
    std::vector<float> hexShow;  // per picture: 0 empty slot ... 1 popped in
    ComPtr<ID2D1PathGeometry> hexGeom;
    POINT mouseLast{-1, -1};
    // The window of the other styles (the band), to come back to.
    SIZE bandSize{};
    POINT bandPosition{};
    // The hexagon grid's window is a band as wide as the monitor and as tall
    // as the grid and its texts; the dimmed desktop is another window behind.
    float hexBandH = 0;
    HWND dimHwnd = nullptr;
    int dimAlpha = 0;
    // The spiral style: circles on a double spiral, the selected one big in
    // the middle. `spScroll` glides to `target` like a spring.
    bool spiral = false, spWrap = false;
    double spScroll = 0, spVel = 0, spClock = 0;
    float spU = 0, spCx = 0, spCy = 0, spEx = 1, spBig = 0, spLabelY = 0;
    SIZE spSize{}, spThumb{};
    POINT spPosition{};
    // A change between the grid and the other styles (-1 none, 0 to the
    // band, 1 to the grid): it fades out, the window changes, it fades in.
    int switchTo = -1;
    double switchStart = 0;
    // Cards style: text formats and the file info of the middle card.
    ComPtr<IDWriteTextFormat> chipMono, chipSmall, chipSans;
    int infoIndex = -1;
    std::wstring infoDims, infoSize, infoName, infoType;
    // Slant style: width of a side card, and the gap between cards.
    float slantSmallW = 0, slantGap = 0;
    // Liquid style: 0 = not, 1 = fully (moves to lqTarget); the scroll's
    // speed (places / s, drives the bend and the RGB split); a clock for the wave.
    double lqMix = 0, lqTarget = 0, lqVel = 0, lqClock = 0;
    float lqW = 0, lqH = 0, lqCy = 0, lqLabelY = 0;  // Liquid's middle card + label
    double openLen = 0.16;
    SIZE thumbSize{};
    // Ambient backdrop: the dim window's own per-pixel-alpha canvas.
    bool ambOn = false, ambBusy = false;
    LayeredCanvas dimCanvas;
    int ambW = 0, ambH = 0, ambFrom = -1, ambTo = -1, ambDrawnTo = -2,
        ambAlpha = -1;
    double ambStart = 0;
    struct AmbEntry {
        int index = -1;
        double used = 0;
        ComPtr<ID2D1Bitmap> bmp;
    };
    AmbEntry ambCache[4];
    // Fisheye and Tunnel (full-screen): window size and place.
    bool fish = false, tun = false;
    SIZE fxSize{};
    POINT fxPosition{};
    // Fisheye grid.
    int fishCols = 4, fishRows = 1;
    float fishTW = 0, fishTH = 0, fishGap = 0, fishLabelY = 0, fishViewY = 0;
    SIZE fishBake{}, fishThumb{};
    double fishScroll = 0, fishVel = 0, fishScrollTarget = 0, fishClock = 0;
    double fishFc = 0, fishFr = 0, fishFcV = 0, fishFrV = 0;
    bool fishMouse = false, fishDrag = false, fishDragMoved = false;
    float fishDragY = 0;
    double fishDragScroll = 0;
    POINT fishMouseAt{-1, -1};
    std::vector<float> fishShow;                    // per picture: pop-in
    std::vector<float> fishX, fishW, fishY, fishH;  // last layout: cells
    // Depth tunnel.
    bool tunWrap = false;
    double tunScroll = 0, tunVel = 0, tunClock = 0;
    float tunVx = 0, tunVy = 0, tunWall = 0, tunFrameH = 0, tunLift = 0,
          tunHeroW = 0, tunHeroH = 0, tunWallHH = 0, tunLabelY = 0;
    SIZE tunBake{}, tunThumb{};
};

CarouselState g_car;
bool g_panelClassRegistered = false;
constexpr PCWSTR kPanelClass = L"FastWallpaperSwitcherPicker";
constexpr PCWSTR kMessageClass = L"FastWallpaperSwitcherMessages";
constexpr PCWSTR kDimClass = L"FastWallpaperSwitcherDim";
bool g_dimClassRegistered = false;

int CarCount() { return (int)g_car.paths.size(); }

bool CarValid(int v) {
    return g_car.wrap || (v >= 0 && v < CarCount());
}

int CarIndex(int v) {
    const int n = CarCount();
    return g_car.wrap ? ((v % n) + n) % n : v;
}

// 0 band, 1 hexagons, 2 spiral, 3 fisheye grid, 4 tunnel.
int CarMode() {
    const CarouselState& C = g_car;
    return C.hex ? 1 : C.spiral ? 2 : C.fish ? 3 : C.tun ? 4 : 0;
}

// A critically damped spring (no overshoot), a few substeps.
void SpringStep(double& x, double& v, double goal, double omega, double dt) {
    const int steps = 3;
    const double h = dt / steps;
    for (int k = 0; k < steps; k++) {
        v += (omega * omega * (goal - x) - 2.0 * omega * v) * h;
        x += v * h;
    }
}

bool SpringSettled(double x, double v, double goal, double eps = 0.0006,
                   double veps = 0.004) {
    return std::fabs(goal - x) < eps && std::fabs(v) < veps;
}

constexpr float kPi = 3.14159265f;
constexpr float kFanStepDeg = 5.0f;   // tilt per card
constexpr float kFanGapDeg = 4.0f;    // extra room around the middle card
constexpr float kFanSmall = 0.84f;    // size of the side cards
constexpr float kFanLift = 0.06f;     // how much the middle card rises
constexpr float kFanReach = 5.0f;     // cards fade out this many places away
constexpr float kFanRadiusK = 3.6f;   // arc radius, in card heights

// Where a card is: center, size, tilt (degrees, clockwise), how "in the
// middle" it is (1..0) and its opacity.
struct CardPose {
    float cx, cy, w, h, angle, closeness, alpha;
    float skew = 0;  // lean: horizontal shear (0 = none)
    float yaw = 0;   // turn about the vertical axis (radians, > 0: right edge farther)
};

// The flat row. `d`: places from the middle.
CardPose StripPose(float d) {
    const CarouselState& C = g_car;
    const float ad = std::fabs(d);
    const float closeness = std::clamp(1 - ad, 0.0f, 1.0f);
    const float w = C.smallW + (C.bigW - C.smallW) * closeness;
    const float h = C.smallH + (C.bigH - C.smallH) * closeness;
    const float shift =
        (d < 0 ? -1.0f : 1.0f) * (C.bigW - C.smallW) / 2 * std::min(ad, 1.0f);
    const float cx = C.size.cx / 2.0f + d * (C.smallW + C.gap) + shift;
    return {cx, C.centerY, w, h, 0.0f, closeness, 1.0f};
}

// The fan: cards sit on a big circle below, each turned to point away from
// its center; the middle one is bigger, raised and in front.
CardPose FanPose(float d, float spread) {
    const CarouselState& C = g_car;
    const float ad = std::fabs(d);
    const float sign = d < 0 ? -1.0f : 1.0f;
    const float linear = std::clamp(1 - ad, 0.0f, 1.0f);
    const float e = linear * linear * (3 - 2 * linear);  // smooth peak
    const float angle =
        (d * kFanStepDeg + sign * std::min(ad, 1.0f) * kFanGapDeg) * spread;
    const float rad = angle * kPi / 180;
    const float scale = kFanSmall + (1 - kFanSmall) * e;
    const float reach =
        C.wrap ? std::min(kFanReach, CarCount() / 2.0f) : kFanReach;
    CardPose pose;
    pose.cx = C.size.cx / 2.0f + C.fanRadius * std::sin(rad);
    pose.cy = C.fanCenterY + C.fanRadius * (1 - std::cos(rad)) -
              C.fanH * kFanLift * e + (1 - spread) * C.fanH * 0.5f;
    pose.w = C.fanW * scale;
    pose.h = C.fanH * scale;
    pose.angle = angle;
    pose.closeness = e;
    pose.alpha = std::clamp((reach - ad) / 1.2f, 0.0f, 1.0f);
    return pose;
}

// How much the slant style leans (0.35 is about 19 degrees).
constexpr float kSlantK = 0.35f;

// The slant: all cards the same height and leaning the same way; the middle
// one wide, the others narrow slices that fade out away from the middle.
CardPose SlantPose(float d) {
    const CarouselState& C = g_car;
    const float ad = std::fabs(d);
    const float closeness = std::clamp(1 - ad, 0.0f, 1.0f);
    const float w = C.slantSmallW + (C.bigW - C.slantSmallW) * closeness;
    const float shift = (d < 0 ? -1.0f : 1.0f) *
                        (C.bigW - C.slantSmallW) / 2 * std::min(ad, 1.0f);
    const float cx = C.size.cx / 2.0f + d * (C.slantSmallW + C.slantGap) + shift;
    const float reach = C.wrap ? std::min(6.5f, CarCount() / 2.0f) : 6.5f;
    const float alpha = std::clamp((reach - ad) / 1.5f, 0.0f, 1.0f);
    return {cx,       C.centerY, w, C.bigH, 0.0f, closeness,
            alpha,    kSlantK * (float)C.leanMix};
}

// The strip or the slant (or in between while changing style).
CardPose BasePose(float d) {
    const float u = (float)g_car.slantMix;
    if (u <= 0.001f) {
        return StripPose(d);
    }
    const CardPose k = SlantPose(d);
    if (u >= 0.999f) {
        return k;
    }
    const CardPose s = StripPose(d);
    auto mix = [u](float a, float b) { return a + (b - a) * u; };
    return {mix(s.cx, k.cx),       mix(s.cy, k.cy),
            mix(s.w, k.w),         mix(s.h, k.h),
            mix(s.angle, k.angle), mix(s.closeness, k.closeness),
            mix(s.alpha, k.alpha), mix(s.skew, k.skew)};
}

// Coverflow: the middle card faces you, the others stand turned toward it,
// close together, like covers on a shelf.
constexpr float kCoverYaw = 1.05f;     // how far the side cards turn (about 60 deg)
constexpr float kCoverOffset = 0.74f;  // first side card's place (card widths)
constexpr float kCoverStep = 0.17f;    // spacing of the next ones (card widths)
constexpr float kCoverSide = 0.88f;    // side cards' height (share of the middle's)
constexpr float kCoverReach = 6.2f;    // cards fade out this many places away

CardPose CoverPose(float d) {
    const CarouselState& C = g_car;
    const float ad = std::fabs(d);
    const float sign = d < 0 ? -1.0f : 1.0f;
    const float t = std::clamp(ad, 0.0f, 1.0f);
    const float e = t * t * (3 - 2 * t);
    // (Opening: the cards slide out a little while fading in.)
    const float off = C.cvW * (kCoverOffset * t +
                               kCoverStep * std::max(ad - 1.0f, 0.0f)) *
                      (0.4f + 0.6f * C.spread);
    const float reach =
        C.wrap ? std::min(kCoverReach, CarCount() / 2.0f) : kCoverReach;
    CardPose p;
    p.cx = C.size.cx / 2.0f + sign * off;
    p.w = C.cvW;
    p.h = C.cvH * (1.0f - (1.0f - kCoverSide) * e);
    p.cy = C.cvCy + (C.cvH - p.h) / 2;  // (all stand on the same floor)
    p.angle = 0.0f;
    p.closeness = std::clamp(1.0f - ad, 0.0f, 1.0f);
    p.alpha = std::clamp((reach - ad) / 1.8f, 0.0f, 1.0f);
    p.skew = 0.0f;
    p.yaw = -sign * kCoverYaw * e;  // (the outer edge comes toward you)
    return p;
}

// The pose now: the strip, the fan, or in between while changing style.
CardPose CarPoseNoCover(float d) {
    const float m = (float)g_car.styleMix;
    if (m <= 0.001f) {
        return BasePose(d);
    }
    const CardPose f = FanPose(d, g_car.spread);
    if (m >= 0.999f) {
        return f;
    }
    const CardPose s = BasePose(d);
    auto mix = [m](float a, float b) { return a + (b - a) * m; };
    return {mix(s.cx, f.cx),     mix(s.cy, f.cy),
            mix(s.w, f.w),       mix(s.h, f.h),
            mix(s.angle, f.angle), mix(s.closeness, f.closeness),
            mix(s.alpha, f.alpha), mix(s.skew, f.skew)};
}

// Deck: the middle card on top, the others stacked behind it on both sides,
// each smaller, a little tilted and darker; a sliver of each one shows.
constexpr float kDeckShrink = 0.14f;  // size lost per place
constexpr float kDeckPeek = 0.18f;    // how much of each card shows (card widths)
constexpr float kDeckTilt = 3.0f;     // degrees per place (up to 2 places)
constexpr float kDeckReach = 5.2f;    // cards fade out this many places away

CardPose DeckPose(float d) {
    const CarouselState& C = g_car;
    const float ad = std::fabs(d);
    const float sign = d < 0 ? -1.0f : 1.0f;
    const float s = std::max(0.45f, 1.0f - kDeckShrink * ad);
    // Each card's outer edge sits `kDeckPeek` further out than the one in front
    // of it. (Opening: the stack spreads out from under the middle card.)
    const float off = C.dkW * (0.5f + kDeckPeek * ad - 0.5f * s) *
                      (0.3f + 0.7f * C.spread);
    const float reach =
        C.wrap ? std::min(kDeckReach, CarCount() / 2.0f) : kDeckReach;
    CardPose p;
    p.cx = C.size.cx / 2.0f + sign * off;
    p.w = C.dkW * s;
    p.h = C.dkH * s;
    p.cy = C.dkCy - C.dkH * 0.035f * std::min(ad, 3.0f);
    p.angle = sign * kDeckTilt * std::min(ad, 2.0f);
    p.closeness = std::clamp(1.0f - ad, 0.0f, 1.0f);
    p.alpha = std::clamp((reach - ad) / 1.6f, 0.0f, 1.0f);
    return p;
}

// The pose now, with the deck blended in while changing to / from it.
CardPose CarPoseWithDeck(float d) {
    const CardPose s = CarPoseNoCover(d);
    const float c = (float)g_car.dkMix;
    if (c <= 0.001f) {
        return s;
    }
    const CardPose v = DeckPose(d);
    if (c >= 0.999f) {
        return v;
    }
    auto mix = [c](float a, float b) { return a + (b - a) * c; };
    CardPose r;
    r.cx = mix(s.cx, v.cx);
    r.cy = mix(s.cy, v.cy);
    r.w = mix(s.w, v.w);
    r.h = mix(s.h, v.h);
    r.angle = mix(s.angle, v.angle);
    r.closeness = mix(s.closeness, v.closeness);
    r.alpha = mix(s.alpha, v.alpha);
    r.skew = mix(s.skew, v.skew);
    r.yaw = mix(s.yaw, v.yaw);
    return r;
}

// The pose now, with Coverflow blended in while changing to / from it.
CardPose CarPoseNoFlow(float d) {
    const CardPose s = CarPoseWithDeck(d);
    const float c = (float)g_car.cfMix;
    if (c <= 0.001f) {
        return s;
    }
    const CardPose v = CoverPose(d);
    if (c >= 0.999f) {
        return v;
    }
    auto mix = [c](float a, float b) { return a + (b - a) * c; };
    CardPose r;
    r.cx = mix(s.cx, v.cx);
    r.cy = mix(s.cy, v.cy);
    r.w = mix(s.w, v.w);
    r.h = mix(s.h, v.h);
    r.angle = mix(s.angle, v.angle);
    r.closeness = mix(s.closeness, v.closeness);
    r.alpha = mix(s.alpha, v.alpha);
    r.skew = mix(s.skew, v.skew);
    r.yaw = mix(s.yaw, v.yaw);
    return r;
}

// Flow: overlapping cards along a smooth S-curve. The left side rises, the
// right side dips, each card leans along the curve; the middle one is big,
// straight and on top.
constexpr float kFlowReach = 5.6f;   // cards fade out this many places away
constexpr float kFlowSwing = 0.20f;  // height of the curve (share of the card's height)
constexpr float kFlowTilt = 8.0f;    // degrees of lean at the far ends
constexpr float kFlowMin = 0.64f;    // size of the side cards (share of the middle's)

CardPose FlowPose(float d) {
    const CarouselState& C = g_car;
    const float ad = std::fabs(d);
    const float sign = d < 0 ? -1.0f : 1.0f;
    const float t = std::clamp(1.0f - ad, 0.0f, 1.0f);
    const float e = t * t * (3 - 2 * t);  // smooth peak at the middle
    const float beyond = std::clamp(ad - 1.0f, 0.0f, 3.0f);
    const float s = (kFlowMin + (1.0f - kFlowMin) * e) * (1.0f - 0.04f * beyond);
    // (Opening: the ribbon spreads out from the middle while fading in.)
    const float open = 0.55f + 0.45f * C.spread;
    const float off = C.bigW * (0.52f * std::min(ad, 1.0f) +
                                0.34f * std::max(ad - 1.0f, 0.0f)) * open;
    const float curve = std::tanh(d * 0.9f);
    const float reach =
        C.wrap ? std::min(kFlowReach, CarCount() / 2.0f) : kFlowReach;
    CardPose p;
    p.w = C.bigW * s;
    p.h = C.bigH * s;
    p.cx = C.size.cx / 2.0f + sign * off;
    p.cy = C.centerY + curve * kFlowSwing * C.bigH * open;
    p.angle = curve * kFlowTilt * open;
    p.closeness = t;
    p.alpha = std::clamp((reach - ad) / 1.6f, 0.0f, 1.0f);
    p.skew = 0.0f;
    p.yaw = 0.0f;
    return p;
}

// The pose now: everything else, with Flow blended in while changing
// to / from it.
CardPose CarPoseNoLiquid(float d) {
    const CardPose s = CarPoseNoFlow(d);
    const float c = (float)g_car.flMix;
    if (c <= 0.001f) {
        return s;
    }
    const CardPose v = FlowPose(d);
    if (c >= 0.999f) {
        return v;
    }
    auto mix = [c](float a, float b) { return a + (b - a) * c; };
    CardPose r;
    r.cx = mix(s.cx, v.cx);
    r.cy = mix(s.cy, v.cy);
    r.w = mix(s.w, v.w);
    r.h = mix(s.h, v.h);
    r.angle = mix(s.angle, v.angle);
    r.closeness = mix(s.closeness, v.closeness);
    r.alpha = mix(s.alpha, v.alpha);
    r.skew = mix(s.skew, v.skew);
    r.yaw = mix(s.yaw, v.yaw);
    return r;
}

// Liquid: slanted accordion. The middle card is widescreen, the others are
// narrow slivers that get shorter away from the middle and sag a little.
constexpr float kLqSkew = 0.404f;      // lean (tan 22 deg)
constexpr float kLqReach = 4.4f;       // cards fade out this many places away
constexpr float kLqBend = 0.34f;       // single C-curve, max (share of the middle card's height)
constexpr float kLqVelMax = 14.0f;     // scroll speed (places / s) is clamped to this
constexpr float kLqSplit = 16.0f;      // RGB offset at full speed, px (before the curve / lens factors)
constexpr float kLqVelRef = 10.0f;     // speed (places / s) where the split reaches full strength
constexpr float kLqPinch = 0.30f;      // barrel pinch of the top / bottom edges (0 = off)
constexpr float kLqBorderVel = 9.0f;   // speed (places / s) where the border is fully faded
constexpr float kLqActiveK = 0.42f;    // middle card width (share of the monitor)
constexpr float kLqSliceK = 0.066f;    // side card width (share of the monitor)

CardPose LiquidPose(float d) {
    const CarouselState& C = g_car;
    const float ad = std::fabs(d);
    const float sign = d < 0 ? -1.0f : 1.0f;
    const float close = std::clamp(1.0f - ad, 0.0f, 1.0f);
    const float e = close * close * (3 - 2 * close);
    const float midW = C.lqW;
    const float midH = C.lqH;
    const float sliceW = std::round(C.size.cx * kLqSliceK);
    const float gap = std::round(3 * C.scale);
    const float w = sliceW + (midW - sliceW) * close;
    const float shift = sign * (midW - sliceW) / 2 * std::min(ad, 1.0f);
    const float beyond = std::min(std::max(ad - 1.0f, 0.0f), 4.0f);
    const float sag = std::min(ad, 5.0f);
    const float reach =
        C.wrap ? std::min(kLqReach, CarCount() / 2.0f) : kLqReach;
    CardPose p;
    p.cx = C.size.cx / 2.0f + d * (sliceW + gap) + shift;
    p.w = w;
    p.h = midH * (0.80f + 0.20f * e) * (1.0f - 0.04f * beyond);
    p.cy = C.lqCy + midH * 0.0045f * sag * sag;
    p.angle = 0.0f;
    p.closeness = close;
    p.alpha = std::clamp((reach - ad) / 1.5f, 0.0f, 1.0f);
    p.skew = kLqSkew;
    p.yaw = 0.0f;
    return p;
}

// The pose now, with Liquid blended in while changing to / from it.
CardPose CarPose(float d) {
    const CardPose s = CarPoseNoLiquid(d);
    const float c = (float)g_car.lqMix;
    if (c <= 0.001f) {
        return s;
    }
    const CardPose v = LiquidPose(d);
    if (c >= 0.999f) {
        return v;
    }
    auto mix = [c](float a, float b) { return a + (b - a) * c; };
    CardPose r;
    r.cx = mix(s.cx, v.cx);
    r.cy = mix(s.cy, v.cy);
    r.w = mix(s.w, v.w);
    r.h = mix(s.h, v.h);
    r.angle = mix(s.angle, v.angle);
    r.closeness = mix(s.closeness, v.closeness);
    r.alpha = mix(s.alpha, v.alpha);
    r.skew = mix(s.skew, v.skew);
    r.yaw = mix(s.yaw, v.yaw);
    return r;
}

// Whether a point is on the (turned) card.
bool CarPoseHit(const CardPose& p, float x, float y) {
    const float rad = p.angle * kPi / 180;
    const float dx = x - p.cx;
    const float dy = y - p.cy;
    const float ly = -dx * std::sin(rad) + dy * std::cos(rad);
    const float lx = dx * std::cos(rad) + dy * std::sin(rad) + p.skew * ly;
    // (A turned card is narrower on the screen.)
    return std::fabs(lx) <= p.w / 2 * std::max(0.2f, std::cos(p.yaw)) &&
           std::fabs(ly) <= p.h / 2;
}

DWORD WINAPI ThumbnailThreadProc(LPVOID parameter) {
    std::unique_ptr<ThumbJob> job((ThumbJob*)parameter);
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    for (const auto& [index, path] : job->items) {
        if (g_unloading || job->generation != g_carouselGeneration) {
            break;
        }
        HBITMAP bitmap = nullptr;
        ComPtr<IShellItemImageFactory> images;
        if (SUCCEEDED(SHCreateItemFromParsingName(
                path.c_str(), nullptr,
                IID_PPV_ARGS(images.GetAddressOf())))) {
            if (FAILED(images->GetImage(
                    job->size, SIIGBF_BIGGERSIZEOK | SIIGBF_THUMBNAILONLY,
                    &bitmap))) {
                bitmap = nullptr;
            }
        }
        auto* result = new ThumbResult{job->generation, index, bitmap};
        if (!PostMessage(job->hwnd, WM_APP_THUMB, 0, (LPARAM)result)) {
            if (bitmap) {
                DeleteObject(bitmap);
            }
            delete result;
            break;
        }
        if (job->slow) {
            Sleep(12);  // spread the pictures out so frames keep flowing
        }
    }
    if (SUCCEEDED(com)) {
        CoUninitialize();
    }
    g_threads--;
    return 0;
}

// ---------------------------------------------------------------------------
// The hexagon style: setup, scrolling and picture loading (drawing and mouse
// are further down).
// ---------------------------------------------------------------------------

constexpr float kHexSizeK = 0.18f;      // hexagon HEIGHT / the monitor's height
constexpr float kHexDim = 0.28f;        // how dark the unselected ones are (0 = none)
constexpr float kHexPop = 0.10f;        // how much the selected one grows
constexpr float kHexBackdrop = 0.42f;   // how much the desktop is dimmed
constexpr float kHexActiveCols = 2.3f;  // full-size zone: +- this many columns (~5 columns)

// Sizes of the honeycomb for this monitor, and the hexagon's shape.
void HexSetup() {
    CarouselState& C = g_car;
    const float monitorH = (float)(C.monitor.bottom - C.monitor.top);
    const float gap = std::round(8 * C.scale);
    C.hexPerCol = 3;
    C.hexH = std::round(monitorH * kHexSizeK);
    C.hexR = C.hexH / 1.7320508f;  // circumradius (flat-top: height = sqrt(3) R)
    C.hexW = 2 * C.hexR;
    C.hexPitchY = C.hexH + gap;
    // (Keeps the gap the same between neighbours in the next column too.)
    C.hexPitchX = 0.75f * C.hexW + gap * 0.8660254f;
    C.hexCols = std::max(1, (CarCount() + C.hexPerCol - 1) / C.hexPerCol);
    // 3 hexagons + the half-pitch stagger = 3.5 rows tall.
    const float gridH = C.hexH + 2.5f * C.hexPitchY;
    C.hexTop = std::round(20 * C.scale);
    C.hexLabelY = C.hexTop + gridH + std::round(14 * C.scale);
    C.hexBandH = std::ceil(C.hexLabelY + std::round(86 * C.scale));
    C.hexAmt.assign(CarCount(), 0.0f);
    C.hexShow.assign(CarCount(), 0.0f);

    // One flat-top hexagon around (0, 0); every card moves and scales it.
    C.hexGeom.Reset();
    ComPtr<ID2D1GeometrySink> sink;
    if (SUCCEEDED(C.d2d->CreatePathGeometry(C.hexGeom.GetAddressOf())) &&
        SUCCEEDED(C.hexGeom->Open(sink.GetAddressOf()))) {
        const float r = C.hexR;
        const float hh = C.hexH / 2;
        sink->BeginFigure(D2D1::Point2F(r, 0), D2D1_FIGURE_BEGIN_FILLED);
        const D2D1_POINT_2F pts[5] = {{r / 2, hh},
                                      {-r / 2, hh},
                                      {-r, 0},
                                      {-r / 2, -hh},
                                      {r / 2, -hh}};
        sink->AddLines(pts, 5);
        sink->EndFigure(D2D1_FIGURE_END_CLOSED);
        sink->Close();
    }
}

// A picture cut to the hexagon once (soft edge): the grid then only draws
// ready bitmaps, which is much lighter than clipping every hexagon with a
// layer on every frame.
ComPtr<ID2D1Bitmap> HexBake(ID2D1RenderTarget* target,
                            IWICImagingFactory* wic,
                            IWICBitmapSource* source) {
    const CarouselState& C = g_car;
    const UINT W = (UINT)std::lround(C.hexW);
    const UINT H = (UINT)std::lround(C.hexH);
    UINT sw = 0, sh = 0;
    if (!target || !wic || !source || W < 4 || H < 4 ||
        FAILED(source->GetSize(&sw, &sh)) || !sw || !sh) {
        return nullptr;
    }
    // Cut to fill the hexagon's box.
    const double k = std::max((double)W / sw, (double)H / sh);
    const UINT coverW = std::max<UINT>(W, (UINT)std::ceil(sw * k));
    const UINT coverH = std::max<UINT>(H, (UINT)std::ceil(sh * k));
    const WICRect crop{(INT)((coverW - W) / 2), (INT)((coverH - H) / 2),
                       (INT)W, (INT)H};
    ComPtr<IWICBitmapScaler> scaler;
    ComPtr<IWICBitmapClipper> clipper;
    if (FAILED(wic->CreateBitmapScaler(scaler.GetAddressOf())) ||
        FAILED(scaler->Initialize(source, coverW, coverH,
                                  WICBitmapInterpolationModeFant)) ||
        FAILED(wic->CreateBitmapClipper(clipper.GetAddressOf())) ||
        FAILED(clipper->Initialize(scaler.Get(), &crop))) {
        return nullptr;
    }
    std::vector<uint32_t> px((size_t)W * H);
    if (FAILED(clipper->CopyPixels(nullptr, W * 4, (UINT)(px.size() * 4),
                                   (BYTE*)px.data()))) {
        return nullptr;
    }
    // The hexagon's soft mask (flat top): distance to its nearest edge.
    const float R = W / 2.0f;   // circumradius
    const float hh = H / 2.0f;  // half height
    for (UINT y = 0; y < H; y++) {
        for (UINT x = 0; x < W; x++) {
            const float dx = std::fabs(x + 0.5f - R);
            const float dy = std::fabs(y + 0.5f - hh);
            const float d =
                std::min(hh - dy, (1.7320508f * (R - dx) - dy) / 2.0f);
            const float cover = std::clamp(d + 0.5f, 0.0f, 1.0f);
            if (cover >= 1.0f) {
                continue;
            }
            uint32_t& p = px[(size_t)y * W + x];
            auto scaleChannel = [&](int shift) {
                return (uint32_t)std::lround(((p >> shift) & 255) * cover)
                       << shift;
            };
            p = scaleChannel(24) | scaleChannel(16) | scaleChannel(8) |
                scaleChannel(0);
        }
    }
    ComPtr<ID2D1Bitmap> bitmap;
    target->CreateBitmap(
        D2D1::SizeU(W, H), px.data(), W * 4,
        D2D1::BitmapProperties(
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                              D2D1_ALPHA_MODE_PREMULTIPLIED),
            96.0f, 96.0f),
        bitmap.GetAddressOf());
    return bitmap;
}

// Puts the selected picture's column in the middle (smoothly; `center`: at
// once, for when the grid opens).
void HexReveal(bool center) {
    CarouselState& C = g_car;
    const double col = (double)(C.target / std::max(1, C.hexPerCol));
    C.hexScrollTarget = std::clamp(col, 0.0, (double)std::max(0, C.hexCols - 1));
    if (center) {
        C.hexScroll = C.hexScrollTarget;
    }
}

// The pictures of the columns around the middle, nearest first, are read on
// a thread; the far ones are let go.
void HexRequest() {
    CarouselState& C = g_car;
    const int n = CarCount();
    const int span = (int)std::ceil(C.size.cx / 2.0f / C.hexPitchX) + 2;
    const int midCol = (int)std::lround(C.hexScrollTarget);
    const int first = std::max(0, (midCol - span) * C.hexPerCol);
    const int last = std::min(n - 1, (midCol + span + 1) * C.hexPerCol - 1);
    std::vector<int> want;
    for (int i = first; i <= last; i++) {
        want.push_back(i);
    }
    const int midIndex = midCol * C.hexPerCol + 1;
    std::sort(want.begin(), want.end(), [&](int a, int b) {
        return std::abs(a - midIndex) < std::abs(b - midIndex);
    });
    const SIZE hexThumb{(LONG)std::ceil(C.hexW * 1.25f),
                        (LONG)std::ceil(C.hexH * 1.25f)};
    auto* job = new ThumbJob{C.hwnd, {}, hexThumb, C.generation, true};
    for (int i : want) {
        if (C.items[i].state == 0) {
            C.items[i].state = 1;
            job->items.push_back({i, C.paths[i]});
        }
    }
    for (int i = 0; i < n; i++) {
        if (C.items[i].state == 2 &&
            (i < first - 3 * C.hexPerCol || i > last + 3 * C.hexPerCol)) {
            C.items[i].bitmap.Reset();
            C.items[i].hexBmp.Reset();
            C.items[i].state = 0;
        }
    }
    if (job->items.empty()) {
        delete job;
        return;
    }
    g_threads++;
    HANDLE thread = CreateThread(nullptr, 0, ThumbnailThreadProc, job, 0,
                                 nullptr);
    if (thread) {
        CloseHandle(thread);
    } else {
        g_threads--;
        for (const auto& item : job->items) {
            C.items[item.first].state = 0;
        }
        delete job;
    }
}

// ---------------------------------------------------------------------------
// The spiral style
// ---------------------------------------------------------------------------

constexpr int kSpiralN = 8;
constexpr float kSpiralStep = 1.2566f;   // turn per place along an arm (72 deg)
constexpr float kSpiralTheta0 = -0.35f;  // where the first place points
constexpr float kSpiralReach = 7.0f;     // places from the middle that show
// Distance from the middle and diameter (units of the spiral's size) at
// 0, 1, 2 ... 7 places from the selected picture. Tune the look here.
constexpr float kSpiralR[kSpiralN] = {0.0f,  0.31f,  0.335f, 0.37f,
                                      0.39f, 0.405f, 0.415f, 0.42f};
constexpr float kSpiralD[kSpiralN] = {0.36f,  0.20f,  0.145f, 0.11f,
                                      0.085f, 0.065f, 0.05f,  0.04f};

struct SpiralSpot {
    float x, y, d, alpha, close;
};

// Smooth (Catmull-Rom) value of a table at a fractional place. `ext` is how
// the table continues below 0: +1 mirrored (sizes), -1 flipped (distances).
float SpiralTable(const float* t, float a, float ext) {
    a = std::clamp(a, 0.0f, (float)(kSpiralN - 1) - 0.001f);
    const int i = (int)a;
    const float f = a - (float)i;
    const float p0 = i > 0 ? t[i - 1] : ext * t[1];
    const float p1 = t[i];
    const float p2 = t[i + 1];
    const float p3 = i + 2 < kSpiralN ? t[i + 2] : t[kSpiralN - 1];
    return 0.5f * (2 * p1 + (p2 - p0) * f +
                   (2 * p0 - 5 * p1 + 4 * p2 - p3) * f * f +
                   (3 * p1 - p0 - 3 * p2 + p3) * f * f * f);
}

bool SpiralValid(int v) {
    return g_car.spWrap || (v >= 0 && v < CarCount());
}

int SpiralIndex(int v) {
    const int n = CarCount();
    return g_car.spWrap ? ((v % n) + n) % n : v;
}

// Where the picture `u` places from the selected one goes (u is fractional
// while it glides). Pictures after the selected one are on one arm, the ones
// before it on the other (the same arm turned half way round), so a picture
// passes straight through the middle when it changes arm. `spClock` drives
// the bloom of the opening: nearer pictures come first.
SpiralSpot SpiralPlace(float u) {
    const CarouselState& C = g_car;
    const float a = std::fabs(u);
    const float side = u < 0 ? -1.0f : 1.0f;
    const float q =
        std::clamp(((float)C.spClock - 0.045f * a) / 0.6f, 0.0f, 1.0f);
    const float e = 1.0f - (1.0f - q) * (1.0f - q) * (1.0f - q);
    const float theta =
        kSpiralTheta0 + a * kSpiralStep - (1.0f - e) * 1.5f;
    const float r = SpiralTable(kSpiralR, a, -1.0f) * (0.2f + 0.8f * e);
    const float d = SpiralTable(kSpiralD, a, 1.0f) * (0.5f + 0.5f * e);
    SpiralSpot s;
    s.x = C.spCx + side * r * std::cos(theta) * C.spEx * C.spU;
    s.y = C.spCy + side * r * std::sin(theta) * C.spU;
    s.d = d * C.spU;
    s.alpha = std::clamp((kSpiralReach - a) / 2.5f, 0.0f, 1.0f) * e;
    const float c = std::clamp(1.0f - a, 0.0f, 1.0f);
    s.close = c * c * (3 - 2 * c);
    return s;
}

// Sizes for this monitor. The window is as tall as the monitor and a bit
// narrower than it (cheaper to draw); the dimmed desktop is behind it.
void SpiralSetup() {
    CarouselState& C = g_car;
    const float monitorW = (float)(C.monitor.right - C.monitor.left);
    const float monitorH = (float)(C.monitor.bottom - C.monitor.top);
    C.spU = std::round(monitorH * 0.92f);
    C.spEx = std::min(1.55f, 0.9f * monitorW / monitorH);
    C.spBig = std::round(kSpiralD[0] * C.spU);
    const float width = std::min(monitorW, std::round(monitorH * 1.5f));
    C.spSize = {(LONG)width, (LONG)monitorH};
    C.spPosition = {C.monitor.left + (LONG)((monitorW - width) / 2),
                    C.monitor.top};
    C.spCx = width / 2;
    C.spCy = std::round(monitorH * 0.455f);
    C.spLabelY = std::round(monitorH * 0.885f);
    C.spWrap = CarCount() >= 17;
    const float box = C.spBig * 1.25f;
    C.spThumb = {(LONG)std::ceil(box * monitorW / monitorH),
                 (LONG)std::ceil(box)};
}

// A picture cut to a circle of diameter D once (soft edge), like HexBake.
ComPtr<ID2D1Bitmap> SpiralBake(ID2D1RenderTarget* target,
                               IWICImagingFactory* wic,
                               IWICBitmapSource* source,
                               UINT D) {
    UINT sw = 0, sh = 0;
    if (!target || !wic || !source || D < 8 ||
        FAILED(source->GetSize(&sw, &sh)) || !sw || !sh) {
        return nullptr;
    }
    const double k = std::max((double)D / sw, (double)D / sh);
    const UINT coverW = std::max<UINT>(D, (UINT)std::ceil(sw * k));
    const UINT coverH = std::max<UINT>(D, (UINT)std::ceil(sh * k));
    const WICRect crop{(INT)((coverW - D) / 2), (INT)((coverH - D) / 2),
                       (INT)D, (INT)D};
    ComPtr<IWICBitmapScaler> scaler;
    ComPtr<IWICBitmapClipper> clipper;
    if (FAILED(wic->CreateBitmapScaler(scaler.GetAddressOf())) ||
        FAILED(scaler->Initialize(source, coverW, coverH,
                                  WICBitmapInterpolationModeFant)) ||
        FAILED(wic->CreateBitmapClipper(clipper.GetAddressOf())) ||
        FAILED(clipper->Initialize(scaler.Get(), &crop))) {
        return nullptr;
    }
    std::vector<uint32_t> px((size_t)D * D);
    if (FAILED(clipper->CopyPixels(nullptr, D * 4, (UINT)(px.size() * 4),
                                   (BYTE*)px.data()))) {
        return nullptr;
    }
    const float R = D / 2.0f;
    const float inner = (R - 1.0f) * (R - 1.0f);
    for (UINT y = 0; y < D; y++) {
        for (UINT x = 0; x < D; x++) {
            const float dx = x + 0.5f - R;
            const float dy = y + 0.5f - R;
            const float d2 = dx * dx + dy * dy;
            if (d2 <= inner) {
                continue;  // (well inside: untouched)
            }
            uint32_t& p = px[(size_t)y * D + x];
            const float cover =
                std::clamp(R - std::sqrt(d2) + 0.5f, 0.0f, 1.0f);
            if (cover <= 0.0f) {
                p = 0;
                continue;
            }
            auto scaleChannel = [&](int shift) {
                return (uint32_t)std::lround(((p >> shift) & 255) * cover)
                       << shift;
            };
            p = scaleChannel(24) | scaleChannel(16) | scaleChannel(8) |
                scaleChannel(0);
        }
    }
    ComPtr<ID2D1Bitmap> bitmap;
    target->CreateBitmap(
        D2D1::SizeU(D, D), px.data(), D * 4,
        D2D1::BitmapProperties(
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                              D2D1_ALPHA_MODE_PREMULTIPLIED),
            96.0f, 96.0f),
        bitmap.GetAddressOf());
    return bitmap;
}

// The pictures around the selected one (nearest first) are read on a thread;
// the far ones are let go.
void SpiralRequest() {
    CarouselState& C = g_car;
    const int n = CarCount();
    const int center = CarIndex(C.target);
    auto* job = new ThumbJob{C.hwnd, {}, C.spThumb, C.generation, true};
    for (int k = 0; k <= 8; k++) {
        for (int sign : {1, -1}) {
            if (k == 0 && sign == -1) {
                continue;
            }
            const int v = C.target + sign * k;
            if (!SpiralValid(v)) {
                continue;
            }
            const int i = SpiralIndex(v);
            if (C.items[i].state == 0) {
                C.items[i].state = 1;
                job->items.push_back({i, C.paths[i]});
            }
        }
    }
    for (int i = 0; i < n; i++) {
        int distance = std::abs(i - center);
        if (C.spWrap) {
            distance = std::min(distance, n - distance);
        }
        if (C.items[i].state == 2 && distance > 16) {
            C.items[i].spBmp.Reset();
            C.items[i].spMip.Reset();
            C.items[i].state = 0;
        }
    }
    if (job->items.empty()) {
        delete job;
        return;
    }
    g_threads++;
    HANDLE thread = CreateThread(nullptr, 0, ThumbnailThreadProc, job, 0,
                                 nullptr);
    if (thread) {
        CloseHandle(thread);
    } else {
        g_threads--;
        for (const auto& item : job->items) {
            C.items[item.first].state = 0;
        }
        delete job;
    }
}
// ---------------------------------------------------------------------------
// Fisheye grid + depth tunnel: sizes, baking, picture requests
// ---------------------------------------------------------------------------

void CarRequest();
void CarKick();

constexpr float kFishPeak = 1.38f;   // size of the tile at the focus
constexpr float kFishRadius = 1.7f;  // reach of the swelling, in tiles
constexpr float kFishRows = 6.0f;    // rows that fit in view, unmagnified
constexpr float kFishAspect = 1.6f;  // tile width / height

constexpr float kTunK = 0.55f;      // perspective: scale = 1 / (1 + k * depth)
constexpr float kTunSpan = 1.3f;    // a frame's length along the wall (places)
constexpr float kTunReach = 10.0f;  // frames ahead that show
constexpr int kTunSlices = 8;       // slices of a skewed frame

float FishGauss(float d) {
    const float sigma = kFishRadius * 0.5f;
    return std::exp(-d * d / (2 * sigma * sigma));
}

// A picture cut to a rounded rectangle of W x H (soft edge), baked once.
ComPtr<ID2D1Bitmap> RoundBake(ID2D1RenderTarget* target,
                              IWICImagingFactory* wic,
                              IWICBitmapSource* source,
                              UINT W,
                              UINT H,
                              float radius) {
    UINT sw = 0, sh = 0;
    if (!target || !wic || !source || W < 4 || H < 4 ||
        FAILED(source->GetSize(&sw, &sh)) || !sw || !sh) {
        return nullptr;
    }
    const double k = std::max((double)W / sw, (double)H / sh);
    const UINT coverW = std::max<UINT>(W, (UINT)std::ceil(sw * k));
    const UINT coverH = std::max<UINT>(H, (UINT)std::ceil(sh * k));
    const WICRect crop{(INT)((coverW - W) / 2), (INT)((coverH - H) / 2),
                       (INT)W, (INT)H};
    ComPtr<IWICBitmapScaler> scaler;
    ComPtr<IWICBitmapClipper> clipper;
    if (FAILED(wic->CreateBitmapScaler(scaler.GetAddressOf())) ||
        FAILED(scaler->Initialize(source, coverW, coverH,
                                  WICBitmapInterpolationModeFant)) ||
        FAILED(wic->CreateBitmapClipper(clipper.GetAddressOf())) ||
        FAILED(clipper->Initialize(scaler.Get(), &crop))) {
        return nullptr;
    }
    std::vector<uint32_t> px((size_t)W * H);
    if (FAILED(clipper->CopyPixels(nullptr, W * 4, (UINT)(px.size() * 4),
                                   (BYTE*)px.data()))) {
        return nullptr;
    }
    const float hw = W / 2.0f, hh = H / 2.0f;
    radius = std::min(radius, std::min(hw, hh));
    for (UINT y = 0; y < H; y++) {
        for (UINT x = 0; x < W; x++) {
            const float qx = std::fabs(x + 0.5f - hw) - (hw - radius);
            const float qy = std::fabs(y + 0.5f - hh) - (hh - radius);
            if (qx <= 0.0f && qy <= 0.0f) {
                continue;
            }
            const float dist =
                std::hypot(std::max(qx, 0.0f), std::max(qy, 0.0f)) +
                std::min(std::max(qx, qy), 0.0f) - radius;
            const float cover = std::clamp(0.5f - dist, 0.0f, 1.0f);
            if (cover >= 1.0f) {
                continue;
            }
            uint32_t& p = px[(size_t)y * W + x];
            auto scaleChannel = [&](int shift) {
                return (uint32_t)std::lround(((p >> shift) & 255) * cover)
                       << shift;
            };
            p = scaleChannel(24) | scaleChannel(16) | scaleChannel(8) |
                scaleChannel(0);
        }
    }
    ComPtr<ID2D1Bitmap> bitmap;
    target->CreateBitmap(
        D2D1::SizeU(W, H), px.data(), W * 4,
        D2D1::BitmapProperties(
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                              D2D1_ALPHA_MODE_PREMULTIPLIED),
            96.0f, 96.0f),
        bitmap.GetAddressOf());
    return bitmap;
}

void FishSetup() {
    CarouselState& C = g_car;
    const float monitorW = (float)(C.monitor.right - C.monitor.left);
    const float monitorH = (float)(C.monitor.bottom - C.monitor.top);
    const float s = C.scale;
    const float height = std::round(monitorH * 0.92f);
    C.fxSize = {(LONG)monitorW, (LONG)height};
    C.fxPosition = {C.monitor.left,
                    C.monitor.top + (LONG)((monitorH - height) / 2)};
    C.fishGap = std::round(10 * s);
    const float labelH = std::round(92 * s);
    const float area = height - labelH - std::round(24 * s);
    const float sigma = kFishRadius * 0.5f;
    const float extra = (kFishPeak - 1.0f) * sigma * 2.5066f;  // extra tiles
    C.fishTH = std::floor((area - 4 * C.fishGap) / kFishRows);
    C.fishTW = std::floor(C.fishTH * kFishAspect);
    const int cols = (int)std::floor(
        (monitorW - 2 * std::round(24 * s) + C.fishGap) /
            (C.fishTW + C.fishGap) -
        extra);
    C.fishCols = std::clamp(cols, 2, 12);
    C.fishRows = std::max(1, (CarCount() + C.fishCols - 1) / C.fishCols);
    C.fishViewY = std::round(12 * s + area * 0.5f);
    C.fishLabelY = height - labelH;
    C.fishBake = {(LONG)std::ceil(C.fishTW * kFishPeak),
                  (LONG)std::ceil(C.fishTH * kFishPeak)};
    C.fishThumb = C.fishBake;
    C.fishShow.assign(CarCount(), 0.0f);
    C.fishX.assign(C.fishCols, 0.0f);
    C.fishW.assign(C.fishCols, 0.0f);
    C.fishY.assign(C.fishRows, 0.0f);
    C.fishH.assign(C.fishRows, 0.0f);
}

// Cell sizes and places for the current focus and scroll. A column's width
// follows its nearest tile to the focus row, a row's height its nearest to
// the focus column, so tiles (centered in their cells) never overlap.
void FishLayout() {
    CarouselState& C = g_car;
    const int cols = C.fishCols, rows = C.fishRows;
    if ((int)C.fishX.size() != cols || (int)C.fishY.size() != rows) {
        return;
    }
    const double fc = C.fishFc, fr = C.fishFr;
    const float cMin = (float)std::fabs(
        fc - std::clamp(std::round(fc), 0.0, (double)(cols - 1)));
    const float rMin = (float)std::fabs(
        fr - std::clamp(std::round(fr), 0.0, (double)(rows - 1)));
    const float peak = kFishPeak - 1.0f;
    float totalW = 0;
    for (int c = 0; c < cols; c++) {
        C.fishW[c] = C.fishTW * (1.0f + peak * FishGauss((float)(c - fc)) *
                                            FishGauss(rMin));
        totalW += C.fishW[c] + C.fishGap;
    }
    totalW -= C.fishGap;
    float x = (C.fxSize.cx - totalW) / 2;
    for (int c = 0; c < cols; c++) {
        C.fishX[c] = x;
        x += C.fishW[c] + C.fishGap;
    }
    float y = 0;
    for (int r = 0; r < rows; r++) {
        C.fishH[r] = C.fishTH * (1.0f + peak * FishGauss((float)(r - fr)) *
                                            FishGauss(cMin));
        C.fishY[r] = y;
        y += C.fishH[r] + C.fishGap;
    }
    const double sc = std::clamp(C.fishScroll, 0.0, (double)(rows - 1));
    const int r0 = (int)std::floor(sc);
    const int r1 = std::min(rows - 1, r0 + 1);
    const float t = (float)(sc - r0);
    const float c0 = C.fishY[r0] + C.fishH[r0] / 2;
    const float c1 = C.fishY[r1] + C.fishH[r1] / 2;
    const float anchor = c0 + (c1 - c0) * t;
    for (int r = 0; r < rows; r++) {
        C.fishY[r] += C.fishViewY - anchor;
    }
}

// The picture whose cell is under a point (or -1).
int FishAt(float x, float y) {
    const CarouselState& C = g_car;
    if ((int)C.fishX.size() != C.fishCols ||
        (int)C.fishY.size() != C.fishRows) {
        return -1;
    }
    const float half = C.fishGap / 2;
    int c = -1, r = -1;
    for (int i = 0; i < C.fishCols; i++) {
        if (x >= C.fishX[i] - half && x < C.fishX[i] + C.fishW[i] + half) {
            c = i;
            break;
        }
    }
    for (int i = 0; i < C.fishRows; i++) {
        if (y >= C.fishY[i] - half && y < C.fishY[i] + C.fishH[i] + half) {
            r = i;
            break;
        }
    }
    if (c < 0 || r < 0) {
        return -1;
    }
    const int index = r * C.fishCols + c;
    return index < CarCount() ? index : -1;
}

// Where the swelling wants to be: under the mouse (read from the last
// layout), or on the selected tile when the keyboard is used.
void FishFocusGoal(double* gc, double* gr) {
    const CarouselState& C = g_car;
    const int cols = C.fishCols, rows = C.fishRows;
    *gc = C.target % cols;
    *gr = C.target / cols;
    if (!C.fishMouse || C.fishMouseAt.x < 0 || (int)C.fishX.size() != cols ||
        (int)C.fishY.size() != rows) {
        return;
    }
    const float mx = (float)C.fishMouseAt.x, my = (float)C.fishMouseAt.y;
    const float half = C.fishGap / 2;
    double fc = mx < C.fishX[0] ? 0.0 : (double)(cols - 1);
    for (int c = 0; c < cols; c++) {
        if (mx >= C.fishX[c] - half && mx < C.fishX[c] + C.fishW[c] + half) {
            fc = c + (mx - (C.fishX[c] + C.fishW[c] / 2)) /
                         (C.fishW[c] + C.fishGap);
            break;
        }
    }
    double fr = my < C.fishY[0] ? 0.0 : (double)(rows - 1);
    for (int r = 0; r < rows; r++) {
        if (my >= C.fishY[r] - half && my < C.fishY[r] + C.fishH[r] + half) {
            fr = r + (my - (C.fishY[r] + C.fishH[r] / 2)) /
                         (C.fishH[r] + C.fishGap);
            break;
        }
    }
    // Snap to whole tiles: the swelling glides from tile to tile (the spring
    // smooths it) instead of wobbling with every pixel of the mouse.
    double snapC = std::clamp(std::round(fc), 0.0, (double)(cols - 1));
    const double snapR = std::clamp(std::round(fr), 0.0, (double)(rows - 1));
    if ((int)snapR * cols + (int)snapC >= CarCount()) {
        snapC = (double)((CarCount() - 1) % cols);  // (the last row may be short)
    }
    *gc = snapC;
    *gr = snapR;
}

void FishSelect(int index, bool reveal) {
    CarouselState& C = g_car;
    index = std::clamp(index, 0, CarCount() - 1);
    C.target = index;
    C.scroll = index;
    if (reveal) {
        C.fishScrollTarget =
            std::clamp(index / C.fishCols, 0, C.fishRows - 1);
    }
    CarRequest();
    CarKick();
}

// The pictures of the rows around the middle, nearest first, are read on a
// thread; the far ones are let go.
void FishRequest() {
    CarouselState& C = g_car;
    const int n = CarCount();
    const int midRow = (int)std::lround(C.fishScrollTarget);
    const int first = std::max(0, (midRow - 5) * C.fishCols);
    const int last = std::min(n - 1, (midRow + 6) * C.fishCols - 1);
    std::vector<int> want;
    for (int i = first; i <= last; i++) {
        want.push_back(i);
    }
    const int midIndex = midRow * C.fishCols + C.fishCols / 2;
    std::sort(want.begin(), want.end(), [&](int a, int b) {
        return std::abs(a - midIndex) < std::abs(b - midIndex);
    });
    auto* job = new ThumbJob{C.hwnd, {}, C.fishThumb, C.generation, true};
    for (int i : want) {
        if (C.items[i].state == 0) {
            C.items[i].state = 1;
            job->items.push_back({i, C.paths[i]});
        }
    }
    for (int i = 0; i < n; i++) {
        if (C.items[i].state == 2 &&
            (i < first - 3 * C.fishCols || i > last + 3 * C.fishCols)) {
            C.items[i].fishBmp.Reset();
            C.items[i].fishMip.Reset();
            C.items[i].state = 0;
        }
    }
    if (job->items.empty()) {
        delete job;
        return;
    }
    g_threads++;
    HANDLE thread =
        CreateThread(nullptr, 0, ThumbnailThreadProc, job, 0, nullptr);
    if (thread) {
        CloseHandle(thread);
    } else {
        g_threads--;
        for (const auto& item : job->items) {
            C.items[item.first].state = 0;
        }
        delete job;
    }
}

bool TunValid(int v) {
    return g_car.tunWrap || (v >= 0 && v < CarCount());
}

int TunIndex(int v) {
    const int n = CarCount();
    return g_car.tunWrap ? ((v % n) + n) % n : v;
}

void TunnelSetup() {
    CarouselState& C = g_car;
    const float monitorW = (float)(C.monitor.right - C.monitor.left);
    const float monitorH = (float)(C.monitor.bottom - C.monitor.top);
    const float height = std::round(monitorH * 0.92f);
    C.fxSize = {(LONG)monitorW, (LONG)height};
    C.fxPosition = {C.monitor.left,
                    C.monitor.top + (LONG)((monitorH - height) / 2)};
    C.tunHeroH = std::round(std::min(height * 0.50f, monitorW * 0.44f / 1.6f));
    C.tunHeroW = std::round(C.tunHeroH * 1.6f);
    C.tunVx = monitorW * 0.5f;
    C.tunVy = std::round(height * 0.42f);
    C.tunWall = std::round(monitorW * 0.58f);
    C.tunFrameH = std::round(height * 0.40f);
    C.tunLift = std::round(height * 0.04f);
    C.tunWallHH = std::round(height * 0.62f);
    C.tunLabelY = C.tunVy + C.tunHeroH / 2 + std::round(18 * C.scale);
    C.tunWrap = CarCount() >= 17;
    C.tunBake = {(LONG)C.tunHeroW, (LONG)C.tunHeroH};
    C.tunThumb = {(LONG)std::ceil(C.tunHeroW * 1.1f),
                  (LONG)std::ceil(C.tunHeroH * 1.1f)};
}

// The frame `v` as a quad: vertical left / right edges at xL / xR, the top
// edge at tL..tR and the bottom edge at bL..bR.
struct TunQuad {
    float xL = 0, xR = 0, tL = 0, bL = 0, tR = 0, bR = 0;
    float alpha = 1, dark = 0, hero = 0;
};

// The camera's fly-in at the opening (places, goes 6 -> 0).
float TunFly() {
    const float q = 1.0f - (float)std::clamp(g_car.tunClock / 0.9, 0.0, 1.0);
    return 6.0f * q * q * q;
}

// d: places from the camera (0 = the selected one, > 0 further on).
bool TunnelPose(int v, float d, TunQuad* q) {
    const CarouselState& C = g_car;
    if (d < -1.4f || d > kTunReach) {
        return false;
    }
    const float side = (((v % 2) + 2) % 2) ? 1.0f : -1.0f;
    const float half = kTunSpan * 0.5f;
    auto P = [](float z) { return 1.0f / (1.0f + kTunK * std::max(z, -1.5f)); };
    const float pn = P(d - half), pf = P(d + half);
    const float xn = C.tunVx + side * C.tunWall * pn;
    const float xf = C.tunVx + side * C.tunWall * pf;
    const float cn = C.tunVy - C.tunLift * pn, cf = C.tunVy - C.tunLift * pf;
    const float hn = C.tunFrameH * pn * 0.5f, hf = C.tunFrameH * pf * 0.5f;
    TunQuad w;
    if (side < 0) {
        w.xL = xn; w.xR = xf;
        w.tL = cn - hn; w.bL = cn + hn; w.tR = cf - hf; w.bR = cf + hf;
    } else {
        w.xL = xf; w.xR = xn;
        w.tL = cf - hf; w.bL = cf + hf; w.tR = cn - hn; w.bR = cn + hn;
    }
    // Near the camera it turns to face it (the selected one: straight-on).
    const float hw = C.tunHeroW * 0.5f, hh = C.tunHeroH * 0.5f;
    const float t = std::clamp(1.0f - std::fabs(d), 0.0f, 1.0f);
    const float k = t * t * (3 - 2 * t);
    auto mix = [k](float a, float b) { return a + (b - a) * k; };
    q->xL = mix(w.xL, C.tunVx - hw);
    q->xR = mix(w.xR, C.tunVx + hw);
    q->tL = mix(w.tL, C.tunVy - hh);
    q->bL = mix(w.bL, C.tunVy + hh);
    q->tR = mix(w.tR, C.tunVy - hh);
    q->bR = mix(w.bR, C.tunVy + hh);
    const float fog = std::clamp(d / kTunReach, 0.0f, 1.0f);
    q->hero = k;
    q->dark = 0.62f * std::pow(fog, 0.8f) * (1.0f - k);
    q->alpha = d < 0 ? std::clamp(1.0f + d, 0.0f, 1.0f)
                     : std::clamp((kTunReach - d) / 2.5f, 0.0f, 1.0f);
    return q->alpha > 0.01f;
}

// A point on frame `v` (`d` places from the camera), `u` of the way across it
// (0 = its left edge, 1 = its right edge), with true perspective: its x on
// the screen and the top / bottom edge there. Matches TunnelPose at both ends.
void TunnelEdge(int v,
                float d,
                float u,
                float hero,
                float* x,
                float* top,
                float* bottom) {
    const CarouselState& C = g_car;
    const float side = (((v % 2) + 2) % 2) ? 1.0f : -1.0f;
    const float half = kTunSpan * 0.5f;
    const float z = side < 0 ? (d - half) + u * kTunSpan
                             : (d + half) - u * kTunSpan;
    const float P = 1.0f / (1.0f + kTunK * std::max(z, -1.5f));
    const float wx = C.tunVx + side * C.tunWall * P;
    const float cy = C.tunVy - C.tunLift * P;
    const float hh = C.tunFrameH * P * 0.5f;
    const float hw = C.tunHeroW * 0.5f, hhh = C.tunHeroH * 0.5f;
    const float hx = C.tunVx - hw + u * 2 * hw;
    *x = wx + (hx - wx) * hero;
    *top = (cy - hh) + ((C.tunVy - hhh) - (cy - hh)) * hero;
    *bottom = (cy + hh) + ((C.tunVy + hhh) - (cy + hh)) * hero;
}

// The frame under a point (the nearest to the camera): its place in the row.
bool TunnelHit(float x, float y, int* hit) {
    const CarouselState& C = g_car;
    const float fly = TunFly();
    const int base = (int)std::floor(C.tunScroll);
    float best = 1e9f;
    bool found = false;
    for (int v = base - 2; v <= base + (int)kTunReach + 2; v++) {
        if (!TunValid(v)) {
            continue;
        }
        const float dd = (float)(v - C.tunScroll);
        const float d = dd + (dd >= -0.001f ? fly : 0.0f);
        TunQuad q;
        if (!TunnelPose(v, d, &q) || q.alpha < 0.3f || x < q.xL ||
            x > q.xR || q.xR - q.xL < 1.0f) {
            continue;
        }
        const float u = (x - q.xL) / (q.xR - q.xL);
        const float top = q.tL + (q.tR - q.tL) * u;
        const float bottom = q.bL + (q.bR - q.bL) * u;
        if (y >= top && y <= bottom && std::fabs(d) < best) {
            best = std::fabs(d);
            *hit = v;
            found = true;
        }
    }
    return found;
}

// The frames ahead of the camera (and two behind) are read on a thread.
void TunnelRequest() {
    CarouselState& C = g_car;
    const int n = CarCount();
    const int center = CarIndex(C.target);
    auto* job = new ThumbJob{C.hwnd, {}, C.tunThumb, C.generation, true};
    for (int k = 0; k <= 12; k++) {
        for (int sign : {1, -1}) {
            if ((k == 0 && sign == -1) || (sign == -1 && k > 2)) {
                continue;
            }
            const int v = C.target + sign * k;
            if (!TunValid(v)) {
                continue;
            }
            const int i = TunIndex(v);
            if (C.items[i].state == 0) {
                C.items[i].state = 1;
                job->items.push_back({i, C.paths[i]});
            }
        }
    }
    for (int i = 0; i < n; i++) {
        int distance = std::abs(i - center);
        if (C.tunWrap) {
            distance = std::min(distance, n - distance);
        }
        if (C.items[i].state == 2 && distance > 20) {
            C.items[i].tunBmp.Reset();
            C.items[i].tunMip.Reset();
            C.items[i].state = 0;
        }
    }
    if (job->items.empty()) {
        delete job;
        return;
    }
    g_threads++;
    HANDLE thread =
        CreateThread(nullptr, 0, ThumbnailThreadProc, job, 0, nullptr);
    if (thread) {
        CloseHandle(thread);
    } else {
        g_threads--;
        for (const auto& item : job->items) {
            C.items[item.first].state = 0;
        }
        delete job;
    }
}
// the far ones are let go.
void CarRequest() {
    CarouselState& C = g_car;
    if (C.hex) {
        HexRequest();
        return;
    }
    if (C.spiral) {
        SpiralRequest();
        return;
    }
    if (C.fish) {
        FishRequest();
        return;
    }
    if (C.tun) {
        TunnelRequest();
        return;
    }
    const int n = CarCount();
    const int center = CarIndex(C.target);
    auto* job = new ThumbJob{C.hwnd,
                             {},
                             C.thumbSize,
                             C.generation};
    for (int k = 0; k <= 6; k++) {
        for (int sign : {1, -1}) {
            if (k == 0 && sign == -1) {
                continue;
            }
            const int v = C.target + sign * k;
            if (!CarValid(v)) {
                continue;
            }
            const int i = CarIndex(v);
            if (C.items[i].state == 0 ||
                (C.lqTarget > 0.5 && k <= 3 && C.items[i].state == 2 &&
                 C.items[i].bitmap && !C.items[i].lqR)) {
                C.items[i].state = 1;
                job->items.push_back({i, C.paths[i]});
            }
        }
    }
    for (int i = 0; i < n; i++) {
        int distance = std::abs(i - center);
        if (C.wrap) {
            distance = std::min(distance, n - distance);
        }
        if (distance > 4) {  // colour copies are only needed near the middle
            C.items[i].lqR.Reset();
            C.items[i].lqG.Reset();
            C.items[i].lqB.Reset();
        }
        if (C.items[i].state == 2 && distance > 14) {
            C.items[i].bitmap.Reset();
            C.items[i].hexBmp.Reset();
            C.items[i].lqR.Reset();
            C.items[i].lqG.Reset();
            C.items[i].lqB.Reset();
            C.items[i].state = 0;
        }
    }
    if (job->items.empty()) {
        delete job;
        return;
    }
    g_threads++;
    HANDLE thread = CreateThread(nullptr, 0, ThumbnailThreadProc, job, 0,
                                 nullptr);
    if (thread) {
        CloseHandle(thread);
    } else {
        g_threads--;
        for (const auto& item : job->items) {
            C.items[item.first].state = 0;
        }
        delete job;
    }
}

// Draws a pill with a line of text, centered; returns where it ends.
float CarPill(ID2D1DCRenderTarget* target,
              ID2D1SolidColorBrush* brush,
              const std::wstring& text,
              IDWriteTextFormat* format,
              float y,
              float padX,
              float padY,
              float backAlpha,
              float textAlpha,
              float maxWidth) {
    CarouselState& C = g_car;
    ComPtr<IDWriteTextLayout> layout;
    if (!format ||
        FAILED(C.dwrite->CreateTextLayout(text.c_str(), (UINT32)text.size(),
                                          format, maxWidth, 1000.0f,
                                          layout.GetAddressOf()))) {
        return y;
    }
    DWRITE_TEXT_METRICS metrics{};
    layout->GetMetrics(&metrics);
    const float w = std::min(metrics.width, maxWidth);
    const D2D1_RECT_F rect{(C.size.cx - w) / 2 - padX, y,
                           (C.size.cx + w) / 2 + padX,
                           y + metrics.height + 2 * padY};
    const float radius = (rect.bottom - rect.top) / 2;
    brush->SetColor(D2D1::ColorF(0, 0, 0, backAlpha));
    target->FillRoundedRectangle({rect, radius, radius}, brush);
    brush->SetColor(D2D1::ColorF(1, 1, 1, textAlpha));
    target->DrawTextLayout({(C.size.cx - w) / 2, y + padY}, layout.Get(), brush);
    return rect.bottom;
}

// Reads what the chip shows for a picture (once per picture): its size in
// pixels (only the file's header is read), file size, name and type.
void CarLoadInfo(int index) {
    CarouselState& C = g_car;
    if (C.infoIndex == index) {
        return;
    }
    C.infoIndex = index;
    const std::wstring& path = C.paths[index];
    C.infoName = PathFindFileName(path.c_str());
    PCWSTR ext = PathFindExtension(path.c_str());
    C.infoType = ext && *ext ? ext + 1 : L"";
    for (auto& ch : C.infoType) {
        ch = (wchar_t)towupper(ch);
    }
    C.infoSize.clear();
    C.infoDims.clear();
    WIN32_FILE_ATTRIBUTE_DATA attr{};
    if (GetFileAttributesEx(path.c_str(), GetFileExInfoStandard, &attr)) {
        const unsigned long long bytes =
            ((unsigned long long)attr.nFileSizeHigh << 32) |
            attr.nFileSizeLow;
        if (bytes >= 1024ull * 1024) {
            const unsigned long long tenths = bytes * 10 / (1024ull * 1024);
            C.infoSize = std::to_wstring(tenths / 10) + L"." +
                         std::to_wstring(tenths % 10) + L" MB";
        } else {
            const unsigned long long tenths = bytes * 10 / 1024;
            C.infoSize = std::to_wstring(tenths / 10) + L"." +
                         std::to_wstring(tenths % 10) + L" KB";
        }
    }
    if (C.wic) {
        ComPtr<IWICBitmapDecoder> decoder;
        ComPtr<IWICBitmapFrameDecode> frame;
        UINT w = 0, h = 0;
        if (SUCCEEDED(C.wic->CreateDecoderFromFilename(
                path.c_str(), nullptr, GENERIC_READ,
                WICDecodeMetadataCacheOnDemand, decoder.GetAddressOf())) &&
            SUCCEEDED(decoder->GetFrame(0, frame.GetAddressOf())) &&
            SUCCEEDED(frame->GetSize(&w, &h))) {
            C.infoDims = std::to_wstring(w) + L" \u00D7 " + std::to_wstring(h);
        }
    }
}

// Cards style: a small box in the corner of the middle card with the
// picture's size in pixels, its file size, its name and a badge with its type.
void CarChip(ID2D1DCRenderTarget* target,
             ID2D1SolidColorBrush* brush,
             const D2D1_RECT_F& card,
             int index,
             float alpha) {
    CarouselState& C = g_car;
    if (alpha <= 0.01f || !C.chipMono || !C.chipSmall || !C.chipSans) {
        return;
    }
    CarLoadInfo(index);
    const float s = C.scale;
    const float pad = std::round(12 * s);
    const float margin = std::round(14 * s);
    const float gap = std::round(3 * s);
    const float badgeGap = std::round(8 * s);
    const float badgePadX = std::round(6 * s);
    const float badgePadY = std::round(2 * s);
    const float maxInner =
        std::max(40.0f, (card.right - card.left) - 2 * margin - 2 * pad);
    auto make = [&](const std::wstring& text, IDWriteTextFormat* format,
                    float width) -> ComPtr<IDWriteTextLayout> {
        ComPtr<IDWriteTextLayout> layout;
        C.dwrite->CreateTextLayout(text.c_str(), (UINT32)text.size(), format,
                                   std::max(10.0f, width), 200.0f,
                                   layout.GetAddressOf());
        return layout;
    };

    ComPtr<IDWriteTextLayout> dims, size, name, badge;
    DWRITE_TEXT_METRICS dm{}, sm{}, nm{}, bm{};
    float badgeW = 0;
    if (!C.infoDims.empty()) {
        dims = make(C.infoDims, C.chipMono.Get(), maxInner);
    }
    if (!C.infoSize.empty()) {
        size = make(C.infoSize, C.chipSmall.Get(), maxInner);
    }
    if (!C.infoType.empty()) {
        badge = make(C.infoType, C.chipSmall.Get(), maxInner);
    }
    if (badge) {
        badge->GetMetrics(&bm);
        badgeW = bm.width + 2 * badgePadX;
    }
    name = make(C.infoName, C.chipSans.Get(),
                maxInner - (badge ? badgeW + badgeGap : 0));
    if (!name) {
        return;
    }
    float contentW = 0, contentH = 0;
    if (dims) {
        dims->GetMetrics(&dm);
        contentW = std::max(contentW, dm.width);
        contentH += dm.height + gap;
    }
    if (size) {
        size->GetMetrics(&sm);
        contentW = std::max(contentW, sm.width);
        contentH += sm.height + gap;
    }
    name->GetMetrics(&nm);
    const float nameW = std::min(nm.width, maxInner - (badge ? badgeW + badgeGap : 0));
    contentW = std::max(contentW, nameW + (badge ? badgeGap + badgeW : 0));
    contentH += nm.height;

    const float left = card.left + margin;
    const float bottom = card.bottom - margin;
    const D2D1_RECT_F box{left, bottom - contentH - 2 * pad,
                          left + contentW + 2 * pad, bottom};
    const float r = std::round(8 * s);
    brush->SetColor(D2D1::ColorF(0.05f, 0.05f, 0.06f, 0.78f * alpha));
    target->FillRoundedRectangle({box, r, r}, brush);
    brush->SetColor(D2D1::ColorF(1, 1, 1, 0.10f * alpha));
    target->DrawRoundedRectangle({box, r, r}, brush, 1.0f);

    float y = box.top + pad;
    if (dims) {
        brush->SetColor(D2D1::ColorF(1, 1, 1, 0.95f * alpha));
        target->DrawTextLayout({left + pad, y}, dims.Get(), brush);
        y += dm.height + gap;
    }
    if (size) {
        brush->SetColor(D2D1::ColorF(0.68f, 0.68f, 0.72f, 0.9f * alpha));
        target->DrawTextLayout({left + pad, y}, size.Get(), brush);
        y += sm.height + gap;
    }
    brush->SetColor(D2D1::ColorF(1, 1, 1, 0.95f * alpha));
    target->DrawTextLayout({left + pad, y}, name.Get(), brush);
    if (badge) {
        float cr = 0.7f, cg = 0.7f, cb = 0.75f;
        if (C.infoType == L"PNG") {
            cr = 0.96f, cg = 0.42f, cb = 0.46f;
        } else if (C.infoType == L"JPG" || C.infoType == L"JPEG" ||
                   C.infoType == L"JFIF") {
            cr = 0.40f, cg = 0.70f, cb = 0.98f;
        } else if (C.infoType == L"WEBP") {
            cr = 0.45f, cg = 0.88f, cb = 0.58f;
        }
        const float bh = bm.height + 2 * badgePadY;
        const float bx = left + pad + nameW + badgeGap;
        const float by = y + (nm.height - bh) / 2;
        const float br = std::round(4 * s);
        brush->SetColor(D2D1::ColorF(cr, cg, cb, 0.18f * alpha));
        target->FillRoundedRectangle({{bx, by, bx + badgeW, by + bh}, br, br},
                                     brush);
        brush->SetColor(D2D1::ColorF(cr, cg, cb, alpha));
        target->DrawTextLayout({bx + badgePadX, by + badgePadY}, badge.Get(),
                               brush);
    }
}

void CarKick();  // (defined further down; the hexagon code below uses it)

// ---------------------------------------------------------------------------
// The hexagon style: where a hexagon is, drawing, and the mouse
// ---------------------------------------------------------------------------

// The middle of picture `i` on the screen. Columns are fixed to the scrolling
// track; odd columns sit half a pitch lower so the honeycomb interlocks.
void HexCenter(int i, float* cx, float* cy) {
    const CarouselState& C = g_car;
    const int col = i / C.hexPerCol;
    const int r = i % C.hexPerCol;
    *cx = C.size.cx / 2.0f + (float)(col - C.hexScroll) * C.hexPitchX;
    *cy = C.hexTop + C.hexH / 2 + r * C.hexPitchY +
          ((col & 1) ? C.hexPitchY / 2 : 0.0f);
}

// Edge falloff: full size and opacity in the middle zone, then each hexagon
// shrinks around its own center and fades out toward the left / right edges.
struct HexFall {
    float scale, alpha;
};

HexFall HexFalloff(float cx) {
    const CarouselState& C = g_car;
    const float half = C.size.cx / 2.0f;
    const float d = std::fabs(cx - half);
    const float outer = half * 0.97f;
    const float inner = std::min(C.hexPitchX * kHexActiveCols, outer * 0.6f);
    const float t =
        std::clamp((d - inner) / std::max(1.0f, outer - inner), 0.0f, 1.0f);
    const float e = t * t * (3 - 2 * t);  // smoothstep
    return {1.0f - e, 1.0f - e};
}

// The columns that can be on the screen now.
void HexColRange(int* first, int* last) {
    const CarouselState& C = g_car;
    const int span = (int)std::ceil(C.size.cx / 2.0f / C.hexPitchX) + 1;
    *first = std::max(0, (int)std::floor(C.hexScroll) - span);
    *last = std::min(C.hexCols - 1, (int)std::ceil(C.hexScroll) + span);
}

// The picture under a point of the window, or -1.
int HexAt(float x, float y) {
    CarouselState& C = g_car;
    int firstCol, lastCol;
    HexColRange(&firstCol, &lastCol);
    const float hw = C.hexR;
    const float hh = C.hexH / 2;
    int best = -1;
    float bestDist = 1e30f;
    for (int col = firstCol; col <= lastCol; col++) {
        for (int r = 0; r < C.hexPerCol; r++) {
            const int i = col * C.hexPerCol + r;
            if (i >= CarCount()) {
                break;
            }
            float cx, cy;
            HexCenter(i, &cx, &cy);
            const HexFall f = HexFalloff(cx);
            if (f.alpha < 0.2f) {
                continue;
            }
            const float dx = std::fabs(x - cx) / f.scale;
            const float dy = std::fabs(y - cy) / f.scale;
            if (dx <= hw && dy <= hh &&
                1.7320508f * dx + dy <= 1.7320508f * hw) {
                const float dist = std::hypot(x - cx, y - cy);
                if (dist < bestDist) {
                    bestDist = dist;
                    best = i;
                }
            }
        }
    }
    return best;
}

// Selects a picture (keys or mouse) and scrolls to it if it's out of view.
void HexSelect(int index, bool reveal = true) {
    CarouselState& C = g_car;
    index = std::clamp(index, 0, CarCount() - 1);
    if (index == C.target) {
        return;
    }
    C.target = index;
    C.scroll = index;  // (the strip's own scroll isn't used in the grid)
    C.hexWheel = false;
    if (reveal) {
        HexReveal(false);
    }
    CarRequest();
    CarKick();
}

// ---------------------------------------------------------------------------
// Ambient backdrop: a blurred, darkened copy of the selected picture, blurred
// once per picture (1/8 size), cached (max 4 bitmaps), cross-faded.
// ---------------------------------------------------------------------------

constexpr float kAmbAlpha = 0.92f;     // opacity of the backdrop window
constexpr float kAmbVignette = 0.55f;  // darkness at the edges
constexpr double kAmbFade = 0.25;      // cross-fade (seconds)

// Bakes the backdrop pixels of a thumbnail (once, on arrival).
void AmbientStore(int index, IWICBitmapSource* source) {
    CarouselState& C = g_car;
    const UINT W = (UINT)C.ambW, H = (UINT)C.ambH;
    UINT sw = 0, sh = 0;
    if (!g_cfg.ambient || !C.wic || !source || W < 8 || H < 8 ||
        FAILED(source->GetSize(&sw, &sh)) || !sw || !sh) {
        return;
    }
    const double k = std::max((double)W / sw, (double)H / sh);
    const UINT coverW = std::max<UINT>(W, (UINT)std::ceil(sw * k));
    const UINT coverH = std::max<UINT>(H, (UINT)std::ceil(sh * k));
    const WICRect crop{(INT)((coverW - W) / 2), (INT)((coverH - H) / 2),
                       (INT)W, (INT)H};
    ComPtr<IWICBitmapScaler> scaler;
    ComPtr<IWICBitmapClipper> clipper;
    if (FAILED(C.wic->CreateBitmapScaler(scaler.GetAddressOf())) ||
        FAILED(scaler->Initialize(source, coverW, coverH,
                                  WICBitmapInterpolationModeFant)) ||
        FAILED(C.wic->CreateBitmapClipper(clipper.GetAddressOf())) ||
        FAILED(clipper->Initialize(scaler.Get(), &crop))) {
        return;
    }
    std::vector<uint32_t> a((size_t)W * H), b((size_t)W * H);
    if (FAILED(clipper->CopyPixels(nullptr, W * 4, (UINT)(a.size() * 4),
                                   (BYTE*)a.data()))) {
        return;
    }
    for (int pass = 0; pass < 2; pass++) {
        FrostBlurLines(a.data(), b.data(), (int)H, (int)W, 1, (size_t)W, 5);
        FrostBlurLines(b.data(), a.data(), (int)W, (int)H, (size_t)W, 1, 5);
    }
    for (uint32_t& c : a) {  // about 60% darker
        c = 0xFF000000u | (((((c >> 16) & 255) * 100) >> 8) << 16) |
            (((((c >> 8) & 255) * 100) >> 8) << 8) | (((c & 255) * 100) >> 8);
    }
    C.items[index].ambPx = std::move(a);
    // Let go of the pixels of pictures that were dropped.
    for (CarouselItem& it : C.items) {
        if (it.state != 2 && !it.ambPx.empty()) {
            it.ambPx.clear();
            it.ambPx.shrink_to_fit();
        }
    }
}

// The cached backdrop bitmap of a picture (made from its pixels when needed).
ID2D1Bitmap* AmbientGet(int index) {
    CarouselState& C = g_car;
    if (index < 0 || index >= CarCount() || !C.dimCanvas.target) {
        return nullptr;
    }
    for (auto& e : C.ambCache) {
        if (e.index == index && e.bmp) {
            e.used = NowSeconds();
            return e.bmp.Get();
        }
    }
    CarouselItem& item = C.items[index];
    if (item.ambPx.empty() ||
        item.ambPx.size() != (size_t)C.ambW * (size_t)C.ambH) {
        return nullptr;
    }
    int slot = -1;
    for (int i = 0; i < 4; i++) {
        const auto& e = C.ambCache[i];
        if (e.index >= 0 && (e.index == C.ambFrom || e.index == C.ambTo)) {
            continue;
        }
        if (slot < 0 || e.used < C.ambCache[slot].used) {
            slot = i;
        }
    }
    if (slot < 0) {
        return nullptr;
    }
    auto& e = C.ambCache[slot];
    e.bmp.Reset();
    e.index = -1;
    if (FAILED(C.dimCanvas.target->CreateBitmap(
            D2D1::SizeU((UINT32)C.ambW, (UINT32)C.ambH), item.ambPx.data(),
            (UINT32)C.ambW * 4,
            D2D1::BitmapProperties(
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                  D2D1_ALPHA_MODE_PREMULTIPLIED),
                96.0f, 96.0f),
            e.bmp.GetAddressOf()))) {
        return nullptr;
    }
    e.index = index;
    e.used = NowSeconds();
    return e.bmp.Get();
}

// Redraws the backdrop only when the picture or the cross-fade changed; a
// change of the picker's fade only re-presents it.
void AmbientRender(float opacity) {
    CarouselState& C = g_car;
    if (!C.dimHwnd || !C.dimCanvas.target || CarCount() == 0) {
        return;
    }
    const double now = NowSeconds();
    const int want = CarIndex(C.target);
    if (want != C.ambTo && AmbientGet(want)) {
        C.ambFrom = C.ambTo;
        C.ambTo = want;
        C.ambStart = now;
    }
    const float f =
        C.ambFrom < 0
            ? 1.0f
            : (float)std::clamp((now - C.ambStart) / kAmbFade, 0.0, 1.0);
    const float e = f * f * (3 - 2 * f);
    const bool fading = f < 1.0f;
    if (fading || C.ambBusy || C.ambDrawnTo != C.ambTo) {
        const SIZE sz{C.monitor.right - C.monitor.left,
                      C.monitor.bottom - C.monitor.top};
        if (C.dimCanvas.Begin(sz)) {
            ID2D1DCRenderTarget* t = C.dimCanvas.target.Get();
            const D2D1_RECT_F full{0, 0, (float)sz.cx, (float)sz.cy};
            ID2D1Bitmap* to = AmbientGet(C.ambTo);
            ID2D1Bitmap* from = fading ? AmbientGet(C.ambFrom) : nullptr;
            if (to) {
                if (from) {
                    t->DrawBitmap(from, full, 1.0f,
                                  D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
                }
                t->DrawBitmap(to, full, from ? e : 1.0f,
                              D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
                const D2D1_GRADIENT_STOP stops[3] = {
                    {0.0f, D2D1::ColorF(0, 0, 0, 0.0f)},
                    {0.55f, D2D1::ColorF(0, 0, 0, 0.0f)},
                    {1.0f, D2D1::ColorF(0, 0, 0, kAmbVignette)}};
                ComPtr<ID2D1GradientStopCollection> collection;
                ComPtr<ID2D1RadialGradientBrush> vignette;
                const D2D1_POINT_2F mid =
                    D2D1::Point2F(sz.cx * 0.5f, sz.cy * 0.5f);
                const float reach = std::hypot(mid.x, mid.y);
                if (SUCCEEDED(t->CreateGradientStopCollection(
                        stops, 3, collection.GetAddressOf())) &&
                    SUCCEEDED(t->CreateRadialGradientBrush(
                        D2D1::RadialGradientBrushProperties(
                            mid, D2D1::Point2F(0, 0), reach, reach),
                        collection.Get(), vignette.GetAddressOf()))) {
                    t->FillRectangle(full, vignette.Get());
                }
            } else {
                ComPtr<ID2D1SolidColorBrush> flat;
                t->CreateSolidColorBrush(D2D1::ColorF(0, 0, 0, 0.42f),
                                         flat.GetAddressOf());
                if (flat) {
                    t->FillRectangle(full, flat.Get());
                }
            }
            C.dimCanvas.Finish();
        }
        C.ambDrawnTo = C.ambTo;
        C.ambAlpha = -1;  // present again
    }
    C.ambBusy = fading;  // (one more frame after it ends)
    const int a = (int)std::lround(std::clamp(opacity, 0.0f, 1.0f) *
                                   kAmbAlpha * 255.0f);
    if (a != C.ambAlpha && C.dimCanvas.dib) {
        C.ambAlpha = a;
        SIZE s = C.dimCanvas.size;
        POINT src{0, 0};
        POINT pos{C.monitor.left, C.monitor.top};
        BLENDFUNCTION blend{AC_SRC_OVER, 0, (BYTE)a, AC_SRC_ALPHA};
        UpdateLayeredWindow(C.dimHwnd, nullptr, &pos, &s, C.dimCanvas.dc,
                            &src, 0, &blend, ULW_ALPHA);
    }
}

// The dimmed desktop behind the grid: a window of its own (plain black with a
// constant see-through level, so it costs nothing to draw), under the picker.
// A click on it closes the picker; the wheel still scrolls the grid.
LRESULT CALLBACK DimProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_ERASEBKGND: {
            RECT rect;
            GetClientRect(hwnd, &rect);
            FillRect((HDC)wParam, &rect, (HBRUSH)GetStockObject(BLACK_BRUSH));
            return 1;
        }
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_MOUSEWHEEL:
            if (g_car.hwnd) {
                SendMessage(g_car.hwnd, WM_MOUSEWHEEL, wParam, lParam);
            }
            return 0;
        case WM_LBUTTONUP:
        case WM_RBUTTONUP:
            if (g_car.hwnd) {
                PostMessage(g_car.hwnd, WM_CLOSE, 0, 0);
            }
            return 0;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

// How dark the desktop is: follows the picker's own fade.
void HexSetDim(float opacity) {
    CarouselState& C = g_car;
    if (!C.dimHwnd) {
        return;
    }
    if (C.ambOn) {
        AmbientRender(opacity);
        return;
    }
    const int alpha = (int)std::lround(std::clamp(opacity, 0.0f, 1.0f) *
                                       kHexBackdrop * 255.0f);
    if (alpha == C.dimAlpha) {
        return;
    }
    C.dimAlpha = alpha;
    SetLayeredWindowAttributes(C.dimHwnd, 0, (BYTE)alpha, LWA_ALPHA);
}

// Shows (under the picker) or hides the dimmed desktop.
void HexShowDim(bool on) {
    CarouselState& C = g_car;
    if (on) {
        if (!g_dimClassRegistered) {
            WNDCLASS wc{};
            wc.lpfnWndProc = DimProc;
            wc.hInstance = GetModuleHandle(nullptr);
            wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
            wc.lpszClassName = kDimClass;
            if (RegisterClass(&wc)) {
                g_dimClassRegistered = true;
            }
        }
        const int w = C.monitor.right - C.monitor.left;
        const int h = C.monitor.bottom - C.monitor.top;
        if (!C.dimHwnd && g_dimClassRegistered) {
            C.dimHwnd = CreateWindowEx(
                WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST |
                    WS_EX_NOACTIVATE,
                kDimClass, L"", WS_POPUP, C.monitor.left, C.monitor.top, w, h,
                nullptr, nullptr, GetModuleHandle(nullptr), nullptr);
            if (C.dimHwnd) {
                C.dimAlpha = 0;
                C.ambOn = g_cfg.ambient;
                if (C.ambOn) {
                    // Per-pixel alpha: AmbientRender fills it.
                    C.ambOn = C.dimCanvas.Create(C.d2d.Get());
                    if (C.ambOn) {
                        C.dimCanvas.target->SetDpi(96.0f, 96.0f);
                    }
                }
                if (!C.ambOn) {
                    SetLayeredWindowAttributes(C.dimHwnd, 0, 0, LWA_ALPHA);
                }
            }
        }
        if (C.dimHwnd) {
            SetWindowPos(C.dimHwnd, HWND_TOPMOST, C.monitor.left,
                         C.monitor.top, w, h,
                         SWP_NOACTIVATE | SWP_SHOWWINDOW);
            // (The picker stays over it.)
            SetWindowPos(C.hwnd, HWND_TOP, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        }
    } else if (C.dimHwnd) {
        if (!C.ambOn) {
            SetLayeredWindowAttributes(C.dimHwnd, 0, 0, LWA_ALPHA);
        }
        C.ambAlpha = -1;
        C.dimAlpha = 0;
        ShowWindow(C.dimHwnd, SW_HIDE);
    }
}

// The name pill at the bottom-center of a hexagon (drawn in the hexagon's own
// coordinates, so it scales with it).
void HexBadge(ID2D1DCRenderTarget* target,
              ID2D1SolidColorBrush* brush,
              int index,
              float alpha) {
    CarouselState& C = g_car;
    if (alpha <= 0.02f || !C.chipSans) {
        return;
    }
    CarouselItem& item = C.items[index];
    if (item.badge.empty()) {
        std::wstring name = PathFindFileName(C.paths[index].c_str());
        const size_t dot = name.find_last_of(L'.');
        if (dot != std::wstring::npos && dot > 0) {
            name.resize(dot);
        }
        item.badge = name;
    }
    const float s = C.scale;
    const float maxW = C.hexW * 0.46f;
    ComPtr<IDWriteTextLayout> layout;
    if (FAILED(C.dwrite->CreateTextLayout(
            item.badge.c_str(), (UINT32)item.badge.size(), C.chipSans.Get(),
            maxW, 100.0f, layout.GetAddressOf()))) {
        return;
    }
    DWRITE_TEXT_METRICS m{};
    layout->GetMetrics(&m);
    const float w = std::min(m.width, maxW);
    const float padX = std::round(8 * s);
    const float padY = std::round(3 * s);
    const float h = m.height + 2 * padY;
    const float bottom = C.hexH / 2 - std::round(14 * s);
    const D2D1_RECT_F rect{-w / 2 - padX, bottom - h, w / 2 + padX, bottom};
    brush->SetColor(D2D1::ColorF(0, 0, 0, 0.62f * alpha));
    target->FillRoundedRectangle({rect, h / 2, h / 2}, brush);
    brush->SetColor(D2D1::ColorF(1, 1, 1, 0.92f * alpha));
    target->DrawTextLayout({-w / 2, bottom - h + padY}, layout.Get(), brush);
}

// The honeycomb: dark empty slots, pictures popping into them, every hexagon
// scaled / faded by its place on the screen; the selected one is lit and
// framed.
void CarDrawHex(float opacity) {
    CarouselState& C = g_car;
    if (!C.hwnd || !C.canvas.Begin(C.size)) {
        return;
    }
    ID2D1DCRenderTarget* target = C.canvas.target.Get();
    ComPtr<ID2D1SolidColorBrush> brush;
    target->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1),
                                  brush.GetAddressOf());
    if (!brush || !C.hexGeom) {
        C.canvas.End(C.hwnd, C.position, 0);
        return;
    }
    const int n = CarCount();
    if ((int)C.hexAmt.size() != n) {
        C.hexAmt.assign(n, 0.0f);
    }
    if ((int)C.hexShow.size() != n) {
        C.hexShow.assign(n, 0.0f);
    }
    const float s = C.scale;
    const D2D1_MATRIX_3X2_F none = D2D1::Matrix3x2F::Identity();

    // (The dimmed desktop is a window of its own; it fades with the picker.)
    HexSetDim(opacity);

    struct Cell {
        int index;
        float cx, cy, scale, alpha, amt, show;
    };
    std::vector<Cell> cells;
    int firstCol, lastCol;
    HexColRange(&firstCol, &lastCol);
    for (int col = firstCol; col <= lastCol; col++) {
        for (int r = 0; r < C.hexPerCol; r++) {
            const int i = col * C.hexPerCol + r;
            if (i >= n) {
                break;
            }
            float cx, cy;
            HexCenter(i, &cx, &cy);
            const HexFall f = HexFalloff(cx);
            if (f.alpha < 0.01f) {
                continue;
            }
            cells.push_back({i, cx, cy, f.scale, f.alpha, C.hexAmt[i],
                             C.hexShow[i]});
        }
    }
    // The lit ones last, so they are over their neighbours.
    std::sort(cells.begin(), cells.end(),
              [](const Cell& a, const Cell& b) { return a.amt < b.amt; });

    for (const Cell& v : cells) {
        CarouselItem& item = C.items[v.index];
        const float ease = 1.0f - std::pow(1.0f - v.show, 3.0f);
        const float pop =
            v.scale * (1.0f + kHexPop * v.amt) * (0.7f + 0.3f * ease);

        // The empty slot (stays under the picture; shows while it isn't in).
        const bool covered = ease > 0.99f && v.alpha > 0.99f && item.hexBmp;
        if (!covered) {
            target->SetTransform(D2D1::Matrix3x2F::Scale(v.scale, v.scale) *
                                 D2D1::Matrix3x2F::Translation(v.cx, v.cy));
            brush->SetColor(D2D1::ColorF(0.03f, 0.04f, 0.08f,
                                         0.40f * v.alpha * (1.0f - 0.6f * ease)));
            target->FillGeometry(C.hexGeom.Get(), brush.Get());
        }

        if (ease < 0.01f || !item.hexBmp) {
            target->SetTransform(none);
            continue;
        }
        const float a = v.alpha * ease;

        // A soft shadow under the lit one.
        if (v.amt > 0.02f) {
            for (int i = 3; i >= 1; i--) {
                const float grow = pop * (1.0f + 0.03f * i);
                target->SetTransform(
                    D2D1::Matrix3x2F::Scale(grow, grow) *
                    D2D1::Matrix3x2F::Translation(v.cx, v.cy + 6 * s));
                brush->SetColor(D2D1::ColorF(0, 0, 0, 0.10f * v.amt * a));
                target->FillGeometry(C.hexGeom.Get(), brush.Get());
            }
        }

        target->SetTransform(D2D1::Matrix3x2F::Scale(pop, pop) *
                             D2D1::Matrix3x2F::Translation(v.cx, v.cy));
        const D2D1_SIZE_F size = item.hexBmp->GetSize();
        target->DrawBitmap(item.hexBmp.Get(),
                           {-size.width / 2, -size.height / 2, size.width / 2,
                            size.height / 2},
                           a, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        // The ones that aren't selected are a little dimmed.
        const float dark = kHexDim * (1.0f - v.amt) * a;
        if (dark > 0.005f) {
            brush->SetColor(D2D1::ColorF(0.01f, 0.02f, 0.05f, dark));
            target->FillGeometry(C.hexGeom.Get(), brush.Get());
        }
        // The selected one: a clean white frame.
        if (v.amt > 0.02f) {
            brush->SetColor(D2D1::ColorF(1, 1, 1, v.amt * a));
            target->DrawGeometry(C.hexGeom.Get(), brush.Get(),
                                 std::max(2.0f, 2.5f * s));
        }
        // The name pill (not on the tiny ones at the edges).
        if (ease > 0.3f && v.scale > 0.45f) {
            HexBadge(target, brush.Get(), v.index, a);
        }
        target->SetTransform(none);
    }

    // The name, the place in the folder, and the keys.
    const int index = C.target;
    std::wstring name = PathFindFileName(C.paths[index].c_str());
    PathRemoveExtension(&name[0]);
    name.resize(wcslen(name.c_str()));
    const std::wstring label = name + L"   \u00B7   " +
                               std::to_wstring(index + 1) + L" / " +
                               std::to_wstring(n);
    const std::wstring hint =
        std::wstring(L"hover or \u2190 \u2191 \u2193 \u2192 browse     wheel / "
                     L"drag scroll     Enter / click set     T transition: ") +
        kTransitionNames[g_cfg.transition] +
        (UsesSubject(g_cfg.transition)
             ? L"     U subject     Del forget"
             : L"") +
        L"     H next full-screen style     S normal styles     F folder     "
        L"Esc close     Live wallpaper library: https://github.com/rocksdanister/lively/wiki/Wallpapers";
    float y = CarPill(target, brush.Get(), label, C.labelFormat.Get(),
                      C.hexLabelY, std::round(16 * s), std::round(6 * s), 0.6f,
                      0.95f, C.size.cx * 0.55f) +
              std::round(8 * s);
    CarPill(target, brush.Get(), hint, C.hintFormat.Get(), y,
            std::round(14 * s), std::round(4 * s), 0.45f, 0.7f,
            C.size.cx * 0.8f);
    C.canvas.End(C.hwnd, C.position,
                 (BYTE)std::clamp(opacity * 255, 0.0f, 255.0f));
}

// The picture under a point of the window: its place in the row.
bool SpiralHit(float x, float y, int* hit) {
    CarouselState& C = g_car;
    const int base = (int)std::floor(C.spScroll);
    float bestD = -1;
    bool found = false;
    for (int v = base - 8; v <= base + 9; v++) {
        if (!SpiralValid(v)) {
            continue;
        }
        const float u = (float)(v - C.spScroll);
        if (std::fabs(u) >= kSpiralReach - 0.5f) {
            continue;
        }
        const SpiralSpot p = SpiralPlace(u);
        if (p.alpha < 0.3f) {
            continue;
        }
        const float rad = std::max(p.d / 2, 10.0f * C.scale);
        const float dx = x - p.x, dy = y - p.y;
        if (dx * dx + dy * dy <= rad * rad && p.d > bestD) {
            bestD = p.d;
            *hit = v;
            found = true;
        }
    }
    return found;
}

// The spiral: a soft glow behind the middle, a thin thread along both arms,
// and the circles on it (small ones first, the big ones over them).
void CarDrawSpiral(float opacity) {
    CarouselState& C = g_car;
    if (!C.hwnd || !C.canvas.Begin(C.size)) {
        return;
    }
    ID2D1DCRenderTarget* target = C.canvas.target.Get();
    ComPtr<ID2D1SolidColorBrush> brush;
    target->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1),
                                  brush.GetAddressOf());
    if (!brush) {
        C.canvas.End(C.hwnd, C.position, 0);
        return;
    }
    const float s = C.scale;
    const D2D1_POINT_2F mid = D2D1::Point2F(C.spCx, C.spCy);
    const float open = (float)std::clamp(C.spClock / 0.6, 0.0, 1.0);

    // (The dimmed desktop is a window of its own; it fades with the picker.)
    HexSetDim(opacity);

    // A soft glow behind the middle picture.
    {
        const float rg = C.spBig * 1.05f;
        const D2D1_GRADIENT_STOP stops[2] = {
            {0.0f, D2D1::ColorF(0.50f, 0.78f, 1.0f, 0.20f * open)},
            {1.0f, D2D1::ColorF(0.50f, 0.78f, 1.0f, 0.0f)}};
        ComPtr<ID2D1GradientStopCollection> collection;
        ComPtr<ID2D1RadialGradientBrush> glow;
        if (SUCCEEDED(target->CreateGradientStopCollection(
                stops, 2, collection.GetAddressOf())) &&
            SUCCEEDED(target->CreateRadialGradientBrush(
                D2D1::RadialGradientBrushProperties(
                    mid, D2D1::Point2F(0, 0), rg, rg),
                collection.Get(), glow.GetAddressOf()))) {
            target->FillEllipse(D2D1::Ellipse(mid, rg, rg), glow.Get());
        }
    }

    // The thread the pictures glide along (both arms, fading out).
    {
        D2D1_POINT_2F last{};
        bool have = false;
        for (int k = -70; k <= 70; k++) {
            const SpiralSpot p = SpiralPlace(k * 0.1f);
            const D2D1_POINT_2F pt = D2D1::Point2F(p.x, p.y);
            if (have) {
                brush->SetColor(
                    D2D1::ColorF(0.75f, 0.88f, 1.0f, 0.20f * p.alpha));
                target->DrawLine(last, pt, brush.Get(),
                                 std::max(1.0f, 1.3f * s));
            }
            last = pt;
            have = true;
        }
    }

    struct Entry {
        int v;
        SpiralSpot p;
    };
    std::vector<Entry> entries;
    const int base = (int)std::floor(C.spScroll);
    for (int v = base - 8; v <= base + 9; v++) {
        if (!SpiralValid(v)) {
            continue;
        }
        const float u = (float)(v - C.spScroll);
        if (std::fabs(u) >= kSpiralReach) {
            continue;
        }
        const SpiralSpot p = SpiralPlace(u);
        if (p.alpha < 0.01f) {
            continue;
        }
        entries.push_back({v, p});
    }
    std::sort(entries.begin(), entries.end(),
              [](const Entry& a, const Entry& b) { return a.p.d < b.p.d; });

    for (const Entry& e : entries) {
        const SpiralSpot& p = e.p;
        CarouselItem& item = C.items[SpiralIndex(e.v)];
        const float rad = p.d / 2;
        const D2D1_POINT_2F c = D2D1::Point2F(p.x, p.y);

        // A soft shadow.
        for (int i = 3; i >= 1; i--) {
            const float g = rad + i * (0.035f * p.d + 1.5f * s);
            brush->SetColor(D2D1::ColorF(0, 0, 0, 0.08f * p.alpha));
            target->FillEllipse(
                D2D1::Ellipse(D2D1::Point2F(p.x, p.y + 0.05f * p.d + 3 * s),
                              g, g),
                brush.Get());
        }

        // The picture (the smaller copy for the small circles), or a dark
        // disc while it is being read.
        ID2D1Bitmap* bmp = item.spBmp.Get();
        if (item.spMip && p.d < 0.8f * C.spBig) {
            bmp = item.spMip.Get();
        }
        if (bmp) {
            const D2D1_RECT_F rect{p.x - rad, p.y - rad, p.x + rad,
                                   p.y + rad};
            target->DrawBitmap(bmp, rect, p.alpha,
                               D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        } else {
            brush->SetColor(D2D1::ColorF(0.10f, 0.11f, 0.14f, 0.85f * p.alpha));
            target->FillEllipse(D2D1::Ellipse(c, rad, rad), brush.Get());
        }

        // The ones away from the middle are a little dimmed.
        const float dark = 0.40f * (1.0f - p.close) * p.alpha;
        if (dark > 0.005f) {
            brush->SetColor(D2D1::ColorF(0.01f, 0.02f, 0.05f, dark));
            target->FillEllipse(D2D1::Ellipse(c, rad, rad), brush.Get());
        }

        // A hairline on all of them, a lit ring on the selected one.
        brush->SetColor(
            D2D1::ColorF(1, 1, 1, (0.10f + 0.10f * p.close) * p.alpha));
        target->DrawEllipse(D2D1::Ellipse(c, rad - 0.5f, rad - 0.5f),
                            brush.Get(), 1.0f);
        if (p.close > 0.02f) {
            const float k = p.close * p.alpha;
            const float w = std::max(2.0f, 3.0f * s);
            brush->SetColor(D2D1::ColorF(0.55f, 0.85f, 1.0f, 0.10f * k));
            target->DrawEllipse(D2D1::Ellipse(c, rad + w, rad + w),
                                brush.Get(), w * 4.0f);
            brush->SetColor(D2D1::ColorF(0.55f, 0.85f, 1.0f, 0.22f * k));
            target->DrawEllipse(D2D1::Ellipse(c, rad + 0.5f * w, rad + 0.5f * w),
                                brush.Get(), w * 2.2f);
            brush->SetColor(D2D1::ColorF(1, 1, 1, k));
            target->DrawEllipse(D2D1::Ellipse(c, rad - 0.5f * w, rad - 0.5f * w),
                                brush.Get(), w);
        }
    }

    // The name, the place in the folder, and the keys.
    const int index = SpiralIndex(C.target);
    std::wstring name = PathFindFileName(C.paths[index].c_str());
    PathRemoveExtension(&name[0]);
    name.resize(wcslen(name.c_str()));
    const std::wstring label = name + L"   \u00B7   " +
                               std::to_wstring(index + 1) + L" / " +
                               std::to_wstring(CarCount());
    const std::wstring hint =
        std::wstring(L"\u2190 \u2191 \u2193 \u2192 browse     wheel scroll     "
                     L"Enter / click set     T transition: ") +
        kTransitionNames[g_cfg.transition] +
        (UsesSubject(g_cfg.transition)
             ? L"     U subject     Del forget"
             : L"") +
        L"     H next full-screen style     S normal styles     F folder     "
        L"Esc close";
    float y = CarPill(target, brush.Get(), label, C.labelFormat.Get(),
                      C.spLabelY, std::round(16 * s), std::round(6 * s), 0.6f,
                      0.95f, C.size.cx * 0.55f) +
              std::round(8 * s);
    CarPill(target, brush.Get(), hint, C.hintFormat.Get(), y,
            std::round(14 * s), std::round(4 * s), 0.45f, 0.7f,
            C.size.cx * 0.9f);
    C.canvas.End(C.hwnd, C.position,
                 (BYTE)std::clamp(opacity * 255, 0.0f, 255.0f));
}

// Switches the window between the band (strip, fan, slant, cards) and the
// full-screen styles: 1 = the hexagon grid (a band of its own, with the dimmed
// desktop behind it), 2 = the spiral. This is instant; CarSwitchMode does it
// while nothing shows.
void CarSetMode(int mode) {
    CarouselState& C = g_car;
    const int now = CarMode();
    if (!C.hwnd || now == mode) {
        return;
    }
    C.hex = mode == 1;
    C.spiral = mode == 2;
    C.fish = mode == 3;
    C.tun = mode == 4;
    C.target = CarIndex(C.target);
    C.scroll = C.target;
    C.lqVel = 0;
    // (The pictures being read were for the other layout: drop them.)
    C.generation = ++g_carouselGeneration;
    const float monitorH = (float)(C.monitor.bottom - C.monitor.top);
    if (mode == 1) {
        C.hexAmt.assign(CarCount(), 0.0f);
        C.hexShow.assign(CarCount(), 0.0f);  // every tile pops in again
        C.hexClock = 0;
        C.hexDrag = C.hexDragMoved = false;
        C.size = {C.monitor.right - C.monitor.left, (LONG)C.hexBandH};
        C.position = {C.monitor.left,
                      C.monitor.top + (LONG)((monitorH - C.hexBandH) / 2)};
        // Only a real mouse move selects: the mouse resting where it is
        // doesn't.
        POINT cursor{};
        GetCursorPos(&cursor);
        C.mouseLast = {cursor.x - C.position.x, cursor.y - C.position.y};
        HexReveal(true);
        HexShowDim(true);
    } else if (mode == 2) {
        SpiralSetup();
        C.size = C.spSize;
        C.position = C.spPosition;
        C.spScroll = C.target;
        C.spVel = 0;
        C.spClock = 0;  // the bloom plays again
        HexShowDim(true);
    } else if (mode == 3) {
        FishSetup();
        C.size = C.fxSize;
        C.position = C.fxPosition;
        const double row = std::clamp(C.target / C.fishCols, 0, C.fishRows - 1);
        C.fishScroll = C.fishScrollTarget = row;
        C.fishVel = 0;
        C.fishClock = 0;
        C.fishFc = C.target % C.fishCols;
        C.fishFr = C.target / C.fishCols;
        C.fishFcV = C.fishFrV = 0;
        C.fishMouse = C.fishDrag = C.fishDragMoved = false;
        C.fishMouseAt = {-1, -1};
        HexShowDim(true);
    } else if (mode == 4) {
        TunnelSetup();
        C.size = C.fxSize;
        C.position = C.fxPosition;
        C.tunScroll = C.target;
        C.tunVel = 0;
        C.tunClock = 0;  // the fly-in plays again
        HexShowDim(true);
    } else {
        C.size = C.bandSize;
        C.position = C.bandPosition;
        C.ambBusy = false;
        HexShowDim(false);
    }
    // Pictures read for another layout don't have the bitmap this one needs:
    // read them again.
    for (CarouselItem& it : C.items) {
        const bool have = mode == 1   ? (bool)it.hexBmp
                          : mode == 2 ? (bool)it.spBmp
                          : mode == 3 ? (bool)it.fishBmp
                          : mode == 4 ? (bool)it.tunBmp
                                      : (bool)it.bitmap;
        if (mode != 2) {
            it.spBmp.Reset();
            it.spMip.Reset();
        }
        if (mode != 3) {
            it.fishBmp.Reset();
            it.fishMip.Reset();
        }
        if (mode != 4) {
            it.tunBmp.Reset();
            it.tunMip.Reset();
        }
        if (mode != 0) {
            it.lqR.Reset();
            it.lqG.Reset();
            it.lqB.Reset();
        }
        if (it.state == 1 || (it.state == 2 && !have)) {
            it.state = 0;
        }
    }
    SetWindowPos(C.hwnd, HWND_TOPMOST, C.position.x, C.position.y, C.size.cx,
                 C.size.cy, SWP_NOACTIVATE);
    CarRequest();
}

// Asks for another layout (0 band, 1 hexagons, 2 spiral): the picker fades
// out, CarTick changes the window while nothing shows, and it fades back in.
void CarSwitchMode(int want) {
    CarouselState& C = g_car;
    if (!C.hwnd) {
        return;
    }
    const int now = CarMode();
    if (now == want) {
        if (C.switchTo >= 0) {
            // Changed its mind halfway: stay, fade back in.
            C.switchTo = -1;
            C.openStart = NowSeconds();
            C.openLen = 0.12;
        }
        return;
    }
    if (C.switchTo == want) {
        return;
    }
    C.switchTo = want;
    C.switchStart = NowSeconds();
}

// The keys line shared by the full-screen styles.
std::wstring CarHint(PCWSTR keys) {
    return std::wstring(keys) + L"     T transition: " +
           kTransitionNames[g_cfg.transition] +
           (UsesSubject(g_cfg.transition)
                ? L"     U subject     Del forget"
                : L"") +
           L"     H next full-screen style     S normal styles     F folder"
           L"     Esc close     Live wallpaper library: https://github.com/rocksdanister/lively/wiki/Wallpapers";
}

// The name pill at the bottom of a tile.
void FishBadge(ID2D1DCRenderTarget* target,
               ID2D1SolidColorBrush* brush,
               int index,
               float cx,
               float bottom,
               float maxW,
               float alpha) {
    CarouselState& C = g_car;
    if (alpha <= 0.02f || !C.chipSans) {
        return;
    }
    CarouselItem& item = C.items[index];
    if (item.badge.empty()) {
        std::wstring name = PathFindFileName(C.paths[index].c_str());
        const size_t dot = name.find_last_of(L'.');
        if (dot != std::wstring::npos && dot > 0) {
            name.resize(dot);
        }
        item.badge = name;
    }
    ComPtr<IDWriteTextLayout> layout;
    if (FAILED(C.dwrite->CreateTextLayout(
            item.badge.c_str(), (UINT32)item.badge.size(), C.chipSans.Get(),
            std::max(20.0f, maxW), 100.0f, layout.GetAddressOf()))) {
        return;
    }
    DWRITE_TEXT_METRICS m{};
    layout->GetMetrics(&m);
    const float w = std::min(m.width, maxW);
    const float padX = std::round(8 * C.scale);
    const float padY = std::round(3 * C.scale);
    const float h = m.height + 2 * padY;
    const D2D1_RECT_F rect{cx - w / 2 - padX, bottom - h, cx + w / 2 + padX,
                           bottom};
    brush->SetColor(D2D1::ColorF(0, 0, 0, 0.62f * alpha));
    target->FillRoundedRectangle({rect, h / 2, h / 2}, brush);
    brush->SetColor(D2D1::ColorF(1, 1, 1, 0.92f * alpha));
    target->DrawTextLayout({cx - w / 2, bottom - h + padY}, layout.Get(),
                           brush);
}

// The fisheye grid: a tidy grid; tiles near the focus swell and push the
// others apart.
void CarDrawFish(float opacity) {
    CarouselState& C = g_car;
    if (!C.hwnd || !C.canvas.Begin(C.size)) {
        return;
    }
    ID2D1DCRenderTarget* target = C.canvas.target.Get();
    ComPtr<ID2D1SolidColorBrush> brush;
    target->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1),
                                  brush.GetAddressOf());
    if (!brush || C.fishCols <= 0) {
        C.canvas.End(C.hwnd, C.position, 0);
        return;
    }
    const int n = CarCount();
    if ((int)C.fishShow.size() != n) {
        C.fishShow.assign(n, 0.0f);
    }
    HexSetDim(opacity);
    FishLayout();
    const float s = C.scale;
    const float peak = kFishPeak - 1.0f;
    const float fadeZone = std::round(70 * s);
    const float cornerR = std::round(14 * s);
    for (int pass = 0; pass < 2; pass++) {  // the selected one last
        for (int r = 0; r < C.fishRows; r++) {
            const float cellH = C.fishH[r];
            const float cy = C.fishY[r] + cellH / 2;
            const float edge = std::clamp(
                std::min(cy, C.fishLabelY - cy) / fadeZone, 0.0f, 1.0f);
            if (edge <= 0.01f) {
                continue;
            }
            for (int c = 0; c < C.fishCols; c++) {
                const int i = r * C.fishCols + c;
                if (i >= n) {
                    break;
                }
                if ((i == C.target) != (pass == 1)) {
                    continue;
                }
                const float cx = C.fishX[c] + C.fishW[c] / 2;
                const float dist = (float)std::hypot(c - C.fishFc, r - C.fishFr);
                const float sc = std::min({1.0f + peak * FishGauss(dist),
                                           C.fishW[c] / C.fishTW,
                                           cellH / C.fishTH});
                CarouselItem& item = C.items[i];
                const float ease = 1.0f - std::pow(1.0f - C.fishShow[i], 3.0f);
                const float pop = sc * (0.93f + 0.07f * ease);
                const float w = C.fishTW * pop, h = C.fishTH * pop;
                const float a = edge * ease;
                const D2D1_RECT_F rect{cx - w / 2, cy - h / 2, cx + w / 2,
                                       cy + h / 2};
                const float rad = cornerR * (w / (float)C.fishBake.cx);
                if (!item.fishBmp || ease < 0.99f) {
                    // The empty slot, until the picture pops in.
                    const float ws = C.fishTW * sc, hs = C.fishTH * sc;
                    brush->SetColor(D2D1::ColorF(
                        0.03f, 0.04f, 0.08f,
                        0.40f * edge * (1.0f - 0.6f * ease)));
                    target->FillRoundedRectangle(
                        {{cx - ws / 2, cy - hs / 2, cx + ws / 2, cy + hs / 2},
                         rad, rad},
                        brush.Get());
                }
                if (!item.fishBmp || ease < 0.01f) {
                    continue;
                }
                const float lift = std::clamp((sc - 1.1f) / peak, 0.0f, 1.0f);
                if (lift > 0.02f) {
                    for (int k = 3; k >= 1; k--) {
                        const float g = k * 4 * s;
                        brush->SetColor(
                            D2D1::ColorF(0, 0, 0, 0.10f * lift * a));
                        target->FillRoundedRectangle(
                            {{rect.left - g, rect.top - g + 6 * s,
                              rect.right + g, rect.bottom + g + 6 * s},
                             rad + g, rad + g},
                            brush.Get());
                    }
                }
                ID2D1Bitmap* bmp = item.fishBmp.Get();
                if (item.fishMip && sc / kFishPeak < 0.6f) {
                    bmp = item.fishMip.Get();
                }
                target->DrawBitmap(bmp, rect, a,
                                   D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
                const float dark =
                    0.30f * (1.0f - std::clamp((sc - 1.0f) / peak, 0.0f, 1.0f)) *
                    a;
                if (dark > 0.005f) {
                    brush->SetColor(D2D1::ColorF(0.01f, 0.02f, 0.05f, dark));
                    target->FillRoundedRectangle({rect, rad, rad}, brush.Get());
                }
                brush->SetColor(D2D1::ColorF(1, 1, 1, 0.10f * a));
                target->DrawRoundedRectangle({rect, rad, rad}, brush.Get(),
                                             1.0f);
                if (i == C.target) {
                    const float w2 = std::max(2.0f, 3.0f * s);
                    brush->SetColor(D2D1::ColorF(0.55f, 0.85f, 1.0f, 0.10f * a));
                    target->DrawRoundedRectangle({rect, rad, rad}, brush.Get(),
                                                 w2 * 4.0f);
                    brush->SetColor(D2D1::ColorF(0.55f, 0.85f, 1.0f, 0.22f * a));
                    target->DrawRoundedRectangle({rect, rad, rad}, brush.Get(),
                                                 w2 * 2.2f);
                    brush->SetColor(D2D1::ColorF(1, 1, 1, a));
                    target->DrawRoundedRectangle({rect, rad, rad}, brush.Get(),
                                                 w2);
                    FishBadge(target, brush.Get(), i, cx,
                              rect.bottom - std::round(12 * s), w * 0.8f, a);
                }
            }
        }
    }
    const int index = C.target;
    std::wstring name = PathFindFileName(C.paths[index].c_str());
    PathRemoveExtension(&name[0]);
    name.resize(wcslen(name.c_str()));
    const std::wstring label = name + L"   \u00B7   " +
                               std::to_wstring(index + 1) + L" / " +
                               std::to_wstring(n);
    const std::wstring hint = CarHint(
        L"\u2190 \u2191 \u2193 \u2192 select     wheel / drag scroll     "
        L"hover swell     Enter / click set");
    float y = CarPill(target, brush.Get(), label, C.labelFormat.Get(),
                      C.fishLabelY, std::round(16 * s), std::round(6 * s),
                      0.6f, 0.95f, C.size.cx * 0.55f) +
              std::round(8 * s);
    CarPill(target, brush.Get(), hint, C.hintFormat.Get(), y,
            std::round(14 * s), std::round(4 * s), 0.45f, 0.7f,
            C.size.cx * 0.9f);
    C.canvas.End(C.hwnd, C.position,
                 (BYTE)std::clamp(opacity * 255, 0.0f, 255.0f));
}

// The depth tunnel: frames on the walls of a corridor, the camera flies
// along it; the selected frame faces you at the end.
void CarDrawTunnel(float opacity) {
    CarouselState& C = g_car;
    if (!C.hwnd || !C.canvas.Begin(C.size)) {
        return;
    }
    ID2D1DCRenderTarget* target = C.canvas.target.Get();
    ComPtr<ID2D1SolidColorBrush> brush;
    ComPtr<ID2D1Layer> layer;
    target->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1),
                                  brush.GetAddressOf());
    target->CreateLayer(nullptr, layer.GetAddressOf());
    if (!brush || !layer) {
        C.canvas.End(C.hwnd, C.position, 0);
        return;
    }
    HexSetDim(opacity);
    const float s = C.scale;
    const D2D1_POINT_2F vp = D2D1::Point2F(C.tunVx, C.tunVy);
    const float open = (float)std::clamp(C.tunClock / 0.9, 0.0, 1.0);
    const float fly = TunFly();
    const D2D1_MATRIX_3X2_F none = D2D1::Matrix3x2F::Identity();
    const float cornerR = std::round(10 * s);

    // Thin glowing lines of the corridor, converging on the vanishing point.
    {
        const D2D1_GRADIENT_STOP stops[3] = {
            {0.0f, D2D1::ColorF(0.55f, 0.85f, 1.0f, 0.0f)},
            {0.45f, D2D1::ColorF(0.55f, 0.85f, 1.0f, 0.10f)},
            {1.0f, D2D1::ColorF(0.55f, 0.85f, 1.0f, 0.40f)}};
        ComPtr<ID2D1GradientStopCollection> collection;
        if (SUCCEEDED(target->CreateGradientStopCollection(
                stops, 3, collection.GetAddressOf()))) {
            for (int e = 0; e < 4; e++) {
                const float sx = (e & 1) ? 1.0f : -1.0f;
                const float sy = (e & 2) ? 1.0f : -1.0f;
                const D2D1_POINT_2F end =
                    D2D1::Point2F(vp.x + sx * C.tunWall * 1.25f,
                                  vp.y + sy * C.tunWallHH * 1.25f);
                ComPtr<ID2D1LinearGradientBrush> lg;
                if (SUCCEEDED(target->CreateLinearGradientBrush(
                        D2D1::LinearGradientBrushProperties(vp, end),
                        collection.Get(), lg.GetAddressOf()))) {
                    lg->SetOpacity(0.30f * open);
                    target->DrawLine(vp, end, lg.Get(),
                                     std::max(4.0f, 7.0f * s));
                    lg->SetOpacity(open);
                    target->DrawLine(vp, end, lg.Get(),
                                     std::max(1.0f, 1.4f * s));
                }
            }
        }
    }

    const int base = (int)std::floor(C.tunScroll);
    for (int v = base + (int)kTunReach + 2; v >= base - 2; v--) {  // far to near
        if (!TunValid(v)) {
            continue;
        }
        const float dd = (float)(v - C.tunScroll);
        const float d = dd + (dd >= -0.001f ? fly : 0.0f);
        TunQuad q;
        if (!TunnelPose(v, d, &q) || q.xR - q.xL < 2.0f) {
            continue;
        }
        const float left = std::min(q.xL, q.xR), right = std::max(q.xL, q.xR);
        const float top = std::min(q.tL, q.tR), bottom = std::max(q.bL, q.bR);
        if (right < -20 || left > C.size.cx + 20 || bottom < 0 ||
            top > C.size.cy) {
            continue;
        }
        CarouselItem& item = C.items[TunIndex(v)];
        ID2D1Bitmap* bmp = item.tunBmp.Get();
        if (item.tunMip && (q.xR - q.xL) < 0.5f * C.tunHeroW) {
            bmp = item.tunMip.Get();
        }
        ComPtr<ID2D1PathGeometry> poly;
        ComPtr<ID2D1GeometrySink> sink;
        if (SUCCEEDED(C.d2d->CreatePathGeometry(poly.GetAddressOf())) &&
            SUCCEEDED(poly->Open(sink.GetAddressOf()))) {
            sink->BeginFigure(D2D1::Point2F(q.xL, q.tL),
                              D2D1_FIGURE_BEGIN_FILLED);
            const D2D1_POINT_2F pts[3] = {{q.xR, q.tR}, {q.xR, q.bR},
                                          {q.xL, q.bL}};
            sink->AddLines(pts, 3);
            sink->EndFigure(D2D1_FIGURE_END_CLOSED);
            sink->Close();
        } else {
            poly.Reset();
        }
        const float pad = 16 * s;
        target->PushLayer(
            D2D1::LayerParameters(
                D2D1::RectF(left - pad, top - pad, right + pad, bottom + pad),
                nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                D2D1::IdentityMatrix(), q.alpha),
            layer.Get());
        if (bmp) {
            const D2D1_SIZE_F bs = bmp->GetSize();
            const bool flat = q.hero > 0.999f;
            // Thin slices (about 3 px) with a perspective-correct picture, so
            // the sloped frame reads as one continuous surface, not steps.
            const int N =
                flat ? 1
                     : std::clamp((int)std::ceil((right - left) / 3.0f), 4,
                                  220);
            float x0, t0, b0;
            TunnelEdge(v, d, 0.0f, q.hero, &x0, &t0, &b0);
            for (int j = 0; j < N; j++) {
                const float u0 = (float)j / N, u1 = (float)(j + 1) / N;
                float x1, t1, b1;
                TunnelEdge(v, d, u1, q.hero, &x1, &t1, &b1);
                const float w = x1 - x0;
                if (w > 0.01f) {
                    const float cm = (t0 + t1 + b0 + b1) * 0.25f;
                    const float hm = ((b0 - t0) + (b1 - t1)) * 0.5f;
                    const float xm = (x0 + x1) * 0.5f;
                    const float sh = ((t1 - t0) + (b1 - b0)) * 0.5f / w;
                    // A little overlap hides seams; the picture is widened by
                    // the same share so it stays continuous.
                    const float over = j + 1 < N ? 1.25f : 0.0f;
                    const float uo =
                        std::min(1.0f, u1 + (u1 - u0) * over / w);
                    target->SetTransform(D2D1::Matrix3x2F(
                        1.0f, sh, 0.0f, 1.0f, 0.0f, -sh * xm));
                    const D2D1_RECT_F dst{x0, cm - hm * 0.5f, x1 + over,
                                          cm + hm * 0.5f};
                    const D2D1_RECT_F src{u0 * bs.width, 0, uo * bs.width,
                                          bs.height};
                    target->DrawBitmap(bmp, dst, 1.0f,
                                       D2D1_BITMAP_INTERPOLATION_MODE_LINEAR,
                                       &src);
                }
                x0 = x1;
                t0 = t1;
                b0 = b1;
            }
            target->SetTransform(none);
        } else if (poly) {
            brush->SetColor(D2D1::ColorF(0.10f, 0.11f, 0.14f, 0.85f));
            target->FillGeometry(poly.Get(), brush.Get());
        }
        if (poly) {
            if (q.dark > 0.01f) {  // fog
                brush->SetColor(D2D1::ColorF(0.01f, 0.02f, 0.05f, q.dark));
                target->FillGeometry(poly.Get(), brush.Get());
            }
            brush->SetColor(
                D2D1::ColorF(0.75f, 0.9f, 1.0f, 0.16f * (1.0f - q.hero)));
            target->DrawGeometry(poly.Get(), brush.Get(), 1.0f);
        }
        const float ringK = q.hero * q.hero * q.hero * q.hero;
        if (ringK > 0.02f) {  // the lit ring of the selected frame
            const D2D1_RECT_F rc{q.xL, q.tL, q.xR, q.bL};
            const float w2 = std::max(2.0f, 3.0f * s);
            brush->SetColor(D2D1::ColorF(0.55f, 0.85f, 1.0f, 0.10f * ringK));
            target->DrawRoundedRectangle({rc, cornerR, cornerR}, brush.Get(),
                                         w2 * 4.0f);
            brush->SetColor(D2D1::ColorF(0.55f, 0.85f, 1.0f, 0.22f * ringK));
            target->DrawRoundedRectangle({rc, cornerR, cornerR}, brush.Get(),
                                         w2 * 2.2f);
            brush->SetColor(D2D1::ColorF(1, 1, 1, ringK));
            target->DrawRoundedRectangle({rc, cornerR, cornerR}, brush.Get(),
                                         w2);
        }
        target->PopLayer();
    }

    const int index = CarIndex(C.target);
    std::wstring name = PathFindFileName(C.paths[index].c_str());
    PathRemoveExtension(&name[0]);
    name.resize(wcslen(name.c_str()));
    const std::wstring label = name + L"   \u00B7   " +
                               std::to_wstring(index + 1) + L" / " +
                               std::to_wstring(CarCount());
    const std::wstring hint = CarHint(
        L"\u2190 \u2191 \u2193 \u2192 / wheel fly     click a frame to "
        L"select, again to set     Enter set");
    float y = CarPill(target, brush.Get(), label, C.labelFormat.Get(),
                      C.tunLabelY, std::round(16 * s), std::round(6 * s),
                      0.6f, 0.95f * open, C.size.cx * 0.55f) +
              std::round(8 * s);
    CarPill(target, brush.Get(), hint, C.hintFormat.Get(), y,
            std::round(14 * s), std::round(4 * s), 0.45f, 0.7f * open,
            C.size.cx * 0.9f);
    C.canvas.End(C.hwnd, C.position,
                 (BYTE)std::clamp(opacity * 255, 0.0f, 255.0f));
}

constexpr float kCoverSlicePx = 4.5f;  // a slice's width (smaller = smoother, heavier)
constexpr float kCoverRefl = 0.42f;    // reflection height (share of the card's)

// A card of the Coverflow style (also while another style changes into it):
// turned about its vertical axis with true perspective, drawn in thin slices,
// with its reflection on the floor under it. It is all drawn in the card's own
// frame and then moved by `turn` (the fan's tilt, the slant's lean), so it
// blends with the other styles.
void CarCoverCard(ID2D1DCRenderTarget* target,
                  ID2D1SolidColorBrush* brush,
                  ID2D1Layer* layer,
                  const CarouselItem& item,
                  const CardPose& pose,
                  const D2D1::Matrix3x2F& turn,
                  float radius,
                  float frameW,
                  float glow,
                  float slant,
                  float places) {
    CarouselState& C = g_car;
    const float cf = (float)C.cfMix;
    const float hw = pose.w / 2, hh = pose.h / 2;
    const float hz = C.cvCy;          // the horizon (eye level)
    const float offY = pose.cy - hz;  // the card's middle, below it
    const float cosY = std::cos(pose.yaw), sinY = std::sin(pose.yaw);
    const float F = 2.4f * C.cvW;  // camera distance
    const D2D1::Matrix3x2F none = D2D1::Matrix3x2F::Identity();
    // A point of the card (x across, y down, from its middle) on the screen.
    auto place = [&](float x, float y, float* sx, float* sy) {
        const float f = F / (F + x * sinY);
        *sx = pose.cx + x * cosY * f;
        *sy = hz + (offY + y) * f;
    };

    // The card's outline (rounded corners, in perspective).
    ComPtr<ID2D1PathGeometry> path;
    ComPtr<ID2D1GeometrySink> sink;
    if (FAILED(C.d2d->CreatePathGeometry(path.GetAddressOf())) ||
        FAILED(path->Open(sink.GetAddressOf()))) {
        return;
    }
    const float r = std::min(radius, std::min(hw, hh));
    bool first = true;
    for (int c = 0; c < 4; c++) {
        const float cxs = (c == 0 || c == 3) ? 1.0f : -1.0f;
        const float cys = c < 2 ? 1.0f : -1.0f;
        for (int k = 0; k <= 6; k++) {
            const float a = (90.0f * c + 90.0f * k / 6.0f) * kPi / 180.0f;
            float px, py;
            place(cxs * (hw - r) + r * std::cos(a),
                  cys * (hh - r) + r * std::sin(a), &px, &py);
            if (first) {
                sink->BeginFigure(D2D1::Point2F(px, py),
                                  D2D1_FIGURE_BEGIN_FILLED);
                first = false;
            } else {
                sink->AddLine(D2D1::Point2F(px, py));
            }
        }
    }
    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
    sink->Close();
    ComPtr<ID2D1TransformedGeometry> clip;
    if (FAILED(C.d2d->CreateTransformedGeometry(path.Get(), &turn,
                                                clip.GetAddressOf()))) {
        return;
    }

    // The picture's part that fills the card.
    float srcX = 0, srcY = 0, srcW = 1, srcH = 1;
    if (item.bitmap) {
        const D2D1_SIZE_F bs = item.bitmap->GetSize();
        const float aspect = pose.w / pose.h;
        if (bs.width / bs.height > aspect) {
            srcH = bs.height;
            srcW = srcH * aspect;
        } else {
            srcW = bs.width;
            srcH = srcW / aspect;
        }
        srcX = (bs.width - srcW) / 2;
        srcY = (bs.height - srcH) / 2;
    }

    const int N =
        std::fabs(sinY) < 0.02f
            ? 1
            : std::clamp((int)std::ceil(pose.w * std::fabs(cosY) /
                                        kCoverSlicePx),
                         4, 160);
    // Thin slices (the picture mapped with perspective); `reflect`: the
    // bottom of the picture, flipped under the card's bottom edge.
    auto slices = [&](bool reflect) {
        if (!item.bitmap) {
            return;
        }
        const int n = reflect && N > 1 ? std::max(3, N / 2) : N;
        float x0, t0, b0, unused;
        place(-hw, -hh, &x0, &t0);
        place(-hw, hh, &unused, &b0);
        for (int j = 0; j < n; j++) {
            const float u0 = (float)j / n, u1 = (float)(j + 1) / n;
            float x1, t1, b1;
            place(-hw + u1 * pose.w, -hh, &x1, &t1);
            place(-hw + u1 * pose.w, hh, &unused, &b1);
            const float w = x1 - x0;
            if (w > 0.01f) {
                const float cm = (t0 + t1 + b0 + b1) * 0.25f;
                const float hm = ((b0 - t0) + (b1 - t1)) * 0.5f;
                const float xm = (x0 + x1) * 0.5f;
                const float sh = ((t1 - t0) + (b1 - b0)) * 0.5f / w;
                // A little overlap hides seams; the picture is widened by the
                // same share so it stays continuous.
                const float over = j + 1 < n ? 1.25f : 0.0f;
                const float uo = std::min(1.0f, u1 + (u1 - u0) * over / w);
                D2D1::Matrix3x2F m(1.0f, sh, 0.0f, 1.0f, 0.0f, -sh * xm);
                float yTop = cm - hm * 0.5f;
                const float yBot = cm + hm * 0.5f;
                float sY0 = srcY;
                if (reflect) {
                    yTop = yBot - hm * kCoverRefl;
                    sY0 = srcY + srcH * (1.0f - kCoverRefl);
                    m = D2D1::Matrix3x2F::Scale(1.0f, -1.0f,
                                                D2D1::Point2F(xm, yBot)) *
                        m;
                }
                target->SetTransform(m * turn);
                const D2D1_RECT_F dst{x0, yTop, x1 + over, yBot};
                const D2D1_RECT_F src{srcX + u0 * srcW, sY0,
                                      srcX + uo * srcW, srcY + srcH};
                target->DrawBitmap(item.bitmap.Get(), dst, 1.0f,
                                   D2D1_BITMAP_INTERPOLATION_MODE_LINEAR,
                                   &src);
            }
            x0 = x1;
            t0 = t1;
            b0 = b1;
        }
        target->SetTransform(none);
    };

    // The card.
    target->SetTransform(none);
    target->PushLayer(
        D2D1::LayerParameters(D2D1::InfiniteRect(), clip.Get(),
                              D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                              D2D1::IdentityMatrix(), pose.alpha),
        layer);
    if (item.bitmap) {
        slices(false);
    } else {
        target->SetTransform(turn);
        brush->SetColor(D2D1::ColorF(0.10f, 0.11f, 0.14f, 1));
        target->FillGeometry(path.Get(), brush);
        target->SetTransform(none);
    }
    // Shade: the sides are darker, and a turned card gets darker toward its
    // far edge.
    {
        const float sideShade =
            (0.35f + 0.2f * slant) * (1.0f - cf) + 0.18f * cf;
        const float base = (1.0f - pose.closeness) * sideShade;
        const float k = std::min(1.0f, std::fabs(sinY) * 1.2f);
        const float nearA = base * (1.0f - 0.3f * k);
        const float farA = std::min(0.8f, base + 0.30f * std::fabs(sinY));
        const float aL = pose.yaw > 0 ? nearA : farA;
        const float aR = pose.yaw > 0 ? farA : nearA;
        if (aL > 0.005f || aR > 0.005f) {
            const D2D1_GRADIENT_STOP stops[2] = {
                {0.0f, D2D1::ColorF(0.01f * slant, 0.02f * slant,
                                    0.05f * slant, aL)},
                {1.0f, D2D1::ColorF(0.01f * slant, 0.02f * slant,
                                    0.05f * slant, aR)}};
            ComPtr<ID2D1GradientStopCollection> collection;
            ComPtr<ID2D1LinearGradientBrush> shade;
            const float half = hw * std::fabs(cosY);
            if (SUCCEEDED(target->CreateGradientStopCollection(
                    stops, 2, collection.GetAddressOf())) &&
                SUCCEEDED(target->CreateLinearGradientBrush(
                    D2D1::LinearGradientBrushProperties(
                        D2D1::Point2F(pose.cx - half, 0),
                        D2D1::Point2F(pose.cx + half, 0)),
                    collection.Get(), shade.GetAddressOf()))) {
                target->SetTransform(turn);
                target->FillGeometry(path.Get(), shade.Get());
                target->SetTransform(none);
            }
        }
    }
    // The middle card's frame (white, with a soft icy glow).
    if (pose.closeness > 0.05f) {
        const float cr = 1 + (0.55f - 1) * glow;
        const float cg = 1 + (0.85f - 1) * glow;
        target->SetTransform(turn);
        if (glow > 0.01f) {
            brush->SetColor(
                D2D1::ColorF(cr, cg, 1, 0.22f * glow * pose.closeness));
            target->DrawGeometry(path.Get(), brush, frameW * 7.0f);
        }
        brush->SetColor(
            D2D1::ColorF(cr, cg, 1, pose.closeness * pose.closeness));
        target->DrawGeometry(path.Get(), brush, frameW * 2.0f);
        target->SetTransform(none);
    }
    target->PopLayer();

    // The reflection: the bottom of the picture, flipped, fading away down.
    const float refl = cf * pose.alpha * (0.45f + 0.55f * pose.closeness) *
                       0.42f * std::clamp((4.5f - places) / 2.0f, 0.0f, 1.0f);
    if (refl > 0.01f && item.bitmap) {
        const float yb = hz + offY + hh;  // the bottom edge, at the middle
        const D2D1_GRADIENT_STOP stops[3] = {
            {0.0f, D2D1::ColorF(0, 0, 0, refl)},
            {0.45f, D2D1::ColorF(0, 0, 0, refl * 0.30f)},
            {1.0f, D2D1::ColorF(0, 0, 0, 0.0f)}};
        ComPtr<ID2D1GradientStopCollection> collection;
        ComPtr<ID2D1LinearGradientBrush> fade;
        if (SUCCEEDED(target->CreateGradientStopCollection(
                stops, 3, collection.GetAddressOf())) &&
            SUCCEEDED(target->CreateLinearGradientBrush(
                D2D1::LinearGradientBrushProperties(
                    D2D1::Point2F(0, yb),
                    D2D1::Point2F(0, yb + 2 * hh * kCoverRefl)),
                collection.Get(), fade.GetAddressOf()))) {
            target->SetTransform(none);
            target->PushLayer(
                D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr,
                                      D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                      D2D1::IdentityMatrix(), 1.0f,
                                      fade.Get()),
                layer);
            slices(true);
            target->SetTransform(none);
            target->PopLayer();
        }
    }
}

// Three copies of a picture, one colour channel each, with alpha 0: drawn
// over each other they ADD up, so shifting them splits the colours.
void LqBakeChannels(CarouselItem& item, IWICBitmapSource* source) {
    CarouselState& C = g_car;
    UINT w = 0, h = 0;
    if (!C.canvas.target || !source || FAILED(source->GetSize(&w, &h)) ||
        !w || !h) {
        return;
    }
    std::vector<uint32_t> px((size_t)w * h);
    if (FAILED(source->CopyPixels(nullptr, w * 4, (UINT)(px.size() * 4),
                                  (BYTE*)px.data()))) {
        return;
    }
    ComPtr<ID2D1Bitmap>* outs[3] = {&item.lqB, &item.lqG, &item.lqR};
    std::vector<uint32_t> ch(px.size());
    for (int k = 0; k < 3; k++) {
        const int shift = k * 8;  // B, G, R of a BGRA pixel
        for (size_t i = 0; i < px.size(); i++) {
            ch[i] = px[i] & (0xFFu << shift);
        }
        outs[k]->Reset();
        C.canvas.target->CreateBitmap(
            D2D1::SizeU(w, h), ch.data(), w * 4,
            D2D1::BitmapProperties(
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                  D2D1_ALPHA_MODE_PREMULTIPLIED),
                96.0f, 96.0f),
            outs[k]->GetAddressOf());
    }
    if (!item.lqR || !item.lqG || !item.lqB) {
        item.lqR.Reset();
        item.lqG.Reset();
        item.lqB.Reset();
    }
}

// One Liquid card (also while another style glides into / out of it). The
// card is cut into horizontal strips; each strip is sheared so that the
// card's edges follow  lean + bend + wave  continuously. The speed of the
// scroll gives the bend (the middle of the card lags behind) and the RGB split.
void LqDrawCard(ID2D1DCRenderTarget* target,
                ID2D1SolidColorBrush* brush,
                ID2D1Layer* layer,
                CarouselItem& item,
                int index,
                const CardPose& pose,
                float d,
                float flatRadius,
                float slant,
                float deck,
                float gk) {
    CarouselState& C = g_car;
    const float s = C.scale;
    const float lm = (float)C.lqMix;
    const float W = pose.w, H = pose.h;
    if (W < 2.0f || H < 2.0f) {
        return;
    }
    const float top = pose.cy - H * 0.5f;
    const float bottom = pose.cy + H * 0.5f;
    const float cy = pose.cy;
    const D2D1::Matrix3x2F none = D2D1::Matrix3x2F::Identity();
    const D2D1::Matrix3x2F rot = D2D1::Matrix3x2F::Rotation(
        pose.angle, D2D1::Point2F(pose.cx, pose.cy));

    // Speed (clamped) -> one smooth C-curve, a barrel pinch, a border fade
    // and the RGB dispersion (all fade out with the style, all 0 when the
    // row is still).
    const float vel = (float)C.lqVel;
    const float velC = std::clamp(vel, -kLqVelMax, kLqVelMax);
    const float bendN = std::tanh(velC / 5.0f) * lm;
    const float chromN = std::min(1.0f, std::fabs(velC) / kLqVelRef) * lm;
    const float chromaPx =
        (velC < 0 ? -1.0f : 1.0f) * chromN * kLqSplit * s;
    // Lens: the dispersion is a bit stronger on the cards farther from the
    // middle of the screen.
    const float lensK =
        0.6f + 0.4f * std::min(1.0f, std::fabs(pose.cx - C.size.cx * 0.5f) /
                                         (C.size.cx * 0.35f));
    // The bend is measured against the MIDDLE card's size and place, the same
    // for every card, so neighbours always shift together and never collide.
    const float bendAmp = kLqBend * C.lqH * bendN;
    const float curveTop = C.lqCy - C.lqH * 0.5f;
    const float skew = pose.skew;
    // How far the card is moved sideways at height y: the lean plus the
    // C-curve, sin(PI * v), nothing else.
    auto shiftAt = [&](float y) {
        const float v = std::clamp((y - curveTop) / C.lqH, 0.0f, 1.0f);
        return skew * (cy - y) + bendAmp * std::sin(kPi * v);
    };

    // Strip boundaries (whole pixels). At rest the shape is a plain
    // parallelogram, so one strip is exact and cheap.
    const bool bending = std::fabs(bendAmp) > 0.5f;
    const int N = bending ? std::clamp((int)std::ceil(H / 24.0f), 8, 18) : 1;
    std::vector<float> yb((size_t)N + 1);
    for (int k = 0; k <= N; k++) {
        yb[(size_t)k] = std::round(top + H * (float)k / (float)N);
    }
    yb[0] = std::floor(top);
    yb[(size_t)N] = std::ceil(bottom);
    for (int k = 1; k <= N; k++) {
        if (yb[(size_t)k] <= yb[(size_t)k - 1]) {
            yb[(size_t)k] = yb[(size_t)k - 1] + 1.0f;
        }
    }

    // The outline: rounded corners, and the sides follow the bend.
    const float r = std::max(
        1.0f, std::min({flatRadius * (1.0f - lm) + std::round(13 * s) * lm,
                        W * 0.5f, H * 0.5f}));
    struct Pt {
        float y, inset;
    };
    std::vector<Pt> pts;
    const int arc = 8;
    for (int i = 0; i <= arc; i++) {
        const float th = kPi * 0.5f * (float)i / (float)arc;
        pts.push_back({top + r * (1.0f - std::cos(th)),
                       r * (1.0f - std::sin(th))});
    }
    for (int k = 1; k < N; k++) {
        const float y = yb[(size_t)k];
        if (y > top + r + 0.5f && y < bottom - r - 0.5f) {
            pts.push_back({y, 0.0f});
        }
    }
    for (int i = arc; i >= 0; i--) {
        const float th = kPi * 0.5f * (float)i / (float)arc;
        pts.push_back({bottom - r * (1.0f - std::cos(th)),
                       r * (1.0f - std::sin(th))});
    }
    const float xlBase = pose.cx - W * 0.5f;
    const float xrBase = pose.cx + W * 0.5f;
    ComPtr<ID2D1PathGeometry> poly;
    ComPtr<ID2D1GeometrySink> sink;
    if (FAILED(C.d2d->CreatePathGeometry(poly.GetAddressOf())) ||
        FAILED(poly->Open(sink.GetAddressOf()))) {
        return;
    }
    // Barrel pinch: the outline is squeezed towards the card's middle line,
    // more the farther it is from the screen's centre (one lens warp for the
    // whole ribbon, so neighbours stay in step). It only moves the outline
    // inwards, so the picture always covers it.
    const float halfScreen = C.size.cx * 0.5f;
    const float pinchK = kLqPinch * std::fabs(bendN);
    auto squeeze = [&](float xn, float y) {
        const float q =
            std::min(1.0f, std::fabs(xn - halfScreen) / halfScreen);
        return cy + (y - cy) * (1.0f - pinchK * q * q);
    };
    const float ua = r / W, ub = 1.0f - r / W;
    const int M = (pinchK > 0.004f && ub > ua)
                      ? std::clamp((int)(W / 40.0f), 2, 10)
                      : 0;
    // Left side down, bottom edge across, right side up, top edge back.
    for (size_t i = 0; i < pts.size(); i++) {
        const float yy = squeeze(xlBase + pts[i].inset, pts[i].y);
        const D2D1_POINT_2F p =
            D2D1::Point2F(xlBase + shiftAt(yy) + pts[i].inset, yy);
        if (i == 0) {
            sink->BeginFigure(p, D2D1_FIGURE_BEGIN_FILLED);
        } else {
            sink->AddLine(p);
        }
    }
    for (int k = 1; k < M; k++) {  // bottom edge, left to right
        const float xn = xlBase + (ua + (ub - ua) * (float)k / M) * W;
        const float yy = squeeze(xn, bottom);
        sink->AddLine(D2D1::Point2F(xn + shiftAt(yy), yy));
    }
    for (size_t i = pts.size(); i-- > 0;) {
        const float yy = squeeze(xrBase - pts[i].inset, pts[i].y);
        sink->AddLine(D2D1::Point2F(
            xrBase + shiftAt(yy) - pts[i].inset, yy));
    }
    for (int k = M - 1; k >= 1; k--) {  // top edge, right to left
        const float xn = xlBase + (ua + (ub - ua) * (float)k / M) * W;
        const float yy = squeeze(xn, top);
        sink->AddLine(D2D1::Point2F(xn + shiftAt(yy), yy));
    }
    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
    sink->Close();
    ComPtr<ID2D1TransformedGeometry> clip;
    if (FAILED(C.d2d->CreateTransformedGeometry(poly.Get(), &rot,
                                                clip.GetAddressOf()))) {
        return;
    }

    ID2D1Bitmap* img = item.bitmap.Get();
    const bool split = img && std::fabs(d) < 2.6f &&
                       std::fabs(chromaPx) >= 0.6f && item.lqR && item.lqG &&
                       item.lqB;

    // The card.
    target->SetTransform(none);
    target->PushLayer(
        D2D1::LayerParameters(D2D1::InfiniteRect(), clip.Get(),
                              D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                              D2D1::IdentityMatrix(), pose.alpha),
        layer);
    target->SetTransform(rot);
    brush->SetColor(split ? D2D1::ColorF(0, 0, 0, 1)
                          : D2D1::ColorF(0.10f, 0.11f, 0.14f, 1));
    target->FillGeometry(poly.Get(), brush);
    if (img) {
        // The picture keeps one size (cut to fill the card), so a narrow card
        // is a window onto its centre and is never squeezed.
        const D2D1_SIZE_F bs = img->GetSize();
        const float f = std::max(W / bs.width, H / bs.height);
        const float halfSrcW = W * 0.5f / f;
        const float sx0 = std::max(0.0f, bs.width * 0.5f - halfSrcW);
        const float sx1 = std::min(bs.width, bs.width * 0.5f + halfSrcW);
        ID2D1Bitmap* chans[3] = {item.lqR.Get(), item.lqG.Get(),
                                 item.lqB.Get()};
        for (int k = 0; k < N; k++) {
            const float y0 = yb[(size_t)k], y1 = yb[(size_t)k + 1];
            const float S0 = shiftAt(y0), S1 = shiftAt(y1);
            const float sh = (S1 - S0) / (y1 - y0);
            target->SetTransform(
                D2D1::Matrix3x2F(1.0f, 0.0f, sh, 1.0f, S0 - sh * y0, 0.0f) *
                rot);
            const float sy0 =
                std::clamp(bs.height * 0.5f + (y0 - cy) / f, 0.0f, bs.height);
            const float sy1 =
                std::clamp(bs.height * 0.5f + (y1 - cy) / f, 0.0f, bs.height);
            if (sy1 - sy0 < 0.01f) {
                continue;
            }
            const D2D1_RECT_F src{sx0, sy0, sx1, sy1};
            if (!split) {
                target->DrawBitmap(img,
                                   D2D1::RectF(xlBase, y0, xrBase, y1), 1.0f,
                                   D2D1_BITMAP_INTERPOLATION_MODE_LINEAR,
                                   &src);
            } else {
                // The offset follows the arc's slope (steepest near the top
                // and bottom, where the edges bend most) and the lens factor,
                // so the fringe curves with the card and is 0 when still.
                const float vm = std::clamp(
                    ((y0 + y1) * 0.5f - curveTop) / C.lqH, 0.0f, 1.0f);
                const float o =
                    chromaPx * (0.30f + 0.70f * std::fabs(std::cos(kPi * vm))) *
                    lensK;
                const float offs[3] = {-o, 0.0f, o};
                for (int j = 0; j < 3; j++) {
                    target->DrawBitmap(
                        chans[j],
                        D2D1::RectF(xlBase + offs[j], y0, xrBase + offs[j], y1),
                        1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, &src);
                }
            }
        }
    }
    // The side cards are darker.
    {
        const float depth = std::clamp(std::fabs(d) - 1.0f, 0.0f, 4.0f);
        const float darkA = std::min(
            0.85f, (1.0f - pose.closeness) *
                           (0.35f * (1.0f - lm) + 0.50f * lm + 0.2f * slant) +
                       0.10f * deck * depth);
        if (darkA > 0.005f) {
            target->SetTransform(rot);
            brush->SetColor(D2D1::ColorF(0.01f, 0.02f, 0.05f, darkA));
            target->FillGeometry(poly.Get(), brush);
        }
    }
    target->SetTransform(none);
    target->PopLayer();

    // The thin frame of the middle card.
    if (pose.closeness > 0.05f) {
        // The border fades out while the row whips and returns as it settles.
        const float vf = std::min(1.0f, std::fabs(vel) / kLqBorderVel);
        const float borderK = 1.0f - lm * vf * vf * (3.0f - 2.0f * vf);
        const float k =
            pose.closeness * pose.closeness * pose.alpha * borderK;
        const float flatFrame = std::max(
            2.0f - 0.5f * slant, std::round(3 * s * (1.0f - 0.5f * slant)));
        const float fw = flatFrame * (1.0f - lm) + std::max(1.5f, 1.5f * s) * lm;
        const float cr = 1 + (0.55f - 1) * gk;
        const float cg = 1 + (0.85f - 1) * gk;
        target->SetTransform(rot);
        if (gk > 0.01f) {
            brush->SetColor(D2D1::ColorF(cr, cg, 1, 0.22f * gk * k));
            target->DrawGeometry(poly.Get(), brush, fw * 3.5f);
        }
        brush->SetColor(D2D1::ColorF(cr, cg, 1, k));
        target->DrawGeometry(poly.Get(), brush, fw);
        target->SetTransform(none);
    }

    // File name (bottom left) and type badge (top left) on the middle card.
    const float lc = std::clamp((pose.closeness - 0.5f) * 2.0f, 0.0f, 1.0f);
    const float la = lc * lc * pose.alpha * lm;
    if (la > 0.02f && C.chipSans && C.chipSmall && index >= 0 &&
        index < CarCount()) {
        const std::wstring& path = C.paths[index];
        const std::wstring name = PathFindFileName(path.c_str());
        const float mg = std::round(14 * s);
        const float padX = std::round(9 * s);
        const float padY = std::round(4 * s);
        const float maxTextW = std::max(20.0f, W * 0.7f - mg);
        target->SetTransform(rot);
        ComPtr<IDWriteTextLayout> nameL;
        C.dwrite->CreateTextLayout(name.c_str(), (UINT32)name.size(),
                                   C.chipSans.Get(), maxTextW, 100.0f,
                                   nameL.GetAddressOf());
        if (nameL) {
            DWRITE_TEXT_METRICS tm{};
            nameL->GetMetrics(&tm);
            const float ph = tm.height + 2 * padY;
            const float py1 = bottom - mg;
            const float px0 = xlBase + shiftAt(py1 - ph * 0.5f) + mg;
            const D2D1_RECT_F rc{px0, py1 - ph,
                                 px0 + std::min(tm.width, maxTextW) + 2 * padX,
                                 py1};
            brush->SetColor(D2D1::ColorF(0.02f, 0.02f, 0.03f, 0.62f * la));
            target->FillRoundedRectangle({rc, ph / 2, ph / 2}, brush);
            brush->SetColor(D2D1::ColorF(1, 1, 1, 0.92f * la));
            target->DrawTextLayout({px0 + padX, py1 - ph + padY}, nameL.Get(),
                                   brush);
        }
        PCWSTR dot = PathFindExtension(path.c_str());
        std::wstring ext = dot && *dot ? dot + 1 : L"";
        for (auto& ch : ext) {
            ch = (wchar_t)towupper(ch);
        }
        ComPtr<IDWriteTextLayout> extL;
        if (!ext.empty()) {
            C.dwrite->CreateTextLayout(ext.c_str(), (UINT32)ext.size(),
                                       C.chipSmall.Get(), 200.0f, 50.0f,
                                       extL.GetAddressOf());
        }
        if (extL) {
            DWRITE_TEXT_METRICS tm{};
            extL->GetMetrics(&tm);
            float cr = 0.7f, cg = 0.7f, cb = 0.75f;
            if (ext == L"PNG") {
                cr = 0.96f, cg = 0.42f, cb = 0.46f;
            } else if (ext == L"JPG" || ext == L"JPEG" || ext == L"JFIF") {
                cr = 0.40f, cg = 0.70f, cb = 0.98f;
            } else if (ext == L"WEBP") {
                cr = 0.45f, cg = 0.88f, cb = 0.58f;
            }
            const float bpx = std::round(6 * s), bpy = std::round(2 * s);
            const float bh = tm.height + 2 * bpy;
            const float by = top + mg;
            const float bx = xlBase + shiftAt(by + bh * 0.5f) + mg;
            const D2D1_RECT_F rc{bx, by, bx + tm.width + 2 * bpx, by + bh};
            brush->SetColor(D2D1::ColorF(0.02f, 0.02f, 0.03f, 0.55f * la));
            target->FillRoundedRectangle(
                {rc, std::round(4 * s), std::round(4 * s)}, brush);
            brush->SetColor(D2D1::ColorF(cr, cg, cb, la));
            target->DrawTextLayout({bx + bpx, by + bpy}, extL.Get(), brush);
        }
        target->SetTransform(none);
    }
}

void CarDraw(float opacity) {
    CarouselState& C = g_car;
    if (C.hex) {
        CarDrawHex(opacity);
        return;
    }
    if (C.spiral) {
        CarDrawSpiral(opacity);
        return;
    }
    if (C.fish) {
        CarDrawFish(opacity);
        return;
    }
    if (C.tun) {
        CarDrawTunnel(opacity);
        return;
    }
    if (!C.hwnd || !C.canvas.Begin(C.size)) {
        return;
    }
    ID2D1DCRenderTarget* target = C.canvas.target.Get();
    ComPtr<ID2D1SolidColorBrush> brush;
    ComPtr<ID2D1Layer> layer;
    target->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1),
                                  brush.GetAddressOf());
    target->CreateLayer(nullptr, layer.GetAddressOf());
    if (!brush || !layer) {
        C.canvas.End(C.hwnd, C.position, 0);
        return;
    }
    // The fan opens: cards rise and spread out a little while fading in.
    C.spread = 0.7f + 0.3f * opacity;
    const float s = C.scale;
    const float m = (float)C.styleMix;
    const float slant = (float)C.slantMix;
    const float deck = (float)C.dkMix;
    const float flow = (float)C.flMix;
    // 1 only in the Cards style (narrow layout, no lean).
    const float cardsK = std::clamp(slant - (float)C.leanMix, 0.0f, 1.0f);
    const float baseRadius = std::round(10 * s);
    const D2D1_MATRIX_3X2_F none = D2D1::Matrix3x2F::Identity();

    // Coverflow: a soft glow on the floor under the middle card.
    if (C.cfMix > 0.01) {
        const float k = (float)C.cfMix * opacity;
        const D2D1_POINT_2F mid =
            D2D1::Point2F(C.size.cx / 2.0f, C.cvCy + C.cvH / 2);
        const float rx = C.cvW * 0.95f, ry = C.cvH * 0.22f;
        const D2D1_GRADIENT_STOP stops[2] = {
            {0.0f, D2D1::ColorF(0.50f, 0.78f, 1.0f, 0.22f * k)},
            {1.0f, D2D1::ColorF(0.50f, 0.78f, 1.0f, 0.0f)}};
        ComPtr<ID2D1GradientStopCollection> collection;
        ComPtr<ID2D1RadialGradientBrush> floorGlow;
        if (SUCCEEDED(target->CreateGradientStopCollection(
                stops, 2, collection.GetAddressOf())) &&
            SUCCEEDED(target->CreateRadialGradientBrush(
                D2D1::RadialGradientBrushProperties(
                    mid, D2D1::Point2F(0, 0), rx, ry),
                collection.Get(), floorGlow.GetAddressOf()))) {
            target->FillEllipse(D2D1::Ellipse(mid, rx, ry), floorGlow.Get());
        }
    }

    // From the farthest to the nearest, so the middle one is over the rest.
    const int base = (int)std::floor(C.scroll);
    std::vector<std::pair<float, int>> order;
    for (int v = base - 6; v <= base + 7; v++) {
        if (CarValid(v)) {
            order.push_back({(float)std::fabs(v - C.scroll), v});
        }
    }
    std::sort(order.begin(), order.end(),
              [](const auto& a, const auto& b) { return a.first > b.first; });

    // Liquid: the whole row fades out toward the left / right edges (the fade
    // grows with the style, so changing style stays smooth).
    ComPtr<ID2D1Layer> edgeLayer;
    ComPtr<ID2D1GradientStopCollection> edgeStops;
    ComPtr<ID2D1LinearGradientBrush> edgeBrush;
    bool edgeFade = false;
    if (C.lqMix > 0.01) {
        const float ea = 1.0f - (float)C.lqMix;
        const D2D1_GRADIENT_STOP stops[6] = {
            {0.0f, D2D1::ColorF(0, 0, 0, ea)},
            {0.05f, D2D1::ColorF(0, 0, 0, ea)},
            {0.20f, D2D1::ColorF(0, 0, 0, 1.0f)},
            {0.80f, D2D1::ColorF(0, 0, 0, 1.0f)},
            {0.95f, D2D1::ColorF(0, 0, 0, ea)},
            {1.0f, D2D1::ColorF(0, 0, 0, ea)}};
        if (SUCCEEDED(target->CreateGradientStopCollection(
                stops, 6, edgeStops.GetAddressOf())) &&
            SUCCEEDED(target->CreateLinearGradientBrush(
                D2D1::LinearGradientBrushProperties(
                    D2D1::Point2F(0, 0), D2D1::Point2F((float)C.size.cx, 0)),
                edgeStops.Get(), edgeBrush.GetAddressOf())) &&
            SUCCEEDED(target->CreateLayer(nullptr,
                                          edgeLayer.GetAddressOf()))) {
            target->PushLayer(
                D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr,
                                      D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                      D2D1::IdentityMatrix(), 1.0f,
                                      edgeBrush.Get()),
                edgeLayer.Get());
            edgeFade = true;
        }
    }
    for (const auto& entry : order) {
        const int v = entry.second;
        const CardPose pose = CarPose((float)(v - C.scroll));
        const float rad = pose.angle * kPi / 180;
        const float halfX = std::fabs(pose.w / 2 * std::cos(rad)) +
                            std::fabs(pose.h / 2 * std::sin(rad)) +
                            std::fabs(pose.skew * pose.h / 2);
        if (pose.alpha < 0.01f || pose.cx + halfX < 0 ||
            pose.cx - halfX > C.size.cx) {
            continue;
        }
        CarouselItem& item = C.items[CarIndex(v)];
        const D2D1_RECT_F rect{pose.cx - pose.w / 2, pose.cy - pose.h / 2,
                               pose.cx + pose.w / 2, pose.cy + pose.h / 2};
        // (Slant cards have nearly square corners.)
        const float radius =
            baseRadius *
            (1.0f - 0.7f * std::clamp(pose.skew / kSlantK, 0.0f, 1.0f));
        const D2D1_ROUNDED_RECT rounded{rect, radius, radius};
        // Lean (shear around the card's middle line), then turn.
        const D2D1::Matrix3x2F lean(1.0f, 0.0f, -pose.skew, 1.0f,
                                    pose.skew * pose.cy, 0.0f);
        // `straight` only turns (for the pictures); `turn` also leans (for
        // the card's shape, its shade and its frame).
        const D2D1::Matrix3x2F straight = D2D1::Matrix3x2F::Rotation(
            pose.angle, D2D1::Point2F(pose.cx, pose.cy));
        const D2D1_MATRIX_3X2_F turn = lean * straight;

        // A soft shadow under the card (fan and deck).
        const float shadowK = std::max({m, deck, flow});
        if (shadowK > 0.01f) {
            target->SetTransform(turn);
            for (int i = 3; i >= 1; i--) {
                const float grow = i * 4 * s;
                brush->SetColor(
                    D2D1::ColorF(0, 0, 0, 0.10f * shadowK * pose.alpha));
                target->FillRoundedRectangle(
                    {{rect.left - grow, rect.top - grow + 6 * s,
                      rect.right + grow, rect.bottom + grow + 6 * s},
                     radius + grow,
                     radius + grow},
                    brush.Get());
            }
            target->SetTransform(none);
        }

        // Coverflow (or on its way): the card turned in perspective, with its
        // reflection.
        const bool persp = C.cfMix > 0.002 || std::fabs(pose.yaw) > 0.002f;
        if (persp) {
            CarCoverCard(target, brush.Get(), layer.Get(), item, pose,
                         lean * straight, radius,
                         std::max(2.0f - 0.5f * slant,
                                  std::round(3 * s * (1.0f - 0.5f * slant))),
                         std::max(m, (float)C.cfMix), slant,
                         (float)std::fabs(v - C.scroll));
        } else if (C.lqMix > 0.002) {
            // Liquid (or on its way): bends and splits with the scroll's speed.
            LqDrawCard(target, brush.Get(), layer.Get(), item, CarIndex(v),
                       pose, (float)(v - C.scroll), radius, slant, deck,
                       std::max({m, deck, flow}));
        } else {
        // The card, cut to its rounded (and turned) shape.
        ComPtr<ID2D1RoundedRectangleGeometry> clip;
        ComPtr<ID2D1TransformedGeometry> clipTurned;
        if (FAILED(C.d2d->CreateRoundedRectangleGeometry(
                rounded, clip.GetAddressOf())) ||
            FAILED(C.d2d->CreateTransformedGeometry(
                clip.Get(), &turn, clipTurned.GetAddressOf()))) {
            continue;
        }
        target->PushLayer(
            D2D1::LayerParameters(D2D1::InfiniteRect(), clipTurned.Get(),
                                  D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                  D2D1::IdentityMatrix(), pose.alpha),
            layer.Get());
        target->SetTransform(turn);
        brush->SetColor(D2D1::ColorF(0.1f, 0.1f, 0.12f, 1));
        target->FillRectangle(rect, brush.Get());
        if (item.bitmap) {
            // Cut to fill. The picture stays straight: only the card's shape
            // leans, so it must cover the leaning frame's full width.
            const float reachW = pose.w + std::fabs(pose.skew) * pose.h;
            const D2D1_SIZE_F size = item.bitmap->GetSize();
            const float scale = std::max(reachW / size.width,
                                         pose.h / size.height);
            const float w = size.width * scale;
            const float h = size.height * scale;
            target->SetTransform(straight);
            target->DrawBitmap(item.bitmap.Get(),
                               {pose.cx - w / 2, pose.cy - h / 2,
                                pose.cx + w / 2, pose.cy + h / 2},
                               1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            target->SetTransform(turn);
        }
        // The ones at the sides are a bit darker (in the deck, the deeper in
        // the stack, the darker).
        if (pose.closeness < 1) {
            const float depth = std::clamp(
                (float)std::fabs(v - C.scroll) - 1.0f, 0.0f, 4.0f);
            brush->SetColor(D2D1::ColorF(
                0.01f * slant, 0.02f * slant, 0.06f * slant,
                std::min(0.85f, (1 - pose.closeness) *
                                        (0.35f + 0.2f * slant) +
                                    0.10f * deck * depth)));
            target->FillRectangle(rect, brush.Get());
        }
        if (deck > 0.01f) {
            // A glassy highlight along the top, and a fine light edge.
            const D2D1_GRADIENT_STOP gs[2] = {
                {0.0f, D2D1::ColorF(1, 1, 1, 0.13f * deck *
                                                 (0.6f + 0.4f * pose.closeness))},
                {1.0f, D2D1::ColorF(1, 1, 1, 0.0f)}};
            ComPtr<ID2D1GradientStopCollection> gloss;
            ComPtr<ID2D1LinearGradientBrush> sheen;
            if (SUCCEEDED(target->CreateGradientStopCollection(
                    gs, 2, gloss.GetAddressOf())) &&
                SUCCEEDED(target->CreateLinearGradientBrush(
                    D2D1::LinearGradientBrushProperties(
                        D2D1::Point2F(0, rect.top),
                        D2D1::Point2F(0, rect.top + pose.h * 0.45f)),
                    gloss.Get(), sheen.GetAddressOf()))) {
                target->FillRectangle(rect, sheen.Get());
            }
            brush->SetColor(D2D1::ColorF(1, 1, 1, 0.14f * deck *
                                                      (1 - pose.closeness)));
            target->DrawRoundedRectangle({rect, radius, radius}, brush.Get(),
                                         1.0f);
        }
        // The middle one has a frame (white in the strip, icy blue in the
        // fan, with a soft glow).
        if (pose.closeness > 0.05f) {
            const float frame = std::max(
                2.0f - 0.5f * slant,
                std::round(3 * s * (1.0f - 0.5f * slant)));
            const D2D1_RECT_F inner{rect.left + frame / 2, rect.top + frame / 2,
                                    rect.right - frame / 2,
                                    rect.bottom - frame / 2};
            const float gk = std::max({m, deck, flow});
            const float cr = 1 + (0.55f - 1) * gk;
            const float cg = 1 + (0.85f - 1) * gk;
            if (gk > 0.01f) {
                brush->SetColor(D2D1::ColorF(cr, cg, 1,
                                             0.22f * gk * pose.closeness));
                target->DrawRoundedRectangle({inner, radius, radius},
                                             brush.Get(), frame * 3.5f);
            }
            brush->SetColor(D2D1::ColorF(cr, cg, 1,
                                         pose.closeness * pose.closeness));
            target->DrawRoundedRectangle({inner, radius, radius}, brush.Get(),
                                         frame);
        }
        target->SetTransform(none);
        target->PopLayer();
        }  // (the flat card)
        // Cards style: the file info sits on the card that is in the middle.
        if (cardsK > 0.01f && pose.closeness > 0.5f) {
            const float c = (pose.closeness - 0.5f) * 2.0f;
            CarChip(target, brush.Get(), rect, CarIndex(v),
                    cardsK * pose.alpha * c * c);
        }
    }

    if (edgeFade) {
        target->PopLayer();
    }
    // The name and the place in the row, and the keys.
    const int index = CarIndex(C.target);
    std::wstring name = PathFindFileName(C.paths[index].c_str());
    PathRemoveExtension(&name[0]);
    name.resize(wcslen(name.c_str()));
    const std::wstring label = name + L"   \u00B7   " +
                               std::to_wstring(index + 1) + L" / " +
                               std::to_wstring(CarCount());
    const std::wstring hint =
        std::wstring(L"\u2190 \u2192 browse     Enter set     T transition: ") +
        kTransitionNames[g_cfg.transition] +
        (UsesSubject(g_cfg.transition)
             ? L"     U subject     Del forget"
             : L"") +
        L"     S style: " + kPickerStyleNames[g_cfg.pickerStyle] +
        L"     H full-screen styles     F folder     Esc close";
    const float stripY = C.centerY + C.bigH / 2 + std::round(14 * s);
    float y = stripY + (C.fanLabelY - stripY) * m;
    y += (C.dkLabelY - y) * (float)C.dkMix;  // Deck: just under the stack
    y += (C.cvLabelY - y) * (float)C.cfMix;  // Coverflow: under the reflection
    y += (C.lqLabelY - y) * (float)C.lqMix;  // Liquid: under the big card
    y = CarPill(target, brush.Get(), label, C.labelFormat.Get(), y,
                std::round(16 * s), std::round(6 * s), 0.6f, 0.95f,
                C.size.cx * 0.55f) +
        std::round(8 * s);
    CarPill(target, brush.Get(), hint, C.hintFormat.Get(), y,
            std::round(14 * s), std::round(4 * s), 0.45f, 0.7f,
            C.size.cx * 0.8f);
    C.canvas.End(C.hwnd, C.position,
                 (BYTE)std::clamp(opacity * 255, 0.0f, 255.0f));
}

// Moving, fading in: drawn at each tick of the timer until it settles.
void CarTick() {
    CarouselState& C = g_car;
    if (!C.hwnd) {
        return;
    }
    const double now = NowSeconds();
    const double dt = std::min(0.05, now - C.lastTick);
    C.lastTick = now;
    const double diff = C.target - C.scroll;
    bool moving = std::fabs(diff) > 0.002;
    if (C.lqTarget > 0.5 || C.lqMix > 0.01) {
        // Liquid: an elastic spring (a little under-damped, so it settles with
        // a small overshoot). Its speed bends the cards and splits the colours.
        const double omega = 13.0, zeta = 0.72;
        const int steps = 4;
        const double h = dt / steps;
        for (int k = 0; k < steps; k++) {
            const double accel =
                omega * omega * ((double)C.target - C.scroll) -
                2.0 * zeta * omega * C.lqVel;
            C.lqVel += accel * h;
            C.scroll += C.lqVel * h;
        }
        C.lqClock += dt;
        if (std::fabs((double)C.target - C.scroll) < 0.0008 &&
            std::fabs(C.lqVel) < 0.01) {
            C.scroll = C.target;
            C.lqVel = 0;
            moving = false;
        } else {
            moving = true;
        }
    } else {
        C.lqVel = 0;
        if (moving) {
            C.scroll += diff * (1 - std::exp(-dt * 16));
        } else {
            C.scroll = C.target;
        }
    }
    // Changing style: the layout slides from one to the other.
    const double mixDiff = C.mixTarget - C.styleMix;
    const bool mixing = std::fabs(mixDiff) > 0.002;
    if (mixing) {
        C.styleMix += mixDiff * (1 - std::exp(-dt * 9));
    } else {
        C.styleMix = C.mixTarget;
    }
    const double slantDiff = C.slantTarget - C.slantMix;
    const bool slanting = std::fabs(slantDiff) > 0.002;
    if (slanting) {
        C.slantMix += slantDiff * (1 - std::exp(-dt * 9));
    } else {
        C.slantMix = C.slantTarget;
    }
    const double leanDiff = C.leanTarget - C.leanMix;
    const bool leaning = std::fabs(leanDiff) > 0.002;
    if (leaning) {
        C.leanMix += leanDiff * (1 - std::exp(-dt * 9));
    } else {
        C.leanMix = C.leanTarget;
    }
    // Changing to / from Coverflow: the turn, the reflection and the layout
    // glide.
    const double cfDiff = C.cfTarget - C.cfMix;
    const bool covering = std::fabs(cfDiff) > 0.002;
    if (covering) {
        C.cfMix += cfDiff * (1 - std::exp(-dt * 8));
    } else {
        C.cfMix = C.cfTarget;
    }
    // Changing to / from the deck: the stack spreads, tilts and darkens.
    const double dkDiff = C.dkTarget - C.dkMix;
    const bool decking = std::fabs(dkDiff) > 0.002;
    if (decking) {
        C.dkMix += dkDiff * (1 - std::exp(-dt * 8));
    } else {
        C.dkMix = C.dkTarget;
    }
    // Changing to / from the drum: the ring turns in / out.
    const double drDiff = C.flTarget - C.flMix;
    const bool flowing = std::fabs(drDiff) > 0.002;
    if (flowing) {
        C.flMix += drDiff * (1 - std::exp(-dt * 8));
    } else {
        C.flMix = C.flTarget;
    }
    // Changing to / from Liquid: the layout, the lean and the fade glide.
    const double lqDiff = C.lqTarget - C.lqMix;
    const bool liquidMix = std::fabs(lqDiff) > 0.002;
    if (liquidMix) {
        C.lqMix += lqDiff * (1 - std::exp(-dt * 7));
    } else {
        C.lqMix = C.lqTarget;
    }
    // Changing between the grid and the other styles: the picture fades out,
    // the window changes while nothing shows, then it fades back in.
    float fadeOut = 1.0f;
    bool switching = false;
    if (C.switchTo >= 0) {
        const double q = (now - C.switchStart) / 0.12;
        if (q < 1.0) {
            fadeOut = (float)(1.0 - q);
            switching = true;
        } else {
            CarSetMode(C.switchTo);
            C.switchTo = -1;
            C.openStart = now;
            C.openLen = 0.22;
        }
    }
    // The honeycomb: it glides to the scroll target (damped, so the wheel
    // feels inertial), every hexagon lights up smoothly, and the pictures
    // pop into their slots one after another.
    bool hexBusy = false;
    if (C.hex) {
        const double scrollDiff = C.hexScrollTarget - C.hexScroll;
        if (std::fabs(scrollDiff) > 0.002) {
            C.hexScroll += scrollDiff * (1 - std::exp(-dt * 7));
            hexBusy = true;
            // While wheel-scrolling, the hexagon under the resting mouse
            // lights up as columns pass by.
            if (C.hexWheel && C.mouseLast.x >= 0) {
                const int hit =
                    HexAt((float)C.mouseLast.x, (float)C.mouseLast.y);
                if (hit >= 0 && hit != C.target) {
                    C.target = hit;
                    C.scroll = hit;
                }
            }
        } else {
            C.hexScroll = C.hexScrollTarget;
        }
        C.hexClock += dt;
        if (C.hexClock < 1.2) {
            hexBusy = true;
        }
        const int perCol = std::max(1, C.hexPerCol);
        const float k = (float)(1 - std::exp(-dt * 16));
        for (int i = 0; i < (int)C.hexAmt.size() &&
                        i < (int)C.hexShow.size(); i++) {
            const float goal = i == C.target ? 1.0f : 0.0f;
            float& a = C.hexAmt[i];
            if (std::fabs(goal - a) > 0.004f) {
                a += (goal - a) * k;
                hexBusy = true;
            } else {
                a = goal;
            }
            float& sh = C.hexShow[i];
            if (C.items[i].hexBmp) {
                // Ripple out from the middle: farther columns pop in later.
                const float delay = std::min(
                    0.8f, (float)(std::fabs(i / perCol - C.hexScroll) * 0.05) +
                              (i % perCol) * 0.03f);
                if (sh < 1.0f) {
                    if (C.hexClock >= delay) {
                        sh = std::min(1.0f, sh + (float)dt * 4.5f);
                    }
                    hexBusy = true;
                }
            } else {
                sh = 0.0f;
            }
        }
    }
    // The spiral: the row glides to the selected picture as a spring (soft
    // start and stop, no overshoot); the opening blooms.
    if (C.spiral) {
        const double omega = 11.0;  // higher = snappier
        const int steps = 3;
        const double h = dt / steps;
        for (int k = 0; k < steps; k++) {
            const double accel =
                omega * omega * ((double)C.target - C.spScroll) -
                2.0 * omega * C.spVel;
            C.spVel += accel * h;
            C.spScroll += C.spVel * h;
        }
        if (std::fabs((double)C.target - C.spScroll) < 0.0006 &&
            std::fabs(C.spVel) < 0.004) {
            C.spScroll = C.target;
            C.spVel = 0;
        } else {
            hexBusy = true;
        }
        C.spClock += dt;
        if (C.spClock < 1.0) {
            hexBusy = true;
        }
    }
    // The fisheye grid: the swelling focus and the scroll are springs; the
    // pictures pop into their tiles one after another.
    if (C.fish) {
        double gc = 0, gr = 0;
        FishFocusGoal(&gc, &gr);
        SpringStep(C.fishFc, C.fishFcV, gc, 9.0, dt);
        SpringStep(C.fishFr, C.fishFrV, gr, 9.0, dt);
        if (SpringSettled(C.fishFc, C.fishFcV, gc, 0.003, 0.01) &&
            SpringSettled(C.fishFr, C.fishFrV, gr, 0.003, 0.01)) {
            C.fishFc = gc;
            C.fishFr = gr;
            C.fishFcV = C.fishFrV = 0;
        } else {
            hexBusy = true;
        }
        SpringStep(C.fishScroll, C.fishVel, C.fishScrollTarget, 8.0, dt);
        if (SpringSettled(C.fishScroll, C.fishVel, C.fishScrollTarget)) {
            C.fishScroll = C.fishScrollTarget;
            C.fishVel = 0;
        } else {
            hexBusy = true;
        }
        C.fishClock += dt;
        if (C.fishClock < 1.2) {
            hexBusy = true;
        }
        const int perRow = std::max(1, C.fishCols);
        for (int i = 0; i < (int)C.fishShow.size() &&
                        i < (int)C.items.size(); i++) {
            float& sh = C.fishShow[i];
            if (C.items[i].fishBmp) {
                const float delay = std::min(
                    0.8f, (float)(std::fabs(i / perRow - C.fishScroll) * 0.06) +
                              (i % perRow) * 0.03f);
                if (sh < 1.0f) {
                    if (C.fishClock >= delay) {
                        sh = std::min(1.0f, sh + (float)dt * 3.0f);
                    }
                    hexBusy = true;
                }
            } else {
                sh = 0.0f;
            }
        }
    }
    // The tunnel: the camera glides to the selected frame as a spring; the
    // opening flies in.
    if (C.tun) {
        SpringStep(C.tunScroll, C.tunVel, (double)C.target, 10.0, dt);
        if (SpringSettled(C.tunScroll, C.tunVel, (double)C.target)) {
            C.tunScroll = C.target;
            C.tunVel = 0;
        } else {
            hexBusy = true;
        }
        C.tunClock += dt;
        if (C.tunClock < 1.0) {
            hexBusy = true;
        }
    }
    const double p = std::clamp((now - C.openStart) / C.openLen, 0.0, 1.0);
    CarDraw((float)(1 - std::pow(1 - p, 3)) * fadeOut);
    if (!moving && !mixing && !slanting && !leaning && !covering &&
        !decking && !flowing && !liquidMix && !hexBusy && !C.ambBusy &&
        !switching && p >= 1) {
        KillTimer(C.hwnd, 1);
        C.timer = false;
    }
}

void CarKick() {
    CarouselState& C = g_car;
    if (C.hwnd && !C.timer) {
        C.timer = true;
        C.lastTick = NowSeconds();
        SetTimer(C.hwnd, 1, 8, nullptr);
    }
}

void ClosePanel() {
    if (g_car.hwnd) {
        DestroyWindow(g_car.hwnd);
    }
}

void CarMove(int delta) {
    CarouselState& C = g_car;
    if (C.hex) {
        HexSelect(C.target + delta);
        return;
    }
    if (C.spiral) {
        int target = C.target + delta;
        if (!C.spWrap) {
            target = std::clamp(target, 0, CarCount() - 1);
        }
        if (target == C.target) {
            return;
        }
        C.target = target;
        C.scroll = target;
        // A long jump only glides the last few places.
        C.spScroll = std::clamp(C.spScroll, (double)target - 12.0,
                                (double)target + 12.0);
        CarRequest();
        CarKick();
        return;
    }
    if (C.fish) {
        C.fishMouse = false;  // the keyboard takes the focus back
        FishSelect(C.target + delta, true);
        return;
    }
    if (C.tun) {
        int tt = C.target + delta;
        if (!C.tunWrap) {
            tt = std::clamp(tt, 0, CarCount() - 1);
        }
        if (tt == C.target) {
            return;
        }
        C.target = tt;
        C.scroll = tt;
        // A long jump only flies the last few places.
        C.tunScroll = std::clamp(C.tunScroll, (double)tt - 12.0,
                                 (double)tt + 12.0);
        CarRequest();
        CarKick();
        return;
    }
    int target = C.target + delta;
    if (!C.wrap) {
        target = std::clamp(target, 0, CarCount() - 1);
    }
    if (target == C.target) {
        return;
    }
    C.target = target;
    if (C.lqTarget > 0.5) {
        C.scroll = std::clamp(C.scroll, (double)target - 12.0,
                              (double)target + 12.0);
    }
    CarRequest();
    CarKick();
}

// The middle picture comes in as the wallpaper. With the ink transition it
// uses the subject remembered for it, or asks for one (`chooseSubject`: asks
// even if there is one).
void CarApply(bool chooseSubject = false) {
    if (g_busy > 0) {
        return;
    }
    const std::wstring path = g_car.paths[CarIndex(g_car.target)];
    std::wstring subject;
    if (UsesSubject(g_cfg.transition)) {
        // Enter never asks: it uses the remembered subject, or ink drops.
        // The dialog only opens when you press U.
        if (!chooseSubject) {
            subject = InkSubjectFor(path);
        }
        if (chooseSubject) {
            // (The file dialog takes the focus: the picker closes first.)
            ClosePanel();
            g_pendingWallpaper = path;
            PostMessage(g_hwnd, WM_APP_PICKSUBJECT, 0, 0);
            return;
        }
    }
    ClosePanel();
    ApplyWallpaper(path, true, subject);
}

// The last non-hexagon style, so H / S can come back to it from the grid
// (main thread only).
int g_bandStyle = 0;
int g_fullStyle = (int)PickerStyle::Hex;

// Applies a picker style (0 strip, 1 fan, 2 slant, 3 cards, 4 hex).
void CarSetStyle(int style) {
    CarouselState& C = g_car;
    g_cfg.pickerStyle = style;
    Wh_SetIntValue(L"pickedStyle", style);
    C.mixTarget = style == (int)PickerStyle::Fan ? 1.0 : 0.0;
    C.slantTarget = style == (int)PickerStyle::Slant ||
                            style == (int)PickerStyle::Cards
                        ? 1.0
                        : 0.0;
    C.leanTarget = style == (int)PickerStyle::Slant ? 1.0 : 0.0;
    C.cfTarget = style == (int)PickerStyle::Coverflow ? 1.0 : 0.0;
    C.dkTarget = style == (int)PickerStyle::Deck ? 1.0 : 0.0;
    C.flTarget = style == (int)PickerStyle::Flow ? 1.0 : 0.0;
    C.lqTarget = style == (int)PickerStyle::Liquid ? 1.0 : 0.0;
    if (style == (int)PickerStyle::Liquid) {
        CarRequest();  // (the pictures already read get their colour copies)
    }
    CarSwitchMode(style == (int)PickerStyle::Hex       ? 1
                  : style == (int)PickerStyle::Spiral  ? 2
                  : style == (int)PickerStyle::Fisheye ? 3
                  : style == (int)PickerStyle::Tunnel  ? 4
                                                       : 0);
    CarKick();
}

LRESULT CALLBACK CarouselProc(HWND hwnd,
                              UINT msg,
                              WPARAM wParam,
                              LPARAM lParam) {
    CarouselState& C = g_car;
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_TIMER:
            CarTick();
            // Wait for the screen's next refresh, so frames are evenly spaced.
            if (C.timer) {
                DwmFlush();
            }
            return 0;
        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE) {
                HWND activated = (HWND)lParam;
                // Keep the picker alive when focus moves to one of its helper
                // windows. Only a real external activation dismisses it.
                if (!activated || GetAncestor(activated, GA_ROOT) != hwnd) {
                    PostMessageW(hwnd, WM_CLOSE, 0, 0);
                }
            }
            return 0;
        case WM_MOUSEWHEEL: {
            const int delta = GET_WHEEL_DELTA_WPARAM(wParam);
            if (C.fish) {
                C.fishScrollTarget = std::clamp(
                    C.fishScrollTarget - (double)delta / WHEEL_DELTA, 0.0,
                    (double)(C.fishRows - 1));
                CarRequest();
                CarKick();
                return 0;
            }
            if (C.hex) {
                // Horizontal, smooth scrolling (one notch = one column;
                // touchpads scroll in proportion to their small deltas).
                const double cols = -(double)delta / WHEEL_DELTA;
                C.hexScrollTarget = std::clamp(
                    C.hexScrollTarget + cols, 0.0,
                    (double)std::max(0, C.hexCols - 1));
                C.hexWheel = true;
                CarRequest();
                CarKick();
                return 0;
            }
            CarMove(delta < 0 ? 1 : -1);
            return 0;
        }
        case WM_MOUSEMOVE:
            if (C.fish) {
                const POINT p{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                if (C.fishDrag) {
                    if (!C.fishDragMoved &&
                        std::fabs((float)p.y - C.fishDragY) > 6.0f) {
                        C.fishDragMoved = true;
                    }
                    if (C.fishDragMoved) {
                        C.fishScrollTarget = std::clamp(
                            C.fishDragScroll -
                                (double)(p.y - C.fishDragY) /
                                    (C.fishTH + C.fishGap),
                            0.0, (double)(C.fishRows - 1));
                        CarRequest();
                    }
                }
                if (p.x != C.fishMouseAt.x || p.y != C.fishMouseAt.y) {
                    C.fishMouse = true;
                    C.fishMouseAt = p;
                    CarKick();
                }
                return 0;
            }
            // Hexagon grid: the hexagon under the mouse becomes the selected
            // one (only when the mouse really moved).
            if (C.hex) {
                const POINT p{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                if (C.hexDrag) {
                    // Dragging: the mouse's X moves the track.
                    if (!C.hexDragMoved &&
                        std::fabs((float)p.x - C.hexDragX) > 6.0f) {
                        C.hexDragMoved = true;
                    }
                    if (C.hexDragMoved) {
                        C.hexScrollTarget = std::clamp(
                            C.hexDragScroll -
                                (double)(p.x - C.hexDragX) / C.hexPitchX,
                            0.0, (double)std::max(0, C.hexCols - 1));
                        C.hexWheel = false;
                        CarRequest();
                        CarKick();
                    }
                    C.mouseLast = p;
                    return 0;
                }
                if (p.x != C.mouseLast.x || p.y != C.mouseLast.y) {
                    C.mouseLast = p;
                    const int hit = HexAt((float)p.x, (float)p.y);
                    if (hit >= 0) {
                        HexSelect(hit, false);
                    }
                }
            }
            return 0;
        case WM_KEYDOWN:
            switch (wParam) {
                case VK_ESCAPE:
                    DestroyWindow(hwnd);
                    break;
                case VK_RIGHT:
                case 'D':
                    CarMove(C.hex ? C.hexPerCol : 1);  // next column, same slot
                    break;
                case VK_LEFT:
                case 'A':
                    CarMove(C.hex ? -C.hexPerCol : -1);
                    break;
                case VK_NEXT:
                    CarMove(C.hex ? 5 * C.hexPerCol : C.fish ? 3 * C.fishCols : 5);
                    break;
                case VK_PRIOR:
                    CarMove(C.hex ? -5 * C.hexPerCol : C.fish ? -3 * C.fishCols : -5);
                    break;
                case VK_DOWN:
                    // (Stays inside its column.)
                    if (C.hex && C.target % C.hexPerCol < C.hexPerCol - 1 &&
                        C.target + 1 < CarCount()) {
                        CarMove(1);
                    } else if (C.spiral || C.tun) {
                        CarMove(1);
                    } else if (C.fish) {
                        CarMove(C.fishCols);
                    }
                    break;
                case VK_UP:
                    if (C.hex && C.target % C.hexPerCol > 0) {
                        CarMove(-1);
                    } else if (C.spiral || C.tun) {
                        CarMove(-1);
                    } else if (C.fish) {
                        CarMove(-C.fishCols);
                    }
                    break;
                case VK_HOME:
                    CarMove(C.wrap ? -CarIndex(C.target) : -C.target);
                    break;
                case VK_END:
                    CarMove(C.wrap ? CarCount() - 1 - CarIndex(C.target)
                                   : CarCount() - 1 - C.target);
                    break;
                case VK_RETURN:
                case VK_SPACE:
                    CarApply();
                    break;
                case 'U':
                    if (UsesSubject(g_cfg.transition)) {
                        CarApply(true);
                    }
                    break;
                case VK_DELETE:
                    if (UsesSubject(g_cfg.transition)) {
                        Wh_DeleteValue(
                            InkSubjectKey(C.paths[CarIndex(C.target)]).c_str());
                    }
                    break;
                case 'T':
                    g_cfg.transition =
                        (g_cfg.transition + 1) % (int)Transition::Count;
                    Wh_SetIntValue(L"pickedTransition", g_cfg.transition);
                    CarKick();
                    break;
                case 'S': {
                    // Cycles Strip, Fan, Slant, Cards only (never a
                    // full-screen style). From a full-screen style it goes
                    // back to the last of those.
                    int next;
                    if (IsFullStyle(g_cfg.pickerStyle)) {
                        next = g_bandStyle;
                    } else {
                        next = (g_cfg.pickerStyle + 1) % (int)PickerStyle::Hex;
                    }
                    g_bandStyle = next;
                    CarSetStyle(next);
                    break;
                }
                case 'H': {
                    // Full-screen styles: each press goes to the next one
                    // (Hexagons, Spiral, ...). From a normal style it goes
                    // to the last full-screen one used.
                    int next;
                    if (IsFullStyle(g_cfg.pickerStyle)) {
                        const int count =
                            (int)PickerStyle::Count - (int)PickerStyle::Hex;
                        next = (int)PickerStyle::Hex +
                               (g_cfg.pickerStyle - (int)PickerStyle::Hex + 1) %
                                   count;
                    } else {
                        g_bandStyle = g_cfg.pickerStyle;
                        next = g_fullStyle;
                    }
                    g_fullStyle = next;
                    CarSetStyle(next);
                    break;
                }
                case 'F':
                    DestroyWindow(hwnd);
                    PostMessage(g_hwnd, WM_APP_PICKFOLDER, 0, 0);
                    break;
            }
            return 0;
        case WM_LBUTTONDOWN:
            if (C.fish) {
                C.fishDrag = true;
                C.fishDragMoved = false;
                C.fishDragY = (float)GET_Y_LPARAM(lParam);
                C.fishDragScroll = C.fishScrollTarget;
                SetCapture(hwnd);
                return 0;
            }
            if (C.hex) {
                C.hexDrag = true;
                C.hexDragMoved = false;
                C.hexDragX = (float)GET_X_LPARAM(lParam);
                C.hexDragScroll = C.hexScrollTarget;
                SetCapture(hwnd);
            }
            return 0;
        case WM_LBUTTONUP: {
            // The recommendation is drawn in the lower help area; clicking there opens it.
            if (GET_Y_LPARAM(lParam) > C.centerY + C.bigH / 2) {
                ShellExecuteW(nullptr, L"open", kFastLibraryUrl, nullptr, nullptr, SW_SHOWNORMAL);
                return 0;
            }
            // The nearest to the middle of the pictures under the mouse.
            const float x = (float)GET_X_LPARAM(lParam);
            const float y = (float)GET_Y_LPARAM(lParam);
            if (C.hex) {
                const bool wasDrag = C.hexDragMoved;
                if (C.hexDrag) {
                    C.hexDrag = false;
                    ReleaseCapture();
                }
                C.hexDragMoved = false;
                if (wasDrag) {
                    return 0;  // it was a drag, not a click
                }
                // The hexagon under the mouse is already the selected one
                // (hover): a click sets it; a click on nothing closes.
                const int hit = HexAt(x, y);
                if (hit < 0) {
                    DestroyWindow(hwnd);
                } else if (hit == C.target) {
                    CarApply();
                } else {
                    HexSelect(hit);
                }
                return 0;
            }
            if (C.spiral) {
                int hit = 0;
                if (SpiralHit(x, y, &hit)) {
                    if (hit == C.target) {
                        CarApply();
                    } else {
                        CarMove(hit - C.target);
                    }
                } else {
                    DestroyWindow(hwnd);
                }
                return 0;
            }
            if (C.fish) {
                const bool wasDrag = C.fishDragMoved;
                if (C.fishDrag) {
                    C.fishDrag = false;
                    ReleaseCapture();
                }
                C.fishDragMoved = false;
                if (wasDrag) {
                    return 0;
                }
                const int tile = FishAt(x, y);
                if (tile < 0) {
                    DestroyWindow(hwnd);
                } else if (tile == C.target) {
                    CarApply();
                } else {
                    FishSelect(tile, false);
                }
                return 0;
            }
            if (C.tun) {
                int frame = 0;
                if (TunnelHit(x, y, &frame)) {
                    if (frame == C.target) {
                        CarApply();
                    } else {
                        CarMove(frame - C.target);
                    }
                } else {
                    DestroyWindow(hwnd);
                }
                return 0;
            }
            const int base = (int)std::floor(C.scroll);
            bool found = false;
            int hit = 0;
            float best = 1e9f;
            for (int v = base - 6; v <= base + 7; v++) {
                if (!CarValid(v)) {
                    continue;
                }
                const float d = (float)(v - C.scroll);
                const CardPose pose = CarPose(d);
                const float distance = std::fabs(d);
                if (pose.alpha > 0.2f && CarPoseHit(pose, x, y) &&
                    distance < best) {
                    best = distance;
                    hit = v;
                    found = true;
                }
            }
            if (found) {
                if (hit == C.target) {
                    CarApply();
                } else {
                    CarMove(hit - C.target);
                }
            }
            return 0;
        }
        case WM_APP_THUMB: {
            std::unique_ptr<ThumbResult> result((ThumbResult*)lParam);
            const bool ok = result->generation == C.generation &&
                            result->index >= 0 && result->index < CarCount();
            if (!ok) {
                if (result->bitmap) {
                    DeleteObject(result->bitmap);
                }
                return 0;
            }
            CarouselItem& item = C.items[result->index];
            item.state = 2;
            if (result->bitmap) {
                ComPtr<IWICBitmap> wicBitmap;
                ComPtr<IWICFormatConverter> converter;
                if (C.wic &&
                    SUCCEEDED(C.wic->CreateBitmapFromHBITMAP(
                        result->bitmap, nullptr, WICBitmapIgnoreAlpha,
                        wicBitmap.GetAddressOf())) &&
                    SUCCEEDED(C.wic->CreateFormatConverter(
                        converter.GetAddressOf())) &&
                    SUCCEEDED(converter->Initialize(
                        wicBitmap.Get(), GUID_WICPixelFormat32bppPBGRA,
                        WICBitmapDitherTypeNone, nullptr, 0,
                        WICBitmapPaletteTypeMedianCut)) &&
                    C.canvas.target) {
                    AmbientStore(result->index, converter.Get());
                    if (C.fish) {
                        item.fishBmp = RoundBake(
                            C.canvas.target.Get(), C.wic.Get(),
                            converter.Get(), (UINT)C.fishBake.cx,
                            (UINT)C.fishBake.cy, std::round(14 * C.scale));
                        item.fishMip = RoundBake(
                            C.canvas.target.Get(), C.wic.Get(),
                            converter.Get(), (UINT)C.fishBake.cx / 2,
                            (UINT)C.fishBake.cy / 2, std::round(7 * C.scale));
                    } else if (C.tun) {
                        item.tunBmp = RoundBake(
                            C.canvas.target.Get(), C.wic.Get(),
                            converter.Get(), (UINT)C.tunBake.cx,
                            (UINT)C.tunBake.cy, std::round(10 * C.scale));
                        item.tunMip = RoundBake(
                            C.canvas.target.Get(), C.wic.Get(),
                            converter.Get(), (UINT)C.tunBake.cx / 2,
                            (UINT)C.tunBake.cy / 2, std::round(5 * C.scale));
                    } else if (C.spiral) {
                        item.spBmp = SpiralBake(C.canvas.target.Get(),
                                                C.wic.Get(), converter.Get(),
                                                (UINT)std::lround(C.spBig));
                        item.spMip = SpiralBake(
                            C.canvas.target.Get(), C.wic.Get(), converter.Get(),
                            (UINT)std::lround(C.spBig * 0.6f));
                    } else {
                        if (!C.hex) {
                            C.canvas.target->CreateBitmapFromWicBitmap(
                                converter.Get(), nullptr,
                                item.bitmap.ReleaseAndGetAddressOf());
                        }
                        item.hexBmp = HexBake(C.canvas.target.Get(),
                                              C.wic.Get(), converter.Get());
                        if (!C.hex && C.lqTarget > 0.5) {
                            const int cnt = CarCount();
                            int dist =
                                std::abs(result->index - CarIndex(C.target));
                            if (C.wrap) {
                                dist = std::min(dist, cnt - dist);
                            }
                            if (dist <= 3) {
                                LqBakeChannels(item, converter.Get());
                            }
                        }
                    }
                }
                DeleteObject(result->bitmap);
            }
            CarKick();
            return 0;
        }
        case WM_DESTROY: {
            KillTimer(hwnd, 1);
            // The picture threads are told to stop; what they posted to this
            // window, about to go, is freed here.
            g_carouselGeneration++;
            MSG pending;
            while (PeekMessage(&pending, hwnd, WM_APP_THUMB, WM_APP_THUMB,
                               PM_REMOVE)) {
                std::unique_ptr<ThumbResult> result(
                    (ThumbResult*)pending.lParam);
                if (result->bitmap) {
                    DeleteObject(result->bitmap);
                }
            }
            if (C.dimHwnd) {
                DestroyWindow(C.dimHwnd);
                C.dimHwnd = nullptr;
            }
            for (auto& e : C.ambCache) {
                e.bmp.Reset();
            }
            C.dimCanvas.Destroy();
            C.items.clear();
            C.canvas.Destroy();
            g_car = CarouselState();
            return 0;
        }
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

void BringToFront(HWND hwnd) {
    // (A process that didn't get the last input may not take the front: the
    // front window's input is joined for a moment.)
    HWND front = GetForegroundWindow();
    const DWORD frontThread =
        front ? GetWindowThreadProcessId(front, nullptr) : 0;
    const DWORD thisThread = GetCurrentThreadId();
    const bool attached =
        frontThread && frontThread != thisThread &&
        AttachThreadInput(thisThread, frontThread, TRUE);
    SetForegroundWindow(hwnd);
    if (attached) {
        AttachThreadInput(thisThread, frontThread, FALSE);
    }
    SetFocus(hwnd);
}

DWORD WINAPI MainThreadProc(LPVOID);

void StartModernUi() {
    if (!g_thread) {
        g_unloading = false;
        g_stop = CreateEvent(nullptr, TRUE, FALSE, nullptr);
        g_thread = CreateThread(nullptr, 0, MainThreadProc, nullptr, 0, nullptr);
    }
}
void OpenModernPickerOnUiThread() {
    if (!g_hwnd || g_unloading) {
        return;
    }
    // Use the existing live/video playlist folder rather than a separate
    // image-only folder setting.
    const std::wstring liveFolder = ::GetWallpaperDirSetting();
    if (!liveFolder.empty()) {
        g_cfg.folder = liveFolder;
    } else if (g_cfg.folder.empty()) {
        const std::wstring current = ::GetVideoPathSetting();
        const size_t slash = current.find_last_of(L"\\/");
        if (slash != std::wstring::npos) {
            g_cfg.folder = current.substr(0, slash);
        }
    }
    OpenPanel();
}
void OpenModernPicker() {
    StartModernUi();
    // Never sleep on the wallpaper window thread. The picker thread posts its
    // own open request once its message window is ready.
    g_openPickerPending.store(true, std::memory_order_release);
    HWND hwnd = g_hwnd;
    if (hwnd && IsWindow(hwnd)) {
        PostMessageW(hwnd, WM_APP_OPENPICKER, 0, 0);
    }
}
void CloseModernPicker() {
    HWND panel = g_car.hwnd;
    if (panel && IsWindow(panel)) {
        // Queue the close on the owner thread. DestroyWindow from another
        // thread can re-enter D2D cleanup while a frame is being presented.
        PostMessageW(panel, WM_CLOSE, 0, 0);
    }
}
void OpenPanel() {
    if (g_car.hwnd) {
        ClosePanel();
        return;
    }
    std::vector<std::wstring> paths = ListWallpapers(g_cfg.folder);
    if (paths.empty()) {
        // No folder (or no pictures in it): ask for one.
        PostMessage(g_hwnd, WM_APP_PICKFOLDER, 0, 0);
        return;
    }
    if (!g_panelClassRegistered) {
        WNDCLASS wc{};
        wc.lpfnWndProc = CarouselProc;
        wc.hInstance = GetModuleHandle(nullptr);
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        wc.lpszClassName = kPanelClass;
        if (!RegisterClass(&wc)) {
            return;
        }
        g_panelClassRegistered = true;
    }
    POINT cursor{};
    GetCursorPos(&cursor);
    MONITORINFO info{sizeof(info)};
    GetMonitorInfo(MonitorFromPoint(cursor, MONITOR_DEFAULTTOPRIMARY), &info);

    g_car = CarouselState();
    CarouselState& C = g_car;
    C.paths = std::move(paths);
    C.items.assign(C.paths.size(), CarouselItem{});
    C.monitor = info.rcMonitor;
    C.wrap = CarCount() >= 9;
    C.generation = ++g_carouselGeneration;
    C.hwnd = CreateWindowEx(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
                            kPanelClass, L"Wallpapers", WS_POPUP,
                            C.monitor.left, C.monitor.top, 100, 100, nullptr,
                            nullptr, GetModuleHandle(nullptr), nullptr);
    if (!C.hwnd) {
        g_car = CarouselState();
        return;
    }
    C.scale = GetDpiForWindow(C.hwnd) / 96.0f;
    CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                     IID_PPV_ARGS(C.wic.GetAddressOf()));
    D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, C.d2d.GetAddressOf());
    DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                        (IUnknown**)C.dwrite.GetAddressOf());
    if (!C.d2d || !C.dwrite || !C.canvas.Create(C.d2d.Get())) {
        DestroyWindow(C.hwnd);
        return;
    }
    C.dwrite->CreateTextFormat(L"Segoe UI Variable Text", nullptr,
                               DWRITE_FONT_WEIGHT_SEMI_BOLD,
                               DWRITE_FONT_STYLE_NORMAL,
                               DWRITE_FONT_STRETCH_NORMAL, 15 * C.scale, L"",
                               C.labelFormat.GetAddressOf());
    C.dwrite->CreateTextFormat(L"Segoe UI Variable Text", nullptr,
                               DWRITE_FONT_WEIGHT_NORMAL,
                               DWRITE_FONT_STYLE_NORMAL,
                               DWRITE_FONT_STRETCH_NORMAL, 12 * C.scale, L"",
                               C.hintFormat.GetAddressOf());
    C.dwrite->CreateTextFormat(L"Consolas", nullptr, DWRITE_FONT_WEIGHT_BOLD,
                               DWRITE_FONT_STYLE_NORMAL,
                               DWRITE_FONT_STRETCH_NORMAL, 13 * C.scale, L"",
                               C.chipMono.GetAddressOf());
    C.dwrite->CreateTextFormat(L"Consolas", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
                               DWRITE_FONT_STYLE_NORMAL,
                               DWRITE_FONT_STRETCH_NORMAL, 10.5f * C.scale, L"",
                               C.chipSmall.GetAddressOf());
    C.dwrite->CreateTextFormat(L"Segoe UI Variable Text", nullptr,
                               DWRITE_FONT_WEIGHT_SEMI_BOLD,
                               DWRITE_FONT_STYLE_NORMAL,
                               DWRITE_FONT_STRETCH_NORMAL, 11.5f * C.scale, L"",
                               C.chipSans.GetAddressOf());
    for (IDWriteTextFormat* format :
         {C.labelFormat.Get(), C.hintFormat.Get(), C.chipMono.Get(),
          C.chipSmall.Get(), C.chipSans.Get()}) {
        if (!format) {
            continue;
        }
        format->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        ComPtr<IDWriteInlineObject> ellipsis;
        if (SUCCEEDED(C.dwrite->CreateEllipsisTrimmingSign(
                format, ellipsis.GetAddressOf()))) {
            const DWRITE_TRIMMING trimming{DWRITE_TRIMMING_GRANULARITY_CHARACTER,
                                           0, 0};
            format->SetTrimming(&trimming, ellipsis.Get());
        }
    }
    // The strip: the monitor's width, in the middle of it. The middle
    // picture is about a third of the width, with the monitor's shape.
    const float monitorW = (float)(C.monitor.right - C.monitor.left);
    const float monitorH = (float)(C.monitor.bottom - C.monitor.top);
    C.bigW = std::round(monitorW * 0.35f);
    C.bigH = std::round(C.bigW * monitorH / monitorW);
    C.smallW = std::round(C.bigW * 0.83f);
    C.smallH = std::round(C.bigH * 0.83f);
    C.gap = std::round(14 * C.scale);
    C.slantSmallW = std::round(C.bigW * 0.17f);  // the narrow side slices
    C.slantGap = std::round(10 * C.scale);
    const float margin = std::round(12 * C.scale);
    const float stripBand = C.bigH + margin * 2 + std::round(100 * C.scale);

    // The fan: portrait cards on a big circle.
    C.fanH = std::round(std::min(monitorH * 0.42f, monitorW * 0.55f));
    C.fanW = std::round(C.fanH * 0.66f);
    C.fanRadius = C.fanH * kFanRadiusK;
    C.fanCenterY = margin + C.fanH * kFanLift + C.fanH / 2;
    C.size = {(LONG)monitorW, 100};  // (the width is what the fan reads)
    C.spread = 1;
    float fanBottom = 0;
    for (int i = 0; i <= 24; i++) {
        const CardPose p = FanPose(i * 0.25f, 1.0f);
        if (p.alpha < 0.02f) {
            continue;
        }
        const float r = p.angle * kPi / 180;
        fanBottom = std::max(fanBottom,
                             p.cy + std::fabs(p.w / 2 * std::sin(r)) +
                                 std::fabs(p.h / 2 * std::cos(r)));
    }
    C.fanLabelY = fanBottom + std::round(14 * C.scale);
    const float fanBand = C.fanLabelY + std::round(86 * C.scale);

    // Liquid: the middle card is half the monitor's width.
    C.lqW = std::round(monitorW * kLqActiveK);
    C.lqH = std::round(std::min(C.lqW * 0.5625f, monitorH * 0.5f));
    const float lqBand = C.lqH + margin * 2 + std::round(100 * C.scale);
    const float bandH = std::max({stripBand, fanBand, lqBand});
    C.lqCy = (bandH - lqBand) / 2 + margin + C.lqH / 2;
    C.lqLabelY = C.lqCy + C.lqH / 2 + std::round(14 * C.scale);
    C.size = {(LONG)monitorW, (LONG)bandH};
    // The strip stays in the middle of the (taller) window.
    C.centerY = (bandH - stripBand) / 2 + margin + C.bigH / 2;
    // Coverflow: the middle card a little smaller than the strip's and raised,
    // with room under it for the reflection and the name.
    C.cvW = std::round(C.bigW * 0.80f);
    C.cvH = std::round(C.bigH * 0.80f);
    C.cvCy = C.centerY - std::round(C.bigH * 0.10f);
    C.cvLabelY = C.cvCy + C.cvH / 2 + std::round(0.20f * C.cvH) +
                 std::round(8 * C.scale);
    // Deck: the middle card on top of the stack, the name just under it.
    C.dkW = std::round(C.bigW * 0.90f);
    C.dkH = std::round(C.bigH * 0.90f);
    C.dkCy = C.centerY - std::round(C.bigH * 0.02f);
    C.dkLabelY = C.dkCy + C.dkH / 2 + std::round(22 * C.scale);
    C.thumbSize = {(LONG)std::ceil(std::max({C.bigW, C.fanH * 1.8f, C.lqW})),
                   (LONG)std::ceil(std::max({C.bigH, C.fanH, C.lqH}))};
    C.position = {C.monitor.left,
                  C.monitor.top + (LONG)((monitorH - bandH) / 2)};
    C.bandSize = C.size;
    C.bandPosition = C.position;
    C.ambW = std::max(16, (int)(monitorW / 8));
    C.ambH = std::max(16, (int)(monitorH / 8));
    HexSetup();
    // It starts at the picture now the wallpaper.
    int start = IndexOfPath(C.paths, CurrentWallpaperPath(C.monitor));
    if (start < 0) {
        start = IndexOfPath(C.paths, g_lastPath);
    }
    C.target = std::max(0, start);
    C.scroll = C.target;
    C.styleMix = C.mixTarget =
        g_cfg.pickerStyle == (int)PickerStyle::Fan ? 1.0 : 0.0;
    C.slantMix = C.slantTarget =
        g_cfg.pickerStyle == (int)PickerStyle::Slant ||
                g_cfg.pickerStyle == (int)PickerStyle::Cards
            ? 1.0
            : 0.0;
    C.leanMix = C.leanTarget =
        g_cfg.pickerStyle == (int)PickerStyle::Slant ? 1.0 : 0.0;
    C.cfMix = C.cfTarget =
        g_cfg.pickerStyle == (int)PickerStyle::Coverflow ? 1.0 : 0.0;
    C.dkMix = C.dkTarget =
        g_cfg.pickerStyle == (int)PickerStyle::Deck ? 1.0 : 0.0;
    C.flMix = C.flTarget =
        g_cfg.pickerStyle == (int)PickerStyle::Flow ? 1.0 : 0.0;
    C.lqMix = C.lqTarget =
        g_cfg.pickerStyle == (int)PickerStyle::Liquid ? 1.0 : 0.0;
    C.lqVel = 0;
    C.lqClock = 0;
    C.openLen = C.mixTarget > 0.5 ? 0.38
                : (C.cfTarget > 0.5 || C.flTarget > 0.5) ? 0.30
                                   : 0.16;  // the fan, Coverflow and Drum open slower
    C.openStart = NowSeconds();
    if (IsFullStyle(g_cfg.pickerStyle)) {
        g_fullStyle = g_cfg.pickerStyle;
        // (The window changes to the full-screen layout.)
        CarSetMode(g_cfg.pickerStyle == (int)PickerStyle::Hex       ? 1
                   : g_cfg.pickerStyle == (int)PickerStyle::Spiral  ? 2
                   : g_cfg.pickerStyle == (int)PickerStyle::Fisheye ? 3
                                                                    : 4);
    } else {
        g_bandStyle = g_cfg.pickerStyle;
    }
    CarRequest();
    CarDraw(0);
    SetWindowPos(C.hwnd, HWND_TOPMOST, C.position.x, C.position.y, C.size.cx,
                 C.size.cy, SWP_NOACTIVATE);
    ShowWindow(C.hwnd, SW_SHOW);
    BringToFront(C.hwnd);
    CarKick();
}

// ---------------------------------------------------------------------------
// Folder dialog
// ---------------------------------------------------------------------------

std::wstring PickFolder(HWND owner) {
    std::wstring result;
    ComPtr<IFileOpenDialog> dialog;
    if (FAILED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_ALL,
                                IID_PPV_ARGS(dialog.GetAddressOf())))) {
        return result;
    }
    DWORD options = 0;
    dialog->GetOptions(&options);
    dialog->SetOptions(options | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM);
    dialog->SetTitle(L"The folder with your wallpapers");
    if (FAILED(dialog->Show(owner))) {
        return result;
    }
    ComPtr<IShellItem> item;
    PWSTR path = nullptr;
    if (SUCCEEDED(dialog->GetResult(item.GetAddressOf())) &&
        SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &path)) && path) {
        result = path;
        CoTaskMemFree(path);
    }
    return result;
}

// The cut-out of the wallpaper's subject (a PNG with a transparent
// background). Cancel = no subject (ink drops).
std::wstring PickSubject(HWND owner) {
    std::wstring result;
    ComPtr<IFileOpenDialog> dialog;
    if (FAILED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_ALL,
                                IID_PPV_ARGS(dialog.GetAddressOf())))) {
        return result;
    }
    DWORD options = 0;
    dialog->GetOptions(&options);
    dialog->SetOptions(options | FOS_FORCEFILESYSTEM | FOS_FILEMUSTEXIST);
    const COMDLG_FILTERSPEC filters[] = {
        {L"Pictures with transparency", L"*.png;*.webp;*.tif;*.tiff"},
        {L"All pictures", L"*.png;*.webp;*.bmp;*.jpg;*.jpeg"}};
    dialog->SetFileTypes(ARRAYSIZE(filters), filters);
    dialog->SetTitle(
        L"Subject of this wallpaper (PNG, transparent background, same size). "
        L"Cancel = ink drops, no subject");
    if (FAILED(dialog->Show(owner))) {
        return result;
    }
    ComPtr<IShellItem> item;
    PWSTR path = nullptr;
    if (SUCCEEDED(dialog->GetResult(item.GetAddressOf())) &&
        SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &path)) && path) {
        result = path;
        CoTaskMemFree(path);
    }
    return result;
}

// ---------------------------------------------------------------------------
// The mod's thread: hidden window (hotkeys), named events, message loop
// ---------------------------------------------------------------------------

void RunAction(int action) {
    switch (action) {
        case ActionPicker:
            OpenPanel();
            break;
        case ActionNext:
            StepWallpaper(+1);
            break;
        case ActionPrev:
            StepWallpaper(-1);
            break;
        case ActionRandom:
            StepWallpaper(0);
            break;
    }
}

LRESULT CALLBACK MessageProc(HWND hwnd,
                             UINT msg,
                             WPARAM wParam,
                             LPARAM lParam) {
    switch (msg) {
        case WM_HOTKEY:
            if (wParam >= 1 && wParam <= 4) {
                RunAction((int)wParam - 1);
            }
            return 0;
        case WM_APP_RELOAD:
            LoadConfig();
            RegisterHotkeys();
            return 0;
        case WM_APP_OPENPICKER:
            if (g_openPickerPending.exchange(false, std::memory_order_acq_rel)) {
                OpenModernPickerOnUiThread();
            }
            return 0;
        case WM_APP_STEPDONE:
            if (g_stepPending && g_busy == 0 && !g_unloading) {
                g_stepPending = false;
                StepWallpaper(g_pendingStep);
            }
            return 0;
        case WM_TIMER:
            if (wParam == kHotkeyRetryTimer) {
                const bool last = --g_hotkeyRetries <= 0;
                if (TryRegisterHotkeys(last) == 0 || last) {
                    KillTimer(hwnd, kHotkeyRetryTimer);
                }
            }
            return 0;
        case WM_APP_PICKFOLDER: {
            const std::wstring folder = PickFolder(hwnd);
            if (!folder.empty()) {
                Wh_SetStringValue(L"pickedFolder", folder.c_str());
                g_cfg.folder = folder;
                // (Only with pictures in it, or it would ask again and
                // again.)
                if (!ListWallpapers(folder).empty()) {
                    OpenPanel();
                }
            }
            return 0;
        }
        case WM_APP_PICKSUBJECT: {
            const std::wstring wallpaper = g_pendingWallpaper;
            g_pendingWallpaper.clear();
            if (wallpaper.empty()) {
                return 0;
            }
            const std::wstring subject = PickSubject(hwnd);
            if (!subject.empty()) {
                Wh_SetStringValue(InkSubjectKey(wallpaper).c_str(),
                                  subject.c_str());
            }
            ApplyWallpaper(wallpaper, true, subject);
            return 0;
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

DWORD WINAPI MainThreadProc(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    HINSTANCE instance = GetModuleHandle(nullptr);
    WNDCLASS wc{};
    wc.lpfnWndProc = MessageProc;
    wc.hInstance = instance;
    wc.lpszClassName = kMessageClass;
    RegisterClass(&wc);
    HWND hwnd = CreateWindowEx(WS_EX_TOOLWINDOW, kMessageClass, L"", WS_POPUP,
                               0, 0, 0, 0, nullptr, nullptr, instance, nullptr);
    g_hwnd = hwnd;
    if (hwnd && !g_unloading) {
        LoadConfig();
        g_lastPath = GetStoredString(L"lastPath");
        // Shared hotkeys remain registered by the existing live wallpaper engine.
        // The Modern picker is opened by that engine and does not register a second set.
        ListWallpapers(g_cfg.folder);  // warm the disk and the list for the first press
        if (g_openPickerPending.load(std::memory_order_acquire)) {
            PostMessageW(hwnd, WM_APP_OPENPICKER, 0, 0);
        }
        HANDLE handles[5] = {g_events[0], g_events[1], g_events[2],
                             g_events[3], g_stop};
        bool running = true;
        while (running) {
            const DWORD wait = MsgWaitForMultipleObjects(5, handles, FALSE,
                                                         INFINITE, QS_ALLINPUT);
            if (wait < WAIT_OBJECT_0 + 4) {
                RunAction((int)(wait - WAIT_OBJECT_0));
                continue;
            }
            if (wait == WAIT_OBJECT_0 + 4) {
                break;  // stop
            }
            MSG msg;
            while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
                if (msg.message == WM_QUIT) {
                    running = false;
                    break;
                }
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
        }
        for (int i = 0; i < 4; i++) {
            UnregisterHotKey(hwnd, i + 1);
        }
    }
    ClosePanel();
    if (hwnd) {
        DestroyWindow(hwnd);
    }
    g_hwnd = nullptr;
    UnregisterClass(kMessageClass, instance);
    if (g_panelClassRegistered) {
        UnregisterClass(kPanelClass, instance);
        g_panelClassRegistered = false;
    }
    if (g_dimClassRegistered) {
        UnregisterClass(kDimClass, instance);
        g_dimClassRegistered = false;
    }
    if (SUCCEEDED(com)) {
        CoUninitialize();
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Windhawk entry points
// ---------------------------------------------------------------------------

BOOL Init() {
    // Only one explorer.exe process runs the Modern picker UI.
    g_mutex = CreateMutex(nullptr, FALSE, L"Local\\FastWallpaperSwitcherMod");
    if (g_mutex && GetLastError() == ERROR_ALREADY_EXISTS) {
        CloseHandle(g_mutex);
        g_mutex = nullptr;
        return TRUE;
    }
    g_unloading = false;
    g_stop = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    g_events[ActionPicker] =
        CreateEvent(nullptr, FALSE, FALSE, L"Local\\FastWallpaper.Picker");
    g_events[ActionNext] =
        CreateEvent(nullptr, FALSE, FALSE, L"Local\\FastWallpaper.Next");
    g_events[ActionPrev] =
        CreateEvent(nullptr, FALSE, FALSE, L"Local\\FastWallpaper.Prev");
    g_events[ActionRandom] =
        CreateEvent(nullptr, FALSE, FALSE, L"Local\\FastWallpaper.Random");
    g_thread = CreateThread(nullptr, 0, MainThreadProc, nullptr, 0, nullptr);
    return TRUE;
}

void SettingsChanged() {
    // What the settings page says wins over what the picker chose.
    Wh_DeleteValue(L"pickedFolder");
    Wh_DeleteValue(L"pickedTransition");
    Wh_DeleteValue(L"pickedStyle");
    if (g_hwnd) {
        PostMessage(g_hwnd, WM_APP_RELOAD, 0, 0);
    }
}

void Shutdown() {
    g_unloading = true;
    if (g_thread) {
        SetEvent(g_stop);
        WaitForSingleObject(g_thread, 5000);
        CloseHandle(g_thread);
        g_thread = nullptr;
        // The transitions and picture threads still running.
        for (int i = 0; i < 100 && g_threads > 0; i++) {
            Sleep(50);
        }
    }
    for (HANDLE& handle : g_events) {
        if (handle) {
            CloseHandle(handle);
            handle = nullptr;
        }
    }
    if (g_stop) {
        CloseHandle(g_stop);
        g_stop = nullptr;
    }
    if (g_mutex) {
        CloseHandle(g_mutex);
        g_mutex = nullptr;
    }
}
} // namespace FastWallpaperBackend

// Global entry points used by the video wallpaper code above. The renderer
// implementation lives in FastWallpaperBackend, so these wrappers must be
// defined at global scope to match the forward declarations near the top.
void BeginVideoTransition() {
    FastWallpaperBackend::BeginVideoTransitionRenderer();
}
void DestroyVideoTransitionWindow() {
    FastWallpaperBackend::DestroyVideoTransitionRenderer();
}
void VideoTransitionOnFirstFrame() {
    FastWallpaperBackend::VideoTransitionOnFirstFrameRenderer();
}
void VideoTransitionTick() {
    FastWallpaperBackend::VideoTransitionTickRenderer();
}
