AmigaOS 3.2 FlashFloppy AutoSwap
================================

This package patches the AmigaOS 3.2 Install disk to select the
required ADF automatically on FlashFloppy.

Place the original AmigaOS 3.2 ADF files in the amigaos32/adf
directory before building.

Copy the AmigaOS32-FFAS directory to your USB drive and boot from:

    AmigaOS32-FFAS/install3.2.adf

Keep all ADF files in the same directory and keep their original file
names. The patch maps the installer's requested AmigaDOS volume names
to the matching ADF filenames, for example:

    Workbench3.2 -> workbench3.2.adf
    Fonts        -> fonts.adf
    Locale-DE    -> locale-de.adf

Normal AmigaOS disk-insert requesters may still appear briefly while
the installer waits for AmigaDOS to mount the newly selected image.
Do not manually swap images during installation.
