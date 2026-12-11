- A dock, receiver or car playing over USB now gets the music without your
  EQ and sound effects, so its own tone controls are not stacked on yours.
  **Sound Settings > Outputs > Dock and Car Sound** brings them back, or
  gives it a set of its own.
- The Playback Report now counts only music still on the player. Plays of
  files you have deleted, or moved where the report cannot follow, drop out
  of its totals and charts, and come back if the files do. The
  report is worked out again the first time you open it.
- **Maximum Volume Limit** now starts at 0 dB, where it was the player's
  most (+12 dB on the Classic, +6 dB on the Video), and the volume bar and
  its steps now end at the limit, so all of the bar is usable. If you never
  changed the limit and your headphones now sound too quiet at full volume,
  raise it in **Sound Settings**. The volume now moves in Perceptual steps
  by default; **System > Volume Adjustment Mode** sets it back to Direct.
- With **Segregate Audiobooks** or **Segregate Podcasts** on, Music's
  **Genre** list no longer shows their genres. Books are listed by genre
  under **Audiobooks > By Genre** instead.
- The player now goes to sleep instead of switching off. **Sleep After**
  replaces Idle Poweroff; if you had changed it, your old time is kept: set
  it to 5 minutes for the new default.
- iClassic Square now comes in the firmware zip beside Scrim, so there is no
  separate Themes download any more. Updating replaces the copy you
  installed from it. **Themify 2** has moved to
  [podbox-themes](https://github.com/anthonyfletcher/podbox-themes/releases/latest)
  with the other extra themes.
- The carousel's angled covers have smoothed edges now (**Smooth Edges**, default 2 px, 0 is Off, in the carousel's Appearance settings), and **Background** has a new choice, **Blurred Art**: the playing album's cover blurred behind the covers.
- In **Liner Notes and Biographies**, Right goes forward again to a page you
  went back from, as a browser's Forward does; it no longer opens the
  selected link. Select opens links as before. **Page Turns**, off at first,
  makes Left and Right turn a screen of text at a time.
- The **Database Log** no longer lists every file a scan looks at, which
  filled its five files within a minute on a large library. It keeps the
  database's loads, scans and rebuilds, and each file a scan could not read.
  A database that will not load is now rebuilt by itself once the player
  has started, where before every Music menu waited on "Building database"
  until a restart.
- This update fixes a fault that could lose changes the player made to the
  disk: a file it deleted, renamed or wrote could keep its old name or size,
  or share space with another file. Thumbnails and the database suffered
  most. Damage made before the update stays until it is repaired: check the
  disk once afterwards (**Install PodBox** does, with `check disk = yes`),
  and if it finds problems, repair it with `chkdsk G: /f /x` and let
  **Update iPod** redraw the art cache.
