PORTLIBS := $(PS3DEV)/portlibs/ppu
CFLAGS   := -O2 -Wall -mcpu=cell -I$(PS3DEV)/ppu/include -I$(PORTLIBS)/include -I$(PORTLIBS)/include/SDL2
LDFLAGS  := -L$(PORTLIBS)/lib -L$(PS3DEV)/ppu/lib
LIBS     := -lSDL2 -lpng -lz -lm -lgcm_sys -lrsx -lsysutil -lrt -llv2 -lio -laudio
CONTENT_ID := UP0001-GDTE00001_00-0000000000000000

pkg: gd-teste.pkg

gd-teste.elf: main.c plist.h
	ppu-gcc $(CFLAGS) main.c -o $@ $(LDFLAGS) $(LIBS)

gd-teste.pkg: gd-teste.elf
	mkdir -p pkg/USRDIR
	ppu-strip gd-teste.elf -o strip.elf
	sprxlinker strip.elf
	make_self_npdrm strip.elf pkg/USRDIR/EBOOT.BIN $(CONTENT_ID)
	sfo.py --title "GD Teste" --appid GDTE00001 -f $(PS3DEV)/bin/sfo.xml pkg/PARAM.SFO
	pkg.py --contentid $(CONTENT_ID) pkg/ $@
	cp $@ gd-teste.gnpdrm.pkg
	package_finalize gd-teste.gnpdrm.pkg
