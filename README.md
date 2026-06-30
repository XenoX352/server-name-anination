<!-- PROJECT LOGO -->
<br />
<div align="center">
  <a href="https://github.com/XenoX352/server-name-animation">
    <img src="https://media.discordapp.net/attachments/1508493991392313406/1521103220578058390/logo.png?ex=6a439d44&is=6a424bc4&hm=22eb3fdc60ae09ae34a6ac5e14f59a65ef9812b893b9c4ce964d2b2167726c74&=&format=webp&quality=lossless&width=575&height=575" alt="Logo" width="80" height="80">
  </a>

  <h3>Logo Animation System</h3>

  <p>
    A smooth, looping textdraw animation for SA‑MP and open.mp servers.
    <br />
    <a href="https://github.com/alexchwoj/pawn-easing-functions"><i class="bi bi-plug"></i> Easing Functions Plugin</a>
    ·
    <a href="#preview"><i class="bi bi-play-circle"></i> Preview</a>
    ·
    <a href="#installation"><i class="bi bi-download"></i> Installation</a>
  </p>
</div>

<!-- BADGES -->
<p align="center">
  <img src="https://img.shields.io/badge/SA--MP-0.3.DL%20%7C%20open.mp-blue" alt="SA-MP Version">
  <img src="https://img.shields.io/badge/language-Pawn-orange" alt="Language">
  <img src="https://img.shields.io/badge/license-MIT-green" alt="License">
  <img src="https://img.shields.io/badge/easing-required-red" alt="Easing Required">
</p>

---

## <i class="bi bi-info-circle"></i> About

The **Logo Animation System** adds a professional, looping textdraw animation to your server.  
It displays a sequence of messages – such as server name, website, and connect info – with a smooth horizontal slide and fade effect.

Perfect for:
- Server branding in the top‑right corner.
- Showing server information without cluttering the screen.
- Providing a modern, polished feel.

---

## <i class="bi bi-play-circle"></i> Preview

Here’s a preview of the animation in action:

![Logo Animation Preview](preview.gif)

*The text slides in, stays for a few seconds, then slides out. The cycle repeats with the next message.*

> **Note**: To add your own preview, replace `preview.gif` in the repository root with an actual GIF recording of the animation.  
> You can create one using tools like [ScreenToGif](https://www.screentogif.com/) or [LICEcap](https://www.cockos.com/licecap/).

---

## <i class="bi bi-stars"></i> Features

- <i class="bi bi-arrow-left-right"></i> Horizontal slide animation with easing (`EASE_OUT_QUAD`).
- <i class="bi bi-brightness-high"></i> Fade‑in / fade‑out colour transitions.
- <i class="bi bi-repeat"></i> Infinite loop through multiple messages.
- <i class="bi bi-gear"></i> Fully configurable – change texts, timing, and position.
- <i class="bi bi-person"></i> Per‑player animation – no interference between players.
- <i class="bi bi-trash"></i> Automatic cleanup on disconnect.

---

## <i class="bi bi-plug"></i> Requirements

- **SA‑MP 0.3.DL** or **open.mp**  
- **[pawn-easing-functions](https://github.com/alexchwoj/pawn-easing-functions)** plugin – required for `PlayerText_MoveTo` and `PlayerText_InterpolateColor` with easing.  
- **YSI** (`YSI_Coding\y_hooks`) – for hook support.

---

## <i class="bi bi-download"></i> Installation

1. Download the easing functions plugin and add it to your `plugins` folder.
2. In your server configuration (`server.cfg`), make sure the plugin is loaded:
3. Compile the script with Pawno or the compiler included in your server package.
4. Place the compiled `.amx` in your `filterscripts` (or `gamemodes`) folder and load it accordingly.

---

## <i class="bi bi-gear"></i> Configuration

Inside the script, you can adjust:
```pawn
#define ANIM_MESSAGES     5           // Number of messages
#define ANIM_INTERVAL     6000        // Time between message changes (ms)
#define ANIM_SPEED        1200        // Slide duration (ms)
#define ANIM_TEXTDRAW_X   550.0       // X position (right edge)
#define ANIM_TEXTDRAW_Y   20.0        // Y position
