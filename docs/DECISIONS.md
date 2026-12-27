# Engineering decisions

- Keep project code freestanding C17, with NASM for CPU transitions. Start
  with a single x86-64 core in QEMU. A modular monolithic design avoids early
  IPC dependencies. Kernel programs share the same trust boundary for now.
- Pin Limine and use its framebuffer and memory map instead of maintaining a
  second bootloader. Keep diagnostic text off the splash through COM1.
- Preserve the original directive verbatim. Mutable evidence and immediate
  work live in separate files so the next session can identify changes.
- Harsh requested a sketch instead of the initial photorealistic wallpaper.
  Use assets/eclipse.png, an original generated illustration with a graphite
  eclipse and amber strokes on warm paper. Preserve the sparse boot identity
  separately. Build the font coverage atlas from DejaVu (license in assets)
  and pack full wallpaper pixels at build time to keep PNG decoding out of
  the kernel. At boot resample once to a cached surface.

- The Home disk is opt-in. Explicit whole-tree snapshots fit the bounded
  RAM volume and let the guest keep one committed copy during updates.
  Three flushes and readback cost latency, but keep write ordering simple
  to test. Change tracking is conservative, so undoing a change can still
  leave the tree marked pending. The disk is a QEMU test fixture.
- Keep the clipboard entirely inside the guest. A paste into a command line
  inserts printable text only and never dispatches a keystroke. The user
  must still press Enter.
- Reuse prefix postings for exact phrases only where a known internal
  separator starts a word. Direct verification preserves substring matches
  such as `"ight sky"` within `night sky`.
- Put task controls in System so monitoring uses a single existing window.
  The window table describes live applications. Reporting per-process
  figures must wait until processes exist.
- Derive the drawing flag from the complete XPM2 profile at mutation
  time. A rename cannot change the file type. Search previews own a path
  and reacquire the current hit on each event, so a removed file cannot
  silently redirect Enter to its old result position.
- Keep the arithmetic parser common to all calculator modes. Word width
  limits bitwise operations at each step. Decimal calculations retain the
  existing fixed-point range and format. Terminal defaults to 32 bits.
- Embed the second executable by the same static build rule. The only
  new call indexes a read-only launch buffer. This retains the loader's
  memory profile and avoids introducing unrestricted path lookup or a
  user-pointer copy API. The cost is one call per byte.
