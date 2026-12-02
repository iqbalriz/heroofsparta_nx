/* config.h -- Hero of Sparta's own constants (the runtime's settings are in
 * port_config.h).
 *
 * com.gameloft.android.GAND.GloftSPAW.ML (the Motorola Xoom HD build),
 * armeabi: libheroofsparta.so is the whole game (Gameloft's own OpenGL ES 1
 * engine, ARMv5TE, soft-float, single-threaded). Its Java is a GLSurfaceView
 * activity; what the library asks of it is small -- the sound (GLMediaPlayer:
 * one MediaPlayer per sound and per music, files named by number), the intro
 * movie and a few activity methods -- and is done here. MIT.
 */
#ifndef HS_CONFIG_H
#define HS_CONFIG_H

#include "rt_settings.h"

#define HS_LIB "libheroofsparta.so"
#define HS_PACKAGE PORT_PACKAGE

/* The Java classes whose natives the library exports */
#define HS_PKG "com/gameloft/android/GAND/GloftSPAW/ML/"
#define HS_CLS_GAME     HS_PKG "HeroOfSparta"
#define HS_CLS_RENDERER HS_PKG "GameRenderer"
#define HS_CLS_VIEW     HS_PKG "GameGLSurfaceView"
#define HS_CLS_MEDIA    HS_PKG "GLMediaPlayer"
#define HS_CLS_RES      HS_PKG "GLResLoader"

/* The game takes the display's size (GameRenderer.nativeInit(1, w, h)) and
 * touches in the same pixels (the Java passes MotionEvent's x and y
 * unscaled). The size is [graphics] render_size; these are the largest it can
 * be. */
#define HS_MAX_W 1280
#define HS_MAX_H 800

/* Where the player's files are, as the game names them (hardcoded in the
 * library and GLMediaPlayer; dcr_path.c maps it) */
#define HS_DATA_DIR "/mnt/sdcard/gameloft/games/hos"

#endif /* HS_CONFIG_H */
