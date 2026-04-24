AmigaOS 3.2 FlashFloppy AutoSwap
================================

This package patches the AmigaOS 3.2 Install disk to select the
required ADF automatically on FlashFloppy.

Place the original AmigaOS 3.2 ADF files in the amigaos32/adf
directory before building.

The AmigaOS 3.2.3 update ADF files can also be included. By default,
the build looks for them in Update3.2.3/ADFs from the repository root.

Copy the AmigaOS32-FFAS directory to your USB drive and boot from:

    AmigaOS32-FFAS/install3.2.adf

To install the 3.2.3 update, boot this patched 3.2 Install disk first
so that autoswap is loaded, then manually select:

    AmigaOS32-FFAS/Update3.2.3.adf

Run the update installer from that disk. The same autoswap map includes
the 3.2.3 Classes, Extras, DiskDoctor, Locale, Modules, and 4ColorIcons
volumes.

The patched Install disk copies its C: and LIBS: drawers to RAM before
Workbench starts. This avoids requests for the Install3.2 disk after
you manually switch to Update3.2.3.adf.

The autoswap tool also hooks AmigaDOS volume requests. If the system
asks for a known volume such as Install3.2 while another packaged ADF is
selected, the matching image is selected automatically and DOS retries.

Keep all ADF files in the same directory and keep their original file
names. The patch maps the installer's requested AmigaDOS volume names
to the matching ADF filenames, for example:

    Workbench3.2 -> workbench3.2.adf
    Fonts        -> fonts.adf
    Locale-DE    -> locale-de.adf
    Classes3.2.3 -> Classes3.2.3.adf

Normal AmigaOS disk-insert requesters may still appear briefly while
the installer waits for AmigaDOS to mount the newly selected image.
Aside from the manual switch to Update3.2.3.adf described above, do
not manually swap images during installation.
