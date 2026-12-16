# Changelog

What Polytracker's PodBox builds change from the developer's PodBox
(anthonyfletcher/podbox), newest first. Each entry says what you'll notice
and names the commit. Every update adds an entry here.

The builds are made from this repository's `master`: the developer's
`master` as of 4 December 2026 (`b1e58cbf8`), with the changes below on
top. The commit a build was made from is part of its version string, so you
can match it against the commit numbers here.

## 16 December 2026

- **A failing disk no longer stalls the database with the Background Task
  Log on.** Each `disk:` line is written to the disk at once. On a disk
  that is failing, that write fails too, and the failure adds more `disk:`
  lines than were just written, so the player kept writing them and never
  got back to the database's own work: the library stopped updating until
  a restart. The player now writes at most 32 of these lines at a time and
  the rest a second later. Only with the Background Task Log on, and only
  on a disk that is failing. Fix by the developer, on the pull request.
- **On a failing disk, the player stops trying to log its own failures.**
  With the Background Task Log on, each `disk:` line is written straight to
  the disk; on a disk whose writes fail, every attempt waits out the
  player's own retries and adds more lines to write, so the database's work
  still crawled with at most 32 a time. The player now stops at the first
  line it can't write and tries again a second later, so a failing disk
  costs at most one failed log write a second. Those lines couldn't have
  reached the disk anyway. Nothing changes while the disk works.
  (`0097d4c`)
  (`240cf6f`)

## 11 December 2026

- **The player no longer loses changes it makes to the disk.** A fault in
  the player's disk cache, also in the Rockbox code it comes from, threw
  away some changes to the disk's own records instead of saving them: which
  space each file uses, and each file's name, size and folder entry. Files
  the player deleted came back, renamed files kept their old name beside
  the new one, files lost their size, and two files could end up sharing
  space. It struck whatever the player was writing at the time, most often
  the art cache thumbnails and the database, on any disk, hard drive or
  flash. Found on an iPod Classic with an iFlash card on 11 December: one
  rebuild of the art cache on the player lost 1,952 such changes; after the
  fix the same rebuild lost none and left the disk clean. Damage from
  before the update needs one repair with chkdsk. (`634f11e`)
- **The Background Task Log records the disk's own recoveries** (iPod
  Classic). When a read or write to the disk fails, the player resets the
  disk and tries again a sector at a time, and if the disk won't save its
  cache before sleeping, keeps it powered and tries later. None of this was
  recorded. Each is now a `disk:` line in the Background Task Log: the
  failed transfer, whether the retry went through, each reset, a save that
  failed and a power cycle to get an answer. Nothing is logged while the
  disk behaves. Added to find what damages art cache thumbnails when the
  iPod rewrites them itself. (`8ab8d71`)
- **The PC tools no longer make the iPod redo a fifth of the library after
  every update.** The database and art cache tools that come with PodBox
  (`database_pb.exe`, `artcache_pb.exe`, run by Update iPod) read the time a
  music or picture file was last changed an hour wrong for every file dated
  in the other half of the year from now: in winter, every file last changed
  in summer time. Measured on an iPod Classic with an iFlash card on 11
  December: the tool marked 1,141 of 5,706 tracks as changed, every one of
  them dated between late March and late October, and none of the rest; the
  iPod, reading the same files, then found the same 1,141 changed again
  after every USB session, and redid them along with a full art cache pass.
  Each round also left the old entries behind in the database: 21,217
  entries for 5,706 tracks by 10 December, until a rebuild cleared them.
  The tools now read each file's time as the iPod does. The first update
  with the new tools corrects those tracks once; after that the iPod finds
  nothing to redo. (`31e3f33`)
- **A database that won't load is rebuilt without a restart.** If the
  player finds that two of the database's files disagree with each other
  when it loads them, it now rebuilds the database straight away (once
  the player has finished starting up, and once per startup). Before,
  every Music menu showed "Building database…" and nothing could be
  played until the player was switched off and on. Seen on an iPod Classic
  with an iFlash card on 10 December: the album file and the database's
  index came from different saves, the cause is not yet known, and the
  rebuild took under a minute. (`d02a260`)
- **A file deleted or renamed during a disk read error no longer lingers
  half-named.** Removing a file clears its long name and then its short
  name. If a read failed between the two, the file stayed on the disk
  under a short name only (such as `DATABA~9.TCD`), still taking its
  space, and the delete or rename reported a failure. The short name is
  now cleared first, so the file is gone either way; at worst a few
  unused entries remain in the folder, which chkdsk tidies. (`d02a260`)
- **Disk read errors are logged.** With the Background Task Log on, a disk
  sector that fails to read, and a file name only partly cleared, each
  get a `disk:` line saying which sector or folder and when. Nothing is
  written unless it happens. (`d02a260`)
- **The Database Log keeps only what matters.** It used to write two lines
  for every file a scan looked at, which on a library of about 15,000
  files filled all five log files in about a minute and pushed out the
  lines from when the player started. It now logs only files the scan
  couldn't read (with their path) and its summary lines, and a rebuild
  logs any old database file it couldn't move aside or delete.
  (`d02a260`) The Database Log's and Background Task Log's Explain text
  and the settings guide now say what each logs, and the upgrade notes
  mention the change. (`162b686`)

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
