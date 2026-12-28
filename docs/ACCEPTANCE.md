# Desktop acceptance checklist

Use the [build instructions](BUILD.md) and [desktop tour](DEMO.md).
The [combined verification record](records/TEST_RESULTS.md#v01-combined-check)
maps each group of checks to the tests that exercised it.

1. Clone the repository.
2. Build YUTI OS using documented commands.
3. Generate a bootable ISO.
4. Launch the ISO inside QEMU.
5. Observe the original YUTI boot identity.
6. Complete actual kernel initialization.
7. Enter the graphical desktop.
8. Move the mouse cursor.
9. Launch the terminal.
10. Execute system information commands.
11. Open the calculator.
12. Perform mathematical calculations.
13. Open File Explorer.
14. Create a directory.
15. Launch the text editor.
16. Create a document containing a unique search term.
17. Save the document through the YUTI filesystem.
18. Launch YUTI Search.
19. Search for the unique term.
20. Open the newly created document from search.
21. Open multiple graphical windows.
22. Move and switch between windows.
23. Minimize and restore an application.
24. Close applications.
25. Inspect genuine memory and system information.
26. Restart or shut down the virtual operating system.

For the optional [Home disk](STORAGE.md), save a snapshot and verify
that the document survives a restart. The default live guest starts
with a fresh RAM volume at every boot.
