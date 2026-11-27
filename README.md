# Live Video Wallpaper

Use local videos or HTML pages as your Windows desktop wallpaper. The mod runs
inside Explorer through Windhawk and uses Direct3D 11 and Windows Media
Foundation for video playback. 

---

## 📸 See it in Action
![Preview 1](previews/Cg9lrHFcFl.gif)

![Preview 2](previews/EerdVGrwSe.gif)

![Preview 3](previews/mK1bYBmiWq.gif)


https://github.com/user-attachments/assets/1edb5d7f-9e8f-4214-9802-2fe30d30c1fd

## ✨Features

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
- **HHeitlager** — Classic wallpaper picker UI design, based on [Simple Wallpaper Switcher](https://github.com/hheitlager/windhawk-mods/tree/simple-wallpaper-switcher-v0.1.3) (MIT).
- **Sarthakaksh** — Modern wallpaper picker UI design.
- **liixini** — Ideas and features inspired by [skwd-wall](https://github.com/liixini/skwd-wall) (Linux).
