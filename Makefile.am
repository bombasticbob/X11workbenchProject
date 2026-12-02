bin_PROGRAMS = X11workbench

BUILT_SOURCES = include/X11workbenchToolkit_install_config.h

X11workbench_SOURCES = X11workbench.c X11workbench.h main_frame.c main_frame.h refactor.c refactor.h
X11workbench_SOURCES += gizzard.c gizzard.h gdb_helper.c gdb_helper.h resource_edit.c resource_edit.h
X11workbench_SOURCES += context_help.c context_help.h
X11workbench_SOURCES += application_icon.xpm splash.xpm textfiledoc.xpm newdoc.xpm clangdoc.xpm makefiledoc.xpm
X11workbench_SOURCES += doxy_comments.dox doxy.txt doxy_footer.html doxy_header.html doxy_stylesheet.css

X11workbench_DEPENDENCIES = include/X11workbenchToolkit_install_config.h toolkit_lib
TOOLKIT_DOCDEPENDS = doxy.txt doxy_comments.dox doxy_footer.html doxy_header.html doxy_stylesheet.css

if HAVE_DOXYGEN
  X11workbench_DEPENDENCIES += toolkit_doc
endif

# allow multiple simultaneous jobs to speed up automake process
if MULTIPLE_CORES
  AUTOMAKE_JOBS = ${NUM_CORES}
else
  AUTOMAKE_JOBS = 2
endif

# This next thing is needed for conf_help.h so it doesn't gripe at me
# NOTE:  GLOBAL_XPATH and GLOBAL_PATH need the embedded escaped quotes
AM_CPPFLAGS = $(X_CFLAGS) -DGLOBAL_XPATH="\"$(GLOBAL_XPATH)/etc\"" -DGLOBAL_PATH="\"$(sysconfdir)\""


# this allows me to eliminate a few files, like README  Since I have included
# 'README.md' in EXTRA_DIST (see below), I'll get THAT one and any others
# that are present.  But automake won't ENFORCE them.
AUTOMAKE_OPTIONS = foreign

# initially, the toolkit library
LDADD = ./lib/libX11workbenchToolkit.a

# presence of libXpm library.  use --enable-libXpm in configure to enable it
if HAVE_XPM_LIB
  X_EXTRA_LIBS += -lXpm
endif

# presence of libXft library.  use --disble-libXft in configure to disable it
if HAVE_XFT_LIB
  X_EXTRA_LIBS += $(FT2_LIBS)
#  X_EXTRA_LIBS += -lXft
endif

# presence of libXext library.  use --disble-libXext in configure to disable it
if HAVE_XEXT_LIB
  X_EXTRA_LIBS += -lXext
endif

if HAVE_LIBXSETTINGS_CLIENT
  AM_CPPFLAGS += $(XSETTINGS_CFLAGS)
  LDADD += $(XSETTINGS_LIBS)
endif

if HAVE_XSETTINGSD
# add conditional install rules, man pages, etc. here
  AM_CPPFLAGS += -DXSETTINGSD_PATH="${XSETTINGSD}"
endif


# note:  was using AM_LDFLAGS but Ubuntu build borked, so using LIBS instead
#AM_LDFLAGS = $(X_LIBS) -lm -lX11 $(X_PRE_LIBS) $(X_EXTRA_LIBS)
LIBS = -L./lib -lX11workbenchToolkit $(X_LIBS) -lm -lX11 $(X_PRE_LIBS) $(X_EXTRA_LIBS)

# any additional libraries go here - libm and libpthread deliberately mentioned twice
LIBS += -lpthread -lm

if NEED_LRT
  LIBS += -lrt
endif

if NEED_LDL
  LIBS += -ldl
endif

# MAN pages
man1_MANS = @MAN_PAGES@

# Extra distribution files
EXTRA_DIST = README.md BUILD X11workbench.1 X11workbench.interix $(man1_MANS)


if NO_OPT
  NO_OPT_FLAGS = -O0
else
  NO_OPT_FLAGS =
endif

# cygwin does not support cetain compiler warnings
if NOT_CYGWIN

  EXTRA_WARN_FLAGS= -Waddress -Wpointer-sign \
   -Wstrict-overflow=1 -Wvolatile-register-var

else

  EXTRA_WARN_FLAGS=

endif

AM_CFLAGS = $(NO_OPT_FLAGS) -DX11WORKBENCH_PROJECT_BUILDv \
            -ffunction-sections -fdata-sections

if NO_DEBUG

  AM_CFLAGS += -DNO_DEBUG -Wall -fno-strict-aliasing

if FATAL_WARN

  AM_CFLAGS += -Werror

endif

else

if WARN_ALL

  AM_CFLAGS += -Wall

endif

if FATAL_WARN

  AM_CFLAGS += -Werror

endif

  AM_CFLAGS += $(EXTRA_WARN_FLAGS) -Wimplicit-int \
   -Wimplicit-function-declaration -Wmissing-braces \
   -Wnonnull -Wparentheses -Wreturn-type \
   -Wsequence-point -Wswitch -Wtrigraphs \
   -Wuninitialized -Wunknown-pragmas -Wunused-label \
   -fno-strict-aliasing

endif

# subdirectories containing additional sources
SUBDIRS = lib

# make sure autoheader runs when it needs to
include/X11workbenchToolkit_config.h:
	autoheader

# pseudo target for building the library

.PHONY: toolkit_lib

lib/libX11workbenchToolkit.a: toolkit_lib

include/X11workbenchToolkit_install_config.h: include/X11workbenchToolkit_config.h
	@echo forcing build of include/X11workbenchToolkit_install_config.h
	$(MAKE) -j 1 -C lib ../include/X11workbenchToolkit_config.h

toolkit_lib: include/X11workbenchToolkit_install_config.h
	@echo Building X11workbench Toolkit Libraries
	$(MAKE) -j $(NUM_CORES) -C lib libX11workbenchToolkit.a


# pseudo target for building documentation

libX11workbenchToolkit_DOCDEPEND = lib/pixmap_helper.c lib/window_helper.c lib/font_helper.c lib/font_legacy.c
libX11workbenchToolkit_DOCDEPEND += lib/edit_window.c lib/child_frame.c lib/frame_window.c lib/dialog_window.c
libX11workbenchToolkit_DOCDEPEND += lib/dialog_impl.c lib/dialog_controls.c lib/dialog_support.c lib/graphical_api.c
libX11workbenchToolkit_DOCDEPEND += lib/menu.c lib/menu_bar.c lib/menu_popup.c lib/conf_help.c lib/file_help.c lib/draw_text.c
libX11workbenchToolkit_DOCDEPEND += lib/window_dressing.c lib/platform_helper.c lib/text_object.c lib/clipboard_helper.c
libX11workbenchToolkit_DOCDEPEND += lib/arrays.c

libX11workbenchToolkit_DOCDEPEND += include/pixmap_helper.h include/edit_window.h include/child_frame.h
libX11workbenchToolkit_DOCDEPEND += include/window_helper.h include/font_helper.h include/frame_window.h
libX11workbenchToolkit_DOCDEPEND += include/dialog_window.h include/dialog_controls.h include/dialog_support.h
libX11workbenchToolkit_DOCDEPEND += include/menu.h include/menu_bar.h include/menu_popup.h include/conf_help.h
libX11workbenchToolkit_DOCDEPEND += include/file_help.h include/draw_text.h include/window_dressing.h
libX11workbenchToolkit_DOCDEPEND += include/platform_helper.h include/text_object.h include/debug_helper.h
libX11workbenchToolkit_DOCDEPEND += include/arrays.h

.PHONY: toolkit_doc

toolkit_doc: toolkit_doc.log

toolkit_doc.log: $(TOOLKIT_DOCDEPENDS) Makefile $(libX11workbenchToolkit_DOCDEPEND)
	@echo Building documentation using doxygen. see toolkit_doc.log for output
	@doxygen doxy.txt >toolkit_doc.log 2>&1


.PHONY: toolkit_doc.clean

toolkit_doc.clean:
	@echo cleaning toolkit docs
	@-rm -f doc/html/*
	@-rm toolkit_doc.log

clean-generic:	toolkit_doc.clean

