# Changelog

What Polytracker's PodBox builds change from the developer's PodBox
(anthonyfletcher/podbox), newest first. Each entry says what you'll notice
and names the commit. Every update adds an entry here.

The builds are made from this repository's `master`: the developer's
`master` as of 4 December 2026 (`b1e58cbf8`), with the changes below on
top. The commit a build was made from is part of its version string, so you
can match it against the commit numbers here.

## 9 December 2026

- **This changelog**, and `master` now the line every build comes from.
  It was `master-update` until today; the old `master` (26 November, on
  the developer's code of mid-November) is kept as `master-old`.
  (`6f34bf0`)
- **The disk is saved before a reload, a switch-off, a sleep or USB.**
  The player keeps some of the card's bookkeeping in memory and writes it
  out as files are closed. A reload (after the computer changes the
  database, or a firmware update), switching off, sleeping or plugging into
  the computer could come while a file was being written, and that
  bookkeeping was lost: the next file written could land on top of it. On
  an iPod Classic with an iFlash card this showed as damaged album art
  thumbnails that chkdsk had to repair. It's now written out first, which takes a few milliseconds. With
  the Background Task Log on, each of these moments also gets a line in the
  log (`reload:`, `power:`, `sleep:`), written before it happens, and a
  reload no longer drops the log lines waiting to be written. (`0aa7db7`)
- **Turn Off After Sleep: Straight Away** (Settings > Battery & Power,
  Advanced). Sleeping after idle, holding Play for about 3 seconds and the
  Sleep Timer's end then switch the player off instead of sleeping. On a
  charger it still sleeps. Auto stays the default. (`e2c0ccc`)
- **Long Press Play Timing: On Release / While Held** (Playback > Now
  Playing Screen). The developer's idle sleep made the long press of Play
  (about 0.3 seconds) act only when you let go. While Held makes it act
  with Play still down, as it used to; a Hold Play to sleep then does the
  long press first. On Release stays the default. (`e2c0ccc`)

## 8 December 2026

- **Album Covers: reflections fade into Blurred Art.** With Background:
  Blurred Art, each cover's reflection now blends into the picture behind
  it instead of standing on a dark band. Any other background is
  unchanged. (`4745e32`)

## 7 December 2026

- **Liner Notes: Polytracker's version of the developer's viewer**, made
  for a wiki written by the notes wiki scraper (Polytracker/podbox-notes-wiki)
  as well as hand-written pages. (`ed3009e`) What it adds:
  - **Scraper mode:** an empty `/Notes/.notes-wiki` file says a scraper
    wrote the wiki, so its pages are opened from their files instead of
    being indexed after every sync. Without the file, everything is as in
    the developer's viewer.
  - **Labelled links** (`[label](People/Steve Gadd)`), **small text**
    (`<small>…</small>`, in the theme's small font) and a **¶ icon** after
    a track's title that opens its write-up.
  - **Banners** drawn straight from a page's own 320×132 `.jpg` on the
    first visit.
  - **Navigation:** Back keeps its history when you leave the viewer and
    come back, and Right goes forward again (up to 8 pages). Select alone
    opens a link; Right no longer does.
  - **Tracks pages:** a track opens at its write-up, on the album's Tracks
    page when the album page has none. A Tracks page opens at the playing
    track, a note marks the playing track, and a track's heading plays the
    album from it.
  - **Settings**, each defaulting to the developer's behaviour: Background
    (Plain, Blurred, Blurred Darker), Subheadings (Underlined, Bold),
    Scroll Bar, Open From Now Playing At, When Playing (Go to Now Playing,
    Stay on Page), Play Button (Play/Pause, Now Playing, Headings), Long
    Press Play (Nothing, Pause, Now Playing) and Page Turns (Off, Hold
    Left-Right, Press Left-Right).
  - **Looks:** album and track icons in a column of their own, wrapped
    track names lined up under the title, a tighter gap under a page's
    title, and an album's other pages titled with the album's real name
    (`Axis: Bold As Love - Tracks`, not `Axis_ Bold As Love`).
- **Liner Notes: the developer's own fixes since 22 November**, brought
  into this viewer: a click steps only to links on screen, a disc heading
  read once, banners for pages in any folder of `/Notes`, a link for each
  artist of a joint album, and the iPod 4G's menu. (`1d37de3`, `34c79d4`)
- **Liner Notes: a finger resting on the wheel keeps the screen lit**
  while you read, and the player doesn't switch off under it. With Hold
  on, the screen times out as usual. Brightness is on a page's menu (hold
  Menu). (`40283c2`, `08bd26a`)

## 26 November 2026

- **Album Covers: Background > Blurred Art**, the playing album's cover
  blurred behind the covers (about 130 KB while the screen is open), and
  **Smooth Edges** (0–3 px, 2 by default), which smooths the angled
  covers' top and bottom edges. (`a2d9b83`)

## 15 November 2026

- **Blurred album art from the moment the player starts.** With Dynamic
  Colors on, Scrim's menus come up with the blurred cover of the album you
  were last playing, instead of a flat colour until something plays. It
  holds 32 KB until the first real cover loads. (`bad624c`)
