# Vim for AmigaOS 3.x on a 68020 or better, with bebbo's m68k-amigaos-gcc
# and libnix (toolchain/README.md, section 7), from Vim's own Amiga port
# plus vim-amiga.patch:
#   - the size of AmiBash's Terminal (and other consoles without a
#     console.device unit) from the window bounds report, $LINES/$COLUMNS
#     as a last resort, so Vim fills the whole window and follows resizes
#   - functions Vim 9.2 needs that the Amiga port lacks
#
#   make          fetch Vim $(VIM_TAG), patch it, build vim and the runtime
#   make clean
#
# To move to a newer Vim: set VIM_TAG and VIM_COMMIT (git ls-remote --tags
# $(VIM_GIT) $(VIM_TAG)^{}), make clean all, and refresh the patch if it no
# longer applies.

VIM_TAG    := v9.2.1617
VIM_COMMIT := 4b44ea34f2a5cbd4df36c2f125d9a1936c2e086c
VIM_GIT    := https://github.com/vim/vim.git
AMIGCC     ?= /home/user/toolchain/amiga
SRC        := vim-src

PATCHLEVEL := $(patsubst v%,%,$(VIM_TAG))
PATCHLEVEL := $(lastword $(subst ., ,$(PATCHLEVEL)))

all: vim runtime/.done

CC     := $(AMIGCC)/bin/m68k-amigaos-gcc
# -fcommon: term.c and termlib.c both define PC (gcc 10 and later made
# that a link error)
CFLAGS := -O2 -m68020 -noixemul -std=gnu99 -fno-strict-aliasing -DAMIGA \
	  -DNO_ARP -DUSE_TMPNAM -DHAVE_TGETENT -DHAVE_TERMCAP -DNEW_SHELLSIZE \
	  -DWORDS_BIGENDIAN -DHAVE_ERRNO_H -DHAVE_MATH_H \
	  -DFEAT_BROWSE -DFEAT_MOUSE -DFEAT_HUGE \
	  -DPATCHLEVEL=\"$(PATCHLEVEL)\" -DBUILDDATE=\"$(shell date +%d.%m.%Y)\" \
	  -I$(SRC)/src -I$(SRC)/src/proto -Wno-attributes -w -fcommon

# the sources are the ones Vim's Make_ami.mak lists (its conditionals do
# not parse with GNU make 4, so it is not run itself)
SRCS = $(shell sed -n '/^SRC +=/,/^$$/{s/^[[:space:]]*//;s/[[:space:]]*\\$$//;/\.c$$/p}' $(SRC)/src/Make_ami.mak)
OBJS = $(addprefix build/,$(SRCS:.c=.o))

# a sub-make, as the list of objects needs the source tree; it relinks
# only when something changed
vim: $(SRC)/.patched FORCE
	$(MAKE) build/vim
	if [ ! -f $@ ] || [ build/vim -nt $@ ]; then $(AMIGCC)/bin/m68k-amigaos-strip build/vim -o $@; fi

build/vim: $(OBJS)
	$(CC) -noixemul -o $@ $(OBJS) -lm

build/%.o: $(SRC)/src/%.c $(SRC)/.patched
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# the runtime files the package carries (see runtime.list)
runtime/.done: $(SRC)/.patched runtime.list vimrc $(shell find vimfiles -type f)
	rm -rf runtime
	mkdir runtime
	cd $(SRC)/runtime && grep -v '^#' ../../runtime.list | while read p; do \
	    for f in $$p; do mkdir -p ../../runtime/$$(dirname $$f); cp -r $$f ../../runtime/$$f; done; done
	find runtime -name testdir -type d -prune -exec rm -rf {} +
	cd runtime && rm -f gvimrc_example.vim menu.vim synmenu.vim delmenu.vim makemenu.vim \
	    mswin.vim evim.vim macmap.vim bugreport.vim
	cp vimrc runtime/
	cp -r vimfiles runtime/
	touch $@

$(SRC)/.patched: vim-amiga.patch
	rm -rf $(SRC)
	git -c advice.detachedHead=false clone -q --depth 1 --branch $(VIM_TAG) $(VIM_GIT) $(SRC)
	test "$$(git -C $(SRC) rev-parse HEAD)" = $(VIM_COMMIT)
	cd $(SRC) && patch -s -p1 <../vim-amiga.patch
	touch $@

clean:
	rm -rf $(SRC) build runtime vim

.PHONY: all clean FORCE
FORCE:
