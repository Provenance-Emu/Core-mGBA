/* Core-mGBA: the macros libmGBA is built with (engine.json `flags`).
 * Several of them change the layout of public structs such as struct mCore, so
 * every consumer must see the same values. mgba-util/common.h includes this
 * file first, so importing the module or any header is enough. A consumer that
 * defines one of these to another value gets an error instead of a second layout.
 * Keep it in step with engine.json; smoke/main.c is built without the macros. */
#ifndef M_CORE_MGBA_FLAGS_H
#define M_CORE_MGBA_FLAGS_H

#ifndef M_CORE_GBA
#define M_CORE_GBA 1
#elif M_CORE_GBA != 1
#error "Core-mGBA: libmGBA is built with M_CORE_GBA=1"
#endif
#ifndef M_CORE_GB
#define M_CORE_GB 1
#elif M_CORE_GB != 1
#error "Core-mGBA: libmGBA is built with M_CORE_GB=1"
#endif
#ifndef MINIMAL_CORE
#define MINIMAL_CORE 1
#elif MINIMAL_CORE != 1
#error "Core-mGBA: libmGBA is built with MINIMAL_CORE=1"
#endif
#ifndef DISABLE_THREADING
#define DISABLE_THREADING 1
#elif DISABLE_THREADING != 1
#error "Core-mGBA: libmGBA is built with DISABLE_THREADING=1"
#endif
#ifndef MGBA_STANDALONE
#define MGBA_STANDALONE 1
#elif MGBA_STANDALONE != 1
#error "Core-mGBA: libmGBA is built with MGBA_STANDALONE=1"
#endif
#ifndef ENABLE_VFS
#define ENABLE_VFS 1
#elif ENABLE_VFS != 1
#error "Core-mGBA: libmGBA is built with ENABLE_VFS=1"
#endif
#ifndef ENABLE_VFS_FD
#define ENABLE_VFS_FD 1
#elif ENABLE_VFS_FD != 1
#error "Core-mGBA: libmGBA is built with ENABLE_VFS_FD=1"
#endif
#ifndef ENABLE_DIRECTORIES
#define ENABLE_DIRECTORIES 1
#elif ENABLE_DIRECTORIES != 1
#error "Core-mGBA: libmGBA is built with ENABLE_DIRECTORIES=1"
#endif
#ifndef HAVE_FUTIMENS
#define HAVE_FUTIMENS 1
#elif HAVE_FUTIMENS != 1
#error "Core-mGBA: libmGBA is built with HAVE_FUTIMENS=1"
#endif
#ifndef HAVE_FUTIMES
#define HAVE_FUTIMES 1
#elif HAVE_FUTIMES != 1
#error "Core-mGBA: libmGBA is built with HAVE_FUTIMES=1"
#endif
#ifndef HAVE_LOCALE
#define HAVE_LOCALE 1
#elif HAVE_LOCALE != 1
#error "Core-mGBA: libmGBA is built with HAVE_LOCALE=1"
#endif
#ifndef HAVE_LOCALTIME_R
#define HAVE_LOCALTIME_R 1
#elif HAVE_LOCALTIME_R != 1
#error "Core-mGBA: libmGBA is built with HAVE_LOCALTIME_R=1"
#endif
#ifndef HAVE_REALPATH
#define HAVE_REALPATH 1
#elif HAVE_REALPATH != 1
#error "Core-mGBA: libmGBA is built with HAVE_REALPATH=1"
#endif
#ifndef HAVE_SETLOCALE
#define HAVE_SETLOCALE 1
#elif HAVE_SETLOCALE != 1
#error "Core-mGBA: libmGBA is built with HAVE_SETLOCALE=1"
#endif
#ifndef HAVE_SNPRINTF_L
#define HAVE_SNPRINTF_L 1
#elif HAVE_SNPRINTF_L != 1
#error "Core-mGBA: libmGBA is built with HAVE_SNPRINTF_L=1"
#endif
#ifndef HAVE_STRDUP
#define HAVE_STRDUP 1
#elif HAVE_STRDUP != 1
#error "Core-mGBA: libmGBA is built with HAVE_STRDUP=1"
#endif
#ifndef HAVE_STRLCPY
#define HAVE_STRLCPY 1
#elif HAVE_STRLCPY != 1
#error "Core-mGBA: libmGBA is built with HAVE_STRLCPY=1"
#endif
#ifndef HAVE_STRNDUP
#define HAVE_STRNDUP 1
#elif HAVE_STRNDUP != 1
#error "Core-mGBA: libmGBA is built with HAVE_STRNDUP=1"
#endif
#ifndef HAVE_STRTOF_L
#define HAVE_STRTOF_L 1
#elif HAVE_STRTOF_L != 1
#error "Core-mGBA: libmGBA is built with HAVE_STRTOF_L=1"
#endif
#ifndef HAVE_USELOCALE
#define HAVE_USELOCALE 1
#elif HAVE_USELOCALE != 1
#error "Core-mGBA: libmGBA is built with HAVE_USELOCALE=1"
#endif
#ifndef HAVE_VASPRINTF
#define HAVE_VASPRINTF 1
#elif HAVE_VASPRINTF != 1
#error "Core-mGBA: libmGBA is built with HAVE_VASPRINTF=1"
#endif
#ifndef HAVE_XLOCALE
#define HAVE_XLOCALE 1
#elif HAVE_XLOCALE != 1
#error "Core-mGBA: libmGBA is built with HAVE_XLOCALE=1"
#endif

/* Options that libmGBA is built without. Each one changes a public struct or
 * typedef (mColor, struct mCore, struct mCoreThread), so a consumer that turns
 * one on would read the library's data with the wrong layout. */
#ifdef COLOR_16_BIT
#error "Core-mGBA: libmGBA is built without COLOR_16_BIT"
#endif
#ifdef COLOR_5_6_5
#error "Core-mGBA: libmGBA is built without COLOR_5_6_5"
#endif
#ifdef ENABLE_DEBUGGERS
#error "Core-mGBA: libmGBA is built without ENABLE_DEBUGGERS"
#endif
#ifdef ENABLE_SCRIPTING
#error "Core-mGBA: libmGBA is built without ENABLE_SCRIPTING"
#endif

#endif
