/* hs_java.c -- the Java side of Hero of Sparta, as the library sees it.
 *
 * Gameloft's Java (HeroOfSparta, GameRenderer, GLMediaPlayer, MyVideoView,
 * the installer and its licence and billing screens, the IGP activity) does
 * not run here: hs_game.c does what the activity and the renderer did. What
 * the LIBRARY calls back through JNI is small, all of it static methods:
 *
 *   HeroOfSparta   quitting, the browser and IGP, the language, the demo /
 *                  full version state and the launch counter (the Java keeps
 *                  them in SharedPreferences "HOS")
 *   GLMediaPlayer  the sound (one MediaPlayer per sound and per music, the
 *                  files named by their number) and the intro movie
 *   GLResLoader    files of the APK, by name
 *
 * The answers are those of the full game on a phone with no network. Anything
 * else the library asks for is logged once as unhandled (jni_core.c): that
 * list is the to-do list. MIT.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <switch.h>

#include "hs.h"
#include "config.h"
#include "dcr_config.h"
#include "dcr_path.h"
#include "jni.h"
#include "rt_applet.h"
#include "util.h"

#define H(fn) static jvalue fn(JObj *self, const jvalue *a, const JMethod *m)

static int g_quit;

int hs_quit_requested(void) { return g_quit; }

/* HeroOfSparta.detectPhoneLang(): the phone's ISO-3 language as the game
 * numbers it: eng 0, fra 1, deu 2, ita 3, spa 4, por 5, jpn 6 (anything else
 * 0). hs_language_codes[] is in that order. */
int hs_language(void) {
  const int i = dcr_config()->language;
  return i >= 0 && i < 7 ? i : 0;
}

/* HeroOfSparta.Exit(): System.exit -- the game's own quit */
H(h_exit) {
  debugPrintf("[java] Exit(): closing the game\n");
  g_quit = 1;
  return jv_none();
}

H(h_lang) { return jv_i(hs_language()); }

/* The demo and the full version: the Java's IsDemo() is 0 in this build;
 * getVersionMode() is SharedPreferences "playMode" (1 until unlockDemo()
 * writes 0): the full game answers 0 everywhere. */
H(h_version_mode) { return jv_i(0); }

/* getNumLaunch(): "lastNumOfLaunchs", which loadConfig() counts up at each
 * start; the game shows its first-start screens while it is small. Kept in
 * <game folder>/launches.txt. */
static int g_launches = -1;

static void launches_path(char *out, size_t cap) { snprintf(out, cap, "%s/launches.txt", dcr_game_root()); }

static int launches_get(void) {
  if (g_launches < 0) {
    char p[DCR_PATH_MAX];
    launches_path(p, sizeof p);
    FILE *f = fopen(p, "r");
    g_launches = 0;
    if (f) {
      if (fscanf(f, "%d", &g_launches) != 1 || g_launches < 0)
        g_launches = 0;
      fclose(f);
    }
  }
  return g_launches;
}

static void launches_set(int n) {
  g_launches = n;
  char p[DCR_PATH_MAX];
  launches_path(p, sizeof p);
  FILE *f = fopen(p, "w");
  if (f) {
    fprintf(f, "%d\n", n);
    fclose(f);
  }
}

H(h_num_launch) { return jv_i(launches_get()); }
/* loadConfig(): reads the counter (the Java writes it back unchanged) */
H(h_load_config) {
  debugPrintf("[java] loadConfig(): %d launch(es) so far\n", launches_get());
  return jv_none();
}
/* updateNumLaunch(): one more */
H(h_update_launch) {
  launches_set(launches_get() + 1);
  return jv_none();
}

/* isCompleteDemo / setStateCompleteDemo: SharedPreferences "CompleteDemo";
 * kept for the session (only the demo's end screen sets it) */
static int g_complete_demo;
H(h_is_complete_demo) { return jv_z(g_complete_demo); }
H(h_set_complete_demo) {
  g_complete_demo = a[0].z != 0;
  return jv_none();
}

/* IsDoubleOption(): 0 (no carrier's two-price screen); its texts empty */
H(h_empty_bytes) { return jv_l(jni_array('B', 0)); }

/* ------------------------------------------------------------ GLMediaPlayer */
/* loadSound(id): /mnt/sdcard/gameloft/games/hos/<id>.ogg (60, 66 and 95 have
 * no file); loadMusic(id): .../m_<id>.ogg. playSound / playMusic load the
 * player first if it is not there, as the Java does. */
static void snd_name(int id) {
  if (id < 0 || hs_audio_loaded(HS_SND, id))
    return;
  char p[64];
  snprintf(p, sizeof p, HS_DATA_DIR "/%d.ogg", id);
  hs_audio_register(HS_SND, id, p);
}

static void mus_name(int id) {
  if (id < 0 || hs_audio_loaded(HS_MUS, id))
    return;
  char p[64];
  snprintf(p, sizeof p, HS_DATA_DIR "/m_%d.ogg", id);
  hs_audio_register(HS_MUS, id, p);
}

H(h_snd_load) { snd_name(a[0].i); return jv_none(); }
H(h_mus_load) { mus_name(a[0].i); return jv_none(); }
H(h_snd_unload) { hs_audio_unregister(HS_SND, a[0].i); return jv_none(); }
H(h_mus_unload) { hs_audio_unregister(HS_MUS, a[0].i); return jv_none(); }
/* isSoundLoaded(id): 1 once its MediaPlayer exists */
H(h_snd_loaded) { return jv_i(hs_audio_loaded(HS_SND, a[0].i)); }
/* playSound(id, loop) / playMusic(id, loop): loop != 0 loops */
H(h_snd_play) {
  snd_name(a[0].i);
  hs_audio_play(HS_SND, a[0].i, a[1].i);
  return jv_none();
}
H(h_mus_play) {
  mus_name(a[0].i);
  hs_audio_play(HS_MUS, a[0].i, a[1].i);
  return jv_none();
}
H(h_snd_stop) { hs_audio_stop(HS_SND, a[0].i); return jv_none(); }
H(h_mus_stop) { hs_audio_stop(HS_MUS, a[0].i); return jv_none(); }
H(h_snd_pause) { hs_audio_pause_id(HS_SND, a[0].i, 1); return jv_none(); }
H(h_mus_pause) { hs_audio_pause_id(HS_MUS, a[0].i, 1); return jv_none(); }
H(h_snd_resume) { hs_audio_pause_id(HS_SND, a[0].i, 0); return jv_none(); }
H(h_mus_resume) { hs_audio_pause_id(HS_MUS, a[0].i, 0); return jv_none(); }
/* isMediaPlaying(id): the SOUND id's player plays; isMusicPlaying(id): the music's */
H(h_snd_playing) { return jv_i(hs_audio_playing(HS_SND, a[0].i)); }
H(h_mus_playing) { return jv_i(hs_audio_playing(HS_MUS, a[0].i)); }
H(h_snd_stop_all) { hs_audio_stop_all(HS_SND); return jv_none(); }
H(h_mus_stop_all) { hs_audio_stop_all(HS_MUS); return jv_none(); }
/* setSoundVolume(id, v): that sound's player; setMusicVolume(v): every music */
H(h_snd_volume) { hs_audio_set_volume(HS_SND, a[0].i, a[1].f); return jv_none(); }
H(h_mus_volume) { hs_audio_set_volume(HS_MUS, -1, a[0].f); return jv_none(); }
H(h_duration) {
  snd_name(a[0].i);
  return jv_i(hs_audio_duration_ms(HS_SND, a[0].i));
}
/* getSoundStatus(id): the Java's player state -- 6 playing, 8 paused, 5
 * prepared (ready to play), 0 none */
H(h_snd_status) {
  const int id = a[0].i;
  if (!hs_audio_loaded(HS_SND, id))
    return jv_i(0);
  return jv_i(hs_audio_playing(HS_SND, id) ? 6 : hs_audio_paused(HS_SND, id) ? 8 : 5);
}
/* resetSound(id): the player back to its start (stopped) */
H(h_snd_reset) { hs_audio_stop(HS_SND, a[0].i); return jv_none(); }

/* GLMediaPlayer.loadMovie(name): on Android MyVideoView plays <name> (a full
 * path: .../hos/intro.vdo, an MP4) and the game's activity is closed and
 * started again after it. Here the frame loop plays it before the next frame
 * (hs_video.c). IsVedioFinished() answers 1 once it is over (or skipped). */
static char g_movie_last[256];
static u64 g_movie_tick;
static int g_movie_skipped, g_movie_done = 1;

/* the frame loop, after a movie was shown: its requests count from here */
void hs_java_movie_shown(void) {
  g_movie_tick = armGetSystemTick();
  g_movie_done = 1;
}

H(h_movie) {
  char *last = g_movie_last;
  const char *name = a[0].l ? jni_utf(a[0].l) : NULL;
  const u64 now = armGetSystemTick();
  const int again = name && !strcmp(name, last) && armTicksToNs(now - g_movie_tick) < 5000000000ull;
  g_movie_tick = now;
  if (again)
    return jv_none();
  snprintf(last, sizeof g_movie_last, "%s", name ? name : "");
  debugPrintf("[java] loadMovie(%s)%s\n", name ? name : "?", dcr_config()->intro_video ? "" : ": skipped");
  g_movie_done = 0;
  if (name && dcr_config()->intro_video)
    hs_video_request(name);
  else
    g_movie_skipped = 1;
  return jv_none();
}

H(h_movie_finished) { return jv_i(g_movie_done); }

/* A movie not played ([game] movies off) still closes and reopens the game's
 * activity on Android. The frame loop asks once per movie. */
int hs_java_take_skipped_movie(void) {
  const int s = g_movie_skipped;
  g_movie_skipped = 0;
  return s;
}

/* ------------------------------------------------------------ GLResLoader */
/* getResourceFull / Bytes / Length(name): the Java looks the file's base
 * name up as a drawable resource of the APK ("res_" + name); here: the file
 * in the data folder if it is there, else res/drawable/<name> in the APK. */
static uint8_t *res_read(const char *name, size_t *len) {
  *len = 0;
  if (!name)
    return NULL;
  while (name[0] == '.' && name[1] == '/') /* "./x", ".//x" */
    for (name += 2; *name == '/'; name++)
      ;
  const size_t root = strlen(HS_DATA_DIR);
  if (!strncmp(name, HS_DATA_DIR "/", root + 1))
    name += root + 1;
  while (*name == '/')
    name++;
  char want[DCR_PATH_MAX], real[DCR_PATH_MAX];
  snprintf(want, sizeof want, "%s/%s", HS_DATA_DIR, name);
  FILE *f = fopen(dcr_translate_path(want, real, sizeof real), "rb");
  if (f) {
    fseek(f, 0, SEEK_END);
    const long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t *d = n > 0 ? malloc((size_t)n) : NULL;
    if (d && fread(d, 1, (size_t)n, f) == (size_t)n) {
      fclose(f);
      *len = (size_t)n;
      return d;
    }
    free(d);
    fclose(f);
  }
  const char *base = strrchr(name, '/');
  base = base ? base + 1 : name;
  char entry[256];
  snprintf(entry, sizeof entry, "res/drawable/%s", base);
  return hs_apk_read(entry, len);
}

H(h_res_full) {
  const char *name = a[0].l ? jni_utf(a[0].l) : NULL;
  size_t n = 0;
  uint8_t *d = res_read(name, &n);
  debugPrintf("[java] getResourceFull(%s): %u bytes\n", name ? name : "?", (unsigned)n);
  if (!d)
    return jv_l(NULL);
  JObj *arr = jni_array('B', (jsize)n);
  if (arr)
    memcpy(arr->a.data, d, n);
  free(d);
  return jv_l(arr);
}

H(h_res_bytes) {
  const char *name = a[0].l ? jni_utf(a[0].l) : NULL;
  const int off = a[1].i, want = a[2].i;
  size_t n = 0;
  uint8_t *d = res_read(name, &n);
  if (!d || off < 0 || want < 0 || (size_t)off > n) {
    free(d);
    return jv_l(NULL);
  }
  const size_t k = (size_t)want < n - (size_t)off ? (size_t)want : n - (size_t)off;
  JObj *arr = jni_array('B', (jsize)k);
  if (arr)
    memcpy(arr->a.data, d + off, k);
  free(d);
  return jv_l(arr);
}

H(h_res_length) {
  const char *name = a[0].l ? jni_utf(a[0].l) : NULL;
  size_t n = 0;
  uint8_t *d = res_read(name, &n);
  free(d);
  debugPrintf("[java] getResourceLength(%s): %u\n", name ? name : "?", (unsigned)n);
  return jv_i(d ? (jint)n : -1);
}

#define GAME HS_CLS_GAME
#define MP HS_CLS_MEDIA
#define RES HS_CLS_RES

const JMethodDef jni_method_defs[] = {
    {GAME, "Exit", "()V", h_exit},
    {GAME, "Pause", NULL, jni_h_void},
    {GAME, "openBrowser", NULL, jni_h_void},
    {GAME, "OpenIGP", NULL, jni_h_void},
    {GAME, "detectPhoneLang", "()I", h_lang},
    {GAME, "unlockDemo", NULL, jni_h_void},
    {GAME, "getVersionMode", "()I", h_version_mode},
    {GAME, "getNumLaunch", "()I", h_num_launch},
    {GAME, "updateNumLaunch", NULL, h_update_launch},
    {GAME, "loadConfig", NULL, h_load_config},
    {GAME, "isCompleteDemo", "()Z", h_is_complete_demo},
    {GAME, "setStateCompleteDemo", "(Z)V", h_set_complete_demo},
    {GAME, "LaunchBilling", NULL, jni_h_void},
    {GAME, "IsDemo", "()I", jni_h_zero},
    {GAME, "IsDoubleOption", "()I", jni_h_zero},
    {GAME, "GetDoubleOptionText1", "()[B", h_empty_bytes},
    {GAME, "GetDoubleOptionText2", "()[B", h_empty_bytes},
    {GAME, "GetDoubleOptionText3", "()[B", h_empty_bytes},
    {GAME, "TrackingRegisterFirstRun", NULL, jni_h_void},
    {GAME, "updateModeGame", NULL, jni_h_void},
    {MP, "loadSound", NULL, h_snd_load},
    {MP, "loadMusic", NULL, h_mus_load},
    {MP, "unloadSound", NULL, h_snd_unload},
    {MP, "unloadMusic", NULL, h_mus_unload},
    {MP, "isSoundLoaded", NULL, h_snd_loaded},
    {MP, "playSound", NULL, h_snd_play},
    {MP, "playMusic", NULL, h_mus_play},
    {MP, "stopSound", NULL, h_snd_stop},
    {MP, "stopMusic", NULL, h_mus_stop},
    {MP, "pauseSound", NULL, h_snd_pause},
    {MP, "pauseMusic", NULL, h_mus_pause},
    {MP, "resumeSound", NULL, h_snd_resume},
    {MP, "resumeMusic", NULL, h_mus_resume},
    {MP, "isMediaPlaying", NULL, h_snd_playing},
    {MP, "isMusicPlaying", NULL, h_mus_playing},
    {MP, "stopAllSounds", NULL, h_snd_stop_all},
    {MP, "stopAllMusic", NULL, h_mus_stop_all},
    {MP, "setSoundVolume", NULL, h_snd_volume},
    {MP, "setMusicVolume", NULL, h_mus_volume},
    {MP, "getSoundDuration", NULL, h_duration},
    {MP, "getSoundStatus", NULL, h_snd_status},
    {MP, "resetSound", NULL, h_snd_reset},
    {MP, "updateSound", NULL, jni_h_void},
    {MP, "loadMovie", NULL, h_movie},
    {MP, "IsVedioFinished", "()I", h_movie_finished},
    {MP, "ResumeMovie", NULL, jni_h_void},
    {RES, "getResourceFull", "(Ljava/lang/String;)[B", h_res_full},
    {RES, "getResourceBytes", NULL, h_res_bytes},
    {RES, "getResourceLength", NULL, h_res_length},
    {NULL, NULL, NULL, NULL},
};

const JFieldDef jni_field_defs[] = {
    {NULL, NULL, NULL, 0, NULL},
};

const char *const jni_class_supers[][2] = {
    {NULL, NULL},
};

/* The game's own dex has no optional classes the library probes for. */
const char *const jni_missing_classes[] = {
    NULL,
};

void hs_java_init(void) {
  jni_init();
  debugPrintf("[java] JNI up\n");
}
