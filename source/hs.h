/* hs.h -- the Hero of Sparta side of the port: the pieces that stand in for
 * the game's Java (the activity, its GLSurfaceView renderer, the sound
 * player, the resource loader), talking to each other. MIT. */
#ifndef HS_H
#define HS_H
#include <stddef.h>
#include <stdint.h>

#include "jni.h"

/* ------------------------------------------------------------ the library */
/* The natives libheroofsparta.so exports: (env, class or object, args...).
 * NULL when the library lacks one. Signatures from the APK's classes.dex;
 * argument meanings from the Java that calls them. hs_loader.c fills this in. */
typedef struct {
  /* GameRenderer: nativeGetJNIEnv is an instance method (the renderer) */
  void (*RendererGetEnv)(void *env, void *self);
  /* nativeInit(1, display width, display height) */
  void (*RendererInit)(void *env, void *cls, jint one, jint w, jint h);
  void (*RendererResize)(void *env, void *cls, jint w, jint h);
  void (*RendererRender)(void *env, void *cls);
  void (*RendererDone)(void *env, void *cls);
  /* GameGLSurfaceView (instance methods) */
  void (*ViewPause)(void *env, void *self);
  void (*ViewResume)(void *env, void *self);
  /* HeroOfSparta (the activity) */
  void (*GameInit)(void *env, void *cls, jint zero);
  /* nativeOnTouch(pointer id, action 1 down / 0 up / 2 move / 3 cancel, x,
   * y), x and y in the display's pixels */
  void (*Touch)(void *env, void *cls, jint id, jint action, jint x, jint y);
  void (*KeyDown)(void *env, void *cls, jint code);
  void (*KeyUp)(void *env, void *cls, jint code);
  jint (*CanInterrupt)(void *env, void *cls);
  /* GLMediaPlayer */
  void (*MediaInit)(void *env, void *cls, jint zero);
  jint (*MediaTotalSounds)(void *env, void *cls);
  jint (*MediaTotalMusics)(void *env, void *cls);
  void (*MediaSetStopOnSound)(void *env, void *cls, jint on);
  void (*MediaSetStopOnMusic)(void *env, void *cls, jint on);
  /* GLResLoader */
  void (*ResInit)(void *env, void *cls, jint zero);
} HsNatives;

extern HsNatives g_n;

int hs_load_engine(void);        /* load, relocate, resolve, map the module; 0 on success */
void hs_run_constructors(void);
/* an export of libheroofsparta.so, or 0 */
uintptr_t hs_engine_sym(const char *name);

/* ---------------------------------------------------------- the Java side */
void hs_java_init(void);
int hs_quit_requested(void);
int hs_language(void); /* the game's number for [game] language */
void hs_java_movie_shown(void); /* a movie just ended: its repeated requests are ignored */
int hs_java_take_skipped_movie(void); /* 1 once after a movie asked for and not played */

/* ------------------------------------------------------------- the game */
int hs_game_run(void);

/* ------------------------------------------------------------- sound */
/* hs_audio.c: GLMediaPlayer, through audout. The Java has one MediaPlayer per
 * sound id and one per music id (two separate id ranges), each made from the
 * file the library names (loadSound / loadMusic(id, path)); play(id, loop)
 * restarts it, setSoundVolume(id, v) sets one sound's volume,
 * setMusicVolume(v) every music's. The files are .ogg. */
enum { HS_SND = 0, HS_MUS = 1 };
int hs_audio_init(void);
void hs_audio_shutdown(void);
void hs_audio_pause(int paused);          /* HOME: everything holds */
void hs_audio_register(int kind, int id, const char *path);
void hs_audio_unregister(int kind, int id);
int hs_audio_loaded(int kind, int id);
void hs_audio_play(int kind, int id, int loop);
void hs_audio_stop(int kind, int id);
void hs_audio_pause_id(int kind, int id, int paused);
int hs_audio_playing(int kind, int id);   /* started, not over, not paused */
int hs_audio_paused(int kind, int id);
void hs_audio_stop_all(int kind);
void hs_audio_set_volume(int kind, int id, float volume); /* id < 0: every one */
int hs_audio_duration_ms(int kind, int id);

/* ------------------------------------------------------------- the movies */
/* hs_video.c: the intro (MP4), played by FFmpeg
 * between the engine's frames */
void hs_video_request(const char *name);
int hs_video_pending(void);
int hs_video_begin(void);  /* 1: playing */
int hs_video_active(void);
void hs_video_skip(void);
void hs_video_draw(void);  /* one frame's picture, before the swap */
void hs_video_end(void);
void hs_video_mix(int16_t *out, int frames, int out_rate, float gain); /* from the mixer */

/* ------------------------------------------------------------- the data */
/* hs_res.c: a file of the APK (res/raw/...) or of the game's .pak archives,
 * whole, in a malloc'ed buffer; NULL if there is none */
uint8_t *hs_apk_read(const char *entry, size_t *len);
/* a movie the game names (".../data/video/x.mp4") as a file on the SD card:
 * itself if it is there, else taken out of the .pak that holds it into
 * <game folder>/cache/; 0 when found */
int hs_movie_file(const char *name, char *out, size_t cap);

/* ------------------------------------------------------------- GL */
void hs_gltrace_report(void);           /* hs_gltrace.c */
uintptr_t hs_gltrace_wrap(const char *name, uintptr_t real);
void hs_gl_set_window(int w, int h);    /* hs_gl.c */
void hs_gl_report(void);

/* hs_saltynx.c: the frame rate for SaltyNX's overlays (Status Monitor) */
void hs_saltynx_init(int width, int height);
void hs_saltynx_second(unsigned fps); /* once a second: the frames of the last second */

#endif /* HS_H */
