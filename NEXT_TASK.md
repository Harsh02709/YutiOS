# Connect the graphical desktop

The verified kernel idles after timer startup in kernel/main.c. Add a clipped
backbuffer renderer using the Limine framebuffer and kmalloc, render the Y
splash then the sketched eclipse desktop, consume input_poll() in the main
loop, and connect apps to include/yuti/{terminal,fs,calc}.h. Run make test
then inject QMP input via tests/boot.py and check real framebuffer captures.
Acceptance requires opening a terminal with a keyboard and mouse and using
a real command in the guest. Verify the full workflow in MASTER_PLAN §43.
