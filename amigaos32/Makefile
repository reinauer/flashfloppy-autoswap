PREFIX = m68k-amigaos-
CC = $(PREFIX)gcc
AS = $(PREFIX)as
PYTHON = python3

CFLAGS += -MMD -MF .$(@F).d
DEPS = .*.d

CFLAGS += -nostdlib -fno-builtin -I..
CFLAGS += -Os -m68000 -Wall -Werror -std=gnu99 -msoft-float
#CFLAGS += -DDEBUG
LDFLAGS += $(CFLAGS) -s
AFLAGS += $(CFLAGS) -D__ASSEMBLY__ -Wa,--register-prefix-optional
AFLAGS += -Wa,-l -Wa,--bitwise-or -Wa,--base-size-default-16
AFLAGS += -Wa,--disp-size-default-16 -Wa,--pcrel

TARGET = AmigaOS32-FFAS
VER = v0.1
ADF_DIR ?= adf
ADF_IMAGES := $(wildcard $(ADF_DIR)/*.adf)
UPDATE323_ADF_DIR ?= ../Update3.2.3/ADFs
UPDATE323_SOURCE_ADF := $(UPDATE323_ADF_DIR)/Update3.2.3.adf
UPDATE323_PATCHED_ADF := $(if $(wildcard $(UPDATE323_SOURCE_ADF)),Update3.2.3.adf)
UPDATE323_ADF_IMAGES := $(filter-out $(UPDATE323_SOURCE_ADF),$(wildcard $(UPDATE323_ADF_DIR)/*.adf))

all: $(TARGET)-$(VER).zip

$(TARGET)-$(VER).zip: install3.2.adf $(UPDATE323_PATCHED_ADF) 00-README.txt $(ADF_IMAGES) $(UPDATE323_ADF_IMAGES)
	rm -rf $(TARGET)
	mkdir -p $(TARGET)
	cp $(ADF_IMAGES) $(TARGET)/.
	if [ -n "$(UPDATE323_ADF_IMAGES)" ]; then cp $(UPDATE323_ADF_IMAGES) $(TARGET)/.; fi
	if [ -n "$(UPDATE323_PATCHED_ADF)" ]; then cp $(UPDATE323_PATCHED_ADF) $(TARGET)/.; fi
	rm -f $(TARGET)/install3.2.adf
	cp install3.2.adf $(TARGET)/install3.2.adf
	cp 00-README.txt $(TARGET)/.
	rm -f $@
	zip -r $@ $(TARGET)

install3.2.adf: $(ADF_DIR)/install3.2.adf amigaos32_autoswap patch_install.py
	rm -rf Install3.2 Install3.2.xdfmeta Install3.2.blkdev Install3.2.bootcode
	xdftool $< unpack .
	rm -f Install3.2/ActivateCDROM Install3.2/ActivateCDROM.info
	rm -f Install3.2/L/CDFileSystem
	rm -f Install3.2/Storage/DOSDrivers/CD0 Install3.2/Storage/DOSDrivers/CD0.info
	cp amigaos32_autoswap Install3.2/C/.
	$(PYTHON) patch_install.py Install3.2/Install/Install
	sed -e 's/LoadWB LEGACY/MakeDir RAM:C RAM:Libs\nCopy C: RAM:C QUIET ALL NOREQ\nCopy LIBS: RAM:Libs QUIET ALL NOREQ\nAssign >NIL: C: RAM:C\nAssign >NIL: LIBS: RAM:Libs\necho "AmigaOS 3.2 FlashFloppy AutoSwap $(VER)"\nc:amigaos32_autoswap\nLoadWB LEGACY/' -i Install3.2/S/Startup-sequence
	rm -f $@
	xdftool $@ pack Install3.2
	rm -rf Install3.2 Install3.2.xdfmeta Install3.2.blkdev Install3.2.bootcode

Update3.2.3.adf: $(UPDATE323_SOURCE_ADF) patch_update323_icons.py
	rm -rf Update3.2.3 Update3.2.3.xdfmeta Update3.2.3.blkdev Update3.2.3.bootcode
	xdftool $< unpack .
	$(PYTHON) patch_update323_icons.py Update3.2.3
	rm -f $@
	xdftool $@ pack Update3.2.3
	rm -rf Update3.2.3 Update3.2.3.xdfmeta Update3.2.3.blkdev Update3.2.3.bootcode

amigaos32_autoswap: amigaos32_autoswap_1 amigaos32_autoswap_2
	$(PYTHON) ../shared/hunk_cat.py -o $@ $^

amigaos32_autoswap_1: amigaos32_autoswap_entry.o
	$(CC) -o $@ $^ $(LDFLAGS)

amigaos32_autoswap_2: amigaos32_autoswap.o libnix.o crc.o
	$(CC) -o $@ $^ $(LDFLAGS)

libnix.c: ../shared/libnix.c
	ln -sf $< $@

crc.c: ../shared/crc.c
	ln -sf $< $@

amigaos32_autoswap_entry.S: ../shared/amigados_autoswap_entry.S
	ln -sf $< $@

%.o: %.S
	$(CC) -o $@ -c $< $(AFLAGS)

%.o: %.c
	$(CC) -o $@ -c $< $(CFLAGS)

clean:
	rm -rf *.o *.adf amigaos32_autoswap $(DEPS) $(TARGET)* amigaos32_autoswap_* crc.c libnix.c Install3.2* Update3.2.3*

DRIVE ?= /dev/sdb1
write: all
	sudo mount $(DRIVE) /mnt
	sudo rm -rf /mnt/$(TARGET)
	sudo cp -r $(TARGET) /mnt/.
	echo -n "$(TARGET)/install3.2.adf" >IMAGE_A.CFG
	sudo cp IMAGE_A.CFG /mnt/.
	rm -f IMAGE_A.CFG
	sudo umount /mnt
	sudo fatsort $(DRIVE)

.PHONY: all clean write

-include $(DEPS)
