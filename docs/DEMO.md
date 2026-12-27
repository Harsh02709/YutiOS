# Desktop walkthrough

Use `make run` with a graphical QEMU install. On a headless host use
`make test-integration` and inspect the captures in build/debug.

1. Watch the Y splash and sketched landscape. Click Terminal in the dock
   or use Ctrl+T. Type `sysinfo`, `memory`, `help` and `calc 2+3*4`.
2. Use Alt+4, enter `sqrt(144)` and press Enter. Switch modes with Tab.
   Drag the title bar or resize at the lower right. Try Alt+Tab, Alt+M
   (minimize), the dock (restore), Alt+Enter (maximize) and Alt+F4 (close).
3. Alt+1 opens Files. Ctrl+Shift+N creates a folder. Type `draft`, Enter,
   then Enter to open the selection. Ctrl+N creates a file. Type `entry.txt`
   then Enter. In Notes type `a field journal` and on a second line type
   `sundial487`. Save with Ctrl+S and close Notes.
4. Ctrl+Space opens Search. Type `sundial487`. Select a result with arrows,
   then Enter to open the saved text. Esc clears a query or closes Search.
5. Alt+6 opens live System information. Alt+7 changes session preferences.
   The Yuti menu at top left and Alt+Space show app and power controls.
   Finish using Terminal's `reboot` or `shutdown`. RAM files are temporary.

For a recording use the host's window recorder on QEMU only. Start before
boot, use disposable test content and capture the steps above. No playback
or special demonstration mode is built into the guest.

For a second run, follow the [Home snapshot walkthrough](STORAGE.md).
The optional storage test saves a note, reboots, reopens it through Search
and recovers the older version after damaging the newer one.
