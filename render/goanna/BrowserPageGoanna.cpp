/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Jihad Browser &mdash; BrowserPageGoanna implementation. See BrowserPageGoanna.h.
 * Bridges the YAP BrowserPage command surface to GoannaRenderPage and emits the
 * server->adapter messages via IPageMessageSink.
 */
#include "BrowserPageGoanna.h"
extern bool gJihadViewportFollow;   // EngineHost.cpp: jihad.viewport.followOverflow (T-499)
#include "EngineCompat.h"
#include "EngineHost.h"
#include "DialogService.h"   // T-599: PostNotification (media-playing)
#include "nsIObserver.h"            // T-672: jihad-memory-script-stopped
#include "nsIObserverService.h"
#include "nsISupportsPrimitives.h"    // T-679: jihad-formfill-view, the question and its answer in one string
#include "nsStringGlue.h"              // T-679: the frozen string classes (this file links externally)
#include "nsServiceManagerUtils.h"
#include "mozIDOMWindow.h"
#include "GoannaRenderPage.h"
#include "BrowserOffscreenInfo.h"   // isis shmem header (from render/browserserver/Src)
#include "JihadFrameWindow.h"       // T-517: the frame window trailer (render/browserserver/Src)
#include "JihadFlashAudio.h"   // the plugin's sound streams raised as they open (T-657)
#include "JihadLogo.h"              // JIHAD_LOGO_B64 (app icon for about: pages)
#include "JihadRuntimePaths.h"      // the ONE runtime-state dir (T-057 / R8)
#include "JihadCrashGuard.h"        // do not reopen a page that just killed the daemon twice
#include "JihadCertStore.h"         // webOS platform certificate store (R5)
#include "JihadFrameLock.h"         // T-515: the express lane's frame lock
#include "JihadLogUri.h"           // T-686: an address as the log shows it (no query, fragment or user part)
#include "JihadLinkParts.h"         // T-712: the address a mailto:, tel: or sms: link's app is handed (CleanPersonalLink)

#include <cstdio>
#include <sys/time.h>   // gettimeofday (paint render timing)
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <cerrno>
#include <regex.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/stat.h>   // chmod (popup menu data file 0644), mkfifo (dialog reply pipe)
#include <fcntl.h>      // open() the dialog reply FIFO
#include <sys/statvfs.h> // room on /tmp before an on-request frame dump
#include <poll.h>       // wait for the card's answer with a deadline
#include <unistd.h>
#include <sys/syscall.h>
#include <pthread.h>    // Jihad audio-scenario poll thread
#include <signal.h>     // kill: the level subscriber's process group
#include <sys/wait.h>   // waitpid for the detached audio-route helper
#include <cerrno>
#include <cstring>
#include <algorithm>   // std::remove (live-page registry)
#include <vector>
#include <climits>              // LONG_MAX
#include <set>                  // T-515: the express lane's pages
#include <thread>
#include <condition_variable>
#include <chrono>
#include <dirent.h>             // T-515: the frame threads by name
#include <sys/resource.h>       // setpriority

#include "JihadGpuLog.h"   // T-512: JIHAD_GPU_LOG

namespace { }  // (UrlRule defined below in the jihad namespace)

namespace jihad {

class BrowserPageGoanna;
// Every page that is alive, oldest first. Its only job is to decide who owns the process-wide
// dialog sink when a page goes away (see the constructor and destructor).
static void jihadWatchScriptStops();   // T-672, defined with ShedNewestPage
static void jihadWatchFormFillView();  // T-679's limit, defined with VisibleDocRect
static void jihadWatchLoginOffers();   // T-680, defined beside it
static void jihadWatchHandoffs();      // 2026-11-28, defined beside it
void jihadScratchSweepOnce();           // T-689, defined beside saveImage
// T-680: the name of the card's offer to save a login on both frozen messages that carry it: msgActionData's dataType
// to the card, popupMenuSelect's identifier back (components/jihadLogins.js, LoginOffer: the wire's whole shape).
static const char kLoginOfferName[] = "jihad-login-offer";
static std::vector<BrowserPageGoanna*>& jihadLivePages() {
  static std::vector<BrowserPageGoanna*> pages;
  return pages;
}

// How long after the last adapter scroll/zoom update an engine-driven repaint is held back. Long
// enough to cover the gaps between setScrollPosition messages during a fling, short enough that a
// page which updates itself while the user rests a finger still refreshes promptly.
// The scroll-settle gate constant is gone with the gate (see maybePaint). mLastScrollMs
// remains the "a pan is in flight" signal for echo suppression and fling-mode painting.

// A compiled URL redirect rule (POSIX regex &mdash; exception-free, unlike std::regex,
// which matters under -fno-exceptions).
struct BrowserPageGoanna::UrlRule {
  regex_t re;
  std::string userData;
  bool redirect;
};

// ── Jihad/webOS media audio routing ──────────────────────────────────────────────────────────
// webOS's audiod never routes OUR stream to the built-in speaker (it only manages registered media
// apps), and it will not scale our volume either — its media volume lives in pulse and only bites a
// stream it classified as media, which the forced route below deliberately is not. So the daemon
// drives the WM8994 mixer directly: while engine media plays it sets the speaker output level
// (numid 74/86) from the system media volume and closes the DAC1->speaker switches; at rest it
// mutes the speaker amp (numid 87) so the NEXT playback is silent until the level is set, which is
// what kills the max-volume burst. libcubeb (linked into this daemon) counts PLAYING output streams
// in jihad_pulse_active_streams(); a background thread polls it and runs the scripts on the 0<->N
// transition. The scripts live in the daemon's state dir and are (re)written from the constants
// below on every startup — edit them HERE, not on the device (a restart overwrites device edits).
// All best-effort: absent symbol / no state dir / exec failure => silent no-op. Because the amp is
// shared with system sounds, audio-off only mutes it and audiod turns it back on for its own
// scenarios (notifications/calls). See context/impl/impl-audio-backend.md. UNVERIFIED gaps: the
// system volume OSD does not track these direct mixer writes, and video-controls taps are the
// separate offscreen hit-test residual.
// jihad_pulse_active_streams: EngineCompat.h (optional engine export).

// application.name (not media.role): keeps our cubeb stream OFF the pmedia media-policy sink and on
// pcm_output (the real DAC), which is what the forced speaker mixer actually drives. media.role
// would send it to a null policy sink the mixer route never reaches.
static const char* const kJihadPulseProps = "application.name=Jihad Browser\n";

static const char* const kJihadAudioOnScript =
  "#!/bin/sh\n"
  "# Written by the daemon (BrowserPageGoanna.cpp). Runs when engine media starts. Sets the WM8994\n"
  "# speaker output level from the system media volume, then routes DAC1 -> speaker.\n"
  "A=\"/usr/bin/amixer -c 0\"; L=\"/usr/bin/luna-send -n 1\"\n"
  "V=$($L palm://com.palm.audio/media/getVolume '{}' 2>/dev/null | sed -n 's/.*\"volume\":\\([0-9]\\{1,3\\}\\).*/\\1/p')\n"
  "[ -z \"$V\" ] && V=50\n"
  "lvl=$((V*63/100))\n"
  "$A cset numid=74 $lvl >/dev/null 2>&1\n"   // Output Volume  (0-63)
  "$A cset numid=86 $lvl >/dev/null 2>&1\n"   // Speaker Volume (0-63)
  "$A cset numid=191 on >/dev/null 2>&1\n"    // SPKL DAC1 Switch
  "$A cset numid=186 on >/dev/null 2>&1\n"    // SPKR DAC1 Switch
  "$A cset numid=237 on >/dev/null 2>&1\n"    // SPKL Boost SPKL Switch
  "$A cset numid=235 on >/dev/null 2>&1\n"    // SPKR Boost SPKR Switch
  "$A cset numid=87  on >/dev/null 2>&1\n"    // Speaker Switch
  "exit 0\n";

static const char* const kJihadAudioOffScript =
  "#!/bin/sh\n"
  "# Written by the daemon. Runs at startup and when engine media stops. Mutes the speaker amp so\n"
  "# the next playback stays silent until audio-on.sh sets the level (kills the max-volume burst).\n"
  "# audiod re-enables the amp for its own scenarios, so system sounds are unaffected.\n"
  "/usr/bin/amixer -c 0 cset numid=87 off >/dev/null 2>&1\n"
  "exit 0\n";

// Runs repeatedly WHILE media plays. audiod moves a pulse volume that our forced pcm_output->speaker
// route bypasses, so the level would otherwise freeze at its playback-start value; mirror the live
// system media volume onto the speaker output level (numid 74/86) so volume-button presses track.
// The amp too (T-614): the three variants' daemons share it, and one whose card closed mutes it when its
// plugin exits, seconds later, while another variant plays (2026-11-13: amp off under a running Flash tone).
static const char* const kJihadAudioVolScript =
  "#!/bin/sh\n"
  "A=\"/usr/bin/amixer -c 0\"; L=\"/usr/bin/luna-send -n 1\"\n"
  "$A cset numid=87 on >/dev/null 2>&1\n"
  "V=$($L palm://com.palm.audio/media/getVolume '{}' 2>/dev/null | sed -n 's/.*\"volume\":\\([0-9]*\\).*/\\1/p')\n"
  "[ -z \"$V\" ] && exit 0\n"
  "lvl=$((V*63/100))\n"
  "$A cset numid=74 $lvl >/dev/null 2>&1\n"
  "$A cset numid=86 $lvl >/dev/null 2>&1\n"
  "exit 0\n";

// T-614: webOS's audio policy opens a stream from a process it does not know at 0 % (-inf dB), and the plugin runs as
// ld-2.23.so: Flash's stream sat on pcm_output at 0 % with the amp and the route on, silent (the owner, 2026-11-13,
// heard the tone once its stream was raised by hand). The engine's own streams are named "Jihad Browser"
// (pulse.props) and keep their volume; the plugin's, through ALSA's pulse plugin, are "ALSA plug-in [ld-2.23.so]".
// Run once a second while a plugin has a pulse stream: each sound a movie opens can be a new stream at 0 %.
static const char* const kJihadFlashVolScript =
  "#!/bin/sh\n"
  "# Written by the daemon. Raises the plugin's pulse streams from the audio policy's 0 % to 100 % (the speaker level\n"
  "# itself follows the media volume through audio-on.sh / audio-vol.sh).\n"
  "/usr/bin/pactl list 2>/dev/null | awk '/^[^ \\t]/ {i=\"\"} /^Sink Input #/ {i=substr($3,2)}\n"
  "  i != \"\" && /application.name = \"ALSA plug-in \\[ld-2.23.so\\]\"/ {print i}' | sort -u | while read i; do\n"
  "  /usr/bin/pactl set-sink-input-volume \"$i\" 65536 >/dev/null 2>&1\n"
  "done\n"
  "exit 0\n";

// The level followed while a sound plays, by the audio service's own events (2026-11-17, cavekit-flash.md R3).
// audio-vol.sh was run every 400 ms for that: a luna-send and three amixers each time (70 ms of CPU apiece: amixer
// reads ALSA's whole configuration), with flash-vol.sh's `pactl list` every second 23-26 new processes a second and
// some 60 % of a core while a game played, taken from a player that was at 50 % of one and drew 7 frames a second
// where the stock browser drew 22 (Achievement Unlocked; docs/rounds/t576-games-2026-11-16). One subscriber
// instead: com.palm.audio/media/status says the volume once and at each change, and the level is set then.
// The daemon's audio thread holds it: started in a process group of its own when a sound starts, the group ended
// when the sound stops, started again if it has gone while a sound plays (jihadTrackStart/Stop below; a pid file and
// a `stop` run as a second script raced with the start, the review of 2026-11-17). $1 is the daemon's pid.
static const char* const kJihadAudioTrackScript =
  "#!/bin/sh\n"
  "A=\"/usr/bin/amixer -c 0\"\n"
  // A daemon that is killed stops nothing itself, and the subscriber would wait on the bus for ever (2026-11-17: one left
  // by every daemon a test round restarted, dozens on the bus, the device's sessions dropping). The script leads its own
  // process group: a watcher ends the whole group within two seconds of the daemon's going.
  "( while [ -d \"/proc/$1\" ]; do sleep 2; done; kill 0 ) &\n"
  "/usr/bin/luna-send -i palm://com.palm.audio/media/status '{\"subscribe\":true}' 2>/dev/null | while read l; do\n"
  "  [ -d \"/proc/$1\" ] || break\n"       // the daemon that started it is gone: no level is its to set
  "  V=$(echo \"$l\" | sed -n 's/.*\"volume\":\\([0-9]*\\).*/\\1/p'); [ -z \"$V\" ] && continue\n"
  "  lvl=$((V*63/100))\n"
  "  $A cset numid=87 on >/dev/null 2>&1; $A cset numid=74 $lvl >/dev/null 2>&1; $A cset numid=86 $lvl >/dev/null 2>&1\n"
  "done\n"
  "exit 0\n";

// The amp alone, every second while a sound plays (T-614: another variant's daemon may mute it): one amixer.
static const char* const kJihadAudioAmpScript =
  "#!/bin/sh\n"
  "/usr/bin/amixer -c 0 cset numid=87 on >/dev/null 2>&1\n"
  "exit 0\n";

static void jihadWriteFile(const std::string& path, const char* content, mode_t mode) {
  if (path.empty()) { return; }
  FILE* f = fopen(path.c_str(), "w");
  if (!f) { return; }
  fwrite(content, 1, strlen(content), f);
  fclose(f);
  chmod(path.c_str(), mode);
}

// The scripts' environment: an inherited (bundled glibc-2.23) LD_LIBRARY_PATH segfaults /bin/sh and the device's
// luna-send and amixer, so exec gets a minimal device PATH and nothing else. execve with the argument list built
// here: execle with a null argument before the list's own null took that null for the list's end and the next
// one for the environment (2026-11-17, a day: the scripts ran on the shell's default PATH).
static void jihadExecScript(const char* script, const char* arg) {
  char* const env[] = { (char*)"PATH=/usr/bin:/bin:/usr/sbin:/sbin", nullptr };
  char* const argv[] = { (char*)"sh", (char*)script, (char*)arg, nullptr };
  // Nothing of the daemon's goes with it but the three standard streams (T-696, 2026-12-06, hw5): the level's
  // subscriber lives as long as a page's sound plays and held, among every descriptor open at its fork, the write end
  // of the pipe inside the vendor's OMX video decoder. That library ends its message thread by closing the pipe and
  // joining the thread; with a copy of the write end alive in the script the thread never saw the end, and
  // OMX_FreeHandle stood 9 to 13 s (until the script was replaced) whenever a video's decoder was closed while its
  // sound played on: a card behind another, a failure in mid-stream; half a second at a clip's end. Plain closes:
  // only async-signal-safe calls between fork and exec.
  for (int fd = 3; fd < 1024; ++fd) close(fd);
  execve("/bin/sh", argv, env);
  _exit(127);
}

static void jihadRunAudioScript(const char* script, const char* arg = nullptr) {
  // fork twice so the grandchild (the script) is reparented to init: no zombie to reap, and we
  // never waitpid(-1) which would steal plugin-container's exit. Only async-signal-safe calls
  // between fork and exec.
  pid_t pid = fork();
  if (pid == 0) {
    if (fork() == 0) jihadExecScript(script, arg);
    _exit(0);
  } else if (pid > 0) {
    waitpid(pid, nullptr, 0);   // reap only our short-lived intermediate child
  }
}

// The level's subscriber (audio-track.sh): our own child, the leader of a process group, so the script, its
// luna-send and the amixer it may be running end together and in order. Only the audio thread calls these.
static pid_t gJihadTrackPid = 0;
// reaped here if it has ended; should something else in the process have reaped it (no child of that pid: -1), the
// pid's own existence answers
static bool jihadTrackAlive() {
  const pid_t r = waitpid(gJihadTrackPid, nullptr, WNOHANG);
  if (r == gJihadTrackPid) return false;
  return r == 0;   // an error (no such child) is a tracker gone: the pid may by now be another process's
}
static void jihadTrackStop() {
  if (gJihadTrackPid <= 0) return;
  kill(-gJihadTrackPid, SIGTERM);
  for (int i = 0; i < 10 && jihadTrackAlive(); ++i) usleep(20 * 1000);   // not gone at once: a moment, then for certain
  if (jihadTrackAlive()) { kill(-gJihadTrackPid, SIGKILL); waitpid(gJihadTrackPid, nullptr, 0); }
  gJihadTrackPid = 0;
}
static void jihadTrackStart(const char* script) {
  jihadTrackStop();
  char me[16]; snprintf(me, sizeof me, "%d", (int)getpid());
  const pid_t pid = fork();
  if (pid == 0) { setsid(); jihadExecScript(script, me); }
  if (pid > 0) { setpgid(pid, pid); gJihadTrackPid = pid; }
}
// gone by itself (the audio service or the bus restarted): true once, and the pid forgotten
static bool jihadTrackGone() {
  if (gJihadTrackPid <= 0) return false;
  if (jihadTrackAlive()) return false;
  kill(-gJihadTrackPid, SIGTERM);   // what it left behind
  gJihadTrackPid = 0;
  return true;
}

// T-599 (cavekit-gre-widgets.md R1, from Atlas 0.9.6): whether a page's media plays, as the poll below sees it
// (the pulse streams running), for the card — which holds the display's timeout off while it does. Written by the
// poll thread, read and told from the main thread's tick (emitLoadAndLocation), once per change.
static volatile int gJihadMediaPlaying = -1;   // -1 unknown, 0 silent, 1 playing

// T-614: Flash's sound is not engine media. The plugin process (plugin-container, our child) plays through ALSA's
// pulse plugin, which it loads only when the movie opens a sound (its startup probe loads libasound alone), so a
// child plugin-container mapping libasound_module_pcm_pulse is a Flash movie with sound. Without counting it, the
// speaker amp stayed muted at rest (audio-off.sh) and every Flash game was silent (the owner, 2026-11-11; Flash
// audio was heard on 2026-08-10, before this routing landed on 08-15).
// T-657: the plugin processes alive, with or without a sound open: the speaker amp is held on for them, so a
// movie's first short sound does not fall into the second the scan and audio-on.sh take.
static int gJihadPluginsAlive = 0;
static int jihadFlashAudioStreams() {
  int n = 0, alive = 0;
  const pid_t me = getpid();
  DIR* d = opendir("/proc");
  if (!d) { gJihadPluginsAlive = 0; return 0; }
  while (struct dirent* e = readdir(d)) {
    if (e->d_name[0] < '1' || e->d_name[0] > '9') continue;
    char path[64], buf[256];
    snprintf(path, sizeof path, "/proc/%s/stat", e->d_name);
    FILE* f = fopen(path, "r");
    if (!f) continue;
    size_t len = fread(buf, 1, sizeof buf - 1, f); fclose(f); buf[len] = 0;
    const char* rp = strrchr(buf, ')');                 // "pid (comm) state ppid ..."
    int ppid = 0; char st = 0;
    if (!rp || sscanf(rp + 1, " %c %d", &st, &ppid) != 2 || ppid != me) continue;
    // our child launched through the bundled loader: its comm is ld-2.23.so, so the command line names it
    // (the loader's path and its --library-path come first: the name sits ~300 bytes in)
    char cl[2048];
    snprintf(path, sizeof path, "/proc/%s/cmdline", e->d_name);
    if (FILE* c = fopen(path, "r")) {
      size_t cn = fread(cl, 1, sizeof cl - 1, c); fclose(c); cl[cn] = 0;
      for (size_t i = 0; i < cn; i++) if (!cl[i]) cl[i] = ' ';
    } else continue;
    if (!strstr(cl, "plugin-container")) continue;
    ++alive;
    snprintf(path, sizeof path, "/proc/%s/maps", e->d_name);
    if (FILE* m = fopen(path, "r")) {
      char line[512];
      while (fgets(line, sizeof line, m)) {
        if (strstr(line, "libasound_module_pcm_pulse")) { ++n; break; }
      }
      fclose(m);
    }
  }
  closedir(d);
  gJihadPluginsAlive = alive;
  return n;
}

static void* jihadAudioPollThread(void*) {
  const std::string& sd = jihad::RuntimeStateDir();
  if (sd.empty()) { return nullptr; }
  const std::string onp = sd + "/audio-on.sh";
  const std::string offp = sd + "/audio-off.sh";
  const std::string volp = sd + "/audio-vol.sh";
  const std::string flashp = sd + "/flash-vol.sh";
  const std::string trackp = sd + "/audio-track.sh";
  const std::string ampp = sd + "/audio-amp.sh";
  int prev = 0, prevN = 0, tick = 0, flash = 0, scan = 0;
  for (;;) {
    usleep(200 * 1000);
    if (!jihad_pulse_active_streams) { continue; }
    if ((scan++ % 5) == 0) {   // once a second: a /proc scan, and the plugin's streams raised while it has any
      flash = jihadFlashAudioStreams();
      if (flash > 0 && !jihad::FlashAudioWatching()) jihadRunAudioScript(flashp.c_str());   // the watch raises them as they open
    }
    int n = jihad_pulse_active_streams() + flash;
    gJihadMediaPlaying = n > 0 ? 1 : 0;
    // the amp and the level also while a plugin lives without a sound open (T-657); "playing" above stays the streams'
    // A silent plugin holds the amp by the one audio-on.sh of its start: nothing is run again until a sound
    // plays (no script every 400 ms on every page with a movie, no route asserted over and over while silent);
    // the level is read anew the moment a sound starts, then tracked as before.
    const int amp = n + gJihadPluginsAlive;
    if (amp > 0 && prev == 0) { jihadRunAudioScript(onp.c_str()); tick = 0; }
    else if (amp == 0 && prev > 0) { jihadRunAudioScript(offp.c_str()); }
    else if (n > 0 && prevN == 0) { jihadRunAudioScript(volp.c_str()); tick = 0; }
    else if (n > 0 && (++tick % 5) == 0) { jihadRunAudioScript(ampp.c_str()); }  // the amp held, every second: one process
    // the level follows the volume by the audio service's events while a sound plays (audio-track.sh), not by a poll;
    // a subscriber that has gone while the sound plays is started again (its first line sets the level anew)
    if (n > 0 && (prevN == 0 || jihadTrackGone())) jihadTrackStart(trackp.c_str());
    else if (n == 0 && prevN > 0) jihadTrackStop();
    prev = amp; prevN = n;
  }
  return nullptr;
}

static void jihadStartAudioPoll() {
  static bool started = false;
  if (started) { return; }
  started = true;
  const std::string& sd = jihad::RuntimeStateDir();
  if (sd.empty()) { return; }   // desktop / no state dir: inert
  // Export the resolved dir so libcubeb (same process, but it cannot call RuntimeStateDir) finds
  // pulse.props via getenv; setenv(,,0) leaves an explicit harness override in place. Provision all
  // three files and mute the amp SYNCHRONOUSLY here, in the page constructor, so pulse.props exists
  // before cubeb opens any stream and the resting state is muted before the first playback — only
  // then hand the steady-state polling to a background thread.
  setenv("JIHAD_STATE_DIR", sd.c_str(), 0);
  jihadWriteFile(sd + "/pulse.props", kJihadPulseProps, 0644);
  jihadWriteFile(sd + "/audio-on.sh", kJihadAudioOnScript, 0755);
  jihadWriteFile(sd + "/audio-vol.sh", kJihadAudioVolScript, 0755);
  jihadWriteFile(sd + "/flash-vol.sh", kJihadFlashVolScript, 0755);
  jihadWriteFile(sd + "/audio-track.sh", kJihadAudioTrackScript, 0755);
  jihadWriteFile(sd + "/audio-amp.sh", kJihadAudioAmpScript, 0755);
  const std::string offp = sd + "/audio-off.sh";
  jihadWriteFile(offp, kJihadAudioOffScript, 0755);
  jihadRunAudioScript(offp.c_str());
  pthread_t t;
  if (pthread_create(&t, nullptr, jihadAudioPollThread, nullptr) == 0) { pthread_detach(t); }
  jihad::StartFlashAudioWatch();   // T-657: a new plugin stream raised as it opens, not a second later
}

// T-515: the express lane's pages (under the frame lock) and its thread (defined further down)
static std::set<BrowserPageGoanna*>* gXPages = nullptr;
static std::thread* gXThread = nullptr;   // under the frame lock
static void jihadExpressThread();
namespace { void jihadExpressKick(); }   // below (T-584: the engine wakes the express thread with it)

// T-580 (cavekit-flash.md R10): the plugin's CPU boost while every card of this daemon is in the background is given
// back (engine patch 0119), and taken again when one comes to the front
extern "C" void jihad_plugin_boost_background(int aBackground) __attribute__((weak));
static int gJihadPagesLive = 0, gJihadPagesFrozen = 0;
static void jihadBoostFollowCards() {
  if (jihad_plugin_boost_background) jihad_plugin_boost_background(gJihadPagesLive > 0 && gJihadPagesFrozen >= gJihadPagesLive ? 1 : 0);
}

BrowserPageGoanna::BrowserPageGoanna(EngineHost& host, IPageMessageSink& sink)
  : mHost(host), mSink(sink), mPage(nullptr),
    mKey1(0), mKey2(0), mBufSize(0), mActiveKey(0),
    mLoadWasDone(false), mNeedsPaint(false),
    mLastContentW(-1), mLastContentH(-1),
    mLastScrollX(-1), mLastScrollY(-1), mZoom(1.0),
    mAdapterScrollX(0), mAdapterScrollY(0), mFrozen(false), mHadContent(false), mBlankSinceMs(0), mBlankRetryAtMs(0), mGeometryDirty(false), mGeometryTries(0),
    mNavGen(0), mLastScrollMs(0) {
  gJihadPagesLive++; jihadBoostFollowCards();   // T-580: a new card is in front
  for (int i = 0; i < 3; ++i) { mShmBuf[i] = nullptr; mShmId[i] = -1; }
  jihadStartAudioPoll();   // Jihad: hold the audiod media scenario + speaker route during playback

  mTouchSeqActive = false; mTouchSeqConsumed = false;
  mTouchAnchorX = 0; mTouchAnchorY = 0;
  mTouchSeqStartMs = 0; mTouchSuppressUntilMs = 0;
  mInFlight[0] = mInFlight[1] = false; mPaintMs[0] = mPaintMs[1] = 0;
  mLastBackspaceMs = 0; mBackspaceRun = 0;
  mLoadStartMs = 0;
  mLastProgress = 0;
  mWatchdogDismissed = false;
  mDirtyPending = false; mLastDirtyPaintMs = 0; mPaceDeadlineMs = 0; mLastPluginFrameSeq = 0;
  mLastRequestedSeq = 0; mPluginReqMs = 0; mPluginReqTicks = 0; mPluginReqOutstanding = false;
  // Engine dialogs are process-wide (one prompter service), so the LAST page created owns
  // them — the same single-page-embedding assumption DebugRunChromeJs already makes. Without
  // this nothing implements DialogSink and every dialog silently takes its default.
  jihadLivePages().push_back(this);
  EngineHost::SetShedPageHook(&BrowserPageGoanna::ShedNewestPage);   // cavekit-device-headroom.md R1
  EngineHost::SetAllBehindHook([]() -> bool { return gJihadPagesLive > 0 && gJihadPagesFrozen >= gJihadPagesLive; });
  SetDialogSink(this);
  // the engine's word that it stopped a page's script for the memory guard (engine patch 0124): that page is marked
  jihadWatchScriptStops();
  jihadWatchFormFillView();
  jihadWatchLoginOffers();   // T-680: the logins component's word for a page's card
  jihadWatchHandoffs();      // the content policy's question for a mailto:, tel:, ... navigation
  jihadScratchSweepOnce();   // T-689: a wallpaper's scratch file a card never ended (ten minutes old or more)
  // a dialog asked for a window opens in the card of the page that window belongs to (DialogService.cpp)
  SetDialogSinkResolver([](const void* key) -> DialogSink* {
    if (!key) return nullptr;
    for (BrowserPageGoanna* p : jihadLivePages())
      if (p->mPage && p->mPage->DocShellKey() == key) return p;
    return nullptr;
  });
  if (jihadExpressOn()) {   // T-515
    FrameLockGuard g;
    if (!gXPages) {
      gXPages = new std::set<BrowserPageGoanna*>();
      gXThread = new std::thread(jihadExpressThread);
      // T-584: the plugin lane's frames from this thread too, while the main thread is away (laneOffMainStep)
      static const int sOffMs = getenv("JIHAD_PLUGIN_LANE_OFFMAIN_MS") ? atoi(getenv("JIHAD_PLUGIN_LANE_OFFMAIN_MS")) : 15;   // 0: off
      if (sOffMs > 0 && jihad_plugin_offmain_arm) {
        jihad_plugin_offmain_arm(jihadExpressKick);
        fprintf(stderr, "[jihad-bs] plugin lane: its frames off the main thread after %d ms of waiting\n", sOffMs);
      }
      JIHAD_GPU_LOG("[jihad-gpu] express lane on: frames while the main thread is busy (after %s ms)\n",
              getenv("JIHAD_GPU_EXPRESS_MS") ? getenv("JIHAD_GPU_EXPRESS_MS") : "45");
    }
    gXPages->insert(this);
  }
  // Session certificates a previous daemon died holding are removed here, before
  // this page can install any of its own. It is idempotent and runs on the first
  // page ONLY, which is the earliest point this file owns; a daemon that never
  // creates a page also never installs a certificate, so nothing is missed.
  jihad::certstore::InitAndSweepStale();
}

// Deferred editing keys (run in pump(), not the keyDown YAP callback — Codex F-219). Enter may
// submit a form and navigate; Tab in an <input> focuses another field (fires focus/blur JS). Both
// must run in the page-lifetime-protected pump loop. (Tab in a <textarea> just inserts a tab, but
// HandleTab decides that, so all Tabs defer for uniformity.)
enum { PEA_NONE = 0, PEA_TAB = 1, PEA_TAB_BACK = 2, PEA_ENTER = 3 };

// Minimum gap between two damage-driven repaints.
//
// 8 ms, deliberately BELOW the tick period rather than at the target frame time. A floor of
// 33 ms looks like "cap at 30 fps" but a paint can only happen on a tick, and the tick runs at
// ~26 ms under load — so a 33 ms floor pushed every second frame to the following tick and
// produced a 26/52 ms beat: 22 fps average made of alternating fast and slow frames, which is
// exactly what uneven motion looks like. Measured before: gap min 34 avg 45 max 78.
// Keeping the floor under the tick lets every tick that has damage deliver, so the pacing is
// set by the damage rate and the tick, not by a beat between two similar periods. The real
// throttles remain: the in-flight buffer guard, and the cost of the frame itself.
static const int kJihadDirtyPaintMinMs = 8;

// Frame PACING for plugin-driven animation, on a fixed grid rather than a floor.
//
// The floor above is right for ordinary page damage, where a repaint should go out as soon as
// it can, but it is wrong for a plugin, which produces a CONTINUOUS stream of frames. Damage
// from an out-of-process plugin arrives whenever its IPC lands, which bears no relation to our
// 16 ms tick, so "paint on any tick that has damage" delivers frames at essentially random
// instants. Device-measured 2026-08-10 on a 30 fps SWF, and this is the whole diagnosis: the
// gap histogram was FLAT across every bucket from under 16 ms to 55 ms (<16=19 16-23=20
// 24-31=10 32-39=24 40-55=6) at a healthy 35-42 fps average. The compositor then held each
// frame for anywhere between half a refresh and three, which is what a viewer reads as stutter
// even though no frame was ever dropped and the average was ABOVE the content's own rate.
//
// A DEADLINE, not a floor. The distinction is the reason the earlier attempt failed: a floor
// measured from the last actual publish accumulates every late paint into the next interval, so
// it drifts and beats against the tick (the 2026-08 note above records a 26/52 ms alternation
// from exactly that). A deadline advances on its own fixed grid, so a late frame is followed by
// an early one and the spacing averages the target instead of walking away from it.
//
// 33 ms because it is two refreshes of a 60 Hz compositor and because Flash content is
// essentially all 12-30 fps; snapping to it means every frame is held the SAME number of
// refreshes. That trades a few fps of average for even spacing, which is the trade the eye
// wants. $JIHAD_PLUGIN_FRAME_MS overrides it (0 disables the pacer entirely and restores the
// old free-running behaviour) so the period can be A/B'd on the device without a rebuild.
// How long damage may sit unpainted on a plugin page before it is published regardless of the
// plugin. 250 ms is a quarter second of latency for a caret or an image decode in the worst
// case, and it is ~8 plugin periods, so it cannot fire while anything is animating.
static const int kJihadDirtyStaleMs = 250;

static int jihadPluginFramePeriodMs() {
  static int s_ms = -1;
  if (s_ms < 0) {
    const char* e = getenv("JIHAD_PLUGIN_FRAME_MS");
    s_ms = (e && *e) ? atoi(e) : 33;
    if (s_ms < 0) s_ms = 0;
  }
  return s_ms;
}

static uint32_t gJihadPaintWanted = 0;
static uint32_t gJihadPaintDeferInFlight = 0;
static uint32_t gJihadPaintDone = 0;
static uint32_t gJihadPaintPartial = 0;
// Why a frame took the FULL path instead of a partial one (reported next to partial=):
// nodmg = no damage box, force = a forced full repaint, slot = no valid buffer for this key,
// geom = the buffer's size/zoom/strip/scroll differ, small = the box was neither worth a
// partial nor eligible for band-only.
static uint32_t gJihadPartialMiss[5] = {0, 0, 0, 0, 0};
static uint32_t gJihadTicks = 0;
static uint32_t gJihadDirtyTrue = 0;

// Frame PACING, not frame rate. An average hides the thing a viewer actually notices: a run
// of 30 ms frames with an occasional 200 ms stall reads as stutter even though it averages
// well. This keeps the spread between consecutive delivered frames.
static int64_t  gJihadPrevFrameMs = 0;
static uint32_t gJihadGapMin = 0, gJihadGapMax = 0, gJihadGapN = 0;
static uint64_t gJihadGapSum = 0;

// Frame-gap HISTOGRAM, because min/avg/max cannot show the failure this is looking for.
// A publisher free-running near the content's own rate delivers a BEAT: most frames one tick
// apart and a few two ticks apart. That reads as stutter to a viewer while producing a healthy
// average and an unremarkable max, so the summary statistics all look fine. A bimodal bucket
// count is the signature, and it is the only cheap way to tell "evenly late" from "unevenly
// on time". Buckets are centred on the 33 ms a 30 fps plugin wants: everything in one bucket
// is smooth, weight split across two non-adjacent buckets is judder.
enum { kGapBuckets = 6 };
static uint32_t gJihadGapHist[kGapBuckets] = {0};
static const char* const kGapLabels[kGapBuckets] =
  { "<16", "16-23", "24-31", "32-39", "40-55", "56+" };
static void JihadRecordFrameGap(int64_t aNowMs)
{
  if (gJihadPrevFrameMs) {
    uint32_t gap = (uint32_t)(aNowMs - gJihadPrevFrameMs);
    if (!gJihadGapN || gap < gJihadGapMin) gJihadGapMin = gap;
    if (gap > gJihadGapMax) gJihadGapMax = gap;
    gJihadGapSum += gap;
    gJihadGapN++;
    gJihadGapHist[gap < 16 ? 0 : gap < 24 ? 1 : gap < 32 ? 2
                : gap < 40 ? 3 : gap < 56 ? 4 : 5]++;
  }
  gJihadPrevFrameMs = aNowMs;
}

// Monotonic-enough wall clock in ms.
//
// int64_t, NOT long. `long` is 32 BITS on this ARM target, and tv_sec*1000 for any date after
// 1970+49.7 days overflows it — right now the old version returned -379298136. Differences
// between two wrapped stamps still come out right, which is why this went unnoticed, but a
// comparison against a literal 0 sentinel does not: `now - 0 >= 150` is FALSE for the whole
// ~25-day window in which the wrapped value is negative, and TRUE for the next. That silently
// disabled the dirty-driven repaint path — every plugin frame and every JS animation — on a
// calendar cycle, which is about the least debuggable failure shape available. Measured:
// Flash drawing at 30fps while the card repainted 5 times in 25 seconds.
static int64_t jihadNowMs() {
  struct timeval tv; gettimeofday(&tv, NULL);
  return (int64_t)tv.tv_sec * 1000 + tv.tv_usec / 1000;
}
// The clock of the stamps the daemon's tick reads (JihadBrowserServer.cpp's core hold: the last pen down on a movie,
// the last input of a card): its own, CLOCK_MONOTONIC. They were taken with jihadNowMs() until 2026-12-06, the wall
// clock against the tick's monotonic one: "now less the stamp" was minus 1.8e12 ms, under any bound, and core 1 was
// held from a movie's first touch for as long as it stood in front (the review of probe80's change, F-1).
static int64_t jihadMonoMs() {
  struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
  return (int64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

// T-637 (JIHAD_GPU_DRAG565=1, the GPU path only): while the card is dragged, the engine composes a frame into an
// RGB565 target and reads it in that format (CompositorOGL.cpp: about half the draw and well under half the read
// of 8888 on the Adreno 220), widened to the adapter's 32-bit rows before they reach the slot. This side says when:
// every position the card sends is a move (the YAP reader thread's expressWant, the main thread's setScrollPosition
// and setZoomAndScroll), and JIHAD_GPU_DRAG565_HOLD_MS (250) without one is the rest. At the rest, when the engine
// has read 565 rows since this page's slots were last cleared of them, every slot is painted whole again (maybePaint):
// the rows a pan keeps from frame to frame would carry the 565 ones on otherwise, and the frame at rest is never 565.
// Declared here, not in EngineCompat.h: optional, and an engine without them leaves the lever off.
extern "C" {
void jihad_gpu_drag565(int aOn) __attribute__((weak));
uint32_t jihad_gpu_drag565_frames() __attribute__((weak));
}
static std::atomic<uint32_t> gDrag565LastMs{0};   // the last move (the clock's low 32 bits: differences only)
static std::atomic<int> gDrag565Active{0};
static bool jihadDrag565On() {
  static const bool sOn = getenv("JIHAD_GPU_DRAG565") && atoi(getenv("JIHAD_GPU_DRAG565")) != 0 &&
                          getenv("JIHAD_GPU_COMPOSITOR") != nullptr && jihad_gpu_drag565 && jihad_gpu_drag565_frames;
  return sOn;
}
static void jihadDrag565Move() {   // any thread
  if (!jihadDrag565On()) return;
  gDrag565LastMs.store((uint32_t)jihadNowMs());
  gDrag565Active.store(1);
  jihad_gpu_drag565(1);
}

// T-515, the express lane: frames composed and published by a thread of their own while the main
// thread is busy in the engine (JihadFrameLock.h says why). JIHAD_GPU_EXPRESS=1 with the GPU path
// (JIHAD_GPU_COMPOSITOR); JIHAD_GPU_EXPRESS_MS (default 45) is how long the card waits for the main
// lane's frame before the express lane makes one.
// T-515 device rounds (JIHAD_GPU_TIMELINE=1): one line per published frame, either lane, and per
// long engine call of the main thread, on one clock ("[jihad-tl] t=<ms>"), to see where gaps come from
bool jihadTimelineOn() {
  static const bool sOn = getenv("JIHAD_GPU_TIMELINE") != nullptr;
  return sOn;
}

// T-505 (the owner's "prove the cause first", 2026-10-26), device rounds only: JIHAD_GPU_NO_PUBLISH=1 makes and reads
// every GPU frame as usual but never hands one to the card (no msgPainted, the slot not out with it), so the
// daemon's GPU work runs with the card drawing nothing new: what the read waits for without LunaSysMgr's redraws
bool jihadNoPublish() {
  static const bool sOn = getenv("JIHAD_GPU_NO_PUBLISH") != nullptr;
  static bool sSaid = false;
  if (sOn && !sSaid) { sSaid = true; fprintf(stderr, "[jihad-bs] JIHAD_GPU_NO_PUBLISH: GPU frames are not handed to the card\n"); }
  return sOn;
}

// T-527 device rounds (JIHAD_GPU_TIMELINE=1): why the express lane made no frame, on the timeline when the
// reason changes or every 25 ms while it stays (the pan's 56 ms+ gaps traced to their source)
static void jihadXNote(const char* why) {
  if (!jihadTimelineOn()) return;
  static const char* sLast = nullptr;
  static int64_t sLastMs = 0;
  const int64_t now = jihadNowMs();
  if (why == sLast && now - sLastMs < 25) return;
  sLast = why; sLastMs = now;
  fprintf(stderr, "[jihad-tl] t=%lld express idle: %s\n", (long long)now, why);
}
static int64_t gJihadTlLastPub = 0;
static void jihadTimelinePublish(const char* lane, int64_t start, int y, double zoom) {
  if (!jihadTimelineOn()) return;
  const int64_t now = jihadNowMs();
  fprintf(stderr, "[jihad-tl] t=%lld publish %s gap=%ld made=%ld y=%d zoom=%.4f\n", (long long)now, lane,
          gJihadTlLastPub ? (long)(now - gJihadTlLastPub) : -1L, start ? (long)(now - start) : -1L, y, zoom);
  gJihadTlLastPub = now;
}
// T-555: the process's first content frame, once, so a benchmark reads "daemon start to first frame" from the
// timeline alone ("daemon main" in Main.cpp to this line).
static void jihadTimelineFirstPainted() {
  static bool sLogged = false;
  if (sLogged || !jihadTimelineOn()) return;
  sLogged = true;
  fprintf(stderr, "[jihad-tl] t=%lld first painted frame\n", (long long)jihadNowMs());
}
// T-631/T-619: a named moment on the timeline (a card's page created, its first address opened), so the time from a
// card's connection to its first frame splits into its parts.
void jihadTimelineMark(const char* what) {
  if (!jihadTimelineOn()) return;
  fprintf(stderr, "[jihad-tl] t=%lld mark %s\n", (long long)jihadNowMs(), what);
}
void jihadTimelineMain(const char* what, long ms) {   // ms: how long it took, ending now
  if (!jihadTimelineOn() || ms < 15) return;
  fprintf(stderr, "[jihad-tl] t=%lld main %s %ld ms\n", (long long)jihadNowMs(), what, ms);
}

bool jihadExpressOn() {
  static const bool sOn = getenv("JIHAD_GPU_EXPRESS") && atoi(getenv("JIHAD_GPU_EXPRESS")) != 0 &&
                          getenv("JIHAD_GPU_COMPOSITOR") != nullptr;
  return sOn;
}

// T-697 (lever 2): JIHAD_GPU_OVERLAP=1 posts a playing video's next band job while the one before it is still composed
// (gpuOverlapTry), so a frame's period is the longer of the compositor's job and the main thread's publish, not their
// sum (hw7/hw11: 21-33 ms and 15-20 ms in series, some 24 frames a second where the video has 30). 0 or unset, the
// default: the frame cycle as it was. Read once. Not with the read on a thread of its own (JIHAD_GPU_READ_THREAD: its
// jobs answer "composed, being read" and round 130's second job serves them) nor one job deep (JIHAD_GPU_ONE_DEEP)
static bool jihadGpuOverlapOn() {
  static const bool sOn = [] {
    const char* e = getenv("JIHAD_GPU_OVERLAP");
    const bool asked = e && atoi(e) != 0;
    const bool on = asked && !getenv("JIHAD_GPU_READ_THREAD") && !getenv("JIHAD_GPU_ONE_DEEP");
    if (asked)
      fprintf(stderr, "[jihad-gpu] T-697 overlap %s\n", on ? "on: a playing video's next band job posted while the one before it is composed"
                                                         : "asked for but off (JIHAD_GPU_READ_THREAD or JIHAD_GPU_ONE_DEEP is set)");
    return on;
  }();
  return sOn;
}
namespace {
std::mutex gXWakeLock;
std::condition_variable gXWake;
bool gXKicked = false;
bool gXQuit = false;              // under gXWakeLock
void jihadExpressKick() {
  { std::lock_guard<std::mutex> l(gXWakeLock); gXKicked = true; }
  gXWake.notify_one();
}
// Each step under the frame lock, short (a decision, a post, a poll, a publish); between steps the
// thread sleeps without it: 3 ms while a page has a frame in flight or a card waiting, else until
// the next want.
}  // namespace

// T-515: the frame's threads ahead of the engine's others. While a gesture runs, the page's script,
// the image decoders at the new resolution and the JS helpers compete for the two cores, and the
// compositor's read and swizzle of a zoom's first frame took 33-82 ms of CPU where 7 is usual
// (rounds 273-274). The compositor, its read thread and the express thread go to nice
// JIHAD_GPU_FRAME_NICE (-6; 0 leaves them), found by name, retried until all three are seen.
static void jihadBoostFrameThreads() {
  static int sFound = 0;            // a bit per thread name boosted
  static int64_t sLastMs = 0;
  static const int sNice = getenv("JIHAD_GPU_FRAME_NICE") ? atoi(getenv("JIHAD_GPU_FRAME_NICE")) : -6;
  if (sNice == 0 || sFound == 7) return;
  const int64_t now = jihadNowMs();
  if (now - sLastMs < 1000) return;
  sLastMs = now;
  static const char* kNames[3] = { "Compositor", "JihadRead", "JihadExpress" };
  DIR* d = opendir("/proc/self/task");
  if (!d) { sFound = 7; return; }
  while (struct dirent* e = readdir(d)) {
    if (e->d_name[0] < '0' || e->d_name[0] > '9') continue;
    char path[64], comm[32] = {0};
    snprintf(path, sizeof path, "/proc/self/task/%s/comm", e->d_name);
    FILE* f = fopen(path, "r");
    if (!f) continue;
    if (!fgets(comm, sizeof comm, f)) comm[0] = 0;
    fclose(f);
    comm[strcspn(comm, "\n")] = 0;
    for (int i = 0; i < 3; ++i) {
      if ((sFound & (1 << i)) || strcmp(comm, kNames[i])) continue;
      const int tid = atoi(e->d_name);
      if (setpriority(PRIO_PROCESS, tid, sNice) == 0) {
        sFound |= 1 << i;
        JIHAD_GPU_LOG("[jihad-gpu] frame thread %s (%d) ahead of the others: nice %d\n", kNames[i], tid, sNice);
      } else {
        sFound |= 1 << i;   // not allowed (not root): once
        fprintf(stderr, "[jihad-gpu] frame thread %s (%d): nice %d refused (%s)\n", kNames[i], tid, sNice, strerror(errno));
      }
    }
  }
  closedir(d);
}

static void jihadExpressThread() {
  pthread_setname_np(pthread_self(), "JihadExpress");
  bool soon = false;
  for (;;) {
    {
      std::unique_lock<std::mutex> l(gXWakeLock);
      if (!gXKicked && !gXQuit) gXWake.wait_for(l, std::chrono::milliseconds(soon ? 3 : 1000));
      gXKicked = false;
      if (gXQuit) return;
    }
    const int64_t w0 = jihadNowMs();
    FrameLockGuard g;
    soon = false;
    const int64_t now = jihadNowMs();
    if (now - w0 >= 30 && jihadTimelineOn())   // device rounds: the main thread held the frame lock this long
      fprintf(stderr, "[jihad-tl] t=%lld express waited %ld ms for the frame lock\n", (long long)now, (long)(now - w0));
    if (gXPages) for (BrowserPageGoanna* p : *gXPages) {
      soon = p->laneOffMainStep(now) || soon;
      soon = p->expressStep(now) || soon; soon = p->overviewStep(now) || soon;
    }
    jihadBoostFrameThreads();
  }
}

// The daemon's exit: the thread ends before the statics it uses go away.
void jihadExpressStop() {
  std::thread* t;
  { FrameLockGuard g; t = gXThread; gXThread = nullptr; }
  if (!t) return;
  { std::lock_guard<std::mutex> l(gXWakeLock); gXQuit = true; }
  gXWake.notify_one();
  t->join();
  delete t;
}

// The address as it may go to the card: at most 8 KiB. A page can make its own URL as long as it
// likes (history.replaceState with a 20 000-character query) and the YAP packet is a fixed
// 16 KiB, in which an oversized field is skipped while the ones after it are still written —
// the malformed message jihadBoundedTitle exists to prevent (inspector 2026-10-06, P3). EVERY
// address the daemon sends goes through this (link clicked, history, failed load, redirect, new
// page): a dropped field reached the adapter as NULL and its strlen crashed the card's host
// (inspector 2026-10-07, P1). The full address stays the engine's; the card gets this one.
static std::string jihadBoundedUri(const std::string& in) {
  return in.size() > 8192 ? in.substr(0, 8192) : in;
}


// Blank-over-good suppression (paintToSharedBuffer): how long a blank frame must persist AFTER
// the load completed before it is accepted as the page itself, and how often a still-suppressed
// blank is re-rendered. 500 ms is long enough to cover a reflow that momentarily renders white
// after load, short enough that a blank page appears to load at once; 100 ms keeps the first
// content frame of a slow load within one retry of when it became available.
static const int64_t kJihadBlankSettleMs = 500;
static const int64_t kJihadBlankRetryMs  = 100;

// How far (CSS px, scaled by the page zoom) the engine's damage box is grown before a
// damage-only repaint — see where TakeDirtyRect is consumed. 32 covers the media controls' time
// bubble (about 22 px above the bar and half a bubble either side of the thumb) with room.
static const double kJihadDamageMarginCssPx = 32.0;

// The daemon's tick period. Defined HERE rather than in Main.cpp, which used to own it, because
// the plugin pull has to express its request period in whole ticks — a request grid that is not
// a tick multiple beats against the tick and reintroduces the uneven spacing it exists to
// remove. Two copies of the env read would let the two drift apart silently, so there is one.
int jihadTickPeriodMs() {
  static int s_ms = -1;
  if (s_ms < 0) {
    s_ms = 8;
    if (const char* e = getenv("JIHAD_TICK_MS")) {
      int v = atoi(e);
      if (v >= 4 && v <= 64) s_ms = v;
    }
  }
  return s_ms;
}

// The tick period WHILE A PLUGIN IS ON THE PAGE: 16 ms, unless $JIHAD_TICK_MS says otherwise.
//
// The 8 ms default above is right for pages and wrong for a plugin, and that has now been
// measured on both OS versions. With an 8 ms timer and a plugin animating, the tick cannot hold
// its period (work is 11-18 ms), the 33 ms request grid becomes "4 ticks of whatever the tick
// actually took", and the plugin is drawn ~39 times a second for 30 fps content: webOS CE 3.1.0,
// 2026-10-01, jihad-anim.swf, 880 frames — gaps <16 ms 12%, 16-23 34%, 24-31 34%, 32-39 16%. At
// 16 ms the same clip gives 32.8 fps with 45% of gaps in the 32-39 ms bucket and nothing
// deferred. Every Flash measurement before 2026-10 was taken at 16 ms — but only because the
// device's job file carried JIHAD_TICK_MS=16 as a local edit, which a reinstall silently drops;
// the shipped build ran Flash on the 8 ms tick. This makes the measured configuration the
// shipped one, for plugin pages only. An explicit $JIHAD_TICK_MS still wins, for A/B runs.
//
// With the plugin lane open (T-576) nothing is painted on a tick but the plugin's frame, and that frame
// waits for the tick: 26 card frames a second of Bloxorz's 36 at 16 ms, 32 at 4 ms, for 3 % of a core.
static int gJihadLanesOpen = 0;

// T-576 (2026-11-23): THE MAIN THREAD IN THE SYSTEM'S APP GROUP WHILE A PLUGIN LANE IS OPEN: A SWITCH, OFF.
// webOS divides the CPU between its groups before it divides it between tasks (/dev/cpuacct: UX 7500 shares, UX/APP
// 10000 under it, against REST 2500 and REST/DAEMONS 2200 for some 270 tasks). The stock browser's server, which
// draws its player's frames into the card's buffer, is in UX/APP; our player is there too since engine 0126; this
// daemon is in REST/DAEMONS, where its job starts it (cavekit-device-headroom.md R1: a page's script is what starves
// the system). With a lane open every frame's copy waited for the card's thread and the system's: 19 ms on 5.5 ms of
// CPU, and the card's message 9 ms on none, for nearly every frame (docs/rounds/t576-count-2026-11-22, run5, run6).
// MEASURED (run7, by turns): with this thread in UX/APP those waits go (1250 long lane frames a minute become 200)
// and the lane carries every frame, AND THE SCREEN SHOWS FEWER: 25 a second for 27.5 with nothing touched, Desktop
// Tower Defense 19.6 for 22. The non-player core has no time left: what this thread no longer waits for, the card's
// thread and the system's now wait for, and they are the ones that show the frame. So the default stays as it was;
// the gain is in less work a frame, not in more share of the core. $JIHAD_LANE_CGROUP=UX/APP (or another group
// under /dev/cpuacct) turns it on: the thread joins when a lane opens and goes back to the group it came from two
// seconds after the last one shut.
static void jihadLaneCpuGroupTick() {
  static int sState = 0;                 // 0 not looked yet, 1 able (the home group known), -1 not able or off
  static std::string sHome, sLane;
  static bool sIn = false;
  static int64_t sLastOpenMs = 0;
  if (sState < 0) return;
  if (sState == 0) {
    sState = -1;
    const char* g = getenv("JIHAD_LANE_CGROUP");
    if (!g || !*g || !strcmp(g, "0") || !strcmp(g, "none")) return;   // off unless named
    if (strstr(g, "..") || strlen(g) > 64) return;
    char path[96]; snprintf(path, sizeof path, "/proc/self/task/%d/cgroup", (int)syscall(SYS_gettid));
    FILE* f = fopen(path, "r");
    if (!f) return;
    char line[256];
    while (fgets(line, sizeof line, f)) {
      // "N:cpuacct,cpu:/REST/DAEMONS" (the controllers' names between the colons)
      char* c1 = strchr(line, ':'); char* c2 = c1 ? strchr(c1 + 1, ':') : nullptr;
      if (!c2 || !strstr(std::string(c1 + 1, c2 - c1 - 1).c_str(), "cpu")) continue;
      std::string home(c2 + 1);
      while (!home.empty() && (home.back() == '\n' || home.back() == ' ')) home.pop_back();
      if (!home.empty() && home[0] == '/' && home.find("..") == std::string::npos) sHome = "/dev/cpuacct" + home + "/tasks";
      break;
    }
    fclose(f);
    sLane = std::string("/dev/cpuacct/") + g + "/tasks";
    if (sHome.empty() || access(sLane.c_str(), W_OK) != 0 || access(sHome.c_str(), W_OK) != 0 || sHome == sLane) return;
    sState = 1;
  }
  const int64_t now = jihadNowMs();
  if (gJihadLanesOpen > 0) sLastOpenMs = now;
  const bool want = gJihadLanesOpen > 0 || (sIn && now - sLastOpenMs < 2000);
  if (want == sIn) return;
  FILE* f = fopen(want ? sLane.c_str() : sHome.c_str(), "w");
  if (!f) { sState = -1; return; }
  const int wrote = fprintf(f, "%d", (int)syscall(SYS_gettid));
  const int closed = fclose(f);
  if (wrote <= 0 || closed != 0) { fprintf(stderr, "[jihad-bs] lane cpu group: %s not joined (%s)\n", want ? sLane.c_str() : sHome.c_str(), strerror(errno)); sState = -1; return; }
  sIn = want;
  fprintf(stderr, "[jihad-bs] lane cpu group: the main thread %s %s\n", want ? "joined" : "back in", want ? sLane.c_str() : sHome.c_str());
}

int jihadPluginTickPeriodMs() {
  static int s_ms = -1;
  if (s_ms < 0) s_ms = getenv("JIHAD_TICK_MS") ? jihadTickPeriodMs() : 16;
  return (gJihadLanesOpen > 0 && !getenv("JIHAD_TICK_MS")) ? 4 : s_ms;
}

static int jihadShmResolve(int keyOrId);   // defined below
#ifndef JIHAD_SHM_CACHE_WRITETHROUGH
#define JIHAD_SHM_CACHE_WRITETHROUGH 0200000   /* the Palm kernel's shmat flag, as IpcBuffer.cpp */
#endif

int BrowserPageGoanna::slotForKey(int key) const {
  if (key && key == mKey1) return 0;
  if (key && key == mKey2) return 1;
  if (key && key == mKey3) return 2;
  return -1;
}

// YAP 0x1600. The adapter allocated a third segment and is telling us its key. Accepting it is
// what turns the paint rotation from "one adapter round trip per frame" into "the adapter holds
// one buffer while we still have a free one" — with two buffers roughly a quarter of paint
// attempts were refused outright (device: deferred 11 -> 38 -> 77 as the plugin sped up, while
// completed paints stayed pinned at ~26/s).
void BrowserPageGoanna::setExtraBuffer(int key3, int size) {
  if (!key3) return;
  FrameLockGuard frameLock;   // T-515
  xInvalidate();
  // Must match the pair we already have, or the rotation would hand the adapter a buffer of a
  // different size than the header it reads describes.
  if (size > 0 && mBufSize > 0 && size != mBufSize) {
    fprintf(stderr, "[jihad-bs] extra buffer REFUSED: size %d != %d\n", size, mBufSize);
    return;
  }
  if (jihadShmResolve(key3) < 0) {
    fprintf(stderr, "[jihad-bs] extra buffer REFUSED: key 0x%x does not resolve\n", (unsigned)key3);
    return;
  }
  mKey3 = key3;
  mInFlight[2] = false; mPaintMs[2] = 0; mBufFull[2].valid = false;
  fprintf(stderr, "[jihad-bs] extra buffer ACCEPTED: 3-buffer rotation active (key 0x%x)\n",
          (unsigned)key3);
}

// Advance the paint target. With two buffers this is the original alternation; with three it
// cycles 1 -> 2 -> 3 -> 1, which is the whole point of the third: the adapter can be holding one
// displayed buffer and STILL leave us a free one, instead of gating every frame on its return.
int BrowserPageGoanna::nextBufferKey() const {
  if (mKey3) {
    if (mActiveKey == mKey1) return mKey2 ? mKey2 : mKey3;
    if (mActiveKey == mKey2) return mKey3;
    return mKey1;
  }
  return (mActiveKey == mKey1 && mKey2) ? mKey2 : mKey1;
}


// Resolve a key/shmid and return a cached attachment (attaching once, then reusing). shmat/shmdt
// per paint cost ~400ms/keystroke on device; the two alternating segments are attached at most once.
unsigned char* BrowserPageGoanna::attachShm(int keyOrId) {
  int id = jihadShmResolve(keyOrId);
  if (id < 0) return nullptr;
  for (int i = 0; i < 3; ++i) if (mShmId[i] == id && mShmBuf[i]) return mShmBuf[i];
  // WRITE-THROUGH, as the adapter attaches its side (IpcBuffer.cpp, the Palm kernel's custom
  // flag). Found on 2026-10-17 (T-502): the compositor path's frames, written by glReadPixels
  // and a NEON swizzle, stayed in this process's CPU cache; a third process and the adapter read
  // white from the same segment while this daemon's own view had the page. The software path
  // only ever worked by the accident of its 3 MB memcpy streaming through the cache. The plain
  // attach stays as the fallback for a kernel without the flag.
  void* p = shmat(id, nullptr, JIHAD_SHM_CACHE_WRITETHROUGH);
  const bool writeThrough = (p != (void*)-1);
  if (p == (void*)-1) p = shmat(id, nullptr, 0);
  if (p != (void*)-1) fprintf(stderr, "[jihad-bs] shm %d attached %s\n", id, writeThrough ? "write-through" : "cached (the write-through flag was refused)");
  if (p != (void*)-1) SetShmWriteThrough(writeThrough);   // T-517: the frame rows' cache clean only for a cached mapping
  if (p == (void*)-1) { perror("[BrowserPageGoanna] shmat"); return nullptr; }
  // Fill the first empty slot; with a third buffer in rotation there are three of them.
  int slot = -1;
  for (int i = 0; i < 3; ++i) if (!mShmBuf[i]) { slot = i; break; }
  if (slot < 0) slot = 0;
  gpuJobDrain();   // T-502: the compositor thread may still be writing this mapping
  if (mShmBuf[slot]) { shmdt(mShmBuf[slot]); }
  mShmBuf[slot] = (unsigned char*)p; mShmId[slot] = id;
  {
    struct shmid_ds ds;
    mShmSize[slot] = shmctl(id, IPC_STAT, &ds) == 0 ? (size_t)ds.shm_segsz : 0;   // T-517
  }
  return mShmBuf[slot];
}

// T-517: the frame window trailer of the segment with this key or shmid (JihadFrameWindow.h)
JihadFrameTrailer* BrowserPageGoanna::shmTrailer(int key) {
  unsigned char* b = key ? attachShm(key) : nullptr;
  if (!b) return nullptr;
  for (int i = 0; i < 3; ++i) if (mShmBuf[i] == b) return jihadFrameTrailer(b, mShmSize[i]);
  return nullptr;
}

// The rows a composite's tree change touched, into the stale rows of every valid slot but the one
// it was read into. The rows are in the composite's frame; in slot t's frame scrolled content sits
// off rows lower (off = the frame's y - t's y) while fixed content sits where it is, and the daemon
// cannot tell which changed, so t takes the hull of both (exact when t has not scrolled, the common
// case on an animated page). A different zoom or x makes t stale whole. T-517: both lanes' frames,
// and a frame composed and dropped, come here (the express lane invalidated every other slot).
void BrowserPageGoanna::gpuStaleAdd(int except, long il, long ih, const GoannaRenderPage::ComposeResult& cr, int frameY,
                                    int x, double zoom, int w, int h) {
  for (int t = 0; t < 3; ++t) {
    if (t == except || !mGpuSlotValid[t] || ih <= il) continue;
    if (mGpuSlotZoom[t] != zoom || mGpuSlotX[t] != x) {
      mGpuStaleLo[t] = 0; mGpuStaleHi[t] = h; mGpuStale2Lo[t] = mGpuStale2Hi[t] = 0;
      mGpuStaleX0[t] = 0; mGpuStaleX1[t] = w;
      continue;
    }
    const long off = (long)frameY - mGpuSlotY[t];
    long a = std::min(il, il + off), b = std::max(ih, ih + off);
    if (a < 0) a = 0;
    if (b > h) b = h;
    if (b <= a) continue;
    // T-511: the change's columns too (0..w when the engine did not say)
    const bool cols = cr.invXKnown && cr.invX1 > cr.invX0;
    const long cx0 = cols ? cr.invX0 : 0, cx1 = cols ? cr.invX1 : w;
    if (mGpuStaleHi[t] <= mGpuStaleLo[t]) { mGpuStaleLo[t] = a; mGpuStaleHi[t] = b; mGpuStaleX0[t] = cx0; mGpuStaleX1[t] = cx1; }
    else {
      if (a < mGpuStaleLo[t]) mGpuStaleLo[t] = a;
      if (b > mGpuStaleHi[t]) mGpuStaleHi[t] = b;
      mGpuStaleX0[t] = std::min(mGpuStaleX0[t], cx0); mGpuStaleX1[t] = std::max(mGpuStaleX1[t], cx1);
    }
  }
}

// T-517: a composite whose change no slot's record took (a job forgotten, or dropped unread): no
// slot's frame can be built on any more
void BrowserPageGoanna::gpuSlotsLost() {
  for (int i = 0; i < 3; ++i) { mGpuSlotValid[i] = false; mSlotParts[i].kind = -1; }   // T-505: their records too
  mGpuLatestSlot = -1;
  ++mGpuLostN;   // T-527: a main-lane job posted before this is not adopted (its slot predates the lost change)
}

// T-544: the stuck block of the segment with this key (JihadFrameWindow.h)
JihadStuckBlock* BrowserPageGoanna::shmStuck(int key) {
  unsigned char* b = key ? attachShm(key) : nullptr;
  if (!b) return nullptr;
  for (int i = 0; i < 3; ++i) if (mShmBuf[i] == b) return jihadStuckBlock(b, mShmSize[i]);
  return nullptr;
}

// T-517: frame windows in this segment: the adapter that made it reads them (its mark in the
// trailer), and JIHAD_GPU_NO_WINDOWS=1 is not set
bool BrowserPageGoanna::windowsFor(int key) {
  static const bool sOff = getenv("JIHAD_GPU_NO_WINDOWS") != nullptr;
  if (sOff) return false;
  JihadFrameTrailer* t = shmTrailer(key);
  return t && t->adapterCaps == kJihadWindowCaps;
}

void BrowserPageGoanna::publishWindow(int key, int windowRows, const long* dirty,
                                      const GoannaRenderPage::ComposeResult* stuck, int viewRow, int beneathSlot) {
  const uint32_t base = mPubSeq++;   // T-527: every publish is numbered, a trailer or not
  if (JihadStuckBlock* sb = shmStuck(key)) {
    // T-544: the frame's fixed and stuck rects for the card (JIHAD_GPU_NO_HOLD=1: none, as before)
    static const bool sNoHold = getenv("JIHAD_GPU_NO_HOLD") != nullptr;
    sb->magic = 0;
    sb->beneathMagic = 0;
    // T-505 (review): a frame without its parts lists every fixed and sticky layer as a part; the card's hold set is
    // the engine's hold list (fixed and stuck ones), as T-544 meant
    const int nHeld = stuck ? (stuck->holdKnown ? stuck->nHold : stuck->nStuck) : 0;
    const int (*held)[4] = stuck ? (stuck->holdKnown ? stuck->hold : stuck->stuck) : nullptr;
    if (nHeld > 0 && !sNoHold) {
      sb->seq = mPubSeq;
      sb->viewX = 0; sb->viewY = viewRow;
      sb->count = std::min(nHeld, kJihadStuckMax);
      for (int k = 0; k < sb->count; k++)
        for (int c = 0; c < 4; c++) sb->rects[k][c] = held[k][c];
      // T-568: what lay beneath each held rect, from the slot's CPU dress, into the area before this block
      // (JIHAD_GPU_NO_BENEATH=1: none, the card fills in one colour as before). Not a rect as tall as the view
      // (its moved copy's overhang is off the card); the whole of a rect of up to twice the overscan rows (a lead
      // is at most the overscan: xStart), else that many first and last rows; a rect the area has no room for
      // gets none. The record is the part that holds the rect (the pass rounds a part's rect out: the long page's
      // header is the part 0,140..765,198 and the hold rect 0,141..764,197), and the rect's own rows and columns
      // are taken from it; a rect of the hold list no part holds gets none
      static const bool sNoBeneath = getenv("JIHAD_GPU_NO_BENEATH") != nullptr;
      sb->beneathBase = 0; sb->reserved = 0;
      for (int k = 0; k < kJihadStuckMax; k++) sb->beneathRows[k] = 0;
      unsigned char* seg = nullptr; size_t segBytes = 0;
      for (int i = 0; i < 3; ++i)
        if (mShmBuf[i] && (unsigned char*)sb >= mShmBuf[i] && (unsigned char*)sb < mShmBuf[i] + mShmSize[i]) { seg = mShmBuf[i]; segBytes = mShmSize[i]; }
      int shipped = 0; size_t at = 0;
      if (!sNoBeneath && beneathSlot >= 0 && beneathSlot < 3 && seg && segBytes > kJihadReservedBytes + sizeof(BrowserOffscreenInfo)) {
        const SlotParts& sp = mSlotParts[beneathSlot];
        unsigned char* const area = seg + segBytes - kJihadReservedBytes;
        const int viewH = mXSnap.h;   // 0 when the express lane has no geometry yet: every rect's then
        for (int k = 0; k < sb->count; k++) {
          const int x0 = sb->rects[k][0], y0 = sb->rects[k][1], x1 = sb->rects[k][2], y1 = sb->rects[k][3];
          const int rw = x1 - x0, rh = y1 - y0;
          int j = -1;
          for (int q = 0; q < sp.n && q < 4; q++)
            if (sp.r[q][0] <= x0 && sp.r[q][1] <= y0 && sp.r[q][2] >= x1 && sp.r[q][3] >= y1) j = q;
          if (j < 0 || rw <= 0 || rh <= 0 || (viewH > 0 && rh >= viewH)) continue;
          int first = rh, last = 0;
          if (viewRow > 0 && rh > 2 * viewRow) { first = viewRow; last = viewRow; }
          const int prw = sp.r[j][2] - sp.r[j][0], prh = sp.r[j][3] - sp.r[j][1];   // the part's size
          const size_t rowBytes = (size_t)rw * 4, bytes = (size_t)(first + last) * rowBytes;
          if (prw <= 0 || at + bytes > kJihadBeneathBytes || sp.off[j] + (size_t)prh * prw * 4 > sp.beneath.size()) continue;
          const unsigned char* const part = sp.beneath.data() + sp.off[j] + (size_t)(x0 - sp.r[j][0]) * 4;   // the rect's first column
          unsigned char* dst = area + at;
          for (int r = 0; r < first; r++, dst += rowBytes)
            memcpy(dst, part + (size_t)(y0 - sp.r[j][1] + r) * prw * 4, rowBytes);
          for (int r = rh - last; r < rh; r++, dst += rowBytes)
            memcpy(dst, part + (size_t)(y0 - sp.r[j][1] + r) * prw * 4, rowBytes);
          sb->beneathRows[k] = first | (last << 16);
          at += bytes; shipped++;
        }
        if (shipped > 0) { sb->beneathBase = (int32_t)(area - seg); sb->beneathMagic = kJihadBeneathMagic; }
      }
      sb->magic = kJihadStuckMagic;
      {
        static uint32_t sBN = 0;
        if (jihadTimelineOn() && (sBN++ % 25) == 0)
          fprintf(stderr, "[jihad-tl] t=%lld beneath: frame %u, %d of %d rects, %zu KB (slot %d, view %d rows, overscan %d)\n", (long long)jihadNowMs(),
                  (unsigned)mPubSeq, shipped, (int)sb->count, at / 1024, beneathSlot, mXSnap.h, viewRow);
      }
      static uint32_t sN = 0;
      if (jihadTimelineOn() && (sN++ % 25) == 0)
        fprintf(stderr, "[jihad-tl] t=%lld stuck: frame %u, view row %d, %d rects, the first %d,%d..%d,%d\n", (long long)jihadNowMs(),
                sb->seq, viewRow, (int)sb->count, sb->rects[0][0], sb->rects[0][1], sb->rects[0][2], sb->rects[0][3]);
    }
  }
  if (JihadFrameTrailer* t = shmTrailer(key)) {
    t->windowRows = windowRows < 0 ? 0 : windowRows;
    t->magic = kJihadWindowMagic;
    // T-567 (b): the colour the card fills past the frame's end with
    const uint32_t bg = mPageBg.load(std::memory_order_relaxed);
    t->reserved[1] = bg;
    t->reserved[0] = bg ? kJihadBgMagic : 0;
    // T-527: the change since the frame before, or the whole
    static const bool sNoDirty = getenv("JIHAD_GPU_NO_DIRTY") != nullptr;
    t->dirtySeq = mPubSeq;
    if (dirty && !sNoDirty) {
      t->dirtyLeft = (int32_t)dirty[0]; t->dirtyTop = (int32_t)dirty[1];
      t->dirtyRight = (int32_t)dirty[2]; t->dirtyBottom = (int32_t)dirty[3];
      t->dirtyBase = base;
      t->dirtyMagic = kJihadDirtyMagic;
    } else {
      t->dirtyMagic = 0;
    }
    if (jihadTimelineOn()) {
      if (t->dirtyMagic) fprintf(stderr, "[jihad-tl] t=%lld trailer: frame %u, changed since %u: x %ld..%ld rows %ld..%ld\n",
                                 (long long)jihadNowMs(), t->dirtySeq, base, dirty[0], dirty[2], dirty[1], dirty[3]);
      else fprintf(stderr, "[jihad-tl] t=%lld trailer: frame %u, whole\n", (long long)jihadNowMs(), t->dirtySeq);
    }
  }
}

void BrowserPageGoanna::pubDirtyAdd(long lo, long hi, long x0, long x1, bool xKnown, int x, int y, int w, int h, double zoom) {
  if (x != mPubX || y != mPubY || w != mPubW || h != mPubH || zoom != mPubZoom) { mPubDirty.all = true; return; }
  if (hi <= lo) return;   // nothing changed
  if (!xKnown || x1 <= x0) { x0 = 0; x1 = w; }
  PubDirty& d = mPubDirty;
  if (d.hi <= d.lo) { d.lo = lo; d.hi = hi; d.x0 = x0; d.x1 = x1; return; }
  d.lo = std::min(d.lo, lo); d.hi = std::max(d.hi, hi); d.x0 = std::min(d.x0, x0); d.x1 = std::max(d.x1, x1);
}

bool BrowserPageGoanna::pubDirtyTake(int x, int y, int w, int h, double zoom, long contentH, bool popups, bool earlierUnknown, long out[4]) {
  // the page's height too: the rows past its end are filled white by its height, outside the engine's
  // changed rect (review 2026-10-25)
  const bool partial = !mPubDirty.all && !earlierUnknown && !popups && !mPubPopups &&
                       x == mPubX && y == mPubY && w == mPubW && h == mPubH && zoom == mPubZoom && contentH == mPubContentH;
  const PubDirty& d = mPubDirty;
  out[0] = d.hi > d.lo ? std::max(0L, d.x0) : 0; out[1] = d.hi > d.lo ? std::max(0L, d.lo) : 0;
  out[2] = d.hi > d.lo ? std::min((long)w, d.x1) : 0; out[3] = d.hi > d.lo ? std::min((long)h, d.hi) : 0;
  mPubDirty = PubDirty(); mPubDirty.all = false;
  mPubX = x; mPubY = y; mPubW = w; mPubH = h; mPubZoom = zoom; mPubPopups = popups; mPubContentH = contentH;
  return partial;
}

void BrowserPageGoanna::detachShm() {
  FrameLockGuard frameLock;   // T-515
  if (mLane.on) pluginLaneClose("the buffers go");   // T-576: its base and its rows are in them
  gpuJobDrain();   // T-502 (and the express lane's frame, T-515)
  xInvalidate();
  for (int i = 0; i < 3; ++i) { if (mShmBuf[i]) shmdt(mShmBuf[i]); mShmBuf[i] = nullptr; mShmId[i] = -1; mShmSize[i] = 0; }
}

void BrowserPageGoanna::mapToContent(int sx, int sy, int* cx, int* cy) {
  // mZoom is clamped to a sane range on set (see setZoomAndScroll), so sx/z can't
  // blow up; still clamp the result to a safe int range (Codex P0).
  double z = (mZoom >= 0.05 && mZoom <= 20.0) ? mZoom : 1.0;
  int scrollX = 0, scrollY = 0;
  if (mPage) mPage->GetScrollXY(&scrollX, &scrollY);   // content-space scroll
  auto clamp = [](double v) -> int {
    if (v < -1000000.0) return -1000000;
    if (v >  1000000.0) return  1000000;
    return (int)v;
  };
  if (cx) *cx = clamp((double)sx / z + scrollX);
  if (cy) *cy = clamp((double)sy / z + scrollY);
}

// Ask for a thumbnail of what this page is showing, written to `path` at its next real paint
// (one is forced). Asynchronous on purpose: the pixels only exist inside a paint.
void BrowserPageGoanna::requestThumbnail(const std::string& path) {
  mThumbPath = path;
  mDamageForceFull = true;
  mNeedsPaint = true;
}

// Box-filter `src` (w x h BGRA rows) down to at most 192 px wide and 144 px high — the top of
// the view, at the view's own aspect — and write it as a PNG.
bool BrowserPageGoanna::writeThumbnail(const unsigned char* src, int w, int h, const std::string& path) {
  const int TW = 192, THMAX = 144;
  if (!src || w < TW || h <= 0) return false;
  const int step = w / TW;                       // whole source pixels per thumbnail pixel
  int th = h / step; if (th > THMAX) th = THMAX;
  if (step <= 0 || th <= 0) return false;
  std::vector<unsigned char> out((size_t)TW * th * 4);
  for (int ty = 0; ty < th; ++ty) {
    for (int tx = 0; tx < TW; ++tx) {
      unsigned long b = 0, g = 0, r = 0;
      for (int yy = 0; yy < step; ++yy) {
        const unsigned char* p = src + ((size_t)(ty * step + yy) * w + (size_t)tx * step) * 4;
        for (int xx = 0; xx < step; ++xx, p += 4) { b += p[0]; g += p[1]; r += p[2]; }
      }
      const unsigned long n = (unsigned long)step * step;
      unsigned char* o = &out[((size_t)ty * TW + tx) * 4];
      o[0] = (unsigned char)(b / n); o[1] = (unsigned char)(g / n); o[2] = (unsigned char)(r / n);
      o[3] = 255;                                // opaque, whatever the buffer's alpha byte held
    }
  }
  return jihad::WritePngBgra(path.c_str(), out.data(), TW, th, TW * 4);
}

BrowserPageGoanna::~BrowserPageGoanna() {
  gJihadPagesLive--; if (mFrozen) gJihadPagesFrozen--; jihadBoostFollowCards();   // T-580
  if (mLane.on) { mLane.on = false; gJihadLanesOpen--; if (mPage) mPage->PluginLaneSet(0, nullptr, 0); }   // T-576
  // T-515: out of the express lane's reach first; its frame in flight is waited out with the jobs
  FrameLockGuard frameLock;
  if (gXPages) gXPages->erase(this);
  overviewForget();   // T-504
  cpuPartsForget();   // T-505
  partsBufsBury();
  // T-512: the lanes' count, one line a page (the [jihad-gpu] lines are off by default; the device
  // rounds' default checks read this one)
  if (mPage && mPage->GpuPath())
    fprintf(stderr, "[jihad-bs] page closed: %u frames by the express lane%s\n", mXFrames,
            mXFailures >= 3 ? " (the lane went off)" : "");
  // Never leave the process-wide sink pointing at a destroyed page — and never take it away
  // from a page that is still alive. If this page owned the dialogs they pass to the newest
  // remaining one; if it did not (an older card closing while a newer one is open), nothing
  // changes. Before 2026-10-02 any closing page nulled the sink, so with two Enyo cards open
  // closing the first left the second's dialogs taking their silent defaults.
  { std::vector<BrowserPageGoanna*>& live = jihadLivePages();
    live.erase(std::remove(live.begin(), live.end(), this), live.end());
    if (GetDialogSink() == static_cast<DialogSink*>(this))
      SetDialogSink(live.empty() ? nullptr : static_cast<DialogSink*>(live.back()));
    ForgetDialogSink(this); }
  // "Trust once" ends with the page that asked, exactly as upstream's dtor did.
  // The startup sweep is what covers the case this one cannot: dying without
  // running at all.
  jihad::certstore::SweepSession(this);
  clearPluginRects();
  // The BrowserAdapter owns the shared segments (it allocated them and passed
  // the keys via connect()); the daemon must NOT IPC_RMID them (Codex P1).
  detachShm();
  delete mPage;
  for (UrlRule* r : mRedirectRules) { regfree(&r->re); delete r; }
}

void BrowserPageGoanna::addUrlRedirect(const char* urlRe, int /*type*/,
                                       bool redirect, const char* userData) {
  if (!urlRe || !*urlRe) return;
  UrlRule* r = new UrlRule();
  if (regcomp(&r->re, urlRe, REG_EXTENDED | REG_NOSUB) != 0) {   // invalid regex
    delete r; return;
  }
  r->userData = userData ? userData : "";
  r->redirect = redirect;
  mRedirectRules.push_back(r);
  // the system's handoffs reach here from the card (Enyo's addSystemRedirects; 2026-11-28 they never did: the card's
  // read of the system's list was refused): each rule said once, its pattern and the app it names
  fprintf(stderr, "[jihad-bs] url handoff rule %zu: %.80s -> %.60s%s\n", mRedirectRules.size(), urlRe, r->userData.c_str(),
          redirect ? "" : " (noted, not handed off)");
}

// T-712 (cavekit-email-phone-links.md R5): a mailto:, tel: or sms: address as its app is handed it, inside the YAP
// packet's 8 KiB (JihadLinkParts.h CleanPersonalLink: the body cut at a whole character, other fields dropped); false
// when it cannot fit without its body (personalRefused). Not cut by jihadBoundedUri: a cut inside an escape and the
// Email app shows the whole body escaped.
static bool jihadPersonalHandoff(const char* url, std::string* out) {
  return jihad::CleanPersonalLink(url, strlen(url), 8192, out) != jihad::PersonalLinkClean::kRefused;
}

// T-712: refused as too long. The scheme alone in the log (R7); the cards told ("link-refused", "long": the one in front
// says "This link is too long to open.", R7's first criterion; the contract has no message of its own for it) only
// after this page's own tap in the last second, as handoffGate reads one (review F2).
void BrowserPageGoanna::personalRefused(const char* url) {
  mHandoffRefused = true;
  const int64_t g = mGestureMs.load(std::memory_order_relaxed);
  const bool tap = g && jihadMonoMs() - g < 1000;
  fprintf(stderr, "[jihad-bs] url handoff: a %s: address too long to hand off (past 8 KiB without its body), %s\n",
          jihad::PersonalLinkScheme(url), tap ? "the card told" : "not told (no tap on this page)");
  if (tap) jihad::PostNotification("link-refused", "long");
}

bool BrowserPageGoanna::applyRedirectRules(const char* url) {
  for (UrlRule* r : mRedirectRules) {
    if (regexec(&r->re, url, 0, nullptr, 0) == 0) {   // matched
      // T-712: a mailto:, tel: or sms: address goes as its app is handed it; one too long opens and loads nothing
      std::string wire;
      if (jihad::PersonalLinkScheme(url) && !jihadPersonalHandoff(url, &wire)) { personalRefused(url); return true; }
      if (wire.empty()) wire = jihadBoundedUri(url ? url : "");
      // the scheme and the app only: a mailto: or tel: address is a person's
      const char* colon = url ? strchr(url, ':') : nullptr;
      fprintf(stderr, "[jihad-bs] url handed off: %.*s to %.60s\n", colon ? (int)(colon - url) : 0, url ? url : "", r->userData.c_str());
      mSink.msgUrlRedirected(wire.c_str(), r->userData.c_str());   // R6: notify the client
      if (r->redirect) return true;   // handled externally; do not load it here
      break;
    }
  }
  return false;
}

// T-711, T-713 (cavekit-email-phone-links.md R4, R6, R7): a mailto:, tel: or sms: address is never a page. With no rule
// of the card's for it (a system with no app for the scheme, or the card's list not here yet: the address loaded and
// failed as an unknown protocol), the card is given it all the same, with no app named: the card asks the system to
// open it (its urlRedirected), which opens the app or says no app on this device opens the link. The page stays.
bool BrowserPageGoanna::handOffPersonalLink(const char* url) {
  const char* k = jihad::PersonalLinkScheme(url);
  if (!k) return false;
  std::string wire;   // T-712: as its app is handed it; one too long is said and opens nothing (handled all the same)
  if (!jihadPersonalHandoff(url, &wire)) { personalRefused(url); return true; }
  fprintf(stderr, "[jihad-bs] url handed off: %s to the card, no rule of the card's for it (the system's app, or a word)\n", k);
  mSink.msgUrlRedirected(wire.c_str(), "");
  return true;
}

// T-711 review F1: a person's tap or key on this page (clickAt, a pen's down or up, a key, a touch's end), the stamp
// the handoff gate reads. Any thread: the YAP reader records input.
void BrowserPageGoanna::noteGesture() { mGestureMs.store(jihadMonoMs(), std::memory_order_relaxed); }

// T-711 review F1: what a page may launch. A page's ways to an app (a link, its script, a frame, a redirect, a new
// window) all come through handOffUrl; a page that launches with no tap could trap the person (fifty window.opens, a
// timer setting location to sms:, twenty frames of tel:, a reload and a redirect in a loop). A tap or key on this page
// in the last second lets its own first launch through, always; a launch with no tap (or a second one of the same tap)
// goes if this page launched none without a tap in the last 3 s, else it is dropped; a script's new window has one
// launch a tap and no second. A dropped one stops the load all the same (nothing loads, nothing opens) and is said by
// its scheme alone. True when the launch may go.
bool BrowserPageGoanna::handoffGate(const char* url, bool fromPopup) {
  const int64_t now = jihadMonoMs(), g = mGestureMs.load(std::memory_order_relaxed);
  const bool tap = g && now - g < 1000;
  if (tap && g != mGestureLaunchMs) { mGestureLaunchMs = g; return true; }   // the tap's own launch
  const bool popupAgain = tap && fromPopup;                                   // a second window of the same tap
  if (!popupAgain && (!mNoTapLaunchMs || now - mNoTapLaunchMs >= 3000)) { mNoTapLaunchMs = now; return true; }
  const char* k = jihad::PersonalLinkScheme(url);
  const char* colon = url ? strchr(url, ':') : nullptr;
  const int n = k ? (int)strlen(k) : colon ? (int)std::min<ptrdiff_t>(colon - url, 20) : 0;
  fprintf(stderr, "[jihad-bs] url handoff: a %.*s: address dropped (%s)\n", n, k ? k : url ? url : "",
          popupAgain ? "a page's new windows, one launch a tap" : "a page's launches without a tap, one in 3 s");
  return false;
}

// A page's own way to an address (JihadHandoffWatch): 1 when the card's handoff took it (the card was told and opens
// the app), 2 when it was taken and the gate dropped it (nothing launched; the load stopped all the same), 0 when none.
int BrowserPageGoanna::handOffUrl(const char* url, bool fromPopup) {
  if (!url) return 0;
  // would it launch? The first rule the address matches, as applyRedirectRules takes it, or a mailto:, tel: or sms:
  bool launches = jihad::PersonalLinkScheme(url) != nullptr;
  for (UrlRule* r : mRedirectRules)
    if (regexec(&r->re, url, 0, nullptr, 0) == 0) { launches = launches || r->redirect; break; }
  if (launches && !handoffGate(url, fromPopup)) return 2;
  mHandoffRefused = false;
  if (applyRedirectRules(url) || handOffPersonalLink(url)) return mHandoffRefused ? 3 : 1;   // 3: too long (T-712)
  // the scheme only, and how many rules the card gave (0: the card's list never reached the daemon)
  const char* colon = strchr(url, ':');
  fprintf(stderr, "[jihad-bs] url handoff: none of the card's %zu rules took the %.*s address\n", mRedirectRules.size(),
          colon ? (int)(colon - url) : 0, url);
  return 0;
}

// The passed shared-buffer handle can be one of two forms: the production isis adapter
// (IpcBuffer::create) IPC_RMID-marks each segment and sends its SysV SHMID (attach by id
// directly &mdash; shmget can't find an IPC_RMID'd segment); our standalone test adapter sends
// an ftok KEY (needs shmget). Resolve either to an attachable shmid: try it as a shmid
// (shmctl succeeds only for a real id), else look it up as a key.
static int jihadShmResolve(int keyOrId) {
  struct shmid_ds ds;
  if (shmctl(keyOrId, IPC_STAT, &ds) == 0) return keyOrId;   // already a valid shmid
  return shmget(keyOrId, 0, 0);                              // else treat as a key (-1 if neither)
}

bool BrowserPageGoanna::init(uint32_t width, uint32_t height,
                             int sharedBufferKey1, int sharedBufferKey2, int sharedBufferSize) {
  // Validate the adapter-provided geometry/buffers (Codex P2): no overflow, and
  // the segment must be large enough for width*height*4.
  if (width == 0 || height == 0 || width > 8192 || height > 8192) return false;
  const size_t need = (size_t)width * height * 4;
  if (sharedBufferSize <= 0 || (size_t)sharedBufferSize < need) return false;
  if (!sharedBufferKey1) return false;

  mKey1 = sharedBufferKey1;
  mKey2 = sharedBufferKey2;
  // A fresh Connect replaces the whole set, so a third announced against the PREVIOUS set is
  // stale — the adapter re-announces once it has allocated the new one.
  mKey3 = 0;
  mBufSize = sharedBufferSize;
  mActiveKey = mKey1; mShownKey = 0;
  mInFlight[0] = mInFlight[1] = mInFlight[2] = false;   // fresh segments: nothing in flight (F-211)

  // Attach-only: the adapter (isis IpcBuffer::create) makes each segment, IPC_RMID-marks
  // it for auto-delete on last detach, and sends the SysV SHMID (not an ftok key). An
  // IPC_RMID'd segment is gone from the shmget key namespace but still reachable by shmid
  // via shmctl/shmat &mdash; so we validate with shmctl(IPC_STAT) by shmid, like IpcBuffer::attach.
  for (int k : { mKey1, mKey2 }) {
    if (!k) continue;
    if (jihadShmResolve(k) < 0) {
      fprintf(stderr, "[jihad-bs] init: shm resolve of 0x%x failed: %s\n", (unsigned)k, strerror(errno));
      return false;
    }
  }

  mPage = new GoannaRenderPage(mHost);
  if (!mPage->Create((int)width, (int)height)) {
    fprintf(stderr, "[jihad-bs] init: GoannaRenderPage::Create(%u,%u) FAILED\n", width, height);
    delete mPage; mPage = nullptr;
    return false;
  }
  return true;
}

void BrowserPageGoanna::setWindowSize(uint32_t width, uint32_t height) {
  FrameLockGuard frameLock;   // T-515
  xInvalidate();
  zoomBackDrop();   // T-527: another size's
  cpuPartsForget();   // T-505
  mGpuZoom = 0.0;   // T-502: the scroll port follows the card size; set again at the next zoom
  mGpuAnchorValid = false;
  // T-499: a new card size (rotation) starts from a layout viewport equal to it; the same size sent
  // again (every NPAPI SetWindow) keeps the page's
  // …and a change of HEIGHT alone (the keyboard) keeps it: the engine keeps the followed width
  // across that (GoannaRenderPage::Resize), so the page neither re-flows nor re-zooms.
  if (!mPage || (int)width != mPage->Width()) mLayoutFollowed = false;
  // Same reasoning as the navigation reset: a resize replaces the whole frame, and both
  // buffers still hold the old one.
  mBufFull[0].valid = mBufFull[1].valid = mBufFull[2].valid = false;
  mLatestSlot = -1; mGrowOwed = false; mSweepLeft = 0; mSweepRow = 0; gpuSlotsReset();
  const bool dpWas = mPage && mPage->GpuDisplayPortWanted();
  if (mPage) mPage->ResetGpuDisplayPort();   // T-502 round 110: per document, from its first scroll
  mDamageValid = false; mDamageForceFull = true;
  if (!mPage) return;
  // The BrowserAdapter owns the shared framebuffer and its size (Codex P1/P2);
  // the daemon must not paint beyond it. Only accept a surface that still fits
  // the segments handed to us at connect(). Growing past that needs the adapter
  // to re-allocate + re-key first (a returnBuffer/reconnect round-trip).
  if (width == 0 || height == 0) return;
  if (width > 8192 || height > 8192) return;                 // bound BEFORE the multiply (32-bit ARM, review #7 P3)
  if ((uint64_t)width * height * 4 > (uint64_t)mBufSize) return;
  // Defer the geometry emit to pump() (after PumpFor lets the reflow settle) rather than
  // emitting synchronously here, mid-resize, when GetContentSize can still read 0x0
  // (review #7 P2). mGeometryDirty is drained on the next tick.
  // T1 instrumentation (device 2026-07-17: "page pushed up off screen when the search bar is
  // focused"): log the engine scroll across the resize — the VKB shrink arrives as a
  // setWindowSize, so these lines show whether the reflow moved the scroll (engine-side push)
  // or the scroll was already moved before the resize (adapter/app-side push). GATED behind
  // JIHAD_T1_LOG (inspector P3): each GetScrollXY forces a layout flush, and two extra full
  // reflows per VKB toggle in the socket-callback context is a real cost on the ARMv7.
  static const bool t1log = getenv("JIHAD_T1_LOG") != nullptr;
  // T1 fix ("page pushed up off screen when the search box is focused"): a VKB-raise
  // arrives as a height SHRINK. The engine's Resize reflow re-scrolls the focused
  // editable into view, shoving the page up — even though the user just tapped that
  // field so it was already visible. Capture the scroll before the shrink and, if a
  // field is focused and the reflow pushed the scroll DOWN (content up), restore the
  // pre-resize offset so the page stays put under the keyboard. Only on a shrink
  // (VKB up); a grow (VKB down) keeps the engine's natural scroll. The field the user
  // tapped stays visible because ClickAt already ensured it was on-screen pre-resize.
  const bool shrink = (mLastWinH != 0 && (int)height < mLastWinH);
  const bool hadEditable = mPage->HasFocusedEditable();
  int sx0 = 0, sy0 = 0;
  if (t1log || (shrink && hadEditable)) mPage->GetScrollXY(&sx0, &sy0);
  if (mPage->Resize((int)width, (int)height)) {
    mNeedsPaint = true; mGeometryDirty = true;
    // T-527 (review): the displayport's base is the old size's (engine 0062 keeps the root's base past
    // a paint) and nothing set it again until a pan or a zoom: the keyboard put away at the page's top
    // left the rows it had covered unpainted. Set again at this size.
    if (dpWas && mPage->GpuPath()) mPage->WantGpuDisplayPort((mZoom >= 0.99 && mZoom <= 1.01) ? 1.0 : mZoom);
  }
  // The window grew back by about a keyboard's height, at the same width, with a field focused:
  // the keyboard was put away, and the field gives up the focus with it (no caret left behind).
  // A rotation to portrait also grows the height, but changes the width. The blur runs page script,
  // so it is owed to the guarded pump: this is a socket callback (inspector round 21).
  if (!shrink && hadEditable && mLastWinH != 0 && (int)width == mLastWinW && (int)height >= mLastWinH + 120)
    mBlurOwed = true;
  if (shrink && hadEditable) {
    int sx1 = 0, sy1 = 0; mPage->GetScrollXY(&sx1, &sy1);
    // Counter an engine-induced downward push (field-into-view).
    // CORRECTION 2026-08-10 (T-133): the field-position guard the previous version of this
    // comment described WAS NEVER IMPLEMENTED. It claimed the restore runs only when the tapped
    // field's top stays inside the shrunken viewport; the test is just sy1 > sy0, so a field the
    // VKB genuinely covers gets pushed back under it. Left as-is on purpose: e1b3197 was tuned on
    // the device, T-119 has not re-run it, and adding the guard blind could regress the verified
    // top-of-page-search-box case.
    // The adapter cannot compensate either. scrollCaretIntoViewAfterResize is DEAD CODE in this
    // port: its first clause tests m_textCaretRect, which is only written by
    // msgGetTextCaretBoundsResponse, and JihadBrowserServer::asyncCmdGetTextCaretBounds is a
    // (void)proxy; no-op (TODO T-016), so that response never arrives and the rect stays (0,0).
    // 2026-10-01 (T-258): the guard is IMPLEMENTED now, with the device run that was missing.
    // Measured on a page four screens tall, scrolled to the end: the bottom field sat at
    // viewport y=829, the keyboard shrank the window to 651, the engine did not move the scroll at
    // all (`scroll 0,1758 -> 0,1758`) and the field stayed at y=829 — under the keyboard, typed
    // into blind. So the engine's reflow cannot be relied on to lift a covered field either.
    // Decide from where the field would be if the page stayed put:
    //   still fully inside the shrunken window -> keep the page exactly where it was (the T1 fix:
    //     the user tapped a visible field, nothing should move);
    //   covered by the keyboard (or pushed off the top) -> scroll just enough to bring its
    //     bottom edge a margin above the keyboard, and TELL THE ADAPTER, whose pan position is
    //     what the user sees. Sent directly rather than left to emitScrollIfChanged: that path
    //     suppresses anything near a recent adapter scroll, and a tap right after a pan is
    //     exactly this case.
    // This branch only at zoom 1, where the engine's scroll is the position. (It said "the card zooms
    // to 1.0 when a field takes focus": no code in the adapter, the daemon or the three shells does
    // that, T-643 2026-11-11.) At any other zoom the branch after it tells the card alone.
    int ft = 0, fb = 0;
    const bool unzoomed = (mZoom >= 0.99 && mZoom <= 1.01);
    if (unzoomed && mPage->FocusedEditableBox(&ft, &fb)) {
      const int kMargin = 16;
      const int vh = (int)height;
      const int topAtOld = ft + (sy1 - sy0), botAtOld = fb + (sy1 - sy0);
      if (topAtOld >= 0 && botAtOld <= vh - kMargin) {
        if (sy1 != sy0) mPage->ScrollTo(sx0, sy0);
      } else {
        int target = sy0 + (botAtOld - (vh - kMargin));          // bottom edge above the keyboard
        if (topAtOld - (target - sy0) < kMargin) target = sy0 + topAtOld - kMargin;   // tall field: its top wins
        if (target < 0) target = 0;
        mPage->ScrollTo(sx0, target);
        int sx2 = 0, sy2 = 0;
        if (mPage->GetScrollXY(&sx2, &sy2)) {
          fprintf(stderr, "[jihad-bs] keyboard would cover the focused field (y=%d..%d in a %d px window): "
                          "scrolled %d -> %d\n", topAtOld, botAtOld, vh, sy0, sy2);
          mLastScrollX = sx2; mLastScrollY = sy2;
          mSink.msgScrolledTo(sx2, sy2);
        }
      }
    } else {
      if (sy1 > sy0) mPage->ScrollTo(sx0, sy0);
      // T-643 (2026-11-11): a field focused at a zoom other than 1 keeps the zoom (no zoom onto a focused
      // field on a tablet: Pale Moon 4498d9b2, its formhelper never zooms when isTablet), and is still
      // brought out from under the keyboard. Until now nothing was done here ("the keyboard-cover check
      // runs only at zoom 1"): a field in the lower half of a zoomed page was typed into blind. The same
      // decision as above, in the page's CSS px: the card shows the page from its own scroll over the
      // zoom, `height / zoom` tall; the field's place in the page is its client box plus the offset a
      // document point loses to become a viewport point (docOffset: the engine's scroll on the GPU path,
      // the render pan on the software one). Only the card is told (msgScrolledTo, which it multiplies by
      // its zoom and clamps): its scroller moves the view and sends the scroll back as a finger's pan
      // does, which is the one way the position reaches the compositor at a zoom (debugCardScrollTo's
      // route). The zoom and the horizontal position are not touched.
      const double z = (mZoom >= 0.05 && mZoom <= 20.0) ? mZoom : 1.0;
      if (!unzoomed && mPage->FocusedEditableBox(&ft, &fb)) {
        double ox = 0, oy = 0;
        docOffset(&ox, &oy, false);
        const double kMargin = 16.0 / z;                       // 16 card px, as at zoom 1
        const double visTop = mAdapterScrollY / z, visH = (double)height / z;
        const double top = ft + oy, bot = fb + oy;             // the field, in page px
        if (top < visTop || bot > visTop + visH - kMargin) {
          double target = bot - (visH - kMargin);              // bottom edge above the keyboard
          if (top - target < kMargin) target = top - kMargin;  // tall field: its top wins
          if (target < 0) target = 0;
          const int tx = (int)(mAdapterScrollX / z + 0.5), ty = (int)(target + 0.5);
          if (std::abs(ty - (int)(visTop + 0.5)) >= 2) {
            fprintf(stderr, "[jihad-bs] keyboard would cover the focused field at zoom %.4f (page y=%d..%d, the card "
                            "shows %d..%d): card scrolled to %d,%d, zoom kept\n",
                    z, (int)top, (int)bot, (int)visTop, (int)(visTop + visH), tx, ty);
            mSink.msgScrolledTo(tx, ty);
          }
        }
      }
    }
  }
  if (mLastWinH != (int)height) { mLastWinResizeDh = (int)height - mLastWinH; mLastWinResizeMs = jihadNowMs(); }
  mLastWinH = (int)height;
  mLastWinW = (int)width;
  if (t1log) {
    int sx2 = 0, sy2 = 0; mPage->GetScrollXY(&sx2, &sy2);
    fprintf(stderr, "[jihad-bs] setWindowSize %ux%u scroll %d,%d -> %d,%d editable=%d shrink=%d\n",
            width, height, sx0, sy0, sx2, sy2, (int)hadEditable, (int)shrink);
  }
}

void BrowserPageGoanna::freeze() {
  // Card backgrounded: stop painting (the adapter may free/reuse the buffers).
  // Drop the cached shm attachments too: the production segments are IPC_RMID-marked,
  // so holding an attach keeps them alive and can exhaust the device's scarce shared
  // memory while backgrounded. thaw() re-validates and maybePaint() re-attaches on demand.
  FrameLockGuard frameLock;   // T-515
  if (!mFrozen) {
    gJihadPagesFrozen++; mFrozen = true; jihadBoostFollowCards();
    // one line a change: which of two cards of a shell is frozen is otherwise invisible (T-580, two cards with movies)
    fprintf(stderr, "[jihad-bs] card frozen: %d of %d pages frozen\n", (int)gJihadPagesFrozen, (int)gJihadPagesLive);
  }
  if (mLane.on) pluginLaneClose("frozen");   // T-576
  mLane.drain = false;
  zoomBackDrop();   // T-527: its memory too
  cpuPartsForget();   // T-505
  if (mPage) mPage->SetActive(false);    // a background card is a background tab: timers clamped, no frames
  detachShm();
}

void BrowserPageGoanna::thaw(int key1, int key2, int size) {
  // T-695 (the full-screen review's F3): "page-fullscreen" names no card, and another card's "0" restores every
  // shell's bars: a page still in full screen when its card comes back to the front tells its card "1" again
  mFullscreenTold = -1;
  // Reattach the (possibly new) shared buffers the adapter provides. Only resume
  // painting if BOTH required segments validate and fit the surface; otherwise
  // STAY FROZEN so maybePaint can't write a stale/reused segment (Codex P0). The
  // adapter must re-thaw with valid buffers.
  if (!mPage) return;
  const size_t need = (size_t)mPage->Width() * mPage->Height() * 4;
  bool ok = key1 && size > 0 && (size_t)size >= need;
  // keys may be SHMIDs (isis) or ftok keys (test adapter) &mdash; validate via the resolver.
  if (ok) for (int k : { key1, key2 }) { if (k && jihadShmResolve(k) < 0) ok = false; }
  if (!ok) return;   // remain frozen; keep the old (already-detached) keys inactive
  FrameLockGuard frameLock;   // T-515
  detachShm();       // the buffers may be new segments — drop stale cached attachments
  mXConsumed[0] = mXConsumed[1] = mXConsumed[2] = 0;
  mKey1 = key1; mKey2 = key2; mBufSize = size; mActiveKey = mKey1; mShownKey = 0;
  mKey3 = 0;   // re-announced by the adapter after thaw; the old third segment may be gone
  mInFlight[0] = mInFlight[1] = mInFlight[2] = false;   // reattached (possibly new) segments: clear in flight (F-211)
  // Possibly NEW segments — detachShm() above just dropped the old attachments — so nothing
  // we recorded about the old buffers' contents survives. Without this the first paint after
  // a card comes back to the foreground passes the damage-only eligibility test (w, h, zoom
  // and scroll are all unchanged by backgrounding) and renders ONLY the damage box into a
  // segment we have never written, publishing whatever its previous owner left there. With a
  // plugin animating, mDamageValid is true on essentially every tick, so that is the
  // guaranteed first frame after thaw, not a rare one.
  mBufFull[0].valid = mBufFull[1].valid = mBufFull[2].valid = false;
  mLatestSlot = -1; mGrowOwed = false; mSweepLeft = 0; mSweepRow = 0; gpuSlotsReset();
  if (mPage) mPage->ResetGpuDisplayPort();   // T-502 round 110: per document, from its first scroll
  mDamageValid = false; mDamageForceFull = true;
  if (mFrozen) {
    gJihadPagesFrozen--; mFrozen = false; jihadBoostFollowCards();
    fprintf(stderr, "[jihad-bs] card thawed: %d of %d pages frozen\n", (int)gJihadPagesFrozen, (int)gJihadPagesLive);
  }
  if (mPage) mPage->SetActive(true);
  // No movie is told it has the focus here any more. T-580's call (engine 0135's jihad_plugin_palm_page_focus, a
  // movie that lost the focus to a tap on another card's movie given it back with its card) answered an element's
  // blur becoming Palm's lose-focus; since engine 0136 a blur tells a movie nothing, so nothing takes the focus away,
  // and flash-two-cards with the call left out reads the second card in front again at 15.7 to 17.0 a second in the
  // three shells, as with it (docs/rounds/t700-2026-11-27/nofocus). The call was a waiting one on the plugin child
  // under the frame lock at every thaw (the review 2026-11-27, H-001, H-011, H-012). PluginPageFocus stays for a
  // caller that has a page-level lose-focus to undo; none has.
  mNeedsPaint = true;
}

// T-632: with the screen off nothing this page paints can be seen (chain 17: the WebGL cube composed and published 25
// fps to a dark screen). The page is throttled as a background tab is (timers and animation frames at a second; its
// media plays on) and paints nothing; with the screen back the whole frame is painted again, as after a thaw. A card
// frozen meanwhile stays frozen.
void BrowserPageGoanna::setDisplayOn(bool on) {
  if (mDisplayOff == !on) return;
  FrameLockGuard frameLock;
  mDisplayOff = !on;
  if (!on) {
    if (mPage && !mFrozen) mPage->SetActive(false);
    return;
  }
  mBufFull[0].valid = mBufFull[1].valid = mBufFull[2].valid = false;
  mDamageValid = false; mDamageForceFull = true;
  if (mPage && !mFrozen) mPage->SetActive(true);
  mNeedsPaint = true;
}

// A JSON string literal of UTF-8 text: quotes, backslashes and control characters escaped, the rest as it is.
static std::string jihadJsonString(const char* t) {
  std::string out = "\"";
  for (const unsigned char* p = (const unsigned char*)t; p && *p; ++p) {
    if (*p == '"' || *p == '\\') { out += '\\'; out += (char)*p; }
    else if (*p < 0x20) { char b[8]; snprintf(b, sizeof b, "\\u%04x", *p); out += b; }
    else out += (char)*p;
  }
  return out + "\"";
}

// The engine finds; then the page-commands component counts the matches and says which one is selected, and whether the
// search went round, to the card ("find-result": cavekit-find-on-page.md R3, R4, T-674).
bool BrowserPageGoanna::findString(const char* text, bool forward) {
  if (!mPage || !text) return false;
  // an empty text is the find bar's Done: the match's selection goes, and the next search starts afresh (R5)
  if (!*text) { mPage->ForgetFind(); runPageCommand("findClear", ""); return false; }
  const bool found = mPage->Find(text, forward);
  runPageCommand("findCount", std::string("\"text\":") + jihadJsonString(text) + ",\"forward\":" + (forward ? "true" : "false") +
                 ",\"found\":" + (found ? "true" : "false"));
  return found;
}

void BrowserPageGoanna::returnBuffer(int sharedBufferKey) {
  // The adapter is done blitting this buffer (F-211): clear its in-flight mark so the next
  // paint may reuse it. This is what makes per-keystroke immediate painting safe under fast
  // typing — without it the daemon overwrote a buffer the adapter was still reading and the
  // adapter (in LunaSysMgr) crashed. If a queued paint was deferred waiting on this return,
  // paint it now so the latest frame lands promptly instead of on the next tick.
  int s = slotForKey(sharedBufferKey);
  if (s >= 0 && mXConsumed[s] > 0) --mXConsumed[s];   // T-515: the express hook applied this return already
  else if (s >= 0) mInFlight[s] = false;
  if (mNeedsPaint && !mFrozen && !mDisplayOff) maybePaint();
}

// Every navigation lands at the top, on BOTH sides of the YAP boundary. Stock isis reset via the
// msgContentsSizeChanged(0,0) "new page" sentinel (ref-BrowserServer BrowserPage.cpp:1614 —
// saveFrameStateRequested on commit; the adapter's (0,0) branch zeroes mScrollPos + zoom-fit), but
// this port deliberately never emits that sentinel (emitGeometry: a transient (0,0) during resize
// made the adapter drop the live buffer -> white card + zoom flicker). So nothing reset the
// adapter's scroll on navigation, and the daemon's own band state kept the OLD page's scroll: a
// card that navigated while scrolled down painted the new (short) page's band a full viewport
// below the content, and a static plugin at the top of the page never entered the shared buffer
// (device repro 2026-08-09: tall page -> scroll 942 -> flash page = no magenta, doc=0,942 bands).
// msgScrolledTo(0,0) is the sentinel-free reset: the adapter's handler clamps to exactly (0,0) at
// any zoom and moves its scroller (BrowserAdapter.cpp:4218-4224), and the KineticScroller listener
// echoes asyncCmdSetScrollPosition(0,0) back — both sides converge on 0,0. Stock never restored
// scroll on back/forward either (restoreFrameStateRequested is an empty stub), so calling this
// from all five nav commands reproduces stock exactly.
void BrowserPageGoanna::resetScrollForNavigation() {
  FrameLockGuard frameLock;   // T-515: called from the pump too (a page's own navigation)
  // T-711 review F3: where the page stands, kept for a load that ends in a handoff (a tracking link's redirect to a
  // mailto:, tel: or sms: address): no document replaces it, and restoreViewAfterHandoff puts it back
  mHandoffView = HandoffView();
  if (mPage) {
    mHandoffView.valid = true; mHandoffView.atMs = jihadNowMs();
    mPage->GetScrollXY(&mHandoffView.ex, &mHandoffView.ey, /*flushLayout*/false);
    mPage->GetRenderPan(&mHandoffView.px, &mHandoffView.py);
    mHandoffView.ax = mAdapterScrollX; mHandoffView.ay = mAdapterScrollY;
  }
  // (T-499: the next page's layout viewport is decided when its document is shown: emitGeometry)
  // A new document invalidates both buffers wholesale. The damage-only path proves its
  // premise from geometry (size, zoom, scroll), and a navigation can leave every one of
  // those identical while replacing all the pixels — so geometry alone cannot catch it and
  // the record has to be dropped explicitly.
  mBufFull[0].valid = mBufFull[1].valid = mBufFull[2].valid = false;
  mLatestSlot = -1; mGrowOwed = false; mSweepLeft = 0; mSweepRow = 0; gpuSlotsReset();
  if (mPage) mPage->ResetGpuDisplayPort();   // T-502 round 110: per document, from its first scroll
  mDamageValid = false; mDamageForceFull = true;
  // The old page's plugins are gone; their rects must not outlive them. The adapter never
  // clears mFlashRects itself, so leaving them behind makes the NEW page carry invisible
  // gesture dead zones wherever the OLD page happened to have a plugin.
  clearPluginRects();
  mAdapterScrollX = 0; mAdapterScrollY = 0;       // stale band origin + adY band extension
  // T-527: the old document's world offset and rootlessness are not the new one's (review 2026-10-25:
  // about:addons' card scroll stayed the world offset on the next page and its express frames moved
  // twice, until a scroll command reached the main thread)
  mGpuRootless = false;
  zoomBackDrop();   // another document's
  cpuPartsForget();   // T-505
  mPartsOff = false; mPartsMissRun = 0;   // T-505: a new document's parts get their chance
  mPartsCovers = 0; mPartsOffUntil = 0;   // T-606: and its own count of covers (the last document's were carried over)
  if (mPage && mPage->GpuPath() && (mGpuViewRX != 0.0 || mGpuViewRY != 0.0)) gpuSetView(mGpuZoom > 0.0 ? mGpuZoom : 1.0, 0.0, 0.0);
  if (mPage) { mPage->SetRenderPan(0.0, 0.0); mPage->ScrollTo(0, 0); }
  mViewportSent = false;                          // the new page's meta-viewport is sent afresh
  // The first-paint hold belongs to one document: a new one starts its own second, rather than
  // inheriting the remainder of the old one's (Codex review 2026-10-08).
  mWasSuppressed = false; mSuppressedSinceMs = 0;
  mLastContentW = -1; mLastContentH = -1;         // old page's clamp/bound inputs; also forces a
                                                  // re-emit at load-done even if the size repeats
  mLastScrollX = 0; mLastScrollY = 0;             // emitScrollIfChanged dedup cache
  mLastScrollMs = 0;                              // disarm the adapter-driven suppression window
  mPaintedX = 0; mPaintedW = 0; mPaintedLo = 0; mPaintedHi = 0;  // no stale coverage claim (setScrollPosition)
  mPrevPaintScrollY = 0;                          // overscan direction bias
  mSink.msgScrolledTo(0, 0);                      // the adapter-side half of the reset
}

// T-711 review F3 (cavekit-email-phone-links.md R4, "the page stays where it is"): a load that ended in a handoff put no
// document up, but its start reset the page shown (resetScrollForNavigation): its scroll to the top, the render pan
// and the compositor's view, the card's own scroll. They are put back as they stood, unless the person moved the page
// since (the card's scroll then is the one that counts). Not put back, because they come back by themselves: the
// plugins' rects (syncPluginRects re-adds the page's at its next run, 500 ms at most), the plugin lane (its own
// retry), the meta viewport (emitCompletion's emitGeometry sends it again), and the zoom, which the reset never
// changed; the zoom-back frame is a gesture's, and the next pinch makes another. Every other load keeps its reset at
// the start: deferring it to the new document's commit would move every load's buffer, GPU and scroll bookkeeping.
void BrowserPageGoanna::restoreViewAfterHandoff() {
  if (!mPage || !mHandoffView.valid) return;
  const HandoffView v = mHandoffView;
  mHandoffView.valid = false;
  if (v.moved) {
    fprintf(stderr, "[jihad-bs] the load ended in a handoff: the page was moved since, its view left as it is\n");
    return;
  }
  const double z = (mZoom >= 0.05 && mZoom <= 20.0) ? mZoom : 1.0;
  {
    FrameLockGuard frameLock;
    mAdapterScrollX = v.ax; mAdapterScrollY = v.ay;
    if (mPage->GpuPath() && !getenv("JIHAD_GPU_OLD_SCROLL")) {
      // the compositor's path, as the card's own scroll takes it (setScrollPosition): the engine and the view from it
      mPage->SetRenderPan(0.0, 0.0);
      gpuScrollTo(v.ax, v.ay, z);
    } else {
      mPage->SetRenderPan(v.px, v.py);
      mPage->ScrollTo(v.ex, v.ey);
    }
    mLastScrollX = v.ex; mLastScrollY = v.ey;
    mBufFull[0].valid = mBufFull[1].valid = mBufFull[2].valid = false;
    mDamageValid = false; mDamageForceFull = true;
  }
  // the card's half: its scroll as it had it (msgScrolledTo is the page's scroll, which the adapter multiplies by its
  // zoom and gives the header back), and taken as an echo when the card answers with it (setScrollPosition)
  mSink.msgScrolledTo((int)lround(v.ax / z), (int)lround(v.ay / z));
  mGpuEchoMs = jihadNowMs(); mGpuEchoX = v.ax; mGpuEchoY = v.ay;
  mNeedsPaint = true;
  fprintf(stderr, "[jihad-bs] the load ended in a handoff: the page's view put back as it stood\n");
}

// Is the adapter's viewport at (x,y) — zoomed px, its own scroll — inside the region the last
// paint covered, with room to spare? Repaint only when it nears the region's edge or leaves
// it: panning inside the buffer is exactly what the headroom is for.
bool BrowserPageGoanna::panCovered(int x, int y) {
  if (!mPage) return false;
  double z = (mZoom >= 0.05 && mZoom <= 20.0) ? mZoom : 1.0;
  long h2 = (long)mPage->Height(), w2 = (long)mPage->Width();
  long slack = h2 / 2;   // trigger EARLY: the repaint takes real time on this CPU and the
                         // fling keeps consuming rows while it renders ("content doesn't
                         // stay consistently visible" — h/4 triggered too late)
  // ...but never more than the region can give. The paint puts as little as a sixth of its
  // spare rows behind the pan, and a region that is two viewports WIDE has half the rows:
  // with a fixed half-viewport margin the position just painted counted as uncovered, and
  // every pan message asked for another paint. An eighth of the spare rows always fits.
  {
    const long spare = (mPaintedHi - mPaintedLo) - h2;
    if (spare > 0 && spare / 8 < slack) slack = spare / 8;
    if (spare <= 0) slack = 0;
  }
  double Zc = (z >= 0.99 && z <= 1.01) ? 1.0 : z;   // the zoom the paint path would use
  long contentRows = (mLastContentH > 0) ? (long)((double)mLastContentH * Zc) : 0;
  long loBound = (mPaintedLo <= 0) ? 0 : mPaintedLo + slack;             // page top: no slack
  long hiBound = (contentRows > 0 && mPaintedHi >= contentRows)
                     ? mPaintedHi : mPaintedHi - slack;                   // page end: no slack
  // Columns. A region exactly one viewport wide (every unzoomed frame) is covered only at the
  // x it was painted for, as before. A wider one (zoomed in) is covered anywhere inside it,
  // less a quarter viewport of warning at any edge that is not the page's own.
  bool xCovered;
  if (mPaintedW <= w2) {
    xCovered = (x == mPaintedX);
  } else {
    long contentCols = (mLastContentW > 0) ? (long)((double)mLastContentW * Zc) : 0;
    long xs = w2 / 4;
    long loX = (mPaintedX <= 0) ? 0 : (long)mPaintedX + xs;
    long hiX = (long)mPaintedX + mPaintedW;
    if (!(contentCols > 0 && hiX >= contentCols)) hiX -= xs;
    xCovered = (long)x >= loX && (long)x + w2 <= hiX;
  }
  return mPaintedHi > mPaintedLo && xCovered &&
         (mPaintedZoom > Zc - 0.001 && mPaintedZoom < Zc + 0.001) &&
         (long)y >= loBound && (long)y + h2 <= hiBound;
}

// T-502: the adapter's scroll (zoomed px) on the compositor path. The engine scrolls as far as its
// layout viewport allows (CSS px = zoomed px over the zoom); what it could not reach — a pinch-in
// pan past the layout viewport's range — becomes the compositor's residual offset, so the whole
// magnified page stays reachable without the engine's visual-viewport calls (which black the frame).
void BrowserPageGoanna::gpuDisengage(bool moveEngine) {
  if (!mGpuCompositorScroll || !mPage) return;
  const double z = (mZoom >= 0.05 && mZoom <= 20.0) ? mZoom : 1.0;
  if (moveEngine) {
    const double wantX = mAdapterScrollX / z, wantY = mAdapterScrollY / z;
    mPage->ScrollTo((int)wantX, (int)wantY);
    // T-504: zoomed in, the card's view can sit where the engine cannot scroll (sideways past the
    // layout viewport's range: desktop Wikipedia at 1.23 wants x 245 CSS px of a 1116-px-wide scroll
    // port that does not scroll sideways). Turning the compositor's scroll off there published frames
    // at the engine's x 0 under a card at x 302: a grey strip down the right side (the owner's grey
    // areas, 2026-10-18). The compositor keeps the part the engine could not reach.
    int sx = 0, sy = 0;
    if (mPage->GetEngineScroll(&sx, &sy) && (fabs(wantX - sx) > 1.0 || fabs(wantY - sy) > 1.0)) {
      mGpuAnchorX = sx; mGpuAnchorY = sy; mGpuAnchorValid = true;
      mGpuSettledShort = true;
      static uint32_t sK = 0;
      if (sK++ < 20 || (sK % 50) == 0)
        JIHAD_GPU_LOG("[jihad-gpu] compositor scroll kept at %d,%d: the engine stops at %d,%d of %.0f,%.0f CSS px\n",
                mAdapterScrollX, mAdapterScrollY, sx, sy, wantX, wantY);
      return;
    }
  }
  mPage->SetGpuScroll(0.0, 0.0, false);
  mGpuCompositorScroll = false;
  mGpuAnchorValid = false;
  mNeedsPaint = true;
  static uint32_t sN = 0;
  if (sN++ < 20 || (sN % 50) == 0)
    JIHAD_GPU_LOG("[jihad-gpu] compositor scroll off (%s) at %d,%d\n", moveEngine ? "the pan settled, the engine moved there" : "the card follows the page", mAdapterScrollX, mAdapterScrollY);
}

void BrowserPageGoanna::gpuScrollTo(int x, int y, double z) {
  const double wantX = x / z, wantY = y / z;
  mGpuSettledShort = false;   // a new position: the settle tries the engine again
  // T-527: a document with no root scroll frame (a XUL page: about:addons, whose root jihadPersonas.js
  // grows to its list's length) has neither an engine scroll nor the root metrics the compositor's async
  // scroll applies to: the card panned it and every frame showed its top. The card's scroll is the
  // compositor's world offset there (the view offset), in both lanes.
  mGpuRootless = mPage->GpuRootless();
  if (mGpuRootless) {
    if (mGpuCompositorScroll) { mPage->SetGpuScroll(0.0, 0.0, false); mGpuCompositorScroll = false; }
    gpuSetView(z, wantX, wantY);
    return;
  }
  static const bool sEngineScroll = getenv("JIHAD_GPU_ENGINE_SCROLL") != nullptr;
  if (!sEngineScroll) {
    // The compositor-side scroll: the engine stays where it was painted while the card's scroll
    // is within the displayport painted around that anchor (SetGpuViewport: half a width and
    // 1.25 heights of margin), and is moved, early, when it nears the edge; the compositor
    // applies the difference to the root scroll frame's content.
    // 0.6 of the displayport's 1.25 heights (SetGpuViewport): the rest is the paint's slack
    // the displayport from the first scroll on (round 110); until the document takes it the
    // engine is scrolled every step (no painted rows to shift into)
    if (mGpuZoomHoldMs) {
      // T-504: right after a zoom, the compositor shows what is painted at the new zoom and
      // position; the engine and its displayport stay until that frame is out (gpuZoomRelease)
      if (mPage->SetGpuScroll(wantX, wantY, true)) {
        gpuSetView(z, 0.0, 0.0);
        mGpuCompositorScroll = true;
        return;
      }
      gpuZoomRelease("no compositor-side scroll");
    }
    if (!mPage->GpuDisplayPortWanted()) { mPage->WantGpuDisplayPort(z); mGpuAnchorValid = false; }
    else if (!mPage->GpuDisplayPortOk()) { mPage->SetGpuViewport(z); mGpuAnchorValid = false; }
    // JIHAD_GPU_ANCHOR=<fraction of a height> (default 0.3, round 125): smaller, more frequent
    // anchor moves paint less each time (the paint runs on this thread and stalls the frames)
    static const double sAnchor = getenv("JIHAD_GPU_ANCHOR") ? atof(getenv("JIHAD_GPU_ANCHOR")) : 0.25;
    // sideways the displayport has margins only when zoomed in (round 126): otherwise any x move re-anchors
    const double marginX = z > 1.01 ? (mPage->Width() * 0.5 / z) * 0.6 : 0.5, marginY = (mPage->Height() / z) * sAnchor;
    const bool hadAnchor = mGpuAnchorValid;
    if (!mGpuAnchorValid || fabs(wantX - mGpuAnchorX) > marginX || fabs(wantY - mGpuAnchorY) > marginY) {
      mPage->ScrollTo((int)wantX, (int)wantY);
      int sx = 0, sy = 0;
      if (mPage->GetEngineScroll(&sx, &sy)) { mGpuAnchorX = sx; mGpuAnchorY = sy; mGpuAnchorValid = true; }
      static uint32_t sN = 0;
      if (sN++ < 20 || (sN % 50) == 0)
        JIHAD_GPU_LOG("[jihad-gpu] scroll anchor moved to %d,%d (wanted %.0f,%.0f)\n", mGpuAnchorX, mGpuAnchorY, wantX, wantY);
    }
    // T-524: the displayport is painted around what the card shows, which sits at the compositor's
    // shift (want - anchor) from the engine's scroll. Where the engine follows (rows, normally) the
    // shift stays inside the anchor margin and the displayport, set relative to the engine's scroll,
    // follows by itself; where it cannot (sideways on a page laid out at the card's width, zoomed in:
    // no scroll range) the shift grows with every pan, and the displayport is set again with it once
    // it moves past the re-anchor margin — the same cadence as an anchor move.
    if (mGpuAnchorValid) {
      const double shX = wantX - mGpuAnchorX, shY = wantY - mGpuAnchorY;
      // and at a new zoom: the base scales with the resolution, so the old one is wrong by the ratio
      if (!hadAnchor || z != mGpuDpZoom || fabs(shX - mGpuDpShiftX) > marginX || fabs(shY - mGpuDpShiftY) > marginY) {
        mGpuDpShiftX = shX; mGpuDpShiftY = shY; mGpuDpZoom = z;
        mPage->SetGpuShift(shX, shY);
        mPage->SetGpuViewport(z);
        static uint32_t sS = 0;
        if (sS++ < 20 || (sS % 50) == 0)
          JIHAD_GPU_LOG("[jihad-gpu] displayport shifted to %.0f,%.0f from the engine's %d,%d\n", shX, shY, mGpuAnchorX, mGpuAnchorY);
      }
    }
    if (mPage->SetGpuScroll(wantX, wantY, true)) {
      gpuSetView(z, 0.0, 0.0);
      mGpuCompositorScroll = true;
      return;
    }
  }
  mGpuCompositorScroll = false;
  mPage->ScrollTo((int)wantX, (int)wantY);
  int sx = 0, sy = 0;
  double rx = 0.0, ry = 0.0;
  if (mPage->GetEngineScroll(&sx, &sy)) {
    rx = wantX - sx; ry = wantY - sy;
    if (rx < 0.0 && rx > -1.0) rx = 0.0;
    if (ry < 0.0 && ry > -1.0) ry = 0.0;
  }
  gpuSetView(z, rx, ry);
}

// T-505: the compositor's view with the frame's overscan: the view's top sits mGpuViewRow rows down
// the frame, so the world moves the page down by that much (gpuJobStart sets it for each job)
// T-527 device rounds (JIHAD_GPU_ZOOM_DUMP_SEQ=1 with JIHAD_GPU_ZOOM_DUMP=<path>): each lane's first three
// frames at a zoom kept as <path>.<n>.<k> / <path>.x<n>.<k> instead of one file rewritten (the frame at
// rest): the first sharp frame after a zoom is what the critical displayport is judged by; the rest go
static void jihadZoomDumpSeq(char* path, size_t size, char lane, int n) {
  static const bool sSeq = getenv("JIHAD_GPU_ZOOM_DUMP_SEQ") != nullptr;
  if (!sSeq) return;
  static int sN[2] = { -1, -1 }, sK[2] = { 0, 0 };
  const int l = lane == 'x' ? 1 : 0;
  if (sN[l] != n) { sN[l] = n; sK[l] = 0; }
  if (++sK[l] > 3) { snprintf(path, size, "/dev/null"); return; }
  const size_t len = strlen(path);
  snprintf(path + len, size - len, ".%d", sK[l]);
}

// T-506 device rounds: an injected input (a click, a key, a text insert, a script) to the first GPU
// frame with changed rows published after it ("input latency" in the log; the inject channel only)
static int64_t gJihadInputMarkMs = 0;
void MarkInputLatency() { gJihadInputMarkMs = jihadNowMs(); }

// T-509: the GPU path given up for this daemon's life: the jobs forgotten (the compositor writes
// nothing into a slot after that), the engine scrolled to where the card is, the compositor's own
// scroll, view, overscan and resolution back to neutral, the next paint in software
void BrowserPageGoanna::gpuFallBack(const char* why) {
  if (!mPage || !mPage->GpuPath()) return;
  FrameLockGuard frameLock;   // T-515
  if (jihad_offscreen_gpu_given_up) jihad_offscreen_gpu_given_up();   // T-511 (review): WebGL off too
  xForget(mXJob2); xForget(mXJob);   // T-513 (review): the express lane's frames too, or one recovering would write into a slot the software path paints
  overviewForget();   // T-504
  cpuPartsForget();   // T-505
  xInvalidate();
  for (const GpuJob& j : mGpuJobs) gpuForget(j);
  mGpuJobs.clear();
  for (int i = 0; i < 3; ++i) mGpuSlotValid[i] = false;
  mGpuLatestSlot = -1;
  const double z = (mZoom >= 0.05 && mZoom <= 20.0) ? mZoom : 1.0;
  if (mGpuCompositorScroll) mPage->ScrollTo((int)(mAdapterScrollX / z), (int)(mAdapterScrollY / z));
  mPage->SetGpuScroll(0.0, 0.0, false);
  mGpuViewRow = 0; mGpuViewRX = mGpuViewRY = 0.0;
  mPage->SetGpuView(1.0, 0.0, 0.0);
  mPage->SetGpuOverscan(0, z);
  mPage->ResetGpuResolution();
  mGpuCompositorScroll = false; mGpuSettledShort = false; mGpuZoomHoldMs = 0;
  mGpuCriticalMs = 0; mGpuCriticalPaintMs = 0; mGpuCriticalDone = false; mPage->SetGpuDpCritical(false);   // T-527
  mPage->DisableGpu(why);
  mNeedsPaint = true;
}

void BrowserPageGoanna::gpuSetView(double z, double rx, double ry) {
  mGpuViewRX = rx; mGpuViewRY = ry;
  mPage->SetGpuView(z, rx, ry - (z > 0.0 ? (double)mGpuViewRow / z : 0.0));
}

void BrowserPageGoanna::gpuZoomRelease(const char* why) {
  FrameLockGuard frameLock;   // T-527 (review): called from the pump too, and the express lane reads the critical phase
  if (!mGpuZoomHoldMs || !mPage) return;
  const long held = (long)(jihadNowMs() - mGpuZoomHoldMs);
  mGpuZoomHoldMs = 0;
  const double z = mGpuZoom;
  JIHAD_GPU_LOG("[jihad-gpu] zoom %.4f: the displayport and the anchor follow, %ld ms after the zoom (%s)\n", z, held, why);
  // T-527: a new resolution repaints every layer, and with the margins (a height each way, half a
  // width sideways zoomed in) a double tap on desktop Wikipedia painted 4.3 Mpx at 2.33 in 685 ms and
  // uploaded 219 tiles in 442 ms before its first sharp frame. What the card shows goes first; the
  // margins once a frame of it is out (gpuCriticalEnd). JIHAD_GPU_NO_CRITICAL=1: margins at once.
  static const bool sNoCritical = getenv("JIHAD_GPU_NO_CRITICAL") != nullptr;
  if (!sNoCritical && mPage->GpuDisplayPortWanted() && mPage->GpuResolutionChanges(z)) {
    mPage->SetGpuDpCritical(true);
    mGpuCriticalMs = jihadNowMs(); mGpuCriticalPaintMs = 0; mGpuCriticalDone = false;
  }
  mPage->SetGpuViewport(z);
  // The anchor stays where it is unless the view is past its margins at the new zoom (gpuScrollTo's
  // own rule): moving the engine for nothing fires the page's scroll handlers, and desktop
  // Wikipedia restyled for ~1 s after each, holding the next zoom's frame
  gpuScrollTo(mAdapterScrollX, mAdapterScrollY, z);
  mNeedsPaint = true;
}

void BrowserPageGoanna::gpuCriticalEnd(const char* why) {
  FrameLockGuard frameLock;
  if (!mGpuCriticalMs || !mPage) return;
  JIHAD_GPU_LOG("[jihad-gpu] zoom %.4f: the margins follow, %ld ms after the zoom's displayport (%s; its paint done %ld ms after)\n",
          mGpuZoom, (long)(jihadNowMs() - mGpuCriticalMs), why, mGpuCriticalPaintMs ? (long)(mGpuCriticalPaintMs - mGpuCriticalMs) : -1L);
  mGpuCriticalMs = 0; mGpuCriticalPaintMs = 0; mGpuCriticalDone = false;
  mPage->SetGpuDpCritical(false);
  // a newer zoom held meanwhile: its release sets the displayport (at its own zoom, with its own
  // critical phase); set here it took the held zoom's resolution early (review 2026-10-25)
  if (!mGpuZoomHoldMs && mPage->GpuPath() && mPage->GpuDisplayPortWanted()) mPage->SetGpuViewport(mGpuZoom);
  mNeedsPaint = true;
}

void BrowserPageGoanna::zoomBackKeep(double newZoom) {
  FrameLockGuard frameLock;
  static const bool sOff = getenv("JIHAD_GPU_NO_ZOOM_BACK") != nullptr;
  if (sOff || !mPage || !mPage->GpuPath() || mFrozen || mDisplayOff || !mShownKey || !mXSnap.ok) return;
  if (mZoomBack.ok && mZoomBack.pubSeq == mPubSeq) return;   // this very frame is kept already
  // the shown frame from the express lane's snapshot of the segments (attached once, sized without the trailer)
  const XSnap& S = mXSnap;
  int s = -1;
  for (int i = 0; i < 3; ++i) if (S.keys[i] == mShownKey && S.base[i]) s = i;
  if (s < 0) return;
  const unsigned char* b = S.base[s];
  const BrowserOffscreenInfo* oi = (const BrowserOffscreenInfo*)b;
  const double zs = oi->contentZoom;
  // the frame before the zoom in: at a resolution of 1 and not already at the new zoom (a busy main thread
  // handles the zoom after the express lane has published at it: that frame is not the one to go back to)
  if (!(zs > 0.0) || fabs(zs - newZoom) < 1e-4 || GoannaRenderPage::GpuResolutionFor(zs) > 1.0005f) return;
  const int w = oi->bufferWidth, h = oi->bufferHeight;
  if (w <= 0 || h <= 0 || w > 8192 || h > 8192 || S.seg[s] <= S.hdr) return;
  const size_t rowBytes = (size_t)w * 4, rows = (S.seg[s] - S.hdr) / rowBytes;
  const JihadFrameTrailer* t = jihadFrameTrailer(const_cast<unsigned char*>(b), S.seg[s] + kJihadReservedBytes);   // T-568: S.seg stops before the reserved bytes
  const long win = (t && t->magic == kJihadWindowMagic) ? (long)t->windowRows : 0;
  if ((size_t)h > rows || win < 0 || (size_t)win > rows - (size_t)h) return;
  const unsigned char* src = b + S.hdr + (size_t)win * rowBytes;
  if (mOv.forSeq != mPubSeq) overviewDrop();   // T-504: another frame's
  mZoomBackPx.assign(src, src + (size_t)h * rowBytes);   // the capacity kept from the last keep
  ZoomBack& zb = mZoomBack;
  zb.zoom = zs; zb.x = oi->renderedX; zb.y = oi->renderedY; zb.w = w; zb.h = h; zb.contentH = mLastContentH;
  zb.pubSeq = mPubSeq; zb.ok = true;
  JIHAD_GPU_LOG("[jihad-gpu] zoom %.4f: the frame on the card kept (at %.4f, x %d y %d)\n", newZoom, zs, zb.x, zb.y);
}

bool BrowserPageGoanna::zoomBackPublish(int64_t now, double Z, const XWant& want) {
  ZoomBack& zb = mZoomBack;
  if (!zb.ok || fabs(zb.zoom - Z) > 1e-4) return false;
  static int64_t sSeenWant = 0;   // device rounds: when the express lane first looks at the zoom back
  if (sSeenWant != want.ms) {
    sSeenWant = want.ms;
    JIHAD_GPU_LOG("[jihad-gpu] zoom %.4f: the zoom back looked at %ld ms after the zoom (the step at %ld)\n", Z,
                  (long)(jihadNowMs() - want.ms), (long)(now - want.ms));
  }
  const XSnap& S = mXSnap;
  // the same frame size and the page as tall as it was
  if (zb.w != S.w || zb.h != S.frameH || zb.contentH != S.contentH || (size_t)zb.w * zb.h * 4 != mZoomBackPx.size()) {
    zoomBackDrop();
    return false;
  }
  // the card's view inside the kept frame; else (a pan while zoomed in, T-504) a frame drawn from the overview
  const bool kept = zb.x == want.x && zb.y <= want.y && want.y + S.h <= zb.y + zb.h;
  if (!kept && !overviewCovers(Z, want)) {
    if (mOv.ok) JIHAD_GPU_LOG("[jihad-gpu] zoom %.4f: the overview does not cover the card's view (rows %d..%d at the zoom in, the view at %d)\n",
                              Z, mOv.top, mOv.top + 2 * mOv.rows, want.y);
    zoomBackDrop();
    return false;
  }
  // nothing in flight on the compositor or read thread: a composed job's read copies from another slot (its
  // base) after it reports composed, and that slot is no job's own (review 2026-10-26)
  // (device rounds: the first wait of each zoom back is logged with its reason)
  static int64_t sWaitLogged = 0;
  auto waits = [&](const char* why) {
    if (sWaitLogged != want.ms) { sWaitLogged = want.ms; JIHAD_GPU_LOG("[jihad-gpu] zoom %.4f: the zoom back waits, %ld ms after the zoom: %s\n", Z, (long)(now - want.ms), why); }
    return false;
  };
  if (mXJob.on) return waits("the express lane's frame in flight");
  for (const GpuJob& gj : mGpuJobs) if (mPage->ComposePeek(gj.token) != 1) return waits("a main-lane frame in flight");
  // a slot: not the one the card shows, not out with the card, not a lane's
  const size_t need = S.hdr + mZoomBackPx.size();
  int slot = -1;
  for (int t = 0; t < 3 && slot < 0; ++t) {
    if (!S.keys[t] || !S.base[t] || S.seg[t] < need || S.keys[t] == mShownKey) continue;
    if (mInFlight[t] && now - mPaintMs[t] < 2000) continue;
    if (t == mXMainSlot || (mXJob.on && t == mXJob.slot)) continue;
    bool job = false;
    for (const GpuJob& gj : mGpuJobs) if (gj.slot == t) job = true;
    if (!job) slot = t;
  }
  if (slot < 0) return waits("no free slot");   // a return frees one (the hook kicks)
  const int64_t fill0 = jihadNowMs();
  unsigned char* seg = S.base[slot];
  BrowserOffscreenInfo* oi = (BrowserOffscreenInfo*)seg;
  GoannaRenderPage::ComposeResult held;   // T-504: a frame from the overview: its fixed and stuck rects, for the card's hold
  int heldRow = 0;
  if (kept) {
    memcpy(seg + S.hdr, mZoomBackPx.data(), mZoomBackPx.size());
    oi->bufferWidth = zb.w; oi->bufferHeight = zb.h; oi->contentZoom = zb.zoom;
    oi->renderedX = zb.x; oi->renderedY = zb.y; oi->renderedWidth = zb.w; oi->renderedHeight = zb.h;
  } else {
    overviewFill(seg + S.hdr, want, &held);
    heldRow = S.os;
    oi->bufferWidth = S.w; oi->bufferHeight = S.frameH; oi->contentZoom = zb.zoom;
    oi->renderedX = want.x; oi->renderedY = want.y - S.os; oi->renderedWidth = S.w; oi->renderedHeight = S.frameH;
  }
  // not a composite: no slot record and no base for either lane; the card redraws it whole, and the
  // frame after it too
  mGpuSlotValid[slot] = false;
  mSlotParts[slot].kind = -1;   // T-505: not a composite
  if (mGpuLatestSlot == slot) mGpuLatestSlot = -1;
  if (mXPub.slot == slot) mXPub = XPub();
  mBufFull[slot].valid = false;
  pubDirtyAll();
  const int key = S.keys[slot];
  publishWindow(key, 0, nullptr, kept ? nullptr : &held, heldRow);
  mSink.msgPainted(key); noteShown(key);
  mInFlight[slot] = true; mPaintMs[slot] = now;
  if (!mXMainWindow && mActiveKey == key) mActiveKey = keyAfter(key);
  // the newest frame, as an express publish is: the main lane's jobs at the old zoom are dropped at their poll
  ++mXFrames; mXLastZoom = Z; mXLastXPubMs = now;
  if (kept) JIHAD_GPU_LOG("[jihad-gpu] zoom %.4f: the frame kept at the zoom in published again, %ld ms after the zoom\n", Z, (long)(now - want.ms));
  else JIHAD_GPU_LOG("[jihad-gpu] zoom %.4f: a frame from the overview published, %ld ms after the zoom, drawn in %ld ms (the view at %d, the kept frame's at %d; the overview rows %d..%d, %d fixed or stuck rects drawn)\n",
                     Z, (long)(jihadNowMs() - want.ms), (long)(jihadNowMs() - fill0), want.y, zb.y + S.os, mOv.top, mOv.top + 2 * mOv.rows, held.nStuck);
  // device rounds: JIHAD_GPU_ZOOM_BACK_DUMP=<path>, the frame as the adapter reads it (3.7 MB: delete it at once)
  static const char* sBackDump = getenv("JIHAD_GPU_ZOOM_BACK_DUMP");
  if (sBackDump) {
    if (FILE* f = fopen(sBackDump, "wb")) { fwrite(seg + S.hdr, 1, mZoomBackPx.size(), f); fclose(f); }
  }
  jihadTimelinePublish(kept ? "zoom back" : "zoom back (overview)", want.ms, kept ? zb.y : want.y - S.os, zb.zoom);
  zoomBackDrop();
  return true;
}

// T-504 (R6): the overview's jobs, on the express thread after its step (the frame lock held). Posted all at once
// as soon as the card shows the zoom in's first frame, while the layer tree still holds the tiles at a resolution
// of 1: the main thread's paint at the new resolution replaces them in one transaction, as early as ~350 ms after
// the zoom (the card's view alone is painted first), and jobs posted before that transaction are composed before
// it (the compositor thread takes both in order); one at a time, the second came after it (round r8). A window
// composed after it draws the new tree's tiles: the same page at the same place, fewer rows covered (the rest read
// alpha 0 and are left out), and its fixed and stuck parts not where the others have them (overviewPlace refuses
// there). Each job is a verify composite (the lanes' next frames see no change from it, the sticky probe
// included) that reads only its own rows into the scratch at its own place: the parts' whole frame first, then
// each window's half frame. True while any is in flight (step again soon).
static inline uint32_t jihadAvgPx(uint32_t x, uint32_t y) { return (x & y) + (((x ^ y) & 0xFEFEFEFEu) >> 1); }   // per byte

// the scratch of jobs forgotten in flight: a read already handed to the read thread may still write into it, so it
// is freed 10 s later (the daemon gives a frame up after 3 s)
struct JihadOvGrave { unsigned char* p; int64_t freeAt; };
static std::vector<JihadOvGrave>* sOvGraves = nullptr;
static void jihadOvSweep(int64_t now) {
  if (!sOvGraves) return;
  for (size_t i = 0; i < sOvGraves->size();) {
    if (now >= (*sOvGraves)[i].freeAt) { delete[] (*sOvGraves)[i].p; (*sOvGraves)[i] = sOvGraves->back(); sOvGraves->pop_back(); }
    else ++i;
  }
}

__attribute__((optimize("O2"))) bool BrowserPageGoanna::overviewStep(int64_t now) {
  static const bool sOff = getenv("JIHAD_GPU_NO_OVERVIEW") != nullptr;
  jihadOvSweep(now);
  if (sOff || !mPage) return false;
  Overview& o = mOv;
  const XSnap& S = mXSnap;
  const ZoomBack& zb = mZoomBack;
  if (o.inFlight > 0) {
    // the jobs in the order posted: each one's result taken as it is done
    for (int j = 0; j <= o.nWin; j++) {
      if (!o.out[j]) continue;
      GoannaRenderPage::ComposeResult cr;
      const int r = mPage->ComposePoll(o.token[j], nullptr, &cr);
      if (r == -2 || r == -3) {
        if (now - o.tPost > 3000) {
          JIHAD_GPU_LOG("[jihad-gpu] overview: job %d not composed in 3 s, given up\n", j + 1);
          overviewForget();
          return false;
        }
        break;   // the next ones are behind it
      }
      o.out[j] = false; o.token[j] = 0; --o.inFlight;
      const bool keep = !o.dead && r >= 0 && zb.ok && zb.pubSeq == o.forSeq && S.w == zb.w && S.frameH == o.frameH && S.os == o.os;
      if (!keep) {
        if (!o.dead && r < 0) JIHAD_GPU_LOG("[jihad-gpu] overview: job %d failed\n", j + 1);
        continue;
      }
      const unsigned char* src = mOvScratch.get() + o.off[j];
      char rs[160] = "";
      if (j == o.nWin) {
        // the parts: each rect's pixels as read, with their alpha (premultiplied), y from the view
        o.nParts = 0;
        size_t bytes = 0;
        int pr[4][4];
        for (int i = 0; i < cr.nStuck && i < 4; i++) {
          const int x0 = std::max(0, cr.stuck[i][0]), x1 = std::min(S.w, cr.stuck[i][2]);
          const int y0 = std::max(0, cr.stuck[i][1]), y1 = std::min(o.frameH, cr.stuck[i][3]);
          if (x1 <= x0 || y1 <= y0) continue;
          int* q = pr[o.nParts++];
          q[0] = x0; q[1] = y0; q[2] = x1; q[3] = y1;
          bytes += (size_t)(x1 - x0) * (y1 - y0) * 4;
        }
        mOvParts.resize(bytes);
        size_t at = 0;
        for (int i = 0; i < o.nParts; i++) {
          const int* q = pr[i];
          const size_t rowBytes = (size_t)(q[2] - q[0]) * 4;
          o.partOff[i] = at;
          for (int y = q[1]; y < q[3]; y++, at += rowBytes)
            memcpy(mOvParts.data() + at, src + ((size_t)y * S.w + q[0]) * 4, rowBytes);
          o.part[i][0] = q[0]; o.part[i][2] = q[2]; o.part[i][1] = q[1] - o.os; o.part[i][3] = q[3] - o.os;
        }
        o.partsDone = true;
        for (int i = 0, n = 0; i < o.nParts && n < (int)sizeof(rs) - 32; i++)
          n += snprintf(rs + n, sizeof(rs) - n, " %d,%d..%d,%d", o.part[i][0], o.part[i][1], o.part[i][2], o.part[i][3]);
        JIHAD_GPU_LOG("[jihad-gpu] overview: the fixed and stuck parts done %ld ms after their post, %d (%zu KB, y from the view):%s\n",
                      (long)(now - o.tPost), o.nParts, mOvParts.size() / 1024, rs);
        continue;
      }
      // a window's rows into the overview: a row no tile covered (alpha 0 where nothing drew: the displayport's edge,
      // past the page) is left out; a row an earlier window has stays (the windows overlap)
      const int T = o.winTop[j], half = o.frameH / 2;
      const uint32_t* src0 = (const uint32_t*)src;
      int taken = 0;
      for (int r2 = 0; r2 < half; r2++) {
        const int orow = (T - o.top) / 2 + r2;
        if (orow < 0 || orow >= o.rows || mOvRowOk[orow]) continue;
        const uint32_t* sp = src0 + (size_t)r2 * S.w;
        int clear = 0;
        for (int c = 0; c < o.w; c++) if ((sp[c] >> 24) < 128) clear++;
        if (clear > 2 + o.w / 256) continue;
        uint32_t* dp = (uint32_t*)mOvPx.data() + (size_t)orow * o.w;
        for (int c = 0; c < o.w; c++) { const uint32_t v = sp[c]; dp[c] = (v >> 24) < 128 ? 0xFFFFFFFFu : (v | 0xFF000000u); }
        mOvRowOk[orow] = 1; ++taken;
      }
      // its fixed and stuck rects (drawn neither here nor in the overview) at full size, y from its view: where
      // they sit on the card when it is at this window's view (overviewPlace)
      o.nRect[j] = std::min(cr.nStuck, 4);
      for (int i = 0; i < o.nRect[j]; i++) {
        int* q = o.rect[j][i];
        q[0] = std::max(0, std::min(2 * cr.stuck[i][0], S.w)); q[2] = std::max(0, std::min(2 * cr.stuck[i][2], S.w));
        q[1] = std::max(0, std::min(2 * cr.stuck[i][1], S.frameH)) - o.os; q[3] = std::max(0, std::min(2 * cr.stuck[i][3], S.frameH)) - o.os;
      }
      o.winDone[j] = true;
      o.ok = true;
      for (int i = 0, n = 0; i < o.nRect[j] && n < (int)sizeof(rs) - 32; i++)
        n += snprintf(rs + n, sizeof(rs) - n, " %d,%d..%d,%d", o.rect[j][i][0], o.rect[j][i][1], o.rect[j][i][2], o.rect[j][i][3]);
      JIHAD_GPU_LOG("[jihad-gpu] overview: window %d of %d at rows %d..%d done %ld ms after its post, %d of %d half rows taken, %d fixed or stuck rects%s%s\n",
                    j + 1, o.nWin, T, T + 2 * half, (long)(now - o.tPost), taken, half, o.nRect[j], o.nRect[j] ? " (from the view):" : "", rs);
    }
    if (o.inFlight > 0) return true;
    mOvScratch.reset(); mOvScratchBytes = 0;
    if (o.dead) { o = Overview(); std::vector<unsigned char>().swap(mOvParts); return false; }
    if (o.ok) {
      int cov = 0;
      for (int k = 0; k < o.rows; k++) cov += mOvRowOk[k];
      // the rows left out, as card rows (the first eight runs)
      char us[200] = "";
      for (int k = 0, n = 0, runs = 0; k < o.rows && runs < 8 && n < (int)sizeof(us) - 24; k++) {
        if (mOvRowOk[k] || (k > 0 && !mOvRowOk[k - 1])) continue;
        int e = k;
        while (e < o.rows && !mOvRowOk[e]) e++;
        n += snprintf(us + n, sizeof(us) - n, " %d..%d", o.top + 2 * k, o.top + 2 * e);
        ++runs;
      }
      if (cov < o.rows) JIHAD_GPU_LOG("[jihad-gpu] overview: rows left out (no tile drew them):%s\n", us);
      JIHAD_GPU_LOG("[jihad-gpu] overview: built %ld ms after the zoom in, rows %d..%d of the page at %.4f (%d of %d half rows covered, %zu KB and %zu KB of parts)\n",
                    (long)(now - o.t0), o.top, o.top + 2 * o.rows, o.zoom, cov, o.rows, mOvPx.size() / 1024, mOvParts.size() / 1024);
      // device rounds: JIHAD_GPU_OVERVIEW_DUMP=<path>, the overview as built (w x rows B8G8R8A8: delete it at once)
      static const char* sDump = getenv("JIHAD_GPU_OVERVIEW_DUMP");
      if (sDump) {
        if (FILE* f = fopen(sDump, "wb")) { fwrite(mOvPx.data(), 1, mOvPx.size(), f); fclose(f); }
        JIHAD_GPU_LOG("[jihad-gpu] overview: dumped %dx%d to %s\n", o.w, o.rows, sDump);
      }
    }
    return false;
  }
  if (!zb.ok) return false;
  const bool fresh = o.forSeq != zb.pubSeq;
  if (!fresh && o.tried) return false;   // posted, or given up, for this kept frame
  if (!mPage->GpuPath() || !mPage->OverviewReady() || mFrozen || mDisplayOff || !S.ok || S.popups || mXFailures >= 3 || mGpuRootless) return false;
  // the tree is the zoom in's old one only until the paint at the new resolution: once that is in, no job
  if (mXTreeRes > 1.0005) { o = Overview(); o.forSeq = zb.pubSeq; o.tried = true; return false; }
  // the card is zoomed in past a resolution of 1 (else nothing will replace the tiles, and no zoom back needs it)
  double wantZoom;
  int64_t wantMs, zoomMs;
  { std::lock_guard<std::mutex> l(jihadWantLock()); wantZoom = mXWant.seq ? mXWant.zoom : 0.0; wantMs = mXWant.ms; zoomMs = mXZoomWantMs; }
  if (GoannaRenderPage::GpuResolutionFor(wantZoom) <= 1.0005f) return false;
  // due: looked at again every few ms until it can start, for 2 s at most (a zoom whose paint never changes the
  // tree's resolution)
  if (mOvDueSeq != zb.pubSeq) { mOvDueSeq = zb.pubSeq; mOvDueMs = now; }
  else if (now - mOvDueMs > 2000) { o = Overview(); o.forSeq = zb.pubSeq; o.tried = true; return false; }
  // the card shows the zoom in (its first frame is out: the jobs do not hold it back), no frame of the lanes is in
  // flight, and the card has been still for 40 ms (a pinch's frames go first; a double tap's zoom is one command)
  if (mXJob.on || mXJob2.on || !mGpuJobs.empty() || now - wantMs < 40) return true;
  int shown = -1;
  for (int i = 0; i < 3; ++i) if (S.keys[i] == mShownKey && S.base[i]) shown = i;
  if (shown < 0 || fabs(((const BrowserOffscreenInfo*)S.base[shown])->contentZoom - wantZoom) > 1e-4) return true;
  // the kept frame's own window first, then the one below it and the one above (a pan goes down more often), those
  // within the page; the parts at the kept frame's own scroll
  // the windows overlap by 32 card rows: a window's last rows sit at its clip's edge and read uncovered (r v4)
  const int Hs = S.frameH, os = S.os, step = (Hs / 2) * 2 - 32;
  o = Overview();
  std::vector<unsigned char>().swap(mOvParts);
  o.forSeq = zb.pubSeq; o.tried = true;
  if (zb.w != S.w || zb.h != Hs || zb.contentH != S.contentH || step < 64 || S.w < 4) return false;
  const long pageRows = S.contentH > 0 ? (long)ceil((double)S.contentH * zb.zoom) : 0;
  const int tops[3] = { zb.y, zb.y + step, zb.y - step };
  for (int k = 0; k < 3; k++) {
    if (k > 0 && (tops[k] + step <= 0 || (pageRows > 0 && tops[k] >= pageRows))) continue;
    o.winTop[o.nWin++] = tops[k];
  }
  int lo = o.winTop[0], hi = o.winTop[0] + step + 32;
  for (int k = 1; k < o.nWin; k++) { lo = std::min(lo, o.winTop[k]); hi = std::max(hi, o.winTop[k] + step + 32); }
  o.zoom = zb.zoom; o.x = zb.x; o.top = lo; o.w = S.w / 2; o.rows = (hi - lo) / 2;
  o.frameH = Hs; o.os = os; o.t0 = zoomMs ? zoomMs : now; o.tPost = now;
  mOvPx.assign((size_t)o.w * o.rows * 4, 0xFF);
  mOvRowOk.assign(o.rows, 0);
  // the parts' whole frame at the scratch's start, then each window's half frame (the engine writes no row past
  // the rows a bands-only job asks for)
  const size_t stride = (size_t)S.w * 4, frame = stride * Hs, halfFrame = stride * (Hs / 2);
  o.off[o.nWin] = 0;
  for (int k = 0; k < o.nWin; k++) o.off[k] = frame + halfFrame * k;
  mOvScratchBytes = frame + halfFrame * o.nWin;
  mOvScratch.reset(new unsigned char[mOvScratchBytes]);   // not cleared: each job's rows are written before they are read
  const int order[5] = { 0, o.nWin, 1, 2, 3 };   // the kept frame's window, the parts, then the others
  for (int n = 0; n <= o.nWin; n++) {
    const int j = order[n];
    if (j > o.nWin) continue;
    const bool parts = j == o.nWin;
    // the view: half the zoom (the parts: the zoom itself), the card's scroll at the job's view (its top os rows
    // above it, as a frame's)
    const int T = parts ? o.winTop[0] : o.winTop[j];
    const double view[5] = { parts ? o.zoom : o.zoom / 2.0, 0.0, -(double)os / o.zoom, (double)o.x / o.zoom, (double)(T + os) / o.zoom };
    const uint32_t token = mPage->ComposePost(mOvScratch.get() + o.off[j], mOvScratchBytes - o.off[j], Hs, 0, parts ? Hs : Hs / 2, 0, 0, 0,
                                              nullptr, 0, false, view, 0, -1, false, true, true, !parts, parts);
    if (!token) { JIHAD_GPU_LOG("[jihad-gpu] overview: the compositor took no job %d\n", j + 1); break; }
    o.token[j] = token; o.out[j] = true; ++o.inFlight;
    mXLastPostToken = token;   // the newest composite is not a published frame
  }
  if (!o.inFlight) { mOvScratch.reset(); mOvScratchBytes = 0; return false; }
  JIHAD_GPU_LOG("[jihad-gpu] overview: %d windows and the parts posted %ld ms after the zoom in\n", o.nWin, (long)(now - o.t0));
  return true;
}

// T-504: the overview is of this zoom and this kept frame, the frame's geometry is the one it was made for, the
// card's view rows are covered, and the fixed and stuck parts have a place at the card's new position
bool BrowserPageGoanna::overviewCovers(double Z, const XWant& want) const {
  const Overview& o = mOv;
  const XSnap& S = mXSnap;
  const ZoomBack& zb = mZoomBack;
  if (!o.ok || !o.partsDone || !zb.ok || o.forSeq != zb.pubSeq || fabs(o.zoom - Z) > 1e-4 || want.x != o.x || S.frameH != o.frameH ||
      S.os != o.os || S.w / 2 != o.w || mOvPx.size() != (size_t)o.w * o.rows * 4 || mOvRowOk.size() != (size_t)o.rows)
    return false;
  if (want.y < o.top) return false;
  const int h0 = (want.y - o.top) / 2, h1 = (want.y + S.h - 1 - o.top) / 2;
  if (h1 >= o.rows) return false;
  for (int k = h0; k <= h1; k++) {
    if (!mOvRowOk[k]) {
      JIHAD_GPU_LOG("[jihad-gpu] overview: the card's row %d is not in it (no tile drew it)\n", o.top + 2 * k);
      return false;
    }
  }
  int dst[4][4];
  if (overviewPlace(want, dst)) return true;
  JIHAD_GPU_LOG("[jihad-gpu] overview: no place for the fixed and stuck parts at the view %d\n", want.y);
  return false;
}

// T-504: where each fixed and stuck part goes on the card at its new position (dst: frame px, y from the view).
// Each window lists them where they sit at its view; the engine counts a sticky part within its probe (1024 px for
// these jobs) as stuck, so a sidebar still in the flow is listed too. A part is matched in a window by its columns
// and height, one to one, the nearest in y. From the two windows whose views the card's lies between (past the
// outermost, the outermost and the next one), a part is where both have it (held), or moves with the page in
// both, or, lower in the first and higher in the second, moves with the page until it sticks (a sticky top:
// Wikipedia's sidebars near the page's top). Any other case, or a part a window lacks, makes no frame.
bool BrowserPageGoanna::overviewPlace(const XWant& want, int dst[4][4]) const {
  const Overview& o = mOv;
  if (!o.partsDone) return false;
  int ks[4], nk = 0;   // the windows done, by their view
  for (int k = 0; k < o.nWin; k++) if (o.winDone[k]) ks[nk++] = k;
  std::sort(ks, ks + nk, [&](int p, int q) { return o.winTop[p] < o.winTop[q]; });
  if (nk == 0) return false;
  auto view = [&](int k) { return o.winTop[k] + o.os; };
  int a = -1, b = -1;
  for (int i = 0; i < nk; i++) {
    if (view(ks[i]) <= want.y) a = i;
    if (view(ks[i]) >= want.y && b < 0) b = i;
  }
  if (a < 0 || b < 0) {   // past the outermost window: it and the next one in
    if (nk < 2) { if (want.y != view(ks[0])) return false; a = b = 0; }
    else if (a < 0) { a = 0; b = 1; }
    else { a = nk - 2; b = nk - 1; }
  }
  const int ka = ks[a], kb = ks[b], va = view(ka), vb = view(kb);
  if (o.nRect[ka] != o.nParts || o.nRect[kb] != o.nParts) return false;
  // one to one: each part takes the nearest unused rect of the same columns and height
  auto match = [&](int k, int* idx) {
    bool used[4] = {};
    for (int i = 0; i < o.nParts; i++) {
      const int* p = o.part[i];
      int best = -1, bd = 1 << 30;
      for (int j = 0; j < o.nRect[k]; j++) {
        const int* q = o.rect[k][j];
        if (used[j] || abs(q[0] - p[0]) > 4 || abs(q[2] - p[2]) > 4 || abs((q[3] - q[1]) - (p[3] - p[1])) > 6) continue;
        const int d = abs(q[1] - p[1]);
        if (d < bd) { bd = d; best = j; }
      }
      if (best < 0) return false;
      used[best] = true; idx[i] = best;
    }
    return true;
  };
  int ia[4], ib[4];
  if (!match(ka, ia) || !match(kb, ib)) return false;
  for (int i = 0; i < o.nParts; i++) {
    const int ya = o.rect[ka][ia[i]][1], yb = o.rect[kb][ib[i]][1];
    int y;
    if (ka == kb || abs(ya - yb) <= 4) y = (want.y - va <= vb - want.y) ? ya : yb;   // held
    else if (abs((ya - yb) - (vb - va)) <= 4) y = ya - (want.y - va);                 // with the page
    else if (ya > yb && ya - yb < vb - va) y = std::max(ya - (want.y - va), yb);      // with the page until it sticks
    else return false;
    if (abs(y - o.part[i][1]) <= 4) y = o.part[i][1];   // held where the kept frame's scroll has it
    dst[i][0] = o.part[i][0]; dst[i][2] = o.part[i][2];
    dst[i][1] = y; dst[i][3] = y + (o.part[i][3] - o.part[i][1]);
  }
  return true;
}

// T-504: the frame at the card's view drawn from the overview at twice its size (each row and column between two of
// the overview's averaged), the fixed and stuck parts drawn over it with their alpha where they sit at the card's
// new position; each row made in a buffer and written to the slot whole
__attribute__((optimize("O2"))) void BrowserPageGoanna::overviewFill(unsigned char* dst, const XWant& want, GoannaRenderPage::ComposeResult* held) {
  const Overview& o = mOv;
  const XSnap& S = mXSnap;
  const int W = S.w, H = S.frameH, fy = want.y - S.os;
  static std::vector<uint32_t> sRows;   // three rows: two widened, one made (the express thread's alone)
  if (sRows.size() < (size_t)W * 3) sRows.resize((size_t)W * 3);
  uint32_t* buf[2] = { sRows.data(), sRows.data() + W };
  uint32_t* line = sRows.data() + 2 * W;
  int held2[2] = { -1, -1 };   // the overview rows buf[0] and buf[1] hold
  const uint32_t* ov = (const uint32_t*)mOvPx.data();
  const int n = std::min(o.w, W / 2);
  auto widened = [&](int hr) -> const uint32_t* {
    for (int k = 0; k < 2; k++) if (held2[k] == hr) return buf[k];
    const int k = held2[0] == hr - 1 ? 1 : 0;   // rows go down: keep the one above
    uint32_t* out = buf[k];
    const uint32_t* sp = ov + (size_t)hr * o.w;
    for (int i = 0; i + 1 < n; i++) { const uint32_t p = sp[i], q = sp[i + 1]; out[2 * i] = p; out[2 * i + 1] = jihadAvgPx(p, q); }
    for (int c = 2 * (n - 1); c < W; c++) out[c] = sp[n - 1];
    held2[k] = hr;
    return out;
  };
  auto covered = [&](int hr) { return hr >= 0 && hr < o.rows && mOvRowOk[hr]; };
  int at[4][4], nP = 0;   // the parts' rects in this frame (frame rows)
  held->nStuck = 0;
  if (overviewPlace(want, at)) {
    nP = o.nParts;
    for (int i = 0; i < nP; i++) { at[i][1] += S.os; at[i][3] += S.os; }
  }
  for (int r = 0; r < H; r++) {
    const int f = fy + r - o.top, hr = f >= 0 ? f / 2 : -1;
    if (!covered(hr)) for (int c = 0; c < W; c++) line[c] = 0xFFFFFFFFu;   // overscan past it
    else if (!(f & 1) || !covered(hr + 1)) memcpy(line, widened(hr), (size_t)W * 4);
    else {
      const uint32_t* e1 = widened(hr);
      const uint32_t* e2 = widened(hr + 1);
      for (int c = 0; c < W; c++) line[c] = jihadAvgPx(e1[c], e2[c]);
    }
    // the parts over it: premultiplied, so out = part + out * (1 - alpha)
    for (int i = 0; i < nP; i++) {
      if (r < at[i][1] || r >= at[i][3]) continue;
      const int pw = o.part[i][2] - o.part[i][0];
      const uint32_t* pp = (const uint32_t*)(mOvParts.data() + o.partOff[i]) + (size_t)(r - at[i][1]) * pw;
      const int x0 = std::max(0, at[i][0]), x1 = std::min(W, at[i][2]);
      for (int x = x0; x < x1; x++) {
        const uint32_t s = pp[x - at[i][0]], a = s >> 24;
        if (a == 255) { line[x] = s; continue; }
        if (a == 0) continue;
        const uint32_t d = line[x], ia = 255 - a;
        const uint32_t rb = (((d & 0x00FF00FFu) * ia + 0x00800080u) >> 8) & 0x00FF00FFu;
        const uint32_t g = (((d >> 8) & 0xFFu) * ia + 0x80u) >> 8;
        line[x] = 0xFF000000u | (((s & 0x00FF00FFu) + rb) & 0x00FF00FFu) | ((((s >> 8) & 0xFFu) + g) << 8);
      }
    }
    memcpy(dst + (size_t)r * W * 4, line, (size_t)W * 4);
  }
  // the card holds the parts where this frame drew them during a pan (T-544)
  for (int i = 0; i < nP && held->nStuck < 4; i++) {
    const int y0 = std::max(0, at[i][1]), y1 = std::min(H, at[i][3]);
    if (y1 <= y0) continue;
    int* hs = held->stuck[held->nStuck++];
    hs[0] = std::max(0, at[i][0]); hs[1] = y0; hs[2] = std::min(W, at[i][2]); hs[3] = y1;
  }
}

void BrowserPageGoanna::overviewDrop() {
  if (mOv.inFlight > 0) { mOv.dead = true; mOv.ok = false; mOv.partsDone = false; }   // they finish into the scratch, nothing kept
  else mOv = Overview();
  std::vector<unsigned char>().swap(mOvPx);
  std::vector<unsigned char>().swap(mOvRowOk);
  std::vector<unsigned char>().swap(mOvParts);
}

void BrowserPageGoanna::overviewForget() {
  if (mOv.inFlight > 0) {
    // forgotten jobs write nothing once cancelled, but a read already with the read thread may: the scratch is
    // freed later (jihadOvSweep)
    for (int j = 0; j <= mOv.nWin && j < 5; j++) if (mOv.out[j] && mPage) mPage->ComposeForget(mOv.token[j]);
    if (!sOvGraves) sOvGraves = new std::vector<JihadOvGrave>();
    sOvGraves->push_back(JihadOvGrave{ mOvScratch.release(), jihadNowMs() + 10000 });
  }
  mOvScratch.reset(); mOvScratchBytes = 0;
  mOv = Overview();
  std::vector<unsigned char>().swap(mOvPx);
  std::vector<unsigned char>().swap(mOvRowOk);
  std::vector<unsigned char>().swap(mOvParts);
}

// T-505 (the owner's CPU/GPU split): the parts on the CPU (see BrowserPageGoanna.h, PartsPic)
bool BrowserPageGoanna::cpuPartsOn() const {
  // on (the owner, 2026-10-26); JIHAD_GPU_CPU_PARTS=0 or the gate file <state>/no-cpu-parts (read once) turns it off
  static const bool sOn = [] {
    const char* e = getenv("JIHAD_GPU_CPU_PARTS");
    if (e && !strcmp(e, "0")) return false;
    const std::string sd = jihad::RuntimeStateDir();
    return sd.empty() || access((sd + "/no-cpu-parts").c_str(), F_OK) != 0;
  }();
  return sOn && !mPartsOff && mPage && mPage->GpuPath() && mPage->PartsReady() && !mGpuRootless;
}

bool BrowserPageGoanna::cpuPartsFor() const {
  return cpuPartsOn() && jihadNowMs() >= mPartsOffUntil;
}

// T-505 (per part): the engine is sent the signatures of the part pictures held and reads only the rects it lacks — on
// by default (the owner, 2026-11-03, by the numbers: desktop Wikipedia 11.4 against 10.8 fps by finger); JIHAD_GPU_PARTS_PER=0
// or the gate file <state>/no-parts-per (read once) turns it off: every part read when the whole signature moved (E2's
// rule). The pictures are kept by part either way
bool BrowserPageGoanna::partsPerRect() const {
  static const bool sOn = [] {
    const char* e = getenv("JIHAD_GPU_PARTS_PER");
    if (e) return strcmp(e, "0") != 0;
    const std::string sd = jihad::RuntimeStateDir();
    return sd.empty() || access((sd + "/no-parts-per").c_str(), F_OK) != 0;
  }();
  return sOn;
}

int BrowserPageGoanna::partsHaveList(uint32_t* out, int cap) const {
  if (!partsPerRect()) return -1;
  if (mPicForce) return 0;   // a frame found no picture of a part: every rect read
  int n = 0;
  for (int k = 0; k < kPartPics && n < cap; k++) if (mPartPics[k].ok) out[n++] = mPartPics[k].sig;
  return n;
}

const BrowserPageGoanna::SlotParts* BrowserPageGoanna::slotRecord(int slot, uint32_t serial) const {
  if (slot < 0 || slot >= 3 || !serial) return nullptr;
  if (mSlotParts[slot].kind == 1 && mSlotParts[slot].serial == serial) return &mSlotParts[slot];
  if (mSlotPrev[slot].kind == 1 && mSlotPrev[slot].serial == serial) return &mSlotPrev[slot];
  return nullptr;
}

// the parts buffers (E2): one lent to each job without its parts, by token
unsigned char* BrowserPageGoanna::partsBufTake() {
  const int64_t now = jihadNowMs();
  for (size_t i = 0; i < mPartsLent.size();) {   // a job forgotten in flight: its buffer back after 10 s
    if (now - mPartsLent[i].since > 10000) { mPartsFree.push_back(mPartsLent[i].buf); mPartsLent[i] = mPartsLent.back(); mPartsLent.pop_back(); }
    else ++i;
  }
  if (!mPartsFree.empty()) { unsigned char* b = mPartsFree.back(); mPartsFree.pop_back(); return b; }
  return new (std::nothrow) unsigned char[kPartsCap];
}

void BrowserPageGoanna::partsBufLend(unsigned char* buf, uint32_t token) {
  if (!buf) return;
  if (!token) { mPartsFree.push_back(buf); return; }
  mPartsLent.push_back(PartsLend{ buf, token, jihadNowMs() });
}

unsigned char* BrowserPageGoanna::partsBufOf(uint32_t token) {
  for (const PartsLend& l : mPartsLent) if (l.token == token) return l.buf;
  return nullptr;
}

void BrowserPageGoanna::partsBufReturn(uint32_t token) {
  for (size_t i = 0; i < mPartsLent.size(); i++) {
    if (mPartsLent[i].token != token) continue;
    if (mPartsFree.size() < 4) mPartsFree.push_back(mPartsLent[i].buf); else delete[] mPartsLent[i].buf;
    mPartsLent[i] = mPartsLent.back(); mPartsLent.pop_back();
    return;
  }
}

void BrowserPageGoanna::partsBufsBury() {
  for (unsigned char* b : mPartsFree) delete[] b;
  mPartsFree.clear();
  if (!mPartsLent.empty() && !sOvGraves) sOvGraves = new std::vector<JihadOvGrave>();
  for (const PartsLend& l : mPartsLent) sOvGraves->push_back(JihadOvGrave{ l.buf, jihadNowMs() + 10000 });   // a late pass may still write
  mPartsLent.clear();
}

// A frame composed without its parts, in its slot: the pictures its job read (the rects the pass read, packed in rect
// order) go into the cache by their signature; each of the frame's parts is drawn over it from the picture of that
// part's own signature (premultiplied: out = part + out x (1 - alpha)); what lay beneath the parts of the frame it was
// built on back where they landed (outside the rows the job read: those are new); twoDeep (the express lane's second
// frame on the first in flight, review C1): what lay beneath the parts of THAT frame's base too, where they landed,
// outside the rows either job read — the first frame's pixels were copied while this thread dressed them, so every
// pixel its dress touches is put back from the records, whatever the copy caught. What lies beneath this frame's
// parts is kept. The outcome says why a frame was not dressed (it is then not shown).
__attribute__((optimize("O2"))) int BrowserPageGoanna::cpuPartsDress(int s, unsigned char* pixels, const GoannaRenderPage::ComposeResult& cr,
                                                                      int H, int w, int src, long srcY, int jobY, const unsigned char* buf,
                                                                      bool twoDeep) {
  if (cr.partsFlags & 1) return kPartsCovered;
  if (cr.partsFlags & 2) return kPartsTooBig;
  if (!cr.partsSigKnown) return kPartsNoPic;   // an engine without each rect's signature
  // this frame's parts (the engine's list, its order and sizes)
  int nf = 0, fr[4][4];
  size_t need = 0;
  for (int i = 0; i < cr.nStuck && i < 4; i++) {
    const int x0 = cr.stuck[i][0], y0 = cr.stuck[i][1], x1 = cr.stuck[i][2], y1 = cr.stuck[i][3];
    if (x0 < 0 || y0 < 0 || x1 > w || y1 > H || x1 <= x0 || y1 <= y0) return kPartsNoPic;   // not as the engine packs them
    fr[nf][0] = x0; fr[nf][1] = y0; fr[nf][2] = x1; fr[nf][3] = y1; nf++;
    need += (size_t)(x1 - x0) * (y1 - y0) * 4;
  }
  // (review F5) the pictures this frame holds already are the newest now, before the store makes room: a store must
  // not evict a picture this very frame draws
  for (int k = 0; k < nf; k++)
    for (int q = 0; q < kPartPics; q++)
      if (mPartPics[q].ok && mPartPics[q].sig == cr.partsSig[k]) mPartPics[q].used = ++mPicClock;
  // JIHAD_GPU_TEST_DRESS_HOLD=<pre|mid>:<ms> (device rounds, review F4): a first frame's dress held that long before
  // its restores (pre) or between its record and its draw (mid), so a second frame's copy of its slot catches the
  // dress where the double restore must cover it (under verify the reference's read parts the two otherwise)
  static const char* sHold = getenv("JIHAD_GPU_TEST_DRESS_HOLD");
  static const int sHoldMs = sHold && strchr(sHold, ':') ? atoi(strchr(sHold, ':') + 1) : 0;
  static const bool sHoldPre = sHold && !strncmp(sHold, "pre", 3), sHoldMid = sHold && !strncmp(sHold, "mid", 3);
  if (sHoldMs > 0 && sHoldPre && !twoDeep) usleep(sHoldMs * 1000);
  // the pictures its own job read, into the cache (a part's own slot, else an empty one, else the least used)
  if (cr.partsBytes > 0 && buf) {
    size_t readNeed = 0;
    for (int k = 0; k < nf; k++)
      if (cr.partsRead & (1 << k)) readNeed += (size_t)(fr[k][2] - fr[k][0]) * (fr[k][3] - fr[k][1]) * 4;
    if ((size_t)cr.partsBytes == readNeed && readNeed <= (size_t)kPartsCap) {
      size_t o = 0;
      for (int k = 0; k < nf; k++) {
        if (!(cr.partsRead & (1 << k))) continue;
        const int pw = fr[k][2] - fr[k][0], ph = fr[k][3] - fr[k][1];
        const size_t bytes = (size_t)pw * ph * 4;
        int at = -1;
        for (int q = 0; q < kPartPics && at < 0; q++) if (mPartPics[q].ok && mPartPics[q].sig == cr.partsSig[k]) at = q;
        if (at < 0) {
          at = 0;
          for (int q = 0; q < kPartPics; q++) {
            if (!mPartPics[q].ok) { at = q; break; }
            if (mPartPics[q].used < mPartPics[at].used) at = q;
          }
        }
        PartPic& np = mPartPics[at];
        np.sig = cr.partsSig[k]; np.w = pw; np.h = ph; np.ok = true;
        np.px.assign(buf + o, buf + o + bytes);
        np.used = ++mPicClock;
        o += bytes;
        static uint32_t sPicN = 0;
        if (sPicN++ < 40 || (sPicN % 50) == 0)
          JIHAD_GPU_LOG("[jihad-gpu] cpu parts: a picture of part %d (%dx%d, %zu KB, signature %08x) came with the frame (mask %x of %d parts)\n",
                        k, pw, ph, bytes / 1024, np.sig, cr.partsRead, nf);
      }
    } else {
      static uint32_t sBadN = 0;
      if (sBadN++ < 20) JIHAD_GPU_LOG("[jihad-gpu] cpu parts: the pass's %d bytes are not the read rects' %zu (mask %x): not kept\n", cr.partsBytes, readNeed, cr.partsRead);
    }
  }
  // each part's picture, by its signature and size
  const PartPic* pics[4] = { nullptr, nullptr, nullptr, nullptr };
  for (int k = 0; k < nf; k++) {
    for (int q = 0; q < kPartPics && !pics[k]; q++) {
      const PartPic& p = mPartPics[q];
      if (p.ok && p.sig == cr.partsSig[k] && p.w == fr[k][2] - fr[k][0] && p.h == fr[k][3] - fr[k][1]) pics[k] = &p;
    }
    if (!pics[k]) return kPartsNoPic;
  }
  const long y = cr.frameYValid ? cr.frameY : jobY;
  auto readRow = [&](long r) { return (r >= cr.readLo && r < cr.readHi) || (r >= cr.read2Lo && r < cr.read2Hi); };
  // what lay beneath the old frame's parts, where they landed, outside the rows read
  int putBack = 0, putBack2 = 0, baseN = 0, baseR[4] = { 0, 0, 0, 0 };
  uint32_t baseProbe = 0, usedSerial = 0;
  long d = 0;
  size_t baseBytes = 0;
  if (src >= 0) {
    const SlotParts& sp = mSlotParts[src];
    if (sp.kind != 1) return kPartsNoBase;
    d = y - srcY;
    baseN = sp.n; baseBytes = sp.beneath.size(); usedSerial = sp.serial;
    if (sp.n > 0) for (int c = 0; c < 4; c++) baseR[c] = sp.r[0][c];
    if (sp.n > 0 && sp.beneath.size() >= (size_t)(sp.r[0][2] - sp.r[0][0]) * 4 * 2)   // a pixel of the record's second row (what lay beneath the part's top)
      memcpy(&baseProbe, sp.beneath.data() + (size_t)(sp.r[0][2] - sp.r[0][0]) * 4 + 100 * 4, 4);
    if (twoDeep && sp.baseSlot >= 0) {
      // the base's base: its record (by serial: a newer frame may have taken its slot) and the shift the base was built with
      const SlotParts* xp = slotRecord(sp.baseSlot, sp.baseSerial);
      if (!xp) return kPartsNoBase;
      const long dA = sp.y - sp.baseY, d2 = d + dA;
      auto readRowA = [&](long r) { return (r >= sp.readLo && r < sp.readHi) || (r >= sp.read2Lo && r < sp.read2Hi); };   // in the base's frame
      for (int k = xp->n - 1; k >= 0; k--) {
        const int x0 = xp->r[k][0], x1 = xp->r[k][2], rw = x1 - x0;
        for (int yy = xp->r[k][1]; yy < xp->r[k][3]; yy++) {
          const long ny = yy - d2;
          if (ny < 0 || ny >= H || readRow(ny) || readRowA(ny + d)) continue;
          memcpy(pixels + ((size_t)ny * w + x0) * 4, xp->beneath.data() + xp->off[k] + (size_t)(yy - xp->r[k][1]) * rw * 4, (size_t)rw * 4);
          putBack2++;
        }
      }
    }
    for (int k = sp.n - 1; k >= 0; k--) {   // (review F3) the first recorded last: where rects overlap, its record is the oldest
      const int x0 = sp.r[k][0], x1 = sp.r[k][2], rw = x1 - x0;
      for (int yy = sp.r[k][1]; yy < sp.r[k][3]; yy++) {
        const long ny = yy - d;
        if (ny < 0 || ny >= H || readRow(ny)) continue;
        memcpy(pixels + ((size_t)ny * w + x0) * 4, sp.beneath.data() + sp.off[k] + (size_t)(yy - sp.r[k][1]) * rw * 4, (size_t)rw * 4);
        putBack++;
      }
    }
  }
  {
    // the restore, frame by frame (the long page's first shifted frame kept the base's header where it landed, 2026-11-02)
    static uint32_t sDressN = 0;
    if (sDressN++ < 80 || (sDressN % 50) == 0)
      JIHAD_GPU_LOG("[jihad-gpu] cpu parts: slot %d (y %ld, frameY %ld/%d) dressed on slot %d (y %ld; %d parts, first %d,%d..%d,%d, %zu B beneath, (100,1)=%08x): d %ld, read %ld..%ld %ld..%ld, %d rows put back%s%d; its own %d parts, first %d,%d..%d,%d (sig %08x)\n",
                    s, (long)jobY, (long)cr.frameY, (int)cr.frameYValid, src, srcY, baseN, baseR[0], baseR[1], baseR[2], baseR[3], baseBytes, baseProbe, d,
                    cr.readLo, cr.readHi, cr.read2Lo, cr.read2Hi, putBack, twoDeep ? ", two deep: its base's " : " (", twoDeep ? putBack2 : 0,
                    nf, nf > 0 ? fr[0][0] : 0, nf > 0 ? fr[0][1] : 0, nf > 0 ? fr[0][2] : 0, nf > 0 ? fr[0][3] : 0, nf > 0 ? cr.partsSig[0] : 0u);
  }
  for (int k = 0; k < nf; k++) const_cast<PartPic*>(pics[k])->used = ++mPicClock;
  // this frame's record (the slot's last one kept aside: a frame built on this one in flight restores from it too);
  // what lies beneath kept (every part's before any is drawn: where two rects overlap, the second's record would hold
  // the first's drawn pixels, review F3), then the parts drawn over it
  mSlotPrev[s] = std::move(mSlotParts[s]);
  SlotParts& dp = mSlotParts[s];
  dp = SlotParts();
  dp.beneath.resize(need);
  size_t at = 0;
  for (int i = 0; i < nf; i++) {
    const int x0 = fr[i][0], rw = fr[i][2] - x0;
    dp.off[i] = at;
    for (int c = 0; c < 4; c++) dp.r[i][c] = fr[i][c];
    for (int yy = fr[i][1]; yy < fr[i][3]; yy++, at += (size_t)rw * 4)
      memcpy(dp.beneath.data() + at, pixels + ((size_t)yy * w + x0) * 4, (size_t)rw * 4);
  }
  if (sHoldMs > 0 && sHoldMid && !twoDeep) usleep(sHoldMs * 1000);   // (review F4) between the record and the draw
  for (int i = 0; i < nf; i++) {
    const int x0 = fr[i][0], rw = fr[i][2] - x0;
    const unsigned char* ppx = pics[i]->px.data();
    for (int yy = fr[i][1]; yy < fr[i][3]; yy++) {
      uint32_t* row = (uint32_t*)(pixels + ((size_t)yy * w + x0) * 4);
      const uint32_t* pp = (const uint32_t*)ppx + (size_t)(yy - fr[i][1]) * rw;
      for (int x = 0; x < rw; x++) {
        const uint32_t sv = pp[x], a = sv >> 24;
        if (a == 255) { row[x] = sv; continue; }
        if (a == 0) continue;
        const uint32_t dv = row[x], ia = 255 - a;
        const uint32_t rb = (((dv & 0x00FF00FFu) * ia + 0x00800080u) >> 8) & 0x00FF00FFu;
        const uint32_t g = (((dv >> 8) & 0xFFu) * ia + 0x80u) >> 8;
        row[x] = 0xFF000000u | (((sv & 0x00FF00FFu) + rb) & 0x00FF00FFu) | ((((sv >> 8) & 0xFFu) + g) << 8);
      }
    }
  }
  dp.n = nf; dp.kind = 1;
  dp.y = y; dp.baseSlot = src; dp.baseY = srcY; dp.baseSerial = usedSerial;
  dp.readLo = cr.readLo; dp.readHi = cr.readHi; dp.read2Lo = cr.read2Lo; dp.read2Hi = cr.read2Hi;
  dp.serial = ++mSlotSerial;
  if (!dp.serial) dp.serial = ++mSlotSerial;
  mPicNewest = cr.partsGen; mPicHave = true; mPicForce = false;
  mPartsMissRun = 0;
  return kPartsDressed;
}

// A frame not dressed is not shown. No picture of its parts: the next job asks for one (and three in a row turn the
// parts back to the engine's for the document); a content layer above a part (a popup over a fixed bar, a page over a
// fixed background): the engine's parts for 2 s, for the document after three; the parts too big: the engine's
void BrowserPageGoanna::cpuPartsRefused(int outcome, int nStuck) {
  static uint32_t sN = 0;
  const char* why = outcome == kPartsNoPic ? "no picture of its parts" : outcome == kPartsNoBase ? "its base's record gone"
                  : outcome == kPartsCovered ? "a content layer above a part" : "the parts too big";
  if (sN++ < 20 || (sN % 50) == 0) JIHAD_GPU_LOG("[jihad-gpu] cpu parts: the frame not shown (%s; %d parts)\n", why, nStuck);
  if (outcome == kPartsNoPic) {
    mPicForce = true;
    if (++mPartsMissRun >= 3 && !mPartsOff) {
      mPartsOff = true;
      JIHAD_GPU_LOG("[jihad-gpu] cpu parts off for this page: three frames in a row without a picture of their parts\n");
      cpuPartsForget();
    }
  } else if (outcome == kPartsCovered) {
    mPartsOffUntil = jihadNowMs() + 2000;
    if (++mPartsCovers >= 3 && !mPartsOff) {
      mPartsOff = true;
      JIHAD_GPU_LOG("[jihad-gpu] cpu parts off for this page: content drawn above its parts three times\n");
      cpuPartsForget();
    }
  } else if (outcome == kPartsTooBig && !mPartsOff) {
    mPartsOff = true;
    JIHAD_GPU_LOG("[jihad-gpu] cpu parts off for this page: the parts are too big\n");
    cpuPartsForget();
  }
}

void BrowserPageGoanna::cpuPartsForget() {
  for (int k = 0; k < kPartPics; k++) { mPartPics[k] = PartPic(); }
  mPicHave = false; mPicForce = false;
  // a slot holding parts drawn on the CPU is no base for either kind any more
  for (int i = 0; i < 3; i++) {
    if (mSlotParts[i].kind == 1) mSlotParts[i].kind = -1;
    std::vector<unsigned char>().swap(mSlotParts[i].beneath);
    mSlotPrev[i] = SlotParts();
  }
}

// The inject pan (JihadBrowserServer) used to send the card's scroll commands to the daemon itself; the card's
// own view did not move, so a person watching saw the frames for each position drawn into a still view (the
// page's column still, only the sticky sidebars changing: the owner, 2026-10-26). Now it tells the CARD to scroll
// each step: the card's scroller moves its view and sends the daemon the same setScrollPosition a finger's drag
// sends (BrowserAdapter::scrollTo), so the card drives the pan as under a finger, and redraws as then. (Sending
// both made two sources of the scroll: the card's report of a step arrived after the next step, and the daemon
// saw the page go back and forth.) Not an echo: the daemon's echo marks are left alone.
void BrowserPageGoanna::debugCardFollow(int zoomedY) {
  const double z = (mZoom >= 0.05 && mZoom <= 20.0) ? mZoom : 1.0;
  mSink.msgScrolledTo((int)(mAdapterScrollX / z + 0.5), (int)(zoomedY / z + 0.5));
}

void BrowserPageGoanna::debugCardScrollTo(int x, int y) {
  fprintf(stderr, "[jihad-bs] scrolledTo -> card: %d,%d (the inject channel)\n", x, y);
  mSink.msgScrolledTo(x, y);
}

void BrowserPageGoanna::debugCardScroll(int* x, int* y) const {
  const double z = (mZoom >= 0.05 && mZoom <= 20.0) ? mZoom : 1.0;
  if (x) *x = (int)(mAdapterScrollX / z + 0.5);
  if (y) *y = (int)(mAdapterScrollY / z + 0.5);
}

void BrowserPageGoanna::setScrollPosition(int x, int y) {
  if (!mPage) return;
  if (mPage->GpuPath() && !getenv("JIHAD_GPU_OLD_SCROLL") &&
      jihadNowMs() - mGpuEchoMs < 1500 && std::abs(x - mGpuEchoX) <= 2 && std::abs(y - mGpuEchoY) <= 2) {
    // T-502: the card following a scroll the page made (our own msgScrolledTo): not a pan. The
    // engine is already there (or further on); frames follow it.
    mAdapterScrollX = x; mAdapterScrollY = y;
    gpuDisengage(false);
    mNeedsPaint = true;
    return;
  }
  mLastScrollMs = jihadNowMs();   // a pan is in flight (see maybePaint)
  // T-714 m9: the card's answer to the reset (its scroll to the top, our msgScrolledTo(0,0) echoed) is no move of the
  // person's; a scroll anywhere else after a load's start is, and a handoff's end then leaves the view where they put it
  if (mHandoffView.valid && !mHandoffView.moved && (x != 0 || y != 0)) {
    mHandoffView.moved = true;
    fprintf(stderr, "[jihad-bs] after a load's start the card scrolled to %d,%d (kept at %d,%d): a move of the person's\n", x, y, mHandoffView.ax, mHandoffView.ay);
  }
  jihadDrag565Move();   // T-637
  if (mPage->GpuPath() && !getenv("JIHAD_GPU_OLD_SCROLL")) {
    // T-502: the compositor applies the card's scroll (CSS px = zoomed px over the zoom);
    // the engine is scrolled only to re-anchor the displayport (gpuScrollTo).
    double zg = (mZoom >= 0.05 && mZoom <= 20.0) ? mZoom : 1.0;
    // T-541: the scroll's speed from the card's stream of positions, smoothed; the displayport
    // gets a lead in the direction of travel of up to 1 height (what ~0.5 s of this speed
    // covers), 0 again once the stream stops (maybePaint).
    // T-567 (2026-11-03): the speed over the last 40..250 ms of positions, not over the gap to the one
    // message before: a busy main thread (desktop Wikipedia's first drags after a load: pumps of
    // 150-650 ms) hands the card's positions over in bursts 0-2 ms apart after a gap of 300 ms, which
    // read as 10-16 card px/ms then 0, and the lead flapped on and off two or three times a drag —
    // every flap a displayport change, a height of tiles painted and dropped on the main thread that
    // was already the slow one (the thread sampler: 100 % busy through every slow express frame).
    // The lead grows at once and shrinks only when the travel reverses or the stream has stopped
    // (maybePaint, 400 ms), never from one late message.
    {
      const int64_t now = mLastScrollMs;
      mVelRing[mVelN % kVelRing].t = now; mVelRing[mVelN % kVelRing].y = y; mVelN++;
      double v = 0.0; bool have = false;
      for (int k = 1; k < kVelRing && k < mVelN; ++k) {
        const VelSample& s = mVelRing[(mVelN - 1 - k) % kVelRing];
        const int64_t dt = now - s.t;
        if (dt > 250) break;
        if (dt >= 40) { v = (double)(y - s.y) / (double)dt; have = true; }   // the oldest within the window wins
      }
      if (have) mScrollVelY = 0.5 * mScrollVelY + 0.5 * v;
      const double hpx = mLastWinH > 0 ? (double)mLastWinH : (mPage->Height() > 0 ? (double)mPage->Height() : 1024.0);
      double lead = fabs(mScrollVelY) * 500.0 / hpx;
      if (lead > 1.0) lead = 1.0;   // on top of the height at rest: 2 heights ahead while flinging
      if (lead < 0.15) lead = 0.0;
      float up = (float)(mScrollVelY < 0 ? lead : 0.0), down = (float)(mScrollVelY > 0 ? lead : 0.0);
      if (up < mGpuLeadUp && down == 0.0f) up = mGpuLeadUp;         // the lead keeps until the travel reverses
      if (down < mGpuLeadDown && up == 0.0f) down = mGpuLeadDown;
      if (fabs(up - mGpuLeadUp) > 0.25 || fabs(down - mGpuLeadDown) > 0.25) {
        mGpuLeadUp = up; mGpuLeadDown = down; mPage->SetGpuLead(up, down);
        fprintf(stderr, "[jihad-bs] fling lead: up %.2f down %.2f heights (%.2f card px/ms)\n", up, down, mScrollVelY);
      }
    }
    mAdapterScrollX = x; mAdapterScrollY = y;
    mPage->SetRenderPan(0.0, 0.0);
    gpuScrollTo(x, y, zg);
    mNeedsPaint = true;
    return;
  }
  // The adapter's scroll (x,y) is in ZOOMED-content px (its mScrollPos / buffer space); the
  // engine scrolls in CSS px, so divide by the zoom — EXACTLY as setZoomAndScroll does. And keep
  // BrowserOffscreenInfo::renderedX/Y (= mAdapterScrollX/Y) in step so the adapter's composite pan
  // lines up (renderedX == mScrollPos => identity blit). Without this, a drag-pan AFTER a zoom fed
  // zoomed px straight to the CSS-px engine and left renderedX/Y stale, so panned/zoomed content
  // landed off-screen ("cut off"). At zoom==1 this is unchanged (x/1==x) so plain scroll, rotation
  // and first render are unaffected (Codex review 2026-07-26, Finding 2).
  double z = (mZoom >= 0.05 && mZoom <= 20.0) ? mZoom : 1.0;
  mAdapterScrollX = x; mAdapterScrollY = y;
  // Same zoom-aware routing as setZoomAndScroll: at z>1 pan the render's visual viewport (so
  // a drag while zoomed reaches the whole page in both axes) and park the engine scroll; at
  // z<=1 the javascript: engine scroll applies asynchronously (the scrolled-to message is
  // emitted from pump() once the offset actually moves, emitScrollIfChanged).
  if (z < 0.99 || z > 1.01) {
    // Zoomed (|z-1|>1%, so a near-1 fit like 1.0052 stays on the engine-scroll path below and
    // keeps window.onscroll/fixed/sticky correct for normal browsing): PURE visual-viewport pan
    // — this covers zoom-IN (z>1) and zoom-OUT (z<1, e.g. a wide fixed-width page fit into the
    // window). JihadRenderDocument renders an absolute DOCUMENT rect
    // (RENDER_DOCUMENT_RELATIVE), so the whole page is reachable in both axes with no engine
    // scroll and no display-list culling. Clamp the pan to the content so it can't drift into the
    // white margin past the page edge (Codex F6); mLastContentW/H staleness only affects the
    // clamp, not correctness (document-relative never goes blank). The engine scroll is left
    // untouched (the render ignores it) so no spurious scrolled-to echo corrupts the adapter's
    // pan (Codex F2).
    double vpX = x / z, vpY = y / z;                            // visual-viewport top-left, CSS px
    double vw = (double)mPage->Width() / z, vh = (double)mPage->Height() / z;  // visible CSS px @ zoom
    if (vpX < 0.0) vpX = 0.0;
    if (vpY < 0.0) vpY = 0.0;
    if (mLastContentW > 0 && vpX > mLastContentW - vw) vpX = (mLastContentW > vw) ? (mLastContentW - vw) : 0.0;
    if (mLastContentH > 0 && vpY > mLastContentH - vh) vpY = (mLastContentH > vh) ? (mLastContentH - vh) : 0.0;
    mPage->SetRenderPan(vpX, vpY);
  } else {
    mPage->SetRenderPan(0.0, 0.0);
    mPage->ScrollTo((int)(x / z), (int)(y / z));
  }
  // Coverage-aware repaint ("scrolling is still janky... optimize it", device 2026-08-02):
  // with overscan the last painted region usually already CONTAINS the pan target, and the
  // 2+-viewport repaint this used to force on every scroll message starved the
  // single-threaded daemon mid-drag (input, hit-tests and the engine scroll all queue
  // behind it). Repaint only when the viewport nears the painted region's edge (within
  // h/4) or leaves it — panning inside the buffer is exactly what the headroom is for.
  {
    long h2 = (long)mPage->Height();
    double Zc = (z >= 0.99 && z <= 1.01) ? 1.0 : z;   // the zoom the paint path would use
    // Covered by rows that may predate a change to the page (a sweep is owed) is not
    // covered: the viewport is repainted where it now is, so what is on screen is the page
    // as it stands and not as it was. The sweep itself waits for the pan to end.
    bool covered = panCovered(x, y) && mSweepLeft <= 0;
    if (!covered) mNeedsPaint = true;   // covered: keep whatever was already pending
    // T-133 INSTRUMENT: the white band on a VKB toggle, counted in ROWS instead of inferred.
    // This is the only point in the daemon holding the adapter's pan and the painted band in one
    // coordinate space, and the adapter's composite is a pure function of the two. handlePaint
    // computes sT = srcTop - renderedY + scrollY, then CLIPS the dst at whichever edge falls
    // outside the buffer (PGSurface path) or writes FILL = 0xffffffff (dstBuffer path). Rows above
    // mPaintedLo or below mPaintedHi are therefore never drawn, and an undrawn dst reads WHITE on
    // device, which is what handlePaint's own "VKB-whiteout" note records. gapTop/gapBot are those
    // row counts exactly.
    // Prints only when rows are actually missing: `covered` carries h/2 of slack, so !covered by
    // itself is the ordinary early-repaint trigger and proves nothing. sinceResize/dh separate the
    // two producers. A VKB toggle moves the ADAPTER's pan before the daemon can paint at the new
    // height (KineticScroller::setViewportDimensions re-runs constrain() against the new
    // bottomBoundary, so a GROW springs a bottom-of-page pan up by as much as dh), while a fling
    // that outran the overscan has no recent resize. Zoom-matched only, so a pinch cannot print a
    // row count computed at the wrong scale.
    if (mPaintedHi > mPaintedLo &&
        mPaintedZoom > Zc - 0.001 && mPaintedZoom < Zc + 0.001) {
      long gapTop = mPaintedLo - (long)y;
      long gapBot = ((long)y + h2) - mPaintedHi;
      if (gapTop > 0 || gapBot > 0) {
        // Bounded so a fling past the buffer edge cannot flood the log. A full /var freezes the
        // daemon log, and a frozen log has already read here as a live one.
        static int64_t sLastGapLogMs = 0;
        const int64_t gnow = jihadNowMs();
        if (gnow - sLastGapLogMs >= 100) {
          sLastGapLogMs = gnow;
          fprintf(stderr, "[jihad-bs] uncovered pan y=%d h=%ld band=[%ld,%ld) gapTop=%ld gapBot=%ld"
                          " sinceResize=%ldms dh=%d\n",
                  y, h2, mPaintedLo, mPaintedHi, gapTop > 0 ? gapTop : 0, gapBot > 0 ? gapBot : 0,
                  mLastWinResizeMs ? (long)(gnow - mLastWinResizeMs) : -1L, mLastWinResizeDh);
        }
      }
    }
  }
}

void BrowserPageGoanna::setZoomAndScroll(double zoom, int x, int y) {
  if (!mPage) return;
  // Trace what the CARD actually asks for. A zoom injected here for testing is immediately
  // overwritten by the card's next setZoomAndScroll, so the only way to see a real pinch is
  // to log the incoming values; "zoom is unreliable on about:addons" (device 2026-08-03)
  // cannot be told apart from "the card never asked for that zoom" without this. Rate-limited
  // to changes so a pan (which re-sends the same zoom every frame) does not flood the log.
  if (zoom != mLastLoggedZoom) {
    fprintf(stderr, "[jihad-bs] setZoomAndScroll zoom=%.4f (was %.4f) scroll=%d,%d\n",
            zoom, mLastLoggedZoom, x, y);
    mLastLoggedZoom = zoom;
    mGpuZoomCmdMs = jihadNowMs(); mGpuZoomDumpN++;   // T-504: JIHAD_GPU_ZOOM_DUMP's next file
  }
  mLastScrollMs = jihadNowMs();   // a pan is in flight (see maybePaint)
  if (mHandoffView.valid && !mHandoffView.moved && (x != 0 || y != 0)) {   // T-714 m9: as setScrollPosition
    mHandoffView.moved = true;
    fprintf(stderr, "[jihad-bs] after a load's start the card zoomed and scrolled to %d,%d (kept at %d,%d): a move of the person's\n", x, y, mHandoffView.ax, mHandoffView.ay);
  }
  jihadDrag565Move();   // T-637
  if (zoom >= 0.05 && zoom <= 20.0) mZoom = zoom;   // sane range for coord mapping (R5, Codex P0)
  double z = (mZoom >= 0.05 && mZoom <= 20.0) ? mZoom : 1.0;
  mPage->SetZoom(z);   // clamped — SetZoom(raw) diverged from mZoom/contentZoom (review #6 F-008)
  // The adapter's scroll (x,y) is in ZOOMED-content px (its mScrollPos, buffer space);
  // the engine scrolls in CSS px, so divide by the zoom. Keep the zoomed values for
  // BrowserOffscreenInfo::renderedX/Y so the adapter's pan math lines up (== mScrollPos).
  mAdapterScrollX = x; mAdapterScrollY = y;
  static const bool sOldScroll = getenv("JIHAD_GPU_OLD_SCROLL") != nullptr;   // device bisection
  if (mPage->GpuPath() && !sOldScroll) {
    // T-502: no render pan on the compositor path. The zoom is the pres shell's resolution and
    // the scroll is the engine's at every zoom (window.onscroll, position:fixed and sticky stay
    // right); the compositor composes the layer tree scaled and offset, and a scroll inside the
    // displayport is an empty transaction plus a composite.
    static const bool sNoZoomHold = getenv("JIHAD_GPU_NO_ZOOM_HOLD") != nullptr;
    if (z != mGpuZoom) {
      // T-527 (R6): the frame at this zoom, for a zoom back to it (zoomBackPublish)
      if (jihadExpressOn() && mPage->GpuResolutionNow() <= 1.0005f && GoannaRenderPage::GpuResolutionFor(z) > 1.0005f) zoomBackKeep(z);
      if (!sNoZoomHold && mPage->GpuDisplayPortOk()) {
        // T-504: the painted tiles first, at the new zoom (gpuScrollTo keeps the engine where it is)
        mGpuZoom = z; mGpuZoomHoldMs = jihadNowMs(); mGpuZoomHoldZ = z;
        // T-527: unless they would be drawn at under half their size: the express lane makes no such
        // frame (mXTreeRes), and the paint at the new resolution goes at once
        if (jihadExpressOn() && xUnderHalf(z)) gpuZoomRelease("a zoom out past half the painted resolution: its paint first");
      } else {
        mPage->SetGpuViewport(z); mGpuZoom = z; mGpuAnchorValid = false;
      }
    }
    else if (!mGpuZoomHoldMs && !mPage->GpuDisplayPortOk()) mPage->SetGpuViewport(z);   // T-503: the shown-area one too, until the document takes it
    mPage->SetRenderPan(0.0, 0.0);
    gpuScrollTo(x, y, z);
    mNeedsPaint = true;
    return;
  }
  // When zoomed IN (z>1) the engine layout viewport is device-width, so it can't scroll
  // horizontally and can't reach past its unzoomed vertical range — drive the RENDER's
  // visual-viewport pan (CSS px) and park the engine scroll at 0 so the whole magnified page
  // is reachable both axes. (Pinch-zoom pan is a visual-viewport move — no window.onscroll —
  // matching real mobile browsers.) At z<=1 keep the engine scroll unchanged (fires onscroll,
  // drives position:fixed/sticky). See JihadRenderDocument (zoom fix 2026-07-27).
  if (z < 0.99 || z > 1.01) {
    // Zoomed (|z-1|>1%, so a near-1 fit like 1.0052 stays on the engine-scroll path below and
    // keeps window.onscroll/fixed/sticky correct for normal browsing): PURE visual-viewport pan
    // — this covers zoom-IN (z>1) and zoom-OUT (z<1, e.g. a wide fixed-width page fit into the
    // window). JihadRenderDocument renders an absolute DOCUMENT rect
    // (RENDER_DOCUMENT_RELATIVE), so the whole page is reachable in both axes with no engine
    // scroll and no display-list culling. Clamp the pan to the content so it can't drift into the
    // white margin past the page edge (Codex F6); mLastContentW/H staleness only affects the
    // clamp, not correctness (document-relative never goes blank). The engine scroll is left
    // untouched (the render ignores it) so no spurious scrolled-to echo corrupts the adapter's
    // pan (Codex F2).
    double vpX = x / z, vpY = y / z;                            // visual-viewport top-left, CSS px
    double vw = (double)mPage->Width() / z, vh = (double)mPage->Height() / z;  // visible CSS px @ zoom
    if (vpX < 0.0) vpX = 0.0;
    if (vpY < 0.0) vpY = 0.0;
    if (mLastContentW > 0 && vpX > mLastContentW - vw) vpX = (mLastContentW > vw) ? (mLastContentW - vw) : 0.0;
    if (mLastContentH > 0 && vpY > mLastContentH - vh) vpY = (mLastContentH > vh) ? (mLastContentH - vh) : 0.0;
    mPage->SetRenderPan(vpX, vpY);
  } else {
    mPage->SetRenderPan(0.0, 0.0);
    mPage->ScrollTo((int)(x / z), (int)(y / z));
  }
  // The card re-sends the zoom with every pan while zoomed. When the zoom is the one the
  // last frame was painted at and the viewport is still inside that frame, there is nothing
  // to paint — which is what lets a pan across a zoomed page run on the frame it has.
  if (!panCovered(x, y) || mSweepLeft > 0) mNeedsPaint = true;   // (stale rows: see setScrollPosition)
  // NB: do NOT emitGeometry() here. A zoom-only command does not change the page's
  // intrinsic CSS content size, but re-reporting it fed the adapter's fit-zoom, which sent
  // a new zoom, which re-reported size... a cross-process oscillation (mZoom flapped
  // 1.0<->0.75<->0.7837, size 768x942<->1024x686 on rotate). Content size is emitted only
  // from setWindowSize + load-done now; the adapter derives its own contentWidth from the
  // zoom it applied. (review #6 F-001)
}

// Internal about: pages served from inline HTML by the daemon (no engine/omni.ja
// change, so no libxul rebuild). Rendered via SetHtml -> data:text/html, so the markup
// MUST NOT contain '#' (data-URL fragment delimiter), '%' (escape) or newlines.
// navigator.userAgent is filled by script so it always matches the live UA.
static bool jihadAboutPage(const char* url, std::string* outHtml, std::string* outAlias) {
  if (!url) return false;
  // case-insensitive match, tolerate a trailing slash
  std::string u(url);
  for (char& c : u) c = (char)tolower((unsigned char)c);
  while (!u.empty() && (u.back() == '/' || u.back() == ' ')) u.pop_back();
  const char* kHead =
    "<html><head><title>%TITLE%</title>"
    "<meta name=viewport content='width=device-width,initial-scale=1'>"
    "<style>body{font-family:sans-serif;margin:0;padding:24px;"
    "background:rgb(17,17,17);color:rgb(235,235,235);line-height:1.5}"
    ".hdr{display:flex;align-items:center;gap:14px;margin-bottom:20px}"
    ".hdr img{width:64px;height:64px;border-radius:14px}"
    "h1{margin:0;font-size:28px}.sub{color:rgb(140,175,190);margin-top:2px}"
    ".k{color:rgb(140,175,190)}code{background:rgb(40,44,52);padding:16px 18px;"
    "border-radius:8px;font-size:15px;line-height:1.9;overflow-wrap:break-word;"
    "word-break:normal;display:block;margin-top:8px;color:rgb(210,225,240);"
    // The device has no quality monospace font (only Prelude sans + CJK), so the default
    // monospace fallback renders pixelated. Use the body sans-serif for the UA box.
    "font-family:inherit}"
    ".row{margin:10px 0}a{color:rgb(102,204,255)}</style></head><body>";
  // User-agent block (shown before the open-source section).
  const char* kUA =
    "<div class=row><span class=k>User agent</span><br><code id=ua></code></div>"
    "<script>document.getElementById('ua').textContent=navigator.userAgent</script>";
  const char* kClose = "</body></html>";
  // The Jihad Browser logo (app icon) shown on both pages. data-URL safe (no hash/percent).
  const std::string logo =
    std::string("<img src=data:image/png;base64,") + JIHAD_LOGO_B64 + " alt=logo>";
  // Shared blocks so about:jihad and about:isis stay in sync. The open-source section
  // (with each component's license) appears LAST on BOTH pages, ending with the source link.
  const char* kFork =
    "<div class=row>Jihad Browser is a fork of isis-browser with the UXP/Goanna engine "
    "replacing QtWebKit for rendering.</div>";
  const char* kCredits =
    "<div class=row><a href=https://git.trueog.net/NotAlexNoyle/Jihad-Browser>Open source</a> "
    "Jihad Browser builds on the work of:</div>"
    "<div class=row>&bull; <a href=https://github.com/isis-project/isis-browser>isis-browser</a> "
    "&mdash; the webOS browser interface (Apache License 2.0)</div>"
    "<div class=row>&bull; <a href=https://repo.palemoon.org/MoonchildProductions/UXP>UXP / Goanna</a> "
    "&mdash; the web rendering engine by Moonchild Productions (Mozilla Public License 2.0)</div>"
    "<div class=row>&bull; <a href=https://github.com/Herrie82/atlas-browser-app>Atlas by Herrie82</a> "
    "&mdash; webOS browser integration (Apache License 2.0)</div>"
    "<div class=row>&bull; <a href=https://github.com/martok/palefill>Palefill by Martok</a> "
    "&mdash; the bundled site-compatibility add-on, unmodified (Mozilla Public License 2.0)</div>"
    "<div class=row>&bull; <a href=https://easylist.to/>EasyList and EasyPrivacy</a> by The EasyList authors "
    "&mdash; the ad and tracker lists the content blocker uses, bundled unmodified as snapshots of version 202610151429 "
    "(blocklists/ in the engine directory; refreshed from easylist.to). Their authors offer them under the GNU GPL v3 or later "
    "or CC BY-SA 3.0 or later; this browser uses them under the GPL v3 or later (licenses/GPL-3.0.txt)</div>";
  if (u == "about:jihad") {
    std::string body =
      "<div class=hdr>" + logo +
      "<div><h1>Jihad Browser</h1><div class=sub>webOS 3 - UXP/Goanna engine</div></div></div>"
      + kFork + kUA + kCredits + kClose;
    std::string html(kHead); html.replace(html.find("%TITLE%"), 7, "Jihad Browser");
    *outHtml = html + body; *outAlias = "about:jihad"; return true;
  }
  if (u == "about:isis") {
    std::string body =
      "<div class=hdr>" + logo +
      "<div><h1>isis Browser</h1><div class=sub>the project Jihad Browser is forked from</div></div></div>"
      + kFork + kUA + kCredits + kClose;
    std::string html(kHead); html.replace(html.find("%TITLE%"), 7, "isis Browser");
    *outHtml = html + body; *outAlias = "about:isis"; return true;
  }
  return false;
}

void BrowserPageGoanna::openUrl(const char* url, const char* referrer, uint32_t referrerPolicy, bool fromPage) {
  if (!mPage || !url) return;
  jihadTimelineMark("open url");
  mShedForMemory = false;
  // A newer explicit navigation supersedes ALL queued input aimed at the old document, and the
  // generation bump stops an in-flight drain from continuing into the superseded page.
  mPendingMouse.clear(); ++mNavGen;
  mPendingEditActions.clear();   // queued Tab/Enter for the old page are stale after a navigation
  mPendingInserts.clear();       // and text that waited for a held field's focus (T-691)
  // So are queued page commands — but a copy the adapter is waiting on still gets its answer.
  for (const PendingPageCmd& c : mPendingPageCmds)
    if (c.queryNum >= 0) mSink.msgCopySuccessResponse(c.queryNum, false);
  mPendingPageCmds.clear();
  // Any navigation lowers the VKB (covers link tap, JS location.href re-drive, form submit,
  // typed URL, back/forward) — otherwise the keyboard stays up over the new page (F-005).
  if (mPage->ClearEditorFocus()) mSink.msgEditorFocused(false, 0, 0);
  // Internal about:jihad / about:isis pages: render inline HTML and report the typed
  // about: URL as the location (not the underlying data: URL). Any other load clears
  // the alias so a real page never inherits it.
  std::string aboutHtml, alias;
  if (jihadAboutPage(url, &aboutHtml, &alias)) {
    mAliasUrl = alias;
    setHTML(url, aboutHtml.c_str());
    return;
  }
  mAliasUrl.clear();
  // A page that took the last two daemons down is not opened a third time by itself: the
  // card reopens its address whenever a daemon comes back, and that made a crash a loop
  // (JihadCrashGuard.h). Shown once; the link on it, a reload or the address bar loads it.
  if (jihad::CrashGuardShouldRefuse(url)) {
    std::string safe;
    for (const char* c = url; *c && safe.size() < 1200; ++c) {
      switch (*c) {
        case '&': safe += "&amp;"; break;   case '<': safe += "&lt;"; break;
        case '>': safe += "&gt;"; break;    case '"': safe += "&quot;"; break;
        default: safe += *c;
      }
    }
    const std::string html =
      "<!DOCTYPE html><html><head><meta charset=utf-8><title>Page stopped</title>"
      "<meta name=viewport content='width=device-width, initial-scale=1'>"
      "<style>body{font:18px/1.5 sans-serif;background:#1c1c1c;color:#e6e6e6;margin:0;padding:48px 36px}"
      "h1{font-size:24px;margin:0 0 14px}p{margin:0 0 16px;color:#bdbdbd}"
      "a{color:#7fb2e6}.u{word-wrap:break-word;color:#8cafbe;font-size:15px}</style></head><body>"
      "<h1>This page stopped the browser</h1>"
      "<p>It did so twice in a row, so it was not opened again automatically.</p>"
      "<p class=u>" + safe + "</p>"
      "<p><a id=retry href=\"" + safe + "\">Try again</a></p></body></html>";
    // setHTML appends its argument to "data:text/html," as it is, so a '#' would start a
    // fragment and cut the page off there (the first version of this page was blank for
    // exactly that reason: its colours), and a '%' in the address would be decoded. Escape
    // everything that is not plainly safe.
    std::string enc; enc.reserve(html.size() * 2);
    static const char* kHex = "0123456789ABCDEF";
    for (unsigned char c : html) {
      if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
          c == '-' || c == '_' || c == '.' || c == '~') {
        enc += (char)c;
      } else {
        enc += '%'; enc += kHex[c >> 4]; enc += kHex[c & 15];
      }
    }
    mAliasUrl = url;
    setHTML(url, enc.c_str());
    return;
  }
  // R6: a matching redirect rule hands the URL to the client (msgUrlRedirected)
  // and, if it is a redirect, is not loaded in the browser at all. A mailto:, tel: or sms: address no rule took is
  // given to the card all the same (T-711, T-713): it is never loaded, and loaded it would start a load no document
  // ends (the docshell's ShouldLoadURI hands it off) and hold the card's bar for the watchdog's 12 s.
  if (applyRedirectRules(url) || handOffPersonalLink(url)) return;
  // only a load that is made: a handed-off address is not a page, and a person's (cavekit-email-phone-links.md R7)
  jihad::CrashGuardNoteLoad(url);
  resetScrollForNavigation();   // after the redirect/about: outs — those never navigate here
  mLoadWasDone = false;
  mNeedsPaint = false;
  mLastProgress = 0;
  mLoadStartMs = jihadNowMs(); mSink.msgLoadStarted();
  if (!mPage->LoadUrl(url, referrer, referrerPolicy, fromPage)) {
    // Synchronous rejection (bad/unknown-scheme URL): report it as a failed load
    // and don't leave the adapter permanently "loading" (Codex P2 + R3).
    mSink.msgFailedLoad("Goanna", 0, jihadBoundedUri(url ? url : "").c_str(), "Load failed");
    // T-600: the card's panel as for any failed load; NS_ERROR_UNKNOWN_PROTOCOL's words fit a synchronous rejection
    mSink.msgSetMainDocumentError("Goanna", (int32_t)0x804B0012, jihadBoundedUri(url ? url : "").c_str(), "Load failed");
    mSink.msgLoadProgress(100);
    mSink.msgLoadStopped();
    mLoadWasDone = true;
  }
}

void BrowserPageGoanna::setHTML(const char* /*url*/, const char* body) {
  if (!mPage || !body) return;
  resetScrollForNavigation();
  mLoadWasDone = false; mNeedsPaint = false; mLastProgress = 0;
  mLoadStartMs = jihadNowMs(); mSink.msgLoadStarted();
  if (!mPage->SetHtml(body)) { mSink.msgLoadStopped(); mLoadWasDone = true; }
}

// Nav commands restart the load lifecycle so completion re-emits load+location.
// back/forward/reload also clear editor focus so the VKB lowers over the new page (review #7 P2).
void BrowserPageGoanna::pageBackward() {
  // T-695: in a page's full screen the card's back leaves the full screen, as Escape does, and goes nowhere
  if (mPage && mPage->InDomFullscreen()) { fprintf(stderr, "[jihad-bs] pageBackward: the page's full screen left\n"); mPage->ExitDomFullscreen(); return; }
  // ... and a back that crossed the page's own leaving of it on the way (the card's flag still on) goes nowhere either
  // (the review's F4: with no history it would show a load until the watchdog)
  if (mFullscreenLeftMs && jihadNowMs() - mFullscreenLeftMs < 1500) { fprintf(stderr, "[jihad-bs] pageBackward: the page had just left its full screen, nothing done\n"); return; }
  if (mPage) { fprintf(stderr, "[jihad-bs] pageBackward: canGoBack=%d canGoForward=%d\n", (int)mPage->CanGoBack(), (int)mPage->CanGoForward()); mPendingMouse.clear(); ++mNavGen; if (mPage->ClearEditorFocus()) mSink.msgEditorFocused(false,0,0); resetScrollForNavigation(); mLoadWasDone=false; mNeedsPaint=false; mLastProgress=0; mLoadStartMs = jihadNowMs(); mSink.msgLoadStarted(); mPage->GoBack(); } }
void BrowserPageGoanna::pageForward() { if (mPage) { fprintf(stderr, "[jihad-bs] pageForward: canGoBack=%d canGoForward=%d\n", (int)mPage->CanGoBack(), (int)mPage->CanGoForward()); mPendingMouse.clear(); ++mNavGen; if (mPage->ClearEditorFocus()) mSink.msgEditorFocused(false,0,0); resetScrollForNavigation(); mLoadWasDone=false; mNeedsPaint=false; mLastProgress=0; mLoadStartMs = jihadNowMs(); mSink.msgLoadStarted(); mPage->GoForward(); } }
void BrowserPageGoanna::pageReload()  { if (mPage) { mPendingMouse.clear(); ++mNavGen; if (mPage->ClearEditorFocus()) mSink.msgEditorFocused(false,0,0); resetScrollForNavigation(); mLoadWasDone=false; mNeedsPaint=false; mLastProgress=0; mLoadStartMs = jihadNowMs(); mSink.msgLoadStarted(); mPage->Reload(); } }
void BrowserPageGoanna::pageStop()    { if (mPage) mPage->Stop(); }

// cavekit-device-headroom.md R1 (EngineHost::CheckMemoryPressure): of the live pages, the one navigated last is the
// likeliest cause; it is stopped and shows about:stopped?url=<what it was>. The page it left drops out of the
// back-forward cache with the memory-pressure notification the engine host sends next.
// "jihad-memory-script-stopped" (engine patch 0124): its subject is the outer window whose script was stopped; the page
// that window belongs to is the one the guard sheds next (ShedNewestPage, below).
class JihadScriptStopWatch final : public nsIObserver {
public:
  NS_DECL_ISUPPORTS
  NS_IMETHOD Observe(nsISupports* aSubject, const char*, const char16_t*) override {
    nsCOMPtr<mozIDOMWindowProxy> win = do_QueryInterface(aSubject);
    const void* key = RootDocShellKeyOf(win);
    for (BrowserPageGoanna* p : jihadLivePages())
      if (key && p->HasDocShellKey(key)) { p->MarkScriptStoppedForMemory(); break; }
    return NS_OK;
  }
private:
  ~JihadScriptStopWatch() {}
};
NS_IMPL_ISUPPORTS(JihadScriptStopWatch, nsIObserver)

bool BrowserPageGoanna::HasDocShellKey(const void* key) const { return key && mPage && mPage->DocShellKey() == key; }

// What the card shows of its document, in the document's CSS px. The adapter's scroll is in zoomed px (scrollTo divides
// it by the zoom on both paths), and the card is the engine's width and height in device px, so it shows those over the
// zoom: the same rect scrollTo clamps its pan to.
bool BrowserPageGoanna::VisibleDocRect(double* x, double* y, double* w, double* h) const {
  if (!mPage || mPage->Width() <= 0 || mPage->Height() <= 0) return false;
  const double z = (mZoom >= 0.05 && mZoom <= 20.0) ? mZoom : 1.0;
  *x = mAdapterScrollX / z; *y = mAdapterScrollY / z; *w = mPage->Width() / z; *h = mPage->Height() / z;
  // zoomed on the software path the render's own pan is what is shown: scrollTo clamps it to the content, so the
  // adapter's raw scroll can stand past the page's edge (the review 2026-11-27, J-013)
  double px = 0.0, py = 0.0;
  mPage->GetRenderPan(&px, &py);
  if ((z < 0.99 || z > 1.01) && (px != 0.0 || py != 0.0)) { *x = px; *y = py; }
  if (*x < 0.0) *x = 0.0;
  if (*y < 0.0) *y = 0.0;
  return true;
}

// T-679's limit: the logins component asks, before it lays out the offered form values, where the card's view stands
// ("jihad-formfill-view": the subject a string it reads back, the data its page's top outer window id). The answer is
// "x y w h" in the document's CSS px, or nothing for a page this daemon does not have. On a page zoomed in, the
// engine's own view (innerWidth, innerHeight) runs past the screen: a list laid out by it alone could stand where no
// one sees it.
class JihadFormFillView final : public nsIObserver {
public:
  NS_DECL_ISUPPORTS
  NS_IMETHOD Observe(nsISupports* aSubject, const char*, const char16_t* aData) override {
    nsCOMPtr<nsISupportsString> q = do_QueryInterface(aSubject);
    if (!q || !aData) return NS_OK;
    const uint64_t id = strtoull(NS_ConvertUTF16toUTF8(aData).get(), nullptr, 10);
    for (BrowserPageGoanna* p : jihadLivePages()) {
      double x, y, w, h;
      if (id && p->TopOuterWindowId() == id && p->VisibleDocRect(&x, &y, &w, &h)) {
        char b[96]; snprintf(b, sizeof b, "%.1f %.1f %.1f %.1f", x, y, w, h);
        q->SetData(NS_ConvertASCIItoUTF16(b));
        break;
      }
    }
    return NS_OK;
  }
private:
  ~JihadFormFillView() {}
};
NS_IMPL_ISUPPORTS(JihadFormFillView, nsIObserver)

static void jihadWatchFormFillView() {
  static bool s_on = false;
  if (s_on) return;
  nsCOMPtr<nsIObserverService> obs = do_GetService("@mozilla.org/observer-service;1");
  if (!obs) return;
  nsCOMPtr<nsIObserver> o = new JihadFormFillView();
  if (NS_SUCCEEDED(obs->AddObserver(o, "jihad-formfill-view", false))) s_on = true;
}

// T-680 (cavekit-login-autofill.md R1, R4; the header says the whole of it). "jihad-login-offer" from
// components/jihadLogins.js: its data "<word> <id>", the one word and the top outer window id of the page whose card
// has, or has no longer, an offer to save a login (found as jihad-formfill-view finds its page). Not the window as the
// subject: a window handed over from script arrives here as its inner window (XPConnect unwraps the WindowProxy to
// its global), which answers no mozIDOMWindowProxy (nsGlobalWindow::QueryInterface), and the first device probe found
// every offer untold in the three shells (docs/rounds/t686-2026-11-27/probe). The page keeps the word and tells its
// card from its pump, never from here: this runs inside the engine's own events (a page's load, a timer).
class JihadLoginOfferWatch final : public nsIObserver {
public:
  NS_DECL_ISUPPORTS
  NS_IMETHOD Observe(nsISupports*, const char*, const char16_t* aData) override {
    if (!aData) return NS_OK;
    char word[8] = "";
    size_t i = 0;
    for (; aData[i] && aData[i] != ' ' && i + 1 < sizeof word; ++i) { word[i] = aData[i] < 0x80 ? (char)aData[i] : '?'; word[i + 1] = 0; }
    while (aData[i] && aData[i] != ' ') ++i;   // a longer word than the three: kept short, refused by setLoginOffer
    const uint64_t id = aData[i] == ' ' ? strtoull(NS_ConvertUTF16toUTF8(aData + i + 1).get(), nullptr, 10) : 0;
    for (BrowserPageGoanna* p : jihadLivePages())
      if (id && p->TopOuterWindowId() == id) { p->setLoginOffer(word); break; }
    return NS_OK;
  }
private:
  ~JihadLoginOfferWatch() {}
};
NS_IMPL_ISUPPORTS(JihadLoginOfferWatch, nsIObserver)

// THE SYSTEM'S HANDOFFS FOR A PAGE'S OWN NAVIGATION (2026-11-28, cavekit-navigation-events.md R6). The card's rules
// (mailto: to Email, tel: to the Phone, from /usr/palm/command-resource-handlers.json) are applied in openUrl; a link in
// a page, or its script, going to such a scheme never reaches openUrl: Gecko hands the URI to its external protocols
// without a document load (site-handoff-mailto: the tap took the link and nothing came). The content policy
// (jihadContentBlocker.js) asks here first, in place: "<top outer window id> <url>" in, "1" out when a rule took it.
class JihadHandoffWatch final : public nsIObserver {
public:
  NS_DECL_ISUPPORTS
  NS_IMETHOD Observe(nsISupports* aSubject, const char*, const char16_t* aData) override {
    nsCOMPtr<nsISupportsString> q = do_QueryInterface(aSubject);
    if (!q) return NS_OK;
    nsAutoString d; q->GetData(d);
    const NS_ConvertUTF16toUTF8 s(d);
    const char* c = s.get();
    char* end = nullptr;
    const uint64_t id = strtoull(c, &end, 10);
    // the data: "popup" for a script's new window (ProvideWindow, jihadContentBlocker.js's stopped popup): the gate's
    // one launch a tap (T-711 review F1)
    const bool fromPopup = aData && nsDependentString(aData).EqualsLiteral("popup");
    int took = 0;
    bool found = false;
    if (id && end && *end == ' ')
      for (BrowserPageGoanna* p : jihadLivePages())
        if (p->TopOuterWindowId() == id) { found = true; took = p->handOffUrl(end + 1, fromPopup); break; }
    if (!found) fprintf(stderr, "[jihad-bs] url handoff: no page has the window %llu\n", (unsigned long long)id);
    q->SetData(took == 1 ? NS_LITERAL_STRING("1") : took == 2 ? NS_LITERAL_STRING("2") : took == 3 ? NS_LITERAL_STRING("3")
                                                                                           : NS_LITERAL_STRING("0"));
    return NS_OK;
  }
private:
  ~JihadHandoffWatch() {}
};
NS_IMPL_ISUPPORTS(JihadHandoffWatch, nsIObserver)

static void jihadWatchHandoffs() {
  static bool s_on = false;
  if (s_on) return;
  nsCOMPtr<nsIObserverService> obs = do_GetService("@mozilla.org/observer-service;1");
  if (!obs) return;
  nsCOMPtr<nsIObserver> o = new JihadHandoffWatch();
  if (NS_SUCCEEDED(obs->AddObserver(o, "jihad-handoff-ask", false))) s_on = true;
}

static void jihadWatchLoginOffers() {
  static bool s_on = false;
  if (s_on) return;
  nsCOMPtr<nsIObserverService> obs = do_GetService("@mozilla.org/observer-service;1");
  if (!obs) return;
  nsCOMPtr<nsIObserver> o = new JihadLoginOfferWatch();
  if (NS_SUCCEEDED(obs->AddObserver(o, "jihad-login-offer", false))) s_on = true;
}

// The three words of the wire and nothing else; each change is told in its order, so a new offer always reaches the
// card after the "none" that ended the one before (the card opens its sheet by itself once for each offer).
void BrowserPageGoanna::setLoginOffer(const char* word) {
  const std::string w = word ? word : "";
  if ((w != "save" && w != "update" && w != "none") || w == mLoginOffer) return;
  mLoginOffer = w;
  if (mLoginOfferSay.size() < 8) mLoginOfferSay.push_back(w); else mLoginOfferSay.back() = w;
}

// The card's answer, by the list's index: handed to the logins component as a word, for this page's top window. The
// saving, the never-save list and the keeping are the component's; an answer with no offer told is dropped here.
void BrowserPageGoanna::loginOfferAnswer(int idx) {
  static const char* const kWords[] = { "save", "never", "later" };
  const bool known = idx >= 0 && idx <= 2, stands = mLoginOffer != "none";
  fprintf(stderr, "[jihad-bs] login offer: the card answered %s%s\n", known ? kWords[idx] : "with no answer of the three",
          stands ? "" : " (no offer stands: dropped)");
  // an answer to an offer this page does not hold (the daemon restarted under a card that kept its key): the card is
  // told "none" so its key goes (the review 2026-11-27, J-015)
  if (known && !stands && mLoginOfferSay.size() < 8) { mLoginOfferSay.push_back("none"); return; }
  if (!known || !stands || !mPage) return;
  mPage->NotifyChrome("jihad-login-offer-answer", kWords[idx]);
}

static void jihadWatchScriptStops() {
  static bool s_on = false;
  if (s_on) return;
  nsCOMPtr<nsIObserverService> obs = do_GetService("@mozilla.org/observer-service;1");
  if (!obs) return;
  nsCOMPtr<nsIObserver> o = new JihadScriptStopWatch();
  if (NS_SUCCEEDED(obs->AddObserver(o, "jihad-memory-script-stopped", false))) s_on = true;
}

// T-672: a page whose script the engine stopped for the memory guard is the one shed, whichever was navigated last
// (with two cards in a daemon, the newest could be an innocent small page: Codex review 2026-11-19).
bool BrowserPageGoanna::ShedNewestPage() {
  BrowserPageGoanna* best = nullptr;
  for (BrowserPageGoanna* p : jihadLivePages())
    if (p->mPage && !p->mShedForMemory && p->mScriptStoppedForMemory) { best = p; break; }
  if (best) { best->mScriptStoppedForMemory = false; best->shedForMemory(); return true; }
  for (BrowserPageGoanna* p : jihadLivePages())
    if (p->mPage && !p->mShedForMemory && (!best || p->mLastNavMs > best->mLastNavMs)) best = p;
  if (!best) return false;
  best->shedForMemory();
  return true;
}

void BrowserPageGoanna::shedForMemory() {
  if (!mPage) return;
  std::string was = mPage->CurrentUri();
  fprintf(stderr, "[jihad-bs] memory shed: stopping %s\n", jihad::LogUri(was).c_str());
  mPage->Stop();
  static const char kHex[] = "0123456789ABCDEF";
  std::string u = "about:stopped?url=";
  for (unsigned char ch : was) {
    if (isalnum(ch) || ch == '-' || ch == '.' || ch == '_' || ch == '~') u += (char)ch;
    else { u += '%'; u += kHex[ch >> 4]; u += kHex[ch & 15]; }
  }
  mPage->SetNextLoadReplaces();
  openUrl(u.c_str());
  mShedForMemory = true;
}
void BrowserPageGoanna::clearHistory() { if (mPage) mPage->ClearHistory(); }
void BrowserPageGoanna::getHistoryState(bool* back, bool* fwd) {
  if (back) *back = mPage && mPage->CanGoBack();
  if (fwd)  *fwd  = mPage && mPage->CanGoForward();
}

void BrowserPageGoanna::clickAt(int x, int y, int numClicks) {
  { FrameLockGuard frameLock; if (mZoomBack.ok) zoomBackDrop(); }   // T-527 (review): the kept frame is from before this input
  if (!mPage) return;
  mWithheldHit = false;   // T-690: that hit test was a tap's (the adapter asks one before a click too), not a hold's
  notePluginTouch(x, y);   // T-584: the core hold's touch trigger
  jihadCardInputNote();
  noteGesture();   // T-711 review F1: a tap's own launch passes the handoff gate
  fprintf(stderr, "[jihad-bs] clickAt x=%d y=%d n=%d\n", x, y, numClicks);
  // The adapter already sends CONTENT coords (asyncCmdClickAt contentX/contentY =
  // (scroll+event)/zoom). The old mapToContent re-divided by zoom + re-added scroll, so
  // taps were double-transformed and missed the target at any zoom/scroll. Use directly.
  // Record ONLY. All engine interaction for the tap — activation, hit-test
  // (ElementFromPoint flushes layout), mouse/DOMClick synthesis, and navigation — runs in
  // pump() on the tick. clickAt is a YAP socket callback (JihadBrowserServer mInTick==false)
  // with no page-lifetime protection; any of those calls can run page script (onfocus,
  // onmousedown, onclick -> location/history/document.open) that tears the document down
  // mid-callback, then we keep using freed engine objects -> SIGSEGV whose core dump
  // stalled I/O hard enough to REBOOT the device. pump() runs inside the tick's
  // mInTick/mReap guard, so teardown there is safe.
  queueInput(PM_CLICK, x, y, numClicks);
  mNeedsPaint = true;
}
void BrowserPageGoanna::keyDown(int key, int modifiers, int chr) {
  { FrameLockGuard frameLock; if (mZoomBack.ok) zoomBackDrop(); }   // T-527 (review): the kept frame is from before this input
  if (!mPage) return;
  modifiers = palmModifiers(modifiers);
  flushKeyUps(key);   // T-576: a held-back release of this key goes before its next press
  mKeyDownMs[key] = jihadNowMs();
  noteGesture();   // T-711 review F1: a key is a person's act for the handoff gate (Enter on a focused link)
  // cavekit-find-on-page.md R1 (T-675..T-677): Ctrl+F on a hardware keyboard opens the find bar of the card in front
  // ("find-open"). A page that takes the key for itself (preventDefault on its keydown) keeps it, as on a desktop, a
  // focused field's page included (its keydown goes to the field: evenIfEditing; only a keydown, so the letter is never
  // typed). A movie that holds the keys gets the key as any other, and no find bar opens over the game (the inspector's
  // review, 2026-11-21, F-009). With Ctrl held the device sends the letter, or its control code (6).
  if ((modifiers & 1) && (key == 'f' || key == 'F' || chr == 'f' || chr == 'F' || chr == 6) && !mPage->FocusedIsPlugin()) {
    const bool open = mPage->KeyEvent("keydown", key, chr, modifiers, /*evenIfEditing*/ true);
    if (open) jihad::PostNotification("find-open", "1");
    mNeedsPaint = true;
    return;
  }
  // T-131 instrument (cavekit-preferences-ui.md R6), same JIHAD_LOG_INSERT gate as InsertText's.
  // WARRANTED because of an asymmetry that would otherwise void the run: a VKB keystroke arriving
  // with no focused editable never reaches InsertText at all — it falls through to engine dispatch
  // below — so the InsertText probe alone prints NOTHING for the on-device typing case, and an empty
  // log reads as "the instrument did not fire" rather than as the answer. (The inject `text` channel
  // does NOT come through here; it calls InsertText directly, which is why one probe cannot cover
  // both.) NEVER the key or the char (F-163) — the branch bit only.
  { static const bool kLogInsert = getenv("JIHAD_LOG_INSERT") != nullptr;
    if (kLogInsert)
      fprintf(stderr, "[jihad-bs] keydown: editable=%d\n", mPage->HasFocusedEditable() ? 1 : 0); }
  // Never log key/chr — those are user keystrokes (F-163). When a tapped editable is the type
  // target, the webOS VKB delivers each character (and the editing keys) as a keyDown; route it
  // into the field via the engine editor (caret-aware value edits + SetSelectionRange), and render
  // IMMEDIATELY (don't wait for the ~16ms tick) so typing feels responsive. Non-editable focus
  // falls through to normal engine key dispatch.
  // JIHAD_GRE_KEYS — AN EXPERIMENT SWITCH, default off, for cavekit-gre-widgets.md R3: hand the
  // keys of a focused text field to the ENGINE's editor (mapped to DOM codes first) instead of
  // editing the field here. It exists to answer, on the device, the questions that criterion says
  // must be answered before any handover — does a synthesized keypress reach the focused editor,
  // and does lifting the guard in GoannaRenderPage::KeyEvent bring back the crash it was put
  // there for — and to give a person with the on-screen keyboard something to compare. Nothing
  // ships with it on; the kit records what the run showed.
  // Enter and Tab are NOT handed over, on purpose: the engine's Enter in a single-line field
  // clicks the form's submit control from inside this key callback (the crash FireFormSubmit
  // exists to avoid, and a navigation outside pump()), and its Enter in a <textarea> inserts
  // nothing because a synthesized keypress cannot carry the key name the editor tests for.
  { static const bool kGreKeys = getenv("JIHAD_GRE_KEYS") != nullptr;
    const bool enterOrTab = key == 13 || chr == 13 || key == 9 || chr == 9;
    if (kGreKeys && !enterOrTab && mPage->HasFocusedEditable()) {
      mPage->KeyEvent("keydown", key, chr, modifiers, true);
      mPage->KeyEvent("keypress", key, chr, modifiers, true);
      mNeedsPaint = true;
      maybePaint();
      return;
    } }
  if (mPage->HasFocusedEditable()) {
    // T-658: a hardware keyboard's Shift, Alt and Ctrl are keys of their own (raw 0x80-0x83, no character): they
    // edit nothing. Without this they fell to the character branch below and went into the field as U+0080-U+0083.
    if (key >= 0x80 && key <= 0x83 && chr == 0) return;
    // webOS delivers editing keys as ASCII control codes where they exist (ESC=27, Backspace=8,
    // Tab=9, Enter=13, DEL=127) and, for the arrows, its own private-use block 0xE0A0-0xE0A3.
    // The code arrives in `key` with `chr`==0, but we accept it from either field. A printable
    // character inserts at the caret; the editing keys drive the engine caret.
    //
    // T-127 (2026-08-10) DELETED the Qt (0x0100000x/1x) and Apple/NSEvent (0xF7xx) blocks that sat
    // here as "fallbacks". Both were guesses, written in the same commit (f88cd932) that measured
    // the real codes, and both are now PROVEN unreachable by reading the shipped device binary
    // build/webos-oe/device-binaries/libWebKitLuna.so (unstripped). No device run was involved:
    //  * the webOS key path is 16 BITS WIDE end to end. Palm::WebView::keyEvent(unsigned short,
    //    unsigned short, bool) @0x75f760 -> PlatformKeyboardEvent(unsigned short, unsigned short,
    //    bool) @0x540ca4 (540cbc: strh r1,[r7,#34]) -> PluginView::handleKeyboardEvent @0x4e8e68
    //    reads it back (4e8eec: ldrh r0,[r2,#34]) into NPEvent.data.keyEvent.rawkeyCode; `chr` is
    //    one UTF-16 unit of the same text (4e8eb8: ldrh r3,[r1]). Both are <= 0xFFFF, so no
    //    Qt::Key value (>= 0x01000001) can ever appear in either field.
    //  * WebCore::keyIdentifierForPalmCode @0x53fc78 is the authoritative webOS code table:
    //    0x0C Clear, 0x0D Enter, 0x12 Alt, 0x13 Pause, 0x1B Back, 0x2E "U+007F", 0x80-0x83
    //    Shift/Alt/Ctrl/Opt, 0x91 Scroll, 0xE0A0 Up, 0xE0A1 Down, 0xE0A2 Left, 0xE0A3 Right,
    //    0xE0B1 Home (the DEVICE Home button), 0xE0B2 Launcher, 0xE0B3/B4 PageUp/PageDown,
    //    0xE0E2/E3 Previous/Next, 0xE0E5 Menu, 0xE0E7 Meta. No 0xF7xx anywhere in it, nor in
    //    EditorClient::translateKeyWithStickyState or EditorStickyState::*. The NSEvent range
    //    came from WebKit's platform/ios/KeyEventCodesIOS.h, which only the Cocoa port compiles.
    // That table has NO End code at all, which is why Home/End went with the blocks (see below).
    typedef jihad::GoannaRenderPage GRP;
    // kDelete=127 is the 2026-07-15 on-device measurement and is left alone, but T-141 should
    // settle a conflict: the table above says the RAW webOS forward-Delete code is 0x2E and only
    // its keyIdentifier is "U+007F". If 127 only ever arrives in `chr`, a raw 0x2E types '.'.
    const int kBackspace = 8, kTab = 9, kEnter = 13, kDelete = 127;
    // webOS's own special-key block, MEASURED 2026-10-01 on webOS CE 3.1.0 with a kernel input
    // keyboard (render/goanna/test/uinput_kbd.c — LunaSysMgr takes it for a Bluetooth keyboard),
    // read at this daemon's key command with JIHAD_LOG_KEYS: every key arrives in `key` with
    // chr == 0, and
    //     Up 0xE0A0   Down 0xE0A1   Left 0xE0A2   Right 0xE0A3
    //     Home 0xE0B1 End 0xE0B2    PageUp 0xE0B3 PageDown 0xE0B4
    //     Delete 0x7F Backspace 0x08 Tab 0x09     Enter 0x0D        (Escape never arrives)
    // That SETTLES the Up/Down question this block carried since 2026-07-15: the device binary's
    // table was right and the names here were swapped (0xE0A0 was called Down). It also retires
    // two readings of that table — 0xE0B1/0xE0B2 are a keyboard's Home and End, not only the
    // device's Home button and Launcher, and forward Delete is 0x7F in `key`, not 0x2E.
    const int kWebUp = 0xE0A0, kWebDown = 0xE0A1, kWebLeft = 0xE0A2, kWebRight = 0xE0A3;
    const int kWebHome = 0xE0B1, kWebEnd = 0xE0B2;
    const bool shift = (modifiers & (1 << 2)) != 0;   // npPalmShiftKeyModifier
    auto km = [key, chr](int v) { return key == v || chr == v; };
    if (!km(kBackspace)) mBackspaceRun = 0;   // any non-Backspace key breaks the accelerate run
    if (km(kBackspace)) {
      // Accelerate a held Backspace: consecutive presses within the auto-repeat window build a run;
      // once sustained (~0.5s of holding), delete a whole word per repeat so long text clears fast.
      int64_t now = jihadNowMs();
      mBackspaceRun = (now - mLastBackspaceMs <= 250) ? (mBackspaceRun + 1) : 1;
      mLastBackspaceMs = now;
      if (mBackspaceRun >= 12) mPage->DeleteBackwardWord();
      else                     mPage->DeleteBackward();
      mNeedsPaint = true;
    } else if (km(kDelete)) {
      mPage->EditKey(GRP::EK_DELETE); mNeedsPaint = true;
    } else if (km(kTab)) {
      // Tab: <textarea> inserts a tab, single-line <input> moves to the next field (fires focus JS)
      // so defer to pump() (F-219). Shift+Tab goes backward off the MODIFIER; the Qt backtab code
      // that used to be tested here cannot arrive (16-bit path, see above).
      mPendingEditActions.push_back(shift ? PEA_TAB_BACK : PEA_TAB); mNeedsPaint = true;
    } else if (km(kEnter)) {
      // Enter may submit a form and navigate, so defer to pump() (never navigate in a key callback).
      mPendingEditActions.push_back(PEA_ENTER); mNeedsPaint = true;
    } else if (km(kWebLeft))  { mPage->EditKey(GRP::EK_LEFT);  mNeedsPaint = true; }
    else if (km(kWebRight)) { mPage->EditKey(GRP::EK_RIGHT); mNeedsPaint = true; }
    else if (km(kWebUp))    { mPage->EditKey(GRP::EK_UP);    mNeedsPaint = true; }
    else if (km(kWebDown))  { mPage->EditKey(GRP::EK_DOWN);  mNeedsPaint = true; }
    else if (km(kWebHome))  { mPage->EditKey(GRP::EK_HOME);  mNeedsPaint = true; }
    else if (km(kWebEnd))   { mPage->EditKey(GRP::EK_END);   mNeedsPaint = true; }
    // Home/End are back as of 2026-10-01, on the codes a keyboard really sends (see above); the
    // Qt and NSEvent codes they were once wired to cannot arrive here. On-screen keyboard users
    // have neither key and still get field start/end from Up/Down in a single-line field.
    else {
      // The webOS VKB puts the printable character (letters, digits, symbols, and non-ASCII) in
      // `key` (rawkeyCode) with `chr`==0 on device; accept it from whichever field carries it, for
      // the FULL Unicode range (not just ASCII), then UTF-8 encode -> InsertText. Anything >= 0x20
      // and not DEL is treated as a character; Backspace/Enter/Tab (< 0x20) are handled elsewhere.
      unsigned int c = (chr >= 0x20 && chr != 0x7f) ? (unsigned int)chr
                     : (key >= 0x20 && key != 0x7f) ? (unsigned int)key : 0u;
      // Only encode a valid Unicode scalar: reject the UTF-16 surrogate range and anything
      // above U+10FFFF so we never emit malformed UTF-8 into the DOM value (Codex F-210). We do
      // NOT reject keycodes like 0x25-0x28 as "arrow keys": on this device the VKB delivers the
      // actual character in `key`, so those values are the '%','&',apostrophe,'(' symbols — the
      // VKB has no arrow keys. Enter/Tab/Backspace (< 0x20) are handled/swallowed above.
      if (c >= 0xD800 && c <= 0xDFFF) c = 0u;
      else if (c > 0x10FFFF) c = 0u;
      // Function/nav keys arrive as Private-Use code points, NOT text. The ones we map are consumed
      // above; swallow the rest here so an unmapped nav key never inserts an invisible PUA glyph
      // (which read as "arrows type characters" + repaint lag + Backspace eating the invisible
      // chars). 0xE0A0-0xE0BF is webOS's live block, no longer a guess: keyIdentifierForPalmCode
      // (libWebKitLuna @0x53fc78) defines 0xE0A0-A3 arrows, 0xE0B1 Home button, 0xE0B2 Launcher,
      // 0xE0B3/B4 PageUp/PageDown. The same table's 0xE0E2-0xE0E7 (Previous/Next/Menu/Meta)
      // sit past 0xE0BF and are swallowed by their own range below (T-213, 2026-10-01) — until
      // then they fell through and inserted an invisible glyph like any other PUA code.
      // 0xF700-0xF8FF is now a GUARD ONLY - its mapping constants were deleted because nothing on
      // this platform emits them (same table, no 0xF7xx anywhere). Kept because the asymmetry is
      // one-sided: one compare, versus re-opening the invisible-glyph bug above if that binary
      // read is wrong. Do NOT read its presence as evidence that webOS uses the NSEvent range.
      else if ((c >= 0xE0A0 && c <= 0xE0BF) || (c >= 0xE0E2 && c <= 0xE0E7)) c = 0u;
      else if (c >= 0xF700 && c <= 0xF8FF) c = 0u;
      if (c) {
        char buf[5] = {0};
        if (c < 0x80) { buf[0] = (char)c; }
        else if (c < 0x800) { buf[0] = (char)(0xC0 | (c >> 6)); buf[1] = (char)(0x80 | (c & 0x3F)); }
        else if (c < 0x10000) { buf[0] = (char)(0xE0 | (c >> 12)); buf[1] = (char)(0x80 | ((c >> 6) & 0x3F)); buf[2] = (char)(0x80 | (c & 0x3F)); }
        else { buf[0] = (char)(0xF0 | (c >> 18)); buf[1] = (char)(0x80 | ((c >> 12) & 0x3F)); buf[2] = (char)(0x80 | ((c >> 6) & 0x3F)); buf[3] = (char)(0x80 | (c & 0x3F)); }
        mPage->InsertText(buf);
        mNeedsPaint = true;
      }
      // else: an unmapped control/nav key — swallow it (do not insert).
    }
    if (mNeedsPaint) maybePaint();   // paint now, in this keyDown, instead of waiting for the tick
    return;
  }
  mPage->KeyEvent("keydown", key, chr, modifiers);
  // …AND a keypress. Gecko does NOT derive keypress from keydown for SYNTHESIZED events — the
  // native widget code that normally does it is not in this path — so a caller that sends only
  // keydown/keyup produces a key sequence no keypress listener ever sees. That is not a corner
  // case: XUL `<key>` elements match on keypress (about:config's own
  // `<key keycode="VK_RETURN" oncommand="ModifySelected()">` is one), and plenty of web pages
  // listen for keypress rather than keydown. Measured 2026-08-04: with keydown/keyup alone the
  // document saw `down:65,up:65` and no `press:` at all, and Enter on a selected about:config
  // row did nothing.
  mPage->KeyEvent("keypress", key, chr, modifiers);
  mNeedsPaint = true;
}
void BrowserPageGoanna::keyUp(int key, int modifiers, int chr) {
  modifiers = palmModifiers(modifiers);
  static const bool kGreKeys = getenv("JIHAD_GRE_KEYS") != nullptr;   // see keyDown
  // T-576: the keyboard's joystick sends an arrow's press and release together, and a game that looks at the keys once
  // a frame (Key.isDown) never saw one: with no text field focused, a key is held down for kKeyHoldMs at least
  auto it = mKeyDownMs.find(key);
  if (mPage && it != mKeyDownMs.end() && !mPage->HasFocusedEditable()) {
    int64_t due = it->second + kKeyHoldMs;
    mKeyDownMs.erase(it);
    if (jihadNowMs() < due) { mHeldKeyUps.push_back({key, modifiers, chr, due}); return; }
  } else if (mPage) {
    // a release that is NOT held, and why (a Mojo run read a 2 ms hold on a typed letter, 2026-11-08)
    fprintf(stderr, "[jihad-bs] keyup %d not held: %s\n", key, it == mKeyDownMs.end() ? "no press recorded" : "a field is focused");
  }
  if (mPage) { mPage->KeyEvent("keyup", key, chr, modifiers, kGreKeys); mNeedsPaint = true; }
}
// T-658: the modifier mask of a key as the device sends it, into npPalm's (Ctrl 1, Alt 2, Shift 4, Meta 8). A hardware
// keyboard's key pressed with Shift held arrives with the mask 0x80 (measured 2026-11-16 on the emulated kernel
// keyboard), none of which is an npPalm bit: Ctrl+V reached a movie with mods 0, and the engine read 0x20 and 0x80 as
// CapsLock and FnLock. Nothing else passes.
// Ctrl is 0x40 (measured 2026-11-19, cavekit-find-on-page.md R1: Ctrl with F, G and H, left and right Ctrl; Ctrl+H comes
// as key 8, its control code); 0x20 is Ctrl+V's alone, the paste the window server makes of that chord (T-658's own
// reading). Alt sets no bit at all (Alt+F and Alt+G arrive bare). 0x40 had been taken for Alt "by the same layout": every
// Ctrl+letter reached the page as Alt+letter, and Ctrl+F never opened the find bar.
int BrowserPageGoanna::palmModifiers(int modifiers) {
  const int out = (modifiers & 0xF) | ((modifiers & 0x60) ? 1 : 0) | ((modifiers & 0x80) ? 4 : 0);
  if (out != modifiers && mModsLogged < 8) {
    ++mModsLogged;
    fprintf(stderr, "[jihad-bs] key: the modifier mask 0x%x read as 0x%x\n", modifiers, out);
  }
  return out;
}
// the releases held back by keyUp: those due, or with a key all of that key's
void BrowserPageGoanna::flushKeyUps(int onlyKey) {
  static const bool kGreKeys = getenv("JIHAD_GRE_KEYS") != nullptr;
  int64_t now = jihadNowMs();
  for (size_t i = 0; i < mHeldKeyUps.size();) {
    HeldKeyUp k = mHeldKeyUps[i];
    if (onlyKey >= 0 ? k.key != onlyKey : now < k.dueMs) { ++i; continue; }
    mHeldKeyUps.erase(mHeldKeyUps.begin() + i);
    if (mPage) { mPage->KeyEvent("keyup", k.key, k.chr, k.modifiers, kGreKeys); mNeedsPaint = true; }
  }
}
// Shared enqueue for every input kind (F-9). Records only — pump() dispatches.
static int64_t gJihadPressMs = 0, gJihadMoveFirstMs = 0, gJihadMoveLastMs = 0;
static int gJihadPressMoves = 0, gJihadPressSent = 0, gJihadPressMoveMs = 0;

void BrowserPageGoanna::queueInput(int type, int x, int y, int detail) {
  // Coalesce a run of pointer moves into the newest position. A drag delivers a move per touch
  // sample (~60/s) while pump() runs on the ~16 ms tick, so without this the queue grows faster
  // than it drains and every stale intermediate position is still dispatched — latency that
  // compounds for as long as the finger is down. Only the LAST move matters for hover/drag
  // tracking. Merging only when the queue's LAST entry is also a move is what keeps this safe: a
  // move that must PRECEDE a down/click is never swallowed, and down/up/click/contextmenu — each
  // semantically significant — are never coalesced.
  // T-575: over a plugin every position counts: a game follows the path, and the card's moves come in
  // bursts, so a tick's worth merged left 17 of 32 (cavekit-flash R5 asks 20 a second). A few may wait
  // there; a plugin that stops answering still merges them.
  if ((type == PM_MOVE || type == PM_TOUCHMOVE) && !mPendingMouse.empty() &&
      mPendingMouse.back().type == type && (mEmittedFlashRects.empty() || mPendingMouse.size() >= 16)) {
    mPendingMouse.back().x = x; mPendingMouse.back().y = y;
    return;
  }
  // Bound the queue so a page whose handler never yields cannot grow it without limit. Reaching
  // this needs a multi-second pump stall (coalescing keeps a normal drag at ~1 entry), so the
  // policy only has to be sane, not clever: drop the OLDEST entry — and, when that is a
  // press, its matching release too, so a half-gesture is never left behind (a lone mouseup is a
  // stray DOM event; a lone mousedown latches the element :active and the page's drag state until
  // the next gesture).
  if (mPendingMouse.size() >= 256) {
    int dropped = mPendingMouse.front().type;
    mPendingMouse.erase(mPendingMouse.begin());
    if (dropped == PM_DOWN || dropped == PM_TOUCHSTART) {
      const int mate = (dropped == PM_DOWN) ? PM_UP : PM_TOUCHEND;
      for (size_t i = 0; i < mPendingMouse.size(); ++i) {
        if (mPendingMouse[i].type == mate) { mPendingMouse.erase(mPendingMouse.begin() + i); break; }
        if (mPendingMouse[i].type == dropped) break;   // next gesture began; this one had no release
      }
    }
  }
  PendingMouse pm; pm.type = type; pm.x = x; pm.y = y; pm.detail = detail;
  mPendingMouse.push_back(pm);
}

// T-584: a pen down on a movie (content coords, as the flash rects): the core hold's touch trigger
void BrowserPageGoanna::notePluginTouch(int x, int y) {
  for (const auto& kv : mEmittedFlashRects)
    if (x >= kv.second.l && x < kv.second.r && y >= kv.second.t && y < kv.second.b) {
      const bool fresh = !mPluginTouchMs || jihadMonoMs() - mPluginTouchMs > 300;   // a tap's down, then its click
      mPluginTouchMs = jihadMonoMs();
      // with JIHAD_FRAME_GAP_MS, the pen down's wall clock beside the stages' (the card's leg: the tap to here)
      static const int sGapMs = getenv("JIHAD_FRAME_GAP_MS") ? atoi(getenv("JIHAD_FRAME_GAP_MS")) : 0;
      if (sGapMs > 0 && fresh) {
        struct timeval tv; gettimeofday(&tv, nullptr);
        fprintf(stderr, "[jihad-frame] a pen down on the movie at %lld\n", (long long)tv.tv_sec * 1000 + tv.tv_usec / 1000);
      }
      return;
    }
}

void BrowserPageGoanna::mouseEvent(int type, int x, int y, int /*detail*/) {
  if (!mPage) return;
  // The BrowserAdapter's wire convention is 0=mousedown, 1=mouseup, 2=mousemove
  // (asyncCmdMouseEvent in BrowserClientBase). A tap sends down(0) then up(1); the old
  // mapping (1->down, 2->up, 0->move) was shifted, so a tap became move+down with no
  // mouseup -> links/buttons never activated. Match the adapter exactly.
  // RECORD ONLY (F-9) — see mPendingMouse in the header for why this must not dispatch here.
  // x,y are already CONTENT coords (see clickAt) -- do not re-map.
  int t = (type == 0) ? PM_DOWN : (type == 1) ? PM_UP : PM_MOVE;
  if (t == PM_DOWN) { notePluginTouch(x, y); jihadCardInputNote(); }   // T-584: the core hold's touch triggers
  if (t == PM_DOWN || t == PM_UP) noteGesture();   // T-711 review F1: a pen's press is a tap for the handoff gate
  // T-575: how many moves a press sent, against how many reach the engine (the move loop in pump)
  {
    const int64_t now = jihadNowMs();
    if (t == PM_DOWN) { gJihadPressMs = now; gJihadPressMoves = 0; gJihadPressSent = 0; gJihadMoveFirstMs = gJihadMoveLastMs = 0; }
    else if (t == PM_MOVE) { gJihadPressMoves++; if (!gJihadMoveFirstMs) gJihadMoveFirstMs = now; gJihadMoveLastMs = now; }
    else if (gJihadPressMs) {
      fprintf(stderr, "[jihad-bs] a press of %d ms: %d moves from the card in %d ms, %d sent on, %d ms in sending them\n", (int)(now - gJihadPressMs), gJihadPressMoves, (int)(gJihadMoveLastMs - gJihadMoveFirstMs), gJihadPressSent, gJihadPressMoveMs);
      gJihadPressMoveMs = 0;
      gJihadPressMs = 0;
    }
  }
  queueInput(t, x, y, 0);
  mNeedsPaint = true;
}
void BrowserPageGoanna::holdAt(int x, int y) {
  if (!mPage) return;
  // x,y are already CONTENT coords, exactly like mouseEvent/clickAt: the adapter's long-press
  // sends asyncCmdHoldAt(m_penDownDoc.x, m_penDownDoc.y) — the SAME m_penDownDoc it passes to
  // asyncCmdMouseEvent(mousedown) (render/adapter/BrowserAdapter.cpp). The old mapToContent here
  // re-divided by zoom and re-added the engine scroll, so a long-press on a scrolled page resolved
  // against a point far below the finger (scroll y=1000 -> contextmenu at y~2000: wrong element or
  // none). This is the same double-transform already fixed for clickAt. Removing it also drops a
  // layout flush (mapToContent -> GetScrollXY(flushLayout=true)) that ran in the YAP callback —
  // precisely the unguarded engine work this queue exists to eliminate.
  mHoldWithheld = mWithheldHit && x == mWithheldX && y == mWithheldY;   // T-690: this hold's own hit test withheld a link or image
  mWithheldHit = false;
  queueInput(PM_CONTEXTMENU, x, y, 2);
  mNeedsPaint = true;
}

void BrowserPageGoanna::docToViewport(int* x, int* y, bool discrete) {
  if (!mPage) return;
  double ox = 0, oy = 0;
  docOffset(&ox, &oy, discrete);
  *x = (int)(*x - ox + 0.5); *y = (int)(*y - oy + 0.5);
}

// The offset a document point loses to become a point in the engine's viewport.
// The adapter's document coords are already CSS px: every path that makes them divides by
// its own zoom first (clickAt, the native tap, the pen-down anchor: (scroll + point) / zoom).
// docToViewport divided AGAIN (since 2026-08-02, written for "zoomed doc px"), so on any page shown
// at a zoom other than 1 a tap landed 1/zoom too far right and down — desktop Wikipedia at
// its 0.69 fit took a tap at x=751 to x=1091, past the article (owner 2026-10-08: "mojo tap
// targets seem inaccurate … I get duckduckgo when I click wikipedia").
void BrowserPageGoanna::docOffset(double* ox, double* oy, bool discrete) {
  *ox = 0; *oy = 0;
  if (!mPage) return;
  if (gpuAlignForHitTest(discrete)) {
    // T-524: the GPU path keeps the card's position in the ENGINE's scroll (the anchor, the compositor
    // shifting the rest), never in the render pan: the pan branch below read 0 there and a tap on a
    // scrolled page at any zoom but 1 hit the unscrolled viewport (the emulated finger's second double
    // tap on desktop Wikipedia at 2.33: "no block" at a point outside the viewport, 2026-10-24).
    int ex = 0, ey = 0;
    if (mPage->GetEngineScroll(&ex, &ey)) { *ox = ex; *oy = ey; }
    return;
  }
  double z = (mZoom >= 0.99 && mZoom <= 1.01) ? 1.0
           : ((mZoom >= 0.05 && mZoom <= 20.0) ? mZoom : 1.0);
  if (z != 1.0) {
    // Zoomed (software path): the engine scroll is parked at 0; the visual-viewport pan carries the offset.
    mPage->GetRenderPan(ox, oy);
  } else {
    // z~1: the engine scroll carries it. No layout flush in an input path.
    int ex = 0, ey = 0;
    if (mPage->GetScrollXY(&ex, &ey, /*flushLayout*/false)) { *ox = ex; *oy = ey; }
  }
}

// T-524: on the GPU path the engine sits at the anchor, up to a quarter of a height from where the
// card is (gpuScrollTo's margin; the compositor shifts the painted rows the rest of the way), so a
// point in the card's view can fall outside the engine's viewport, where ElementFromPoint answers
// nothing. Before a discrete hit test (a tap, a hold, a double tap; not a move) the engine is
// scrolled to the card's own position — the same move the anchor rule makes a little later — and
// the anchor follows. Returns true when the GPU path's mapping (the engine scroll) applies.
bool BrowserPageGoanna::gpuAlignForHitTest(bool discrete) {
  if (!mPage || !mPage->GpuPath() || getenv("JIHAD_GPU_OLD_SCROLL")) return false;
  if (!discrete || mGpuZoomHoldMs) return true;   // a zoom hold: the engine stays until its frame is out
  const double z = (mZoom >= 0.05 && mZoom <= 20.0) ? mZoom : 1.0;
  const int wx = (int)(mAdapterScrollX / z), wy = (int)(mAdapterScrollY / z);
  int sx = 0, sy = 0;
  if (!mPage->GetEngineScroll(&sx, &sy) || (sx == wx && sy == wy)) return true;
  mPage->ScrollTo(wx, wy);
  int nx = sx, ny = sy;
  if (mPage->GetEngineScroll(&nx, &ny)) { mGpuAnchorX = nx; mGpuAnchorY = ny; mGpuAnchorValid = true; }
  static int sN = 0;
  if (sN++ < 12)
    fprintf(stderr, "[jihad-bs] hit test: the engine moved to the card's %d,%d (was %d,%d, now %d,%d)\n",
            wx, wy, sx, sy, nx, ny);
  return true;
}

// Double-tap zoom (YAP ZoomSmartCalculateRequest → SmartZoomCalculateResponseSimple). The request
// was a stub here until 2026-10-07, so a double tap did nothing in any shell (owner: "double
// tapping to zoom does not work"). (x,y) arrive in CSS page px — the adapter has already added
// its scroll and divided by its zoom (prvSmartZoom) — so only the scroll/pan is taken off here
// (the second half of docToViewport), and put back on the answer. The adapter fits the block's
// width to the screen, and a second double tap on it goes back to the page's fit.
void BrowserPageGoanna::smartZoomRequest(int x, int y) {
  if (!mPage) return;
  double ox = 0, oy = 0;
  docOffset(&ox, &oy, true);
  int vx = (int)(x - ox + 0.5), vy = (int)(y - oy + 0.5);
  // T-575: a double tap on a movie engages it (the adapter's gesture lock) and the keyboard comes up; the
  // keys go to the focused element, which is still the page. The space bar scrolled the page.
  for (const auto& kv : mEmittedFlashRects) {
    if (x >= kv.second.l && x < kv.second.r && y >= kv.second.t && y < kv.second.b) {
      char extra[64];
      snprintf(extra, sizeof extra, "\"x\":%d,\"y\":%d", vx, vy);
      runPageCommand("focusPlugin", extra);
      // 12 s, not 6: the Enyo card's keyboard and resize come later than the others' and its move
      // fell past the window once (cover script, 2026-11-08), read as the adapter's echo and lost
      mContentScrollUntilMs = jihadNowMs() + 12000;
      // T-289: the movie was engaged by its first tap; this double tap asks for the keyboard, not a
      // zoom. No answer (as at the fit, T-524): a block answered here zoomed the page under the
      // finger and the stage no longer landed where the finger did.
      fprintf(stderr, "[jihad-bs] smartZoom at %d,%d: in a movie -> focusPlugin, no zoom\n", x, y);
      return;
    }
  }
  int l = 0, t = 0, r = 0, b = 0;
  if (!mPage->SmartZoomBlockAt(vx, vy, &l, &t, &r, &b)) {
    // No block under the finger. Zoomed in past the page's fit, the double tap goes back to the fit
    // (what a second double tap is for): the page's whole width is answered as the block, and the
    // adapter's zoom for it (narrower than the fit) clamps up to the fit, the tapped row kept in view.
    // At the fit, no answer: stock's empty rect would have the adapter zoom to its maximum (T-524).
    const double z = (mZoom >= 0.05 && mZoom <= 20.0) ? mZoom : 1.0;
    const double fit = mLastContentW > 0 ? (double)mPage->Width() / (double)mLastContentW : 1.0;
    if (mLastContentW > 0 && z > fit * 1.02) {
      fprintf(stderr, "[jihad-bs] smartZoom at %d,%d: no block, zoomed in (%.4f over the fit %.4f) -> the page's width\n",
              x, y, z, fit);
      mSink.msgSmartZoomCalculateResponseSimple(x, y, 0, y - 10, mLastContentW, y + 10, 0);
      return;
    }
    fprintf(stderr, "[jihad-bs] smartZoom at %d,%d: no block\n", x, y);
    return;
  }
  l += (int)ox; r += (int)ox; t += (int)oy; b += (int)oy;
  fprintf(stderr, "[jihad-bs] smartZoom at %d,%d -> block [%d,%d %d,%d]\n", x, y, l, t, r, b);
  mSink.msgSmartZoomCalculateResponseSimple(x, y, l, t, r, b, 0);
}

bool BrowserPageGoanna::imageInfo(int x, int y, GoannaRenderPage::ImageInfo* out) {
  if (!mPage) return false;
  docToViewport(&x, &y);
  return mPage->ImageAt(x, y, out);
}

// T-689: the wallpaper's scratch folder and the files this daemon wrote there, each ended by its card ("jihad:done:")
// when the system's import has its own copy. One a card never ended (it closed, the daemon was stopped) goes at the next
// wallpaper, once it is ten minutes old: never a file another shell's daemon is still handing to the import.
static const char kJihadScratchDir[] = "/media/internal/.jihad-scratch";
// Is the media volume mounted at /media/internal? By the kernel's own list (a bind mount on LuneOS has its parent's
// device number, so the numbers do not say).
static bool jihadMediaMounted() {
  FILE* f = fopen("/proc/mounts", "r");
  if (!f) return false;
  char dev[256], at[256]; bool found = false;
  while (!found && fscanf(f, "%255s %255s %*[^\n]", dev, at) == 2) found = strcmp(at, "/media/internal") == 0;
  fclose(f);
  return found;
}
static std::set<std::string>& jihadScratchFiles() { static std::set<std::string> s; return s; }
// The scratch folder is a folder of its own, never a link to another (a volume that has links, and an app that can
// write the media storage, could point the name elsewhere: the review of 2026-11-30, F-007).
static bool jihadScratchIsFolder() { struct stat st; return lstat(kJihadScratchDir, &st) == 0 && S_ISDIR(st.st_mode); }
// A name the daemon gives a wallpaper's file: "-" and six hex digits before the extension ("-2" and on after them).
static bool jihadScratchName(const char* n) {
  const char* dot = strrchr(n, '.');
  if (!dot) return false;
  const char* e = dot;
  while (e > n && isdigit((unsigned char)e[-1])) --e;             // "-2": a second file of one name
  if (e > n && e < dot && e[-1] == '-') --e; else e = dot;
  if (e - n < 7 || e[-7] != '-') return false;
  for (int i = 1; i <= 6; ++i) if (!isxdigit((unsigned char)e[-i])) return false;
  return true;
}
static void jihadScratchSweep() {
  if (!jihadScratchIsFolder()) return;
  DIR* dp = opendir(kJihadScratchDir);
  if (!dp) return;
  const time_t now = time(nullptr);
  while (struct dirent* e = readdir(dp)) {
    if (e->d_name[0] == '.' || !jihadScratchName(e->d_name)) continue;
    const std::string p = std::string(kJihadScratchDir) + "/" + e->d_name;
    struct stat st;
    if (lstat(p.c_str(), &st) == 0 && S_ISREG(st.st_mode) && now - st.st_mtime > 600) { unlink(p.c_str()); jihadScratchFiles().erase(p); }
  }
  closedir(dp);
  rmdir(kJihadScratchDir);   // once nothing is left in it
}

void jihadScratchSweepOnce() { static bool done = false; if (!done) { done = true; jihadScratchSweep(); } }

void BrowserPageGoanna::saveImage(int x, int y, const char* dir, int32_t queryNum) {
  // T-688 (cavekit-image-menu.md R2): Copy Image rides the same frozen command with the folder "jihad:clipboard": the
  // picture onto the engine's clipboard, and its address as the answer's path for the card to put on the system's
  // clipboard as text (no file is written)
  if (dir && strcmp(dir, "jihad:clipboard") == 0) {
    std::string src, why;
    bool ok = false;
    if (mPage) { docToViewport(&x, &y); ok = mPage->CopyImageAt(x, y, &src, &why); }
    fprintf(stderr, "[jihad-bs] copyImage q=%d: %s\n", queryNum, ok ? "on the clipboard" : why.c_str());
    mSink.msgSaveImageAtPointResponse(queryNum, ok, ok ? src.c_str() : why.c_str());
    return;
  }
  // T-689 (cavekit-image-menu.md R5): "jihad:done:PATH" ends a wallpaper's scratch file once the system has its own
  // copy (or has refused it): only a file this daemon wrote for a wallpaper is removed, whatever the card names
  if (dir && strncmp(dir, "jihad:done:", 11) == 0) {
    const std::string path = dir + 11;
    const bool ours = jihadScratchFiles().count(path) > 0;
    const bool gone = ours && (unlink(path.c_str()) == 0 || errno == ENOENT);
    if (gone) jihadScratchFiles().erase(path);   // still this daemon's to end while it stands
    if (gone) rmdir(kJihadScratchDir);   // the folder too, once it is empty: nothing of the browser's left on the media storage
    fprintf(stderr, "[jihad-bs] saveImage q=%d: the wallpaper's scratch file %s\n", queryNum,
            !ours ? "not this daemon's, left alone" : gone ? "removed" : "NOT removed");
    mSink.msgSaveImageAtPointResponse(queryNum, gone, "");
    return;
  }
  // the folders the card's entries name, and nothing else: /media/internal (Photos) or under it, /tmp (a picture to
  // share); no "..", no other root. "jihad:wallpaper" is the daemon's own scratch folder on the media storage (hidden:
  // the media index never lists it), for the file the system's wallpaper import reads.
  std::string d = dir ? dir : "";
  const bool scratch = d == "jihad:wallpaper";
  if (scratch) d = kJihadScratchDir;
  while (d.size() > 1 && d.back() == '/') d.pop_back();
  const bool allowed = d.find("..") == std::string::npos &&
                       (d == "/media/internal" || d.compare(0, 16, "/media/internal/") == 0 || d == "/tmp");
  // the storage there to be written (R4: "the device in USB drive mode"): the media volume mounted (as a USB drive it is
  // the host's, and /media/internal an empty folder of the system's own volume), the folder a folder and writable
  const char* why = !allowed ? "a folder not the card's to name" : nullptr;
  if (!why && d != "/tmp" && !jihadMediaMounted()) why = "the storage is not available";
  if (!why && scratch) {
    jihadScratchSweep();
    mkdir(kJihadScratchDir, 0755);
    if (!jihadScratchIsFolder()) why = "the storage is not available";
  }
  if (!why) {
    struct stat ds; struct statvfs vf;
    if (stat(d.c_str(), &ds) != 0 || !S_ISDIR(ds.st_mode) || access(d.c_str(), W_OK) != 0 ||
        statvfs(d.c_str(), &vf) != 0 || (vf.f_flag & ST_RDONLY)) why = "the storage is not available";
    else if (vf.f_bavail == 0) why = "the storage is full";
  }
  bool begun = false;
  std::string whyNot;
  if (mPage && !why) {
    docToViewport(&x, &y);
    // the answer goes through this page's sink, if the page is still alive when the file is done
    BrowserPageGoanna* self = this;
    const uint64_t serial = mSerial;
    begun = mPage->SaveImageAt(x, y, d, [self, serial, queryNum, d, scratch](bool ok, const std::string& path) {
      bool alive = false;
      for (BrowserPageGoanna* p : jihadLivePages()) if (p == self && p->mSerial == serial) alive = true;
      struct stat st; long long bytes = (ok && stat(path.c_str(), &st) == 0) ? (long long)st.st_size : -1;
      // where it went, without its name (the name comes from the image's address): in the folder asked or not, shown
      // or hidden, and the name's length (T-693's hostile names)
      const size_t slash = path.rfind('/');
      const std::string base = slash == std::string::npos ? path : path.substr(slash + 1);
      const bool inFolder = ok && slash != std::string::npos && path.compare(0, slash, d) == 0;
      if (ok && scratch) jihadScratchFiles().insert(path);
      if (ok) fprintf(stderr, "[jihad-bs] saveImage q=%d: saved (%lld bytes) %s, %s, a name of %zu characters%s\n", queryNum, bytes,
                      inFolder ? "in the folder asked" : "OUTSIDE the folder asked", !base.empty() && base[0] == '.' ? "HIDDEN" : "shown", base.size(),
                      scratch ? ", for the wallpaper" : "");
      // a failure's `path` is why (the persist's own account: the storage full or gone, or the image no longer to be had)
      else fprintf(stderr, "[jihad-bs] saveImage q=%d: failed, nothing left (%s)\n", queryNum, path.c_str());
      if (alive) self->mSink.msgSaveImageAtPointResponse(queryNum, ok, path.c_str());
      else if (ok && scratch) { unlink(path.c_str()); jihadScratchFiles().erase(path); }   // no card left to end it
    }, &whyNot, scratch);
  }
  if (!begun) {
    if (!why) why = whyNot.empty() ? "no image there" : whyNot.c_str();
    fprintf(stderr, "[jihad-bs] saveImage q=%d: not begun (%s)\n", queryNum, why);
    // the answer's path carries why, as Copy Image's does: the card says it after its own words
    mSink.msgSaveImageAtPointResponse(queryNum, false, allowed ? why : "");
  }
}

void BrowserPageGoanna::hitTest(int x, int y, std::string* json) {
  // x,y arrive as DOCUMENT coords (the adapter's m_penDownDoc); the engine query wants
  // viewport-relative CSS px — same mapping as the input drain. Runs the DOM query inline
  // (read-only — no event dispatch, no layout mutation), so the reply can be sent from the
  // YAP callback and the adapter's queued mousehold proceeds without waiting on a tick.
  if (!mPage) return;
  const int docX = x, docY = y;
  docToViewport(&x, &y);
  // T-690: a link or image where the page listens for contextmenu is withheld from this answer, so the card passes
  // the hold on, the page gets its event, and only a page that leaves it alone has the card's menu (the page-hold
  // notice then says so, by a flag: the card kept the addresses from this answer). The hold that follows names this
  // answer's document point again (the adapter sends the same point to both), which is how it is known for this one:
  // no clock (a busy device took 2.5 s once). Not while the page has taken this touch for itself: the hold's
  // contextmenu is then never given to it (touchSuppressesMouse), no notice would come, and the card's own menu at
  // once is what the person had before (the review of 2026-11-30, F-002).
  const bool pageHasTouch = mTouchSeqActive && mTouchSeqConsumed;
  mWithheldHit = false;
  mPage->HitTestAt(x, y, json, pageHasTouch ? nullptr : &mWithheldHit);
  mWithheldX = docX; mWithheldY = docY;
}

void BrowserPageGoanna::emitSelectPopupIfPending() {
  if (!mPage) return;
  std::string json, id;
  if (!mPage->TakeSelectPopup(&json, &id)) return;
  // The adapter reads the menu data from a FILE and unlinks it (BrowserAdapter::msgPopupMenuShow).
  // Write it to the variant's root-owned state dir (R8: never /media/internal, never /tmp world-
  // writable) as <state>/popup-<id>.json, 0644 (root daemon writes, the card-side adapter reads).
  std::string path = jihad::RuntimeResolvePath("1", (std::string("popup-") + id + ".json").c_str());
  if (path.empty()) {
    fprintf(stderr, "[jihad-bs] popupMenuShow: no state dir — dropping select popup\n");
    return;
  }
  FILE* f = fopen(path.c_str(), "wb");
  if (!f) { fprintf(stderr, "[jihad-bs] popupMenuShow: cannot write %s\n", path.c_str()); return; }
  // Fail CLOSED on a short write: the adapter forwards a truncated/empty file verbatim and
  // the card's createSelectPopup then throws inside JSON.parse mid-flow — AFTER showSpinner()
  // but before hideSpinner() — leaving a modal scrim over the card until relaunch (review #6).
  size_t wrote = fwrite(json.data(), 1, json.size(), f);
  int closed = fclose(f);
  if (wrote != json.size() || closed != 0) {
    fprintf(stderr, "[jihad-bs] popupMenuShow: short write %zu/%zu on %s — dropping popup\n",
            wrote, json.size(), path.c_str());
    unlink(path.c_str());
    return;
  }
  chmod(path.c_str(), 0644);
  fprintf(stderr, "[jihad-bs] popupMenuShow id=%s items->%s\n", id.c_str(), path.c_str());
  mSink.msgPopupMenuShow(id.c_str(), path.c_str());
}

// --- engine JS dialogs -> this page's card (browser-services R3) ------------------------------
//
// The engine raises a dialog on its own thread and BLOCKS the page until it has an answer. The
// frozen contract carries the question over YAP with the path of a FIFO, and the card's
// sendDialogResponse writes the answer back through it (BrowserAdapter::js_sendDialogResponse:
// a 4-byte big-endian length, then each argument NUL-terminated). Until now nothing in the daemon
// implemented DialogSink at all, so every engine dialog took its default and no card ever saw one.
//
// Blocking here is safe and is what the contract expects: the YAP message is written to the socket
// before we wait, and the answer comes back through the FIFO, not through the tick loop we are
// standing in. The TIMEOUT is the part that must not be skipped — a card that never answers (no
// dialog handler, a card that died mid-prompt) would otherwise hang the daemon forever.
// Create the reply FIFO for one dialog. Empty on failure (caller then takes the default).
std::string BrowserPageGoanna::makeDialogPipe() {
  static unsigned sSeq = 0;
  std::string path = jihad::RuntimeResolvePath("1",
      (std::string("dialog-") + std::to_string(++sSeq) + ".fifo").c_str());
  if (path.empty()) {
    fprintf(stderr, "[jihad-bs] dialog: no state dir for the reply pipe\n");
    return std::string();
  }
  unlink(path.c_str());
  if (mkfifo(path.c_str(), 0600) != 0) {
    fprintf(stderr, "[jihad-bs] dialog: mkfifo %s failed (%s)\n", path.c_str(), strerror(errno));
    return std::string();
  }
  return path;
}

// Block until the card answers through the FIFO, or the deadline passes. Fills accept/value
// from the adapter's wire format (4-byte big-endian length, then NUL-terminated args; arg0
// "1" accept / "0" cancel / "2" SSL trust-once, arg1 prompt text or username).
// The deadline is load-bearing: a card that never answers must not wedge the daemon.
bool BrowserPageGoanna::awaitDialogReply(const std::string& path, const char* what,
                                         bool* accept, std::string* value, int* answer,
                                         std::string* value2) {
  int fd = open(path.c_str(), O_RDONLY | O_NONBLOCK);
  if (fd < 0) {
    fprintf(stderr, "[jihad-bs] dialog: cannot open reply pipe (%s)\n", strerror(errno));
    unlink(path.c_str());
    return false;
  }
  // ONE deadline, sized for a person.
  //
  // This used to be two: a short 5 s "has anyone picked up the phone" wait (detected by the
  // read-only FIFO's POLLHUP clearing) followed by a long wait for the answer. That reasoning
  // was wrong about how the card replies. BrowserAdapter::js_sendDialogResponse opens the
  // pipe ONLY at the moment the user answers (BrowserAdapter.cpp — fopen(gDialogResponsePipe)
  // inside the response handler); nothing opens the write end while the dialog is merely on
  // screen. So POLLHUP never cleared early, the 5 s deadline always won, and EVERY dialog a
  // human took more than five seconds to answer was silently defaulted — the daemon had
  // already unlinked the FIFO by the time they tapped.
  //
  // That is the "clicking the button to install the add-on doesn't do anything" report:
  // it worked in every harness, because a scripted answerer replies in ~300 ms.
  //
  // The short deadline existed to stop a daemon with no card — or a front-end with no handler
  // for this dialog kind — from wedging for a full minute. That cost is real but bounded, and
  // it is far better than answering for the user. Harnesses that WANT a fast default set
  // JIHAD_DIALOG_MS.
  // A login dialog gets longer: a user name and a password typed with one finger on the glass
  // took more than a minute by finger (2026-10-25, a proxy's login), and the card still showed the
  // dialog after the daemon had taken the default — the answer then went nowhere.
  long deadlineMs = (what && strcmp(what, "auth") == 0) ? 180000 : 60000;
  if (const char* e = getenv("JIHAD_DIALOG_MS")) {
    long v = atol(e);
    if (v > 0) deadlineMs = v;
  }
  std::string data;
  int64_t start = jihadNowMs();
  bool got = false, writerSeen = false;
  for (;;) {
    int64_t elapsed = jihadNowMs() - start;
    if (elapsed >= deadlineMs) break;
    // The reply pipe, and the card's own socket beside it: a card that closes with the dialog up
    // (by finger 2026-10-25, the busy-script confirm) opens no pipe and sends nothing, so only its
    // socket's hang-up says it is gone — and said nothing to anyone for the rest of the minute.
    struct pollfd pfds[2];
    pfds[0].fd = fd; pfds[0].events = POLLIN; pfds[0].revents = 0;
    const int cfd = mSink.clientFd();
    pfds[1].fd = cfd; pfds[1].events = 0; pfds[1].revents = 0;      // POLLHUP/POLLERR come unasked
    int pr = poll(pfds, cfd >= 0 ? 2 : 1, 200);
    if (pr < 0) { if (errno == EINTR) continue; break; }
    if (cfd >= 0 && (pfds[1].revents & (POLLHUP | POLLERR | POLLNVAL)) && !got) {
      fprintf(stderr, "[jihad-bs] dialog %s: the card's socket hung up after %ld ms — taking the default\n",
              what, (long)(jihadNowMs() - start));
      break;
    }
    struct pollfd& pfd = pfds[0];
    // T-540: a card that closed while its dialog was up (by finger 2026-10-25: the busy-script
    // confirm, the card closed, the next card could not connect for a minute) answers nothing;
    // the main thread is not held for the deadline on its account.
    if (!got && !mSink.clientAlive()) {
      fprintf(stderr, "[jihad-bs] dialog %s: the card is gone after %ld ms — taking the default\n",
              what, (long)(jihadNowMs() - start));
      break;
    }
    if (pr == 0) continue;
    if (!(pfd.revents & POLLHUP) && !writerSeen) {
      // First moment the card has the write end open. Timed because "the dialog took a
      // while to appear" is otherwise unattributable: this line separates OUR side (engine
      // work to produce the dialog, already measured at ~2 ms on desktop) from the card's
      // side (YAP delivery + the front-end actually drawing something). Only the second
      // number can be large, and only the card can fix it.
      // (long) is not decoration: jihadNowMs() is int64_t and long is 32-bit on this ARM
      // target, so a bare %ld prints one word of a two-word vararg — a garbage number in the
      // one line that exists to be read as a measurement.
      fprintf(stderr, "[jihad-bs] dialog %s: card picked up after %ld ms\n",
              what, (long)(jihadNowMs() - start));
    }
    if (!(pfd.revents & POLLHUP)) writerSeen = true;   // someone has the write end open
    char buf[512];
    ssize_t n = read(fd, buf, sizeof buf);
    if (n > 0) { data.append(buf, (size_t)n); got = true; writerSeen = true; continue; }
    // A writer closing is NOT proof the answer is complete: the reply is a 4-byte length
    // followed by that many bytes, and a writer that opens/closes per write (or is simply
    // scheduled between the two) delivers the header alone. Breaking there truncated the
    // answer to nothing and every dialog read as "cancel" — believe the declared length,
    // not the close.
    if (n == 0 && got && data.size() >= 4) {
      const unsigned char* L = reinterpret_cast<const unsigned char*>(data.data());
      size_t declared = ((size_t)L[0] << 24) | ((size_t)L[1] << 16) |
                        ((size_t)L[2] << 8)  |  (size_t)L[3];
      if (data.size() >= 4 + declared) break;    // complete
    }
    // T-540: the card had the write end open and closed it without a byte — it went away with
    // the dialog up (by finger 2026-10-25: the card closed on the busy-script confirm, and the
    // next card could not connect for the rest of the minute). Nothing more will come.
    if (n == 0 && writerSeen && !got && (pfd.revents & POLLHUP)) {
      fprintf(stderr, "[jihad-bs] dialog %s: the card closed its reply pipe without answering after %ld ms "
                      "— taking the default\n", what, (long)(jihadNowMs() - start));
      break;
    }
    if (n < 0 && errno != EAGAIN && errno != EINTR) break;
  }
  if (!writerSeen && !got) {
    fprintf(stderr, "[jihad-bs] dialog %s: nobody opened the reply pipe in %ld ms — "
                    "no card is answering, taking the default\n", what, (long)(jihadNowMs() - start));
  }
  close(fd);
  unlink(path.c_str());
  if (!got || data.size() < 4) {
    fprintf(stderr, "[jihad-bs] dialog %s: no answer from the card — taking the default\n", what);
    return false;
  }
  fprintf(stderr, "[jihad-bs] dialog %s: answered after %ld ms\n", what,
          (long)(jihadNowMs() - start));
  size_t pos = 4;
  std::vector<std::string> args;
  while (pos < data.size() && args.size() < 4) {
    size_t end = data.find('\0', pos);
    if (end == std::string::npos) { args.push_back(data.substr(pos)); break; }
    args.push_back(data.substr(pos, end - pos));
    pos = end + 1;
  }
  // The three-way answer is carried THROUGH, not just collapsed. arg0 is "0"
  // reject / "1" trust always / "2" trust once; every dialog but the SSL confirm
  // only cares about the collapse, and the SSL confirm cannot act correctly
  // without the distinction (permanent vs session trust, on both sides).
  int raw = 0;
  if (!args.empty()) raw = (args[0] == "1") ? 1 : (args[0] == "2") ? 2 : 0;
  if (accept) *accept = (raw != 0);
  if (answer) *answer = raw;
  if (args.size() > 1 && value) *value = args[1];
  if (args.size() > 2 && value2) *value2 = args[2];   // user-name/password dialog: the password
  fprintf(stderr, "[jihad-bs] dialog %s -> %s (answer=%d)\n", what,
          raw ? "ACCEPT" : "cancel", raw);
  return true;
}

void BrowserPageGoanna::OnDialog(DialogKind kind, const char* text, DialogReply* reply) {
  if (!reply) return;
  // Defaults are the safe answer for each kind, and stand if anything below fails.
  reply->accept = false;
  reply->promptValue.clear();

  // The engine's own connection-error alert for a certificate we are about to ASK about.
  // With no error pages in this embedding the docshell reports a failed load through an alert —
  // "An error occurred during a connection to <host>. … (Error code: SSL_ERROR_…)" — and for a
  // certificate failure it arrives first, so the user got an unexplained modal about a
  // "malformed Server Hello" and only then, after dismissing it, the trust question that
  // actually matters (device screenshot 2026-10-01; unattended it also cost the full dialog
  // deadline before the SSL confirm appeared). The SSL confirm is the report of that failure.
  // Matched narrowly — a captured certificate error AND an NSS error identifier in the text —
  // so a page's own alert() is never swallowed.
  if (kind == DialogKind::Alert && mPage && text) {
    std::string h; int c = 0;
    if (mPage->GetCertError(&h, &c) &&
        (strstr(text, "SSL_ERROR_") || strstr(text, "SEC_ERROR_") || strstr(text, "MOZILLA_PKIX_ERROR_"))) {
      fprintf(stderr, "[jihad-bs] dialog alert suppressed — the certificate error on %s is reported "
                      "by the SSL confirm instead\n", h.c_str());
      reply->accept = true;
      return;
    }
  }

  std::string path = makeDialogPipe();
  if (path.empty()) {
    // no pipe (a full /var): nobody can be asked, and the player's question about a runaway script is answered as
    // below for the same reason (the review of 2026-11-24, F-010)
    if (kind == DialogKind::Confirm && text && strcmp(text, "Kill this Action Script?") == 0) {
      fprintf(stderr, "[jihad-bs] dialog confirm: no pipe for the player's runaway script's question: it is ended\n");
      reply->accept = true;
    }
    return;
  }

  const char* kindName = (kind == DialogKind::Alert)   ? "alert"
                       : (kind == DialogKind::Confirm) ? "confirm"
                       : (kind == DialogKind::Prompt)  ? "prompt" : "auth";
  fprintf(stderr, "[jihad-bs] dialog %s -> card (pipe %s)\n", kindName, path.c_str());

  switch (kind) {
    case DialogKind::Alert:   mSink.msgDialogAlert(path.c_str(), text ? text : ""); break;
    case DialogKind::Confirm: mSink.msgDialogConfirm(path.c_str(), text ? text : ""); break;
    case DialogKind::Prompt:  mSink.msgDialogPrompt(path.c_str(), text ? text : "",
                                                    reply->promptValue.c_str()); break;
    default:                  mSink.msgDialogUserPassword(path.c_str(), text ? text : ""); break;
  }

  const bool answered = awaitDialogReply(path, kindName, &reply->accept, &reply->promptValue, nullptr,
                                         kind == DialogKind::Auth ? &reply->password : nullptr);
  // T-580: the player's own question about a script that runs away, asked through the page's confirm in these
  // exact words, with nobody to answer it (the card closed under it, or its minute passed). The default, Cancel,
  // lets the script run on: the player asks again at once and for ever, the instance's destroy never gets through,
  // the main thread stands in that call, and no card of this shell gets a plugin until the hang watchdog ends the
  // daemon (device 2026-11-24: 74 s; docs/rounds/t580-2026-11-24/dialog-look). Nobody to ask means the script is
  // ended. Matched by the player's words alone, so a page's own confirm keeps Cancel as what no answer means.
  if (!answered && kind == DialogKind::Confirm && text && strcmp(text, "Kill this Action Script?") == 0) {
    fprintf(stderr, "[jihad-bs] dialog confirm: the player's runaway script has nobody to ask: it is ended\n");
    reply->accept = true;
  }
}

bool BrowserPageGoanna::popupsOpen() const {
  return mPage ? mPage->PopupsOpen() : false;
}

void BrowserPageGoanna::popupMenuSelect(const char* identifier, int selectedIdx) {
  // The card's native <select> list returned a choice (asyncCmdPopupMenuSelect). Apply it to
  // the held element and fire input/change; a negative index is a dismissal (no change).
  if (!mPage) return;
  // T-680: not a list's choice but the card's answer to its offer to save a login. The identifier is this browser's
  // own (a <select>'s is "sel<number>", GoannaRenderPage's), so the frozen command carries it as it is.
  if (identifier && strcmp(identifier, kLoginOfferName) == 0) { loginOfferAnswer(selectedIdx); return; }
  fprintf(stderr, "[jihad-bs] popupMenuSelect id=%s idx=%d\n", identifier ? identifier : "", selectedIdx);
  mPage->ApplySelectPopup(identifier, selectedIdx);
  mNeedsPaint = true;
}

void BrowserPageGoanna::pageCommand(const char* cmd, int queryNum) {
  if (!cmd) return;
  // A queue a card cannot grow without bound: sixteen is a great many menu taps per tick.
  if (!mPage || mPendingPageCmds.size() >= 16) {
    if (queryNum >= 0) mSink.msgCopySuccessResponse(queryNum, false);
    return;
  }
  PendingPageCmd c; c.cmd = cmd; c.queryNum = queryNum; c.navGen = mNavGen;
  mPendingPageCmds.push_back(c);
}

bool BrowserPageGoanna::runPageCommand(const char* cmd, const std::string& extraJson) {
  if (!mPage || !cmd) return false;
  // Copied text reaches the card as a file in the card's own application directory (the only
  // place a card may load a local file from — see the certificate details above for the same
  // constraint); the component is told where that is.
  std::string dir = jihad::RuntimeProfileDir();
  const size_t cut = dir.find_last_of('/');
  dir = (cut != std::string::npos && cut > 0) ? dir.substr(0, cut) + "/clip" : std::string();
  std::string json = std::string("{\"cmd\":\"") + cmd + "\",\"dir\":\"" + dir + "\"";
  if (!extraJson.empty()) { json += ","; json += extraJson; }
  json += "}";
  // The component reports a hand-over through the notification door, synchronously, so the
  // count moving across this call is the result.
  const unsigned before = jihad::PageCopiedCount();
  if (!mPage->NotifyChrome("jihad-page-command", json.c_str()))
    fprintf(stderr, "[jihad-bs] page command %s: no page window to act on\n", cmd);
  mNeedsPaint = true;
  return jihad::PageCopiedCount() != before;
}

void BrowserPageGoanna::insertStringAtCursor(const char* text) {
  { FrameLockGuard frameLock; if (mZoomBack.ok) zoomBackDrop(); }   // T-527 (review): the kept frame is from before this input
  // NB: never log `text` — it is user keystrokes (incl. passwords) and this stream is redirected
  // to a persistent, user-readable file on device (Jihad review F-163).
  // T-691: no field has the focus and a hold was on one a moment ago (the card's menu for it, Mochi's sheet, took the
  // focus away): the text waits for the pump, which gives that field its focus back first (the page's focus handlers
  // run there, in the page-lifetime guard, never in this socket callback). Pieces that follow wait behind it.
  if (mPage && text && *text && (!mPendingInserts.empty() || mPage->HeldEditableWaits())) {
    if (mPendingInserts.size() < 64) mPendingInserts.push_back(text);
    mNeedsPaint = true;
    return;
  }
  if (mPage && text) { mPage->InsertText(text); mNeedsPaint = true; if (mNeedsPaint) maybePaint(); }
}

void BrowserPageGoanna::dragStart(int x, int y) {
  // Latch the finger position. Normally nothing needs it (deltas drive scroll), but while a
  // menu is open the drag is a menu drag-select and needs an absolute point to hit-test.
  mDragX = x; mDragY = y;
  if (!mPage) return;
  if (mPage->PopupsOpen()) {
    int cx = x, cy = y; docToViewport(&cx, &cy);
    mPage->PopupHover(cx, cy);
    mNeedsPaint = true;
  }
}

void BrowserPageGoanna::dragProcess(int deltaX, int deltaY) {
  if (!mPage) return;
  // While a menu is open the drag belongs to the menu, not the page: track the finger and
  // highlight the row under it. Scrolling the page out from under an open menu is never what
  // the user meant, and the menu would then be drawn over the wrong content anyway.
  mDragX += deltaX; mDragY += deltaY;
  if (mPage->PopupsOpen()) {
    int cx = mDragX, cy = mDragY; docToViewport(&cx, &cy);
    mPage->PopupHover(cx, cy);
    mNeedsPaint = true;
    return;
  }
  // Drag scrolls the content opposite the finger; surface deltas -> content px.
  double z = (mZoom >= 0.05 && mZoom <= 20.0) ? mZoom : 1.0;
  int sx = 0, sy = 0; mPage->GetScrollXY(&sx, &sy);
  auto clamp = [](double v) -> int {
    if (v < -1000000.0) return -1000000; if (v > 1000000.0) return 1000000; return (int)v; };
  mPage->ScrollTo(clamp(sx - deltaX / z), clamp(sy - deltaY / z));
  mNeedsPaint = true;
}

void BrowserPageGoanna::dragEnd(int x, int y) {
  // Lifting over an open menu picks the highlighted row — the drag-select every desktop
  // menu does, and the natural touch equivalent of "press, slide, release".
  if (!mPage) return;
  if (mPage->PopupsOpen()) {
    int cx = (x || y) ? x : mDragX, cy = (x || y) ? y : mDragY;
    docToViewport(&cx, &cy);
    if (mPage->PopupActivate(cx, cy)) {
      fprintf(stderr, "[jihad-bs] drag ended over an open popup — picked that row\n");
    }
    mNeedsPaint = true;
  }
  /* otherwise: scroll already applied by dragProcess */
}

void BrowserPageGoanna::settingsJavaScriptEnabled(bool enable) {
  if (mPage) mPage->SetJavaScriptEnabled(enable);
}

// ---- double-activation suppressor (T-120, 2026-08-15) ---------------------------------------
//
// THE PROBLEM. With the adapter's JIHAD_TOUCH_EVENTS switch on, one finger reaches the page
// TWICE: once as DOM touch events (asyncCmdTouchEvent -> touchEvent above) and once as DOM mouse
// events (asyncCmdMouseEvent/clickAt -> queueInput). The second stream is not synthesized from
// the first — LunaSysMgr generates pen events for every finger whether or not the plugin also
// asked for touch — so Gecko's own touch-to-mouse suppression, which only ever suppresses mouse
// events it synthesized itself, cannot see the relationship. A page that handles touchstart and
// calls preventDefault (every carousel, map, and drawing surface) then gets its gesture AND a
// full mousedown/mouseup/click on top of it. That is the double-activation class this project
// treats as critical.
//
// THE ONLY AVAILABLE SIGNAL. sendTouchEventToWindow reports whether content called
// preventDefault. GoannaRenderPage::TouchEvent used to discard it; it now returns it, and this
// is what consumes it. preventDefault on touchstart is precisely the W3C signal for "I am
// handling this gesture, do not give me the compatibility mouse events".
//
// THE CORRELATION RULE, and why it is not by identity. The two streams share NO event id, no
// sequence number, and no timestamp — they are separate YAP commands. What they DO share is the
// one queue: touch and pen both land in mPendingMouse, so their relative ORDER is total and
// reliable (that is why the queue exists — see the PM_* comment in the header). So:
//
//   1. SEQUENCE STATE is the primary rule. From a touchstart that content consumed until the
//      matching touchend, every queued mouse/click/contextmenu event is dropped. No geometry is
//      involved; during a live consumed gesture there is nothing else the pen stream can be.
//   2. A TIME+DISTANCE WINDOW covers the tail. The pen-up and the synthesized click arrive just
//      AFTER the touchend, when rule 1 has already disarmed. For kTailMs after the touchend, a
//      mouse event within kSlopPx of the last touch point is dropped too.
//   3. A RUNAWAY CAP bounds the damage. If a touchend never arrives (a lost cancel, a card
//      switch or a navigation mid-gesture — a navigation clears the input queue but cannot know
//      a finger is still down), rule 1 would suppress ALL pointer input for the life of the page —
//      an unusable browser. Suppression from rule 1 therefore also expires kMaxSeqMs after the
//      touchstart. Nothing else in this file self-heals, so it is spelled out here.
//
// FAILURE MODES, stated rather than hidden. NONE of this has run on hardware; the ordering and
// the timing constants are reasoned from the code, not measured.
//   * A page that consumes touchMOVE but not touchSTART (a scroll-hijacking list) is NOT
//      suppressed: the rule keys on touchstart, matching the W3C compatibility-event rule. Such
//      a page gets the mouse stream as it does today, which is the current behaviour, not a
//      regression.
//   * A real second finger landing on a DIFFERENT element within kTailMs of a consumed gesture
//      ending, and within kSlopPx of where the first ended, loses its click. kSlopPx is small
//      (a finger's own jitter) to keep that window narrow.
//   * If the device delivers the pen-down BEFORE the touchstart, that one leading mousedown
//      escapes. Its mouseup/click still do not, so a click is not fabricated — but a page
//      watching mousedown alone would see one. Determining the real order needs a device.
//   * The window is wall-clock (gettimeofday, as everything else here is). A clock step during
//      a gesture mis-sizes one window; it cannot latch, because rule 1 does not use time except
//      as a cap.
static const int64_t kTouchTailMs   = 400;   // pen-up + click after a touchend
static const int64_t kTouchMaxSeqMs = 5000;  // runaway cap on an unterminated sequence
static const int     kTouchSlopPx   = 48;    // document px; a fingertip's own wander

bool BrowserPageGoanna::touchSuppressesMouse(int type, int docX, int docY) {
  if (type != PM_DOWN && type != PM_UP && type != PM_MOVE &&
      type != PM_CLICK && type != PM_CONTEXTMENU)
    return false;
  const int64_t now = jihadNowMs();
  if (mTouchSeqActive && mTouchSeqConsumed) {
    if (now - mTouchSeqStartMs <= kTouchMaxSeqMs) return true;
    // Rule 3: the sequence never ended. Disarm and let input through rather than wedge the page.
    fprintf(stderr, "[jihad-bs] touch suppressor: sequence ran %lldms with no touchend — disarming\n",
            (long long)(now - mTouchSeqStartMs));
    mTouchSeqActive = false; mTouchSeqConsumed = false; mTouchSuppressUntilMs = 0;
    return false;
  }
  if (now < mTouchSuppressUntilMs) {
    const int dx = docX - mTouchAnchorX, dy = docY - mTouchAnchorY;
    if (dx * dx + dy * dy <= kTouchSlopPx * kTouchSlopPx) return true;
  }
  return false;
}
void BrowserPageGoanna::touchEvent(int type, int /*count*/, int /*mods*/, const char* touchesJson) {
  if (!mPage) return;
  // Parse EVERY point in the touches payload, not just the first. The adapter builds
  // `[{"x":N,"y":N,"state":S}, …]` (BrowserAdapter::doTouchEvent) with one object per live
  // contact; keeping only the first made a two-finger gesture indistinguishable from a
  // one-finger one, so a pinch could not be expressed at all.
  //
  // COORDINATES ARE ALREADY IN DOCUMENT SPACE. The adapter divides by its zoom level and
  // subtracts the page offset before serializing (`touchDocPt`), unlike clickAt/mouseEvent,
  // which carry surface coordinates for us to map. This path used to call mapToContent on
  // them anyway — a second conversion of an already-converted point, which lands the touch
  // somewhere else entirely on any zoomed or scrolled page. The adapter is the contract, so
  // its coordinates are taken as given.
  std::vector<std::pair<int,int>> pts;
  if (touchesJson) {
    const char* c = touchesJson;
    while ((c = strstr(c, "\"x\"")) != nullptr) {
      int x = 0, y = 0;
      if (sscanf(c, "\"x\"%*[: ]%d", &x) != 1) break;
      const char* yk = strstr(c, "\"y\"");
      if (!yk || sscanf(yk, "\"y\"%*[: ]%d", &y) != 1) break;
      pts.push_back(std::make_pair(x, y));
      c = yk + 3;
    }
  }
  if (pts.empty()) return;
  // Queued like every other input (F-9/F5): TouchEvent -> SendTouchEventToWindow runs
  // touchstart/touchend page JS synchronously, so dispatching it from this YAP callback is the
  // same reboot-class crash door the queue was built to close.
  // type 3 is TouchCancelled (BrowserAdapter::handleTouchCancelled -> doTouchEvent(3, ...)). It used
  // to fall into the else and dispatch a phantom "touchmove" at the released coordinates, which is
  // worse than nothing: a page tracking a drag sees the finger STOP rather than leave. Ending the
  // sequence is the closest thing the current PM_ set can express; a real "touchcancel" needs a new
  // PM_ value, and the engine already accepts the string (GoannaRenderPage::TouchEvent passes the
  // type straight to nsIDOMWindowUtils::sendTouchEventToWindow). Reachable as of 2026-08-15 —
  // BrowserAdapter::doTouchEvent is compiled in — but only when LunaSysMgr is started with
  // JIHAD_TOUCH_EVENTS=1, and never yet exercised on a device.
  int t = (type == 0) ? PM_TOUCHSTART : (type == 2 || type == 3) ? PM_TOUCHEND : PM_TOUCHMOVE;
  queueInput(t, pts[0].first, pts[0].second, 0);
  // Assign in BOTH directions. queueInput coalesces a run of PM_TOUCHMOVE into the queue's last
  // entry, so a two-finger move followed by a one-finger move would otherwise keep the stale
  // two-point list and dispatch a contact the user has already lifted.
  if (pts.size() > 1) mPendingMouse.back().pts = pts;
  else                mPendingMouse.back().pts.clear();
  mNeedsPaint = true;
}

// Emit failure/cert + location + title/url for a settled load, and return the reported uri ("" if the
// load failed, so the caller skips writing history). Does NOT emit the load-stopped boundary — isis's
// pageLoadStopped writes the app history entry from the title/url this sets, so load-stopped must run
// AFTER this or history records stale data (Codex F-004/F-334).
std::string BrowserPageGoanna::emitLocationAndTitle() {
  // R5: an overridable certificate error surfaces as an SSL-confirm dialog rather than a generic
  // failed load. R3: other network failures -> failed.
  bool failed = false; int code = 0; std::string furl;
  mPage->GetLoadError(&failed, &code, &furl);
  std::string chost; int ccode = 0;
  bool certErr = mPage->GetCertError(&chost, &ccode);
  fprintf(stderr, "[jihad-bs] loaderr failed=%d code=0x%x certErr=%d chost=%s ccode=0x%x\n",
          (int)failed, (unsigned)code, (int)certErr, chost.c_str(), (unsigned)ccode);
  if (certErr) {
    // R5: ask the card whether to trust this certificate, and ACT on the answer. This used to
    // pass an empty reply-pipe path, so the card could show the prompt but never answer it and
    // nothing consumed a decision — AcceptCurrentCert() existed and had no caller outside the
    // test. Now it takes the same FIFO every other dialog uses: on accept we add the validity
    // override and RELOAD, which is what makes "trust this site" actually load the page; on
    // decline (or no answer) the failed load stands.
    // The card needs a REAL certificate file: it disables "View Certificate" on
    // every show and re-enables it only once com.palm.certificatemanager has
    // answered getcertificatedetails for this path, and CertificateDetail skips
    // that call entirely when certFile is empty. We passed "" here, so the
    // button was dead by construction on every prompt. The same PEM is what the
    // platform store installs, so it is produced once and used for both.
    std::string certFile;
    std::string der;
    if (mPage->GetCertDer(&der))
      certFile = jihad::certstore::WriteCertPem(der.data(), der.size());
    // …and the certificate's readable details, for the card to show. On webOS CE a card
    // cannot reach com.palm.certificatemanager at all ("Service does not exist" on the public
    // bus, measured 2026-10-02), and while this dialog is up the daemon is parked on the reply
    // pipe and can answer nothing over Luna either — so a file the card reads is the one
    // channel that works inside the window. Two constraints shape it, both measured:
    //   * WHERE: LunaSysMgr lets a card load local files only from its own application
    //     directory ("isAllowedFileAccess: NOT ALLOWING FILE ACCESS … target: /var/ssl/…"),
    //     so it goes in <appdir>/certinfo/, beside the profile this daemon already keeps there.
    //   * WHAT: a SCRIPT, one call carrying one JSON object. The card's WebKit refuses the
    //     same bytes over XMLHttpRequest ("Cross origin requests are only supported for HTTP").
    // The strings in it come from the server's certificate, so the JSON writer escapes
    // everything that could end a string or a line. Named after the PEM so the card can
    // derive it from the certFile it is handed; removed when the dialog resolves.
    std::string certInfoFile;
    if (!certFile.empty()) {
      std::string info;
      std::string appDir = jihad::RuntimeProfileDir();
      const size_t cut = appDir.find_last_of('/');
      const size_t base = certFile.find_last_of('/');
      if (cut != std::string::npos && cut > 0 && mPage->GetCertInfoJson(&info)) {
        const std::string dir = appDir.substr(0, cut) + "/certinfo";
        mkdir(dir.c_str(), 0755);
        const std::string side = dir + "/" + certFile.substr(base == std::string::npos ? 0 : base + 1) + ".js";
        certInfoFile = side;
        FILE* f = fopen(side.c_str(), "w");
        if (f) {
          fputs("if(window.jihadCertInfo){window.jihadCertInfo(", f);
          fwrite(info.data(), 1, info.size(), f);
          fputs(");}\n", f);
          fclose(f); chmod(side.c_str(), 0644);
        }
      }
    }

    // …and the error code has to be in the card's numbering space. mErrorStatus
    // is an nsresult; the card matches Palm's small ordinals, so an unmapped
    // value leaves the dialog body EMPTY under three unexplained buttons.
    jihad::certstore::Problem problem;
    mPage->GetCertProblem(&problem);
    const int ordinal = jihad::certstore::PalmSslErrorOrdinalFor(problem, ccode);

    std::string pipePath = makeDialogPipe();
    fprintf(stderr, "[jihad-bs] dialog ssl-confirm -> card (pipe %s) host=%s "
                    "status=0x%x flags=%d(untrusted=%d selfSigned=%d mismatch=%d badTime=%d "
                    "expired=%d) -> ordinal %d cert=%s\n",
            pipePath.empty() ? "(none)" : pipePath.c_str(), chost.c_str(), (unsigned)ccode,
            (int)problem.haveFlags, (int)problem.untrusted, (int)problem.selfSigned,
            (int)problem.domainMismatch, (int)problem.notValidNow, (int)problem.expired,
            ordinal, certFile.empty() ? "(none)" : certFile.c_str());
    mSink.msgSSLConfirm2(pipePath.c_str(), chost.c_str(), ordinal, certFile.c_str());
    if (!pipePath.empty()) {
      bool trust = false;
      int answer = 0;
      awaitDialogReply(pipePath, "ssl-confirm", &trust, nullptr, &answer);
      // "1" is Trust Always, "2" is Trust Once. These were collapsed into one
      // bool, and the override below was hardcoded temporary, so Trust Always
      // did not survive a daemon restart even in Goanna's own store.
      const bool permanent = (answer == 1);
      if (trust) {
        if (mPage->AcceptCurrentCert(permanent)) {
          // Write-through to the platform store so the rest of the device sees
          // the same decision. Absent or failing store = Goanna-only trust; it
          // must never turn an accepted certificate into a failed load.
          if (!certFile.empty() &&
              jihad::certstore::Install(certFile.c_str(),
                                        permanent ? jihad::certstore::kTrustPermanent
                                                  : jihad::certstore::kTrustSession,
                                        this)) {
            // The store now holds a site's own certificate, where webOS's other trusted ones
            // are. components/jihadCerts.js reads that store for CAs (cavekit-proxies-certs R4)
            // and must never take this one as a root (the inspector, round 24).
            jihad::NotifyChromeGlobal("jihad-platform-cert",
                                      jihad::certstore::PemOf(der.data(), der.size()).c_str());
          }
          // Retry the load that FAILED, not the current document. CurrentUri() is the last
          // page that committed — when the certificate error came from a navigation away from
          // a page (the ordinary case: a link, a typed address), that is the page the user was
          // LEAVING, so "trust this site" reloaded the old page and the site never appeared
          // (device, 2026-10-01: trusted https://…:8443 from a file:// page, got the file://
          // page back). It only worked when the failed load was the card's first, where the
          // current document is still about:blank and the Reload() arm below is taken.
          std::string retry = (failed && !furl.empty()) ? furl : mPage->CurrentUri();
          fprintf(stderr, "[jihad-bs] ssl: %s override remembered for %s — reloading\n",
                  permanent ? "permanent" : "session", chost.c_str());
          // Reload through the normal load path so the retry reports load state as usual.
          if (!retry.empty() && retry != "about:blank") openUrl(retry.c_str());
          else mPage->Reload();
        } else {
          fprintf(stderr, "[jihad-bs] ssl: could not remember the override for %s\n", chost.c_str());
        }
      }
    }
    // Upstream unlinked the cert file once the dialog resolved, and so do we:
    // the card fetches its details at show time (setCertFile -> certFileChanged),
    // which is strictly inside the window we are blocked in, and the store has
    // already copied whatever it installed.
    jihad::certstore::ForgetCertPem(certFile);
    if (!certInfoFile.empty()) unlink(certInfoFile.c_str());
  }
  else if (failed) {
    mSink.msgFailedLoad("Goanna", code, jihadBoundedUri(furl).c_str(), "Load failed");
    mSink.msgSetMainDocumentError("Goanna", code, jihadBoundedUri(furl).c_str(), "Load failed");   // T-600
    // T-600: the bar shows the address that failed — at this moment the docshell still names the previous document
    // (the engine's error page for this failure commits after), so the card's bar kept the address before it
    if (!furl.empty()) mBarUrlOnce = furl;
  }
  std::string uri = emitLocationAndTitleCore();
  return failed ? std::string() : uri;
}

// The location + title/url half, WITHOUT the failure/cert half above. Split out for the
// same-document path: GetLoadError/GetCertError report the state of the last real LOAD, so
// running them again for a fragment change would re-raise the previous load's failure dialog
// (or re-emit msgFailedLoad) on a page that never reloaded.
// A page title as it may go to the card: control characters become spaces and it is cut at
// 1024 bytes on a UTF-8 boundary. The YAP packet is a fixed 16 KiB; a page can make its title as
// long as it likes, and an oversized field was skipped while the fields after it were still
// written — a malformed message (Codex 2026-10-06). No browser shows a 1 KB title anyway.
static std::string jihadBoundedTitle(const std::string& in) {
  std::string t = in;
  for (char& c : t) if ((unsigned char)c < 0x20 || c == 0x7f) c = ' ';
  if (t.size() > 1024) {
    size_t n = 1024;
    while (n > 0 && ((unsigned char)t[n] & 0xC0) == 0x80) --n;   // not inside a UTF-8 sequence
    t.resize(n);
  }
  return t;
}

std::string BrowserPageGoanna::emitLocationAndTitleCore() {
  // For internal about: pages, report the typed about: URL, not the data: URL the engine loaded
  // (keeps the bar showing about:jihad and avoids a huge data: history entry). NB: never emit
  // msgUrlRedirected for an ordinary HTTP 3xx redirect — in isis the app binds onUrlRedirected ->
  // openResource -> the DEFAULT (stock) browser, so a normal redirect (google.com -> www.google.com)
  // would leave Jihad. A redirect is just a location change, reported here.
  std::string uri = mAliasUrl.empty() ? mPage->CurrentUri() : mAliasUrl;
  if (!mBarUrlOnce.empty()) { uri = mBarUrlOnce; mBarUrlOnce.clear(); }   // T-600: a failed load's own address
  // T-600: under the card's error panel the engine shows its own error page; the bar keeps the address that failed
  if (uri.compare(0, 14, "about:neterror") == 0 || uri.compare(0, 15, "about:certerror") == 0 || uri.compare(0, 13, "about:blocked") == 0) {
    bool fl = false; int fc = 0; std::string fu;
    if (mPage->GetLoadError(&fl, &fc, &fu) && !fu.empty()) uri = fu;
  }
  const std::string wireUri = jihadBoundedUri(uri);
  mSink.msgLocationChanged(wireUri.c_str(), mPage->CanGoBack(), mPage->CanGoForward());

  // The isis address bar updates on the title+url message (BasicWebView.titleURLChange ->
  // urlTitleChanged -> ActionBar.setUrl), NOT on msgLocationChanged. If the page has no <title>, fall
  // back to the URL so the bar still shows where we are (review #6 F-003).
  { std::string title = jihadBoundedTitle(mPage->GetTitle());
    if (title.empty()) title = jihadBoundedTitle(wireUri);
    mLastTitleSent = title; mLastTitleEmitMs = jihadNowMs();
    bool cb = mPage->CanGoBack(), cf = mPage->CanGoForward();
    fprintf(stderr, "[jihad-bs] titleAndUrl title=[%.300s] uri=%s back=%d fwd=%d\n", title.c_str(), jihad::LogUri(wireUri).c_str(), (int)cb, (int)cf);
    mSink.msgTitleAndUrlChanged(title.c_str(), wireUri.c_str(), cb, cf); }
  return uri;
}

// Full completion boundary: progress, location/title, load-stopped, global history, geometry, repaint.
// emitProgress100 drives the bar to 100 (true for a normal completion and the watchdog's forced one;
// omit only if it is already at 100). Emits EXACTLY ONE load-stopped per load — the late-completion path
// deliberately does not call this (it only re-syncs the address bar), so pageLoadStopped/history run
// once (Codex F-361).
void BrowserPageGoanna::emitCompletion(bool emitProgress100) {
  if (emitProgress100) mSink.msgLoadProgress(100);
  // T-711, T-713: a load that ended in a handoff (a server's redirect to a mailto:, tel: or sms: address) put no page
  // up: the card is given the page's own address and title back (the bar returns to it) and the load's end, and the
  // global history gets no visit for it
  const bool handedOff = mPage->TakeEndedInHandoff();
  if (handedOff) restoreViewAfterHandoff();   // T-711 review F3: the page stays where it was, not at the reset's top
  mHandoffView.valid = false;                 // another load's end: the kept view is not its page's
  std::string uri = emitLocationAndTitle();
  mSink.msgLoadStopped();   // records app history from the title/url just set (F-334)
  if (!uri.empty() && mAliasUrl.empty() && !handedOff) mSink.msgUpdateGlobalHistory(jihadBoundedUri(uri).c_str(), false);  // R6
  emitGeometry();      // R4: contents-size + meta-viewport once the page settled
  mNeedsPaint = true;  // paint the final frame once (dedup — Codex P2)
}

void BrowserPageGoanna::emitLoadAndLocation() {
  if (!mPage) return;
  // Same-document navigation: a fragment change (location.hash = ...), pushState or
  // replaceState. None of these start a load, so none of the branches below ever fire for
  // them and the card would keep reporting the pre-change url. This is the leg the settings
  // page needs: about:preferences publishes an edited payload by rewriting its own fragment,
  // and the shells adopt it off the committed url (ChromePrefs.adoptFromUrl and its Mochi/Mojo
  // twins). Emitted BEFORE the load branches so a same-document change that lands in the same
  // tick as a completion does not report the old url after the new one.
  // A load in flight whose document has arrived (the engine's address is another than the last
  // one seen here): the next content frame is the new page's first, and its time from the load's
  // start is logged where the frame is painted (cavekit-mojo-ui.md R6, read by the suite).
  // The address is followed on every tick (a pushState or a fragment between loads must not look
  // like the next load's new page); only a change DURING a load arms the line, and a load that
  // began after the arming drops it (its frame would be timed from the wrong start).
  {
    const std::string cur = mPage->CurrentUri();
    if (mNavPaintOwed && mLoadStartMs && mNavStartMs != mLoadStartMs) mNavPaintOwed = false;
    if (cur != mPaintedUri) {
      mPaintedUri = cur;
      if (mLoadStartMs && !mLoadWasDone) { mNavStartMs = mLoadStartMs; mNavPaintOwed = true; }
    }
  }
  if (mPage->TakeSameDocumentLocation()) {
    fprintf(stderr, "[jihad-bs] same-document location -> %s\n", jihad::LogUri(mPage->CurrentUri()).c_str());
    emitLocationAndTitleCore();
  }
  // Incremental load progress: feed the isis address-bar progress bar while the load is in flight so a
  // slow 512 MB-device page visibly advances instead of sitting at 0% — a frozen full-width bar reads
  // as a crashed "loading screen" (the user's #1 complaint). Only emit increases (isis ignores
  // decreases and clears its bar at 100, which the completion boundary sends).
  if (!mLoadWasDone) {
    int p = mPage->GetLoadProgress();
    // Progress also repaints (belt-and-braces under the 0012 dirty flag): bytes arrived, so the
    // incremental render likely changed — show the page building up instead of a stale frame.
    if (p > mLastProgress) { mLastProgress = p; mSink.msgLoadProgress(p); mNeedsPaint = true; }
  }
  bool stalled = (!mLoadWasDone && mLoadStartMs != 0 && (jihadNowMs() - mLoadStartMs) > 12000);
  // T-557 (cavekit-lowpower-uxp.md R3, a lever measured against the baseline): JIHAD_PURGE_AFTER_LOAD_MS=<ms> purges
  // the heap that long after a load completes (jemalloc's freed-but-resident pages back to the kernel; the engine's
  // caches untouched) — the research's "a purge a few seconds after a load goes idle". Unset: no purge but the
  // watcher's and the last card's (EngineHost.cpp).
  static const long sPurgeAfterLoadMs = getenv("JIHAD_PURGE_AFTER_LOAD_MS") ? atol(getenv("JIHAD_PURGE_AFTER_LOAD_MS")) : 0;
  if (mPurgeAtMs && jihadNowMs() >= mPurgeAtMs) { mPurgeAtMs = 0; jihad::JihadPurgeHeap("load idle (JIHAD_PURGE_AFTER_LOAD_MS)"); }
  // T-599: the card learns when the page's media starts and stops ("media-playing" 1/0 on the notification channel,
  // the door the print categories use); told once per change, by whichever page ticks first
  {
    static int sMediaTold = -1;
    const int playing = gJihadMediaPlaying;
    if (playing >= 0 && playing != sMediaTold) {
      sMediaTold = playing;
      jihad::PostNotification("media-playing", playing ? "1" : "0");
      fprintf(stderr, "[jihad-bs] media %s: the card told (media-playing %d)\n", playing ? "playing" : "silent", playing);
    }
  }
  // T-567 (b): the page's canvas background for the frame trailer (an inline read of the presShell's colour)
  if (mPage) mPageBg.store(mPage->CanvasBackgroundARGB(), std::memory_order_relaxed);
  // T-602: a playing <video> (sound or not), checked once a second on the main thread: "video-playing" 1/0 to the
  // card, once per change — the screen lock's button shows for it, and a silent video holds the screen on too
  if (mPage) {
    static int64_t sVideoCheckMs = 0;
    static int sVideoTold = -1;
    const int64_t now = jihadNowMs();
    if (now - sVideoCheckMs >= 1000) {
      sVideoCheckMs = now;
      const int v = mPage->VideoPlaying() ? 1 : 0;
      if (v != sVideoTold) {
        sVideoTold = v;
        jihad::PostNotification("video-playing", v ? "1" : "0");
        fprintf(stderr, "[jihad-bs] video %s: the card told (video-playing %d)\n", v ? "playing" : "stopped", v);
      }
    }
  }
  // T-695: a page's element in full screen (or out of it): "page-fullscreen" 1/0 to the card, at once, so that it hides
  // its own bars and the system's (and shows them again); read every tick, a pointer's test
  if (mPage) {
    const int fs = mPage->InDomFullscreen() ? 1 : 0;
    if (fs != mFullscreenTold) {
      if (mFullscreenTold >= 0 || fs) {
        jihad::PostNotification("page-fullscreen", fs ? "1" : "0");
        fprintf(stderr, "[jihad-bs] the page's full screen %s: the card told (page-fullscreen %d)\n", fs ? "entered" : "left", fs);
      }
      if (!fs && mFullscreenTold == 1) mFullscreenLeftMs = jihadNowMs();
      mFullscreenTold = fs;
    }
  }
  if (mPage->LoadDone() && !mLoadWasDone) {
    // Normal completion — the one and only load-stopped boundary for this load.
    mLoadWasDone = true; mLoadStartMs = 0; mWatchdogDismissed = false;
    if (sPurgeAfterLoadMs > 0) mPurgeAtMs = jihadNowMs() + sPurgeAfterLoadMs;
    fprintf(stderr, "[jihad-bs] load done uri=%s\n", jihad::LogUri(mPage->CurrentUri()).c_str());
    emitCompletion(true);
    if (mPage->GpuPath()) {   // T-502: resolution, scroll port and displayport for the new document
      double z = (mZoom >= 0.05 && mZoom <= 20.0) ? mZoom : 1.0;
      mPage->SetGpuViewport(z); mGpuZoom = z; mGpuAnchorValid = false;
    }
    // New document settled: hang the engine focus/blur listener on it so script-driven
    // focus changes drive the VKB (Atlas IM-context port, device T4). No-op if same doc.
    mPage->RegisterEngineFocusListener();
  } else if (mWatchdogDismissed && mPage->LoadDone()) {
    // LATE completion: the engine finished a load the stall watchdog already gave a full completion
    // boundary. The lifecycle (load-started..load-stopped) is already balanced, so DON'T emit another
    // load-stopped/progress (that would double pageLoadStopped + unbalance the stream — Codex F-361).
    // Just re-sync the address bar to the FINAL url/title in case it changed since the watchdog fired
    // (e.g. a redirect that resolved late) and repaint the final frame.
    mWatchdogDismissed = false;
    mPage->TakeEndedInHandoff();   // T-711: a late end in a handoff is this re-sync's (the page's own address back)
    fprintf(stderr, "[jihad-bs] late load done uri=%s\n", jihad::LogUri(mPage->CurrentUri()).c_str());
    emitLocationAndTitle();
    emitGeometry();
    mNeedsPaint = true;
    mPage->RegisterEngineFocusListener();   // the late-settled doc still needs the focus listener
  } else if (stalled) {
    // Stall watchdog: a load active too long without completing must NEVER pin the isis loading overlay
    // open — it covers the whole card and looks crashed. Force ONE full completion boundary (R3) so the
    // lifecycle is balanced even if the request never finishes (a permanently-stalled load isn't left
    // with load-started unmatched — Codex F-353). By 12s the doc has almost always COMMITTED (headers
    // received) so CurrentUri is the new page, not stale (F-360). This does NOT Stop() the engine: the
    // request keeps loading and, if it finishes, the late branch above re-syncs the final url + repaints
    // (F-288) — without a second load-stopped. ClearProgrammaticLoad lets a form/location.href/
    // meta-refresh nav the user triggers on the partial page still be detected and adopted/re-driven
    // instead of being misread as a command load and dropped (Codex F-333).
    fprintf(stderr, "[jihad-bs] load watchdog: forcing load-stopped after %ldms (engine still loading)\n",
            (long)(jihadNowMs() - mLoadStartMs));
    mLoadWasDone = true; mLoadStartMs = 0; mWatchdogDismissed = true;
    mPage->ClearProgrammaticLoad();
    emitCompletion(true);
    // The watchdog-completed page still needs the engine focus listener — by 12 s the document
    // has almost always committed, and this slow-load path is exactly the wedged-VKB scenario
    // the feature targets (inspector P2). Re-resolves when the load later finishes (late branch).
    mPage->RegisterEngineFocusListener();
  }
}

bool BrowserPageGoanna::emitGeometry() {
  if (!mPage) return false;
  int cw = 0, ch = 0;
  bool got = mPage->GetContentSize(&cw, &ch);
  // Every-call trace, off by default. The change-only line below is what a normal run wants
  // (an unconditional one filled the device's /var — see the note there), but "did it even
  // re-measure?" is exactly the question the scroll bug turned on, and a change-only log
  // cannot answer it. Set JIHAD_LOG_GEOMETRY=1 to see each call.
  { static const bool kTrace = getenv("JIHAD_LOG_GEOMETRY") != nullptr;
    if (kTrace) {
      fprintf(stderr, "[jihad-bs] emitGeometry(call) got=%d raw=%dx%d win=%dx%d last=%dx%d\n",
              (int)got, cw, ch, mPage->Width(), mPage->Height(), mLastContentW, mLastContentH);
    } }
  // NEVER emit a degenerate (0,0) content size. During a resize, GetContentSize (GetRootBounds)
  // momentarily returns (0,0) while the viewport reflow rebuilds the root frame — the Flush_Layout
  // can complete mid-reconstruction. The adapter treats contentsSizeChanged(0,0) as "new page":
  // it DROPS the live offscreen buffer (-> white card) and resets zoom-fit to 1.0 (-> the 1.0<->0.75
  // flicker). Guarding cw>0 && ch>0 kills the dominant path of BOTH the resize white-out and the
  // zoom oscillation (review #7 P1). Keeps the last good size until a real one arrives.
  // Never report content NARROWER than the window ("scrolling is janky", device 2026-08-02):
  // the adapter fit-zooms to mWindow.width/contentWidth, so a 764-wide body in a 768 window
  // produced mZoomLevel=1.0052 — and at inv=0.9948 EVERY blit is a nearest-neighbour
  // resample (row dup/skip shimmer, scroll-position rounding jitter, and the whole click
  // map wobbling by 0.5%). Fit-zoom exists to shrink WIDE desktop layouts; content that
  // already fits the layout viewport should composite at exactly 1.0 (identity blit). The
  // reported height is unchanged — only the width is floored at the window width.
  // T-499: the layout viewport is a document's own. A new document (a navigation's, or the page's
  // own) starts from the card's size: the old one's laid the next page out wide (2026-10-19: a
  // width=device-width page loaded after a followed about:blank, at 980 px and a fit zoom of 0.787)
  const uint64_t docKey = mPage->DocumentKey();
  if (docKey != mLayoutDocKey) {
    mLayoutDocKey = docKey; mLayoutFollowed = false;
    // The adapter's contract: a size of 0,0 is "the first content size after a page load", on which it goes back to the fit
    // zoom and the page's top. The stock server sends it and this daemon never did, so a page zoomed in by a pinch left the
    // next one at that zoom (by finger 2026-11-06: 1.92 kept on to desktop Wikipedia, where the fit is 0.69, in every shell).
    mSink.msgContentsSizeChanged(0, 0);
    mLastContentW = mLastContentH = 0;
    {
      FrameLockGuard frameLock;
      mGpuRootless = mPage->GpuRootless();   // T-527: the express lane's offsets from the document's first frame
      // (review 2026-10-26) a pan while the old rootless document was still shown set the world offset again
      if (!mGpuRootless && mPage->GpuPath() && (mGpuViewRX != 0.0 || mGpuViewRY != 0.0)) gpuSetView(mGpuZoom > 0.0 ? mGpuZoom : 1.0, 0.0, 0.0);
    }
    // the height too: a XUL page's is its list's length (below), and the next page was laid out in a
    // 768x4000 window (innerHeight, 100vh and a bottom:0 bar at 4000: review 2026-10-25)
    if (mPage->LayoutWidth() != mPage->Width() || mPage->LayoutHeight() != mPage->Height()) {
      mPage->ResetLayoutSize();
      cw = ch = 0;
      got = mPage->GetContentSize(&cw, &ch);
      mNeedsPaint = true; mDamageForceFull = true;
    }
  }
  if (got && cw > 0 && cw < mPage->Width()) cw = mPage->Width();
  // T-499: a page laid out wider than the card gets a layout viewport as wide as its content, ONCE
  // per page and size (a reflow at the new width can change the content size; nothing follows that
  // a second time, so there is no loop). Only a page without a meta viewport (one that declares a
  // width is the card's business through initial-scale), only up to 1100 px (a desktop page's
  // width; one overflowing element must not turn a phone layout into a desktop one), and only when
  // the pref says so. Then innerWidth is the page's own width and what it parks just past that
  // edge stays off screen while the card fit-zooms the whole width as before. Never about:blank (a
  // new card's, there until the first page commits), and only once the document is parsed: until its
  // <meta name=viewport> is seen the engine lays it out at 980 px as if it declared none (2026-10-19:
  // a width=device-width page followed to 980 mid-parse and stayed at a fit zoom of 0.787).
  if (got && cw > mPage->Width() + 8 && cw <= 1100 && ch > 0 && ::gJihadViewportFollow && !mLayoutFollowed &&
      mPage->CurrentUri().compare(0, 11, "about:blank") != 0 && mPage->DocumentParsed()) {
    double is = 1.0, mn = 1.0, mx = 1.0; int vw = 0, vh = 0; bool us = true;
    bool declares = mPage->GetViewport(&is, &mn, &mx, &vw, &vh, &us);
    mLayoutFollowed = true;
    if (!declares) {
      int lw = cw, lh = (int)((int64_t)mPage->Height() * lw / mPage->Width());
      if (mPage->SetLayoutSize(lw, lh)) {
        int cw2 = 0, ch2 = 0;
        if (mPage->GetContentSize(&cw2, &ch2) && cw2 > 0 && ch2 > 0) { cw = cw2; ch = ch2; }
        if (cw < lw) cw = lw;
        mNeedsPaint = true; mDamageForceFull = true;
      }
    }
  }
  // T-527: a XUL page (about:addons) is laid out at the window's size whatever its length: its list
  // scrolled only inside itself and the card was told there was nothing to pan. jihadPersonas.js puts
  // the list's whole length on the root; the window (the layout viewport) is made that tall, so the
  // page is laid out, painted and reported at its length and the card pans it (on the GPU path by the
  // compositor's world offset: gpuScrollTo's rootless branch).
  bool xulShorter = false;
  if (got && cw > 0) {
    const int need = mPage->XulContentHeight();
    const int lw = mPage->LayoutWidth();
    const int base = (int)((int64_t)mPage->Height() * lw / mPage->Width());   // the window's own height at this width
    const int want = need > base ? need : base;   // 0 (a view with no list): the window's own again
    if (need >= 0 && want != mPage->LayoutHeight()) {
      xulShorter = want < mPage->LayoutHeight();
      if (mPage->SetLayoutSize(lw, want)) {
        int cw2 = 0, ch2 = 0;
        if (mPage->GetContentSize(&cw2, &ch2) && cw2 > 0 && ch2 > 0) { cw = cw2 < mPage->Width() ? mPage->Width() : cw2; ch = ch2; }
        mNeedsPaint = true; mDamageForceFull = true;
      }
    }
  }
  if (got && cw > 0 && ch > 0 && (cw != mLastContentW || ch != mLastContentH)) {
    // Log only on a REAL change. This used to log unconditionally, and emitGeometry is retried
    // from the pump on EVERY tick while mGeometryDirty is set — which made this line the single
    // biggest producer in the daemon log (1263 of the last 1400 lines on device) and the main
    // reason the three logs grew to 55 MB and filled the TouchPad's 62 MB /var, silently killing
    // all daemon logging (2026-08-06). A no-change retry carries no information; the change does.
    fprintf(stderr, "[jihad-bs] emitGeometry contentSize=%dx%d win=%dx%d mZoom=%.4f\n",
            cw, ch, mPage->Width(), mPage->Height(), mZoom);
    mLastContentW = cw; mLastContentH = ch;
    mSink.msgContentsSizeChanged(cw, ch);        // R4: contents-size-changed
    if (xulShorter) {
      // T-527: the card keeps its scroll when a page gets shorter (its scroller is only told the new
      // size), and a XUL page's view change (about:addons: a list to an add-on's details) left it
      // past the end, white below. Its own position again, which it clamps to the new length.
      const double z = (mZoom >= 0.05 && mZoom <= 20.0) ? mZoom : 1.0;
      const int sx = (int)(mAdapterScrollX / z), sy = (int)(mAdapterScrollY / z);
      fprintf(stderr, "[jihad-bs] scrolledTo -> card: %d,%d (a XUL page got shorter)\n", sx, sy);
      mSink.msgScrolledTo(sx, sy);
    }
  }
  // R4: meta-viewport — when the page declares one, and only when it CHANGES. This used to go
  // out on every call (the pump retries emitGeometry on every tick while geometry is dirty), and
  // a card that acts on the message — the Mojo WebView re-applies the initial scale each time —
  // was being told to reset its zoom several times a second.
  double is = 1.0, mn = 1.0, mx = 1.0; int vw = 0, vh = 0; bool us = true;
  if (mPage->GetViewport(&is, &mn, &mx, &vw, &vh, &us)) {
    // Again only when what the PAGE declares changes (width, limits, scalability) — not when the
    // computed initial scale or height moves with the window. In the Mojo shell the "window" is
    // the WebView's node, which the widget sizes to page x initial scale; a page that declares a
    // width (Wikipedia: 1120) gets an initial scale of window / width, so every re-send shrank the
    // node and the next scale with it — 768 -> 526 -> 360 -> ... -> 76 px, the page a stripe at the
    // left (device 2026-10-07, en.m.wikipedia.org; the owner's report "glitch out and jump around
    // and appear as a stripe at the left"). The stock server sends this once per page.
    if (!mViewportSent || mn != mVpMn || mx != mVpMx || vw != mVpW || us != mVpUs) {
      mViewportSent = true; mVpIs = is; mVpMn = mn; mVpMx = mx; mVpW = vw; mVpH = vh; mVpUs = us;
      fprintf(stderr, "[jihad-bs] metaViewport -> card: initial=%.4f min=%.4f max=%.4f %dx%d userScalable=%d\n",
              is, mn, mx, vw, vh, (int)us);
      mSink.msgMetaViewportSet(is, mn, mx, vw, vh, us);
    }
  } else {
    mViewportSent = false;   // a later page (or a tag added by script) reports afresh
  }
  return got && cw > 0 && ch > 0;   // a valid content size was available (deferred-emit can stop retrying)
}

void BrowserPageGoanna::pluginSpotlightStart(int x, int y, int w, int h) {
  mSpotlightPending = true;
  mSpotlightOn = true;
  // Document space in, absolute edges out — and note the two frozen messages disagree on
  // shape: the spotlight command carries origin + WIDTH/HEIGHT, while the interactive-rect
  // JSON carries absolute right/bottom. Normalising here keeps that asymmetry in one place.
  mSpotL = x; mSpotT = y; mSpotR = x + w; mSpotB = y + h;
}

void BrowserPageGoanna::pluginSpotlightEnd() {
  mSpotlightPending = true;
  mSpotlightOn = false;
  mSpotL = mSpotT = mSpotR = mSpotB = 0;
}

void BrowserPageGoanna::drainPluginSpotlight() {
  if (!mSpotlightPending || !mPage) return;
  mSpotlightPending = false;
  // The plugin thinks in the same viewport CSS px its own coordinates arrive in, so the rect
  // goes through docToViewport exactly like a pen event does.
  int l = mSpotL, t = mSpotT, r = mSpotR, b = mSpotB;
  if (mSpotlightOn) { docToViewport(&l, &t); docToViewport(&r, &b); }
  int n = mPage->SetPluginSpotlight(mSpotlightOn, l, t, r, b);
  // Logged even at zero. This command spent the whole port as a silent no-op; "no plugin was
  // listening" and "we never delivered it" have to stay distinguishable — and now so does
  // "we deliberately refused to deliver it", which is the default (see SetPluginSpotlight).
  if (n < 0) {
    fprintf(stderr, "[jihad-bs] pluginSpotlight %s %d,%d..%d,%d -> SUPPRESSED "
                    "(JIHAD_PLUGIN_SPOTLIGHT unset; delivering it kills Flash)\n",
            mSpotlightOn ? "start" : "end", l, t, r, b);
    return;
  }
  fprintf(stderr, "[jihad-bs] pluginSpotlight %s %d,%d..%d,%d -> %d instance(s)\n",
          mSpotlightOn ? "start" : "end", l, t, r, b, n);
}

void BrowserPageGoanna::clearPluginRects() {
  if (mLane.on) pluginLaneClose("no plugin");   // T-576
  mLane.drain = false;
  // The adapter has no expiry of its own: mFlashRects is only ever mutated by our two
  // messages, and nothing — navigation, load, resize, freeze — clears it. A rect we forget
  // to withdraw is a permanent dead zone in the card's gesture arbitration, on every page
  // the card visits afterwards. So teardown is not housekeeping, it is part of the contract.
  for (const auto& kv : mEmittedFlashRects) {
    char buf[64];
    snprintf(buf, sizeof buf, "{\"id\":%d,\"type\":1}", kv.first);
    mSink.msgRemoveFlashRects(buf);
    fprintf(stderr, "[jihad-bs] flashRect remove id=%d (teardown)\n", kv.first);
  }
  mEmittedFlashRects.clear();
  mPluginRectIds.clear();
  for (const auto& kv : mEmittedVideoRects) {   // T-598: the controls' strips are a dead zone just the same if left
    char buf[64];
    snprintf(buf, sizeof buf, "{\"id\":%d,\"type\":0}", kv.first);
    mSink.msgRemoveFlashRects(buf);
    fprintf(stderr, "[jihad-bs] videoRect remove id=%d (teardown)\n", kv.first);
  }
  mEmittedVideoRects.clear();
  mVideoRectIds.clear();
}

// The adapter keeps every interactive rect in ONE map keyed by id: plugins' and video strips' ids from one counter
static int& jihadInteractiveRectNextId() { static int sNext = 1; return sNext; }

void BrowserPageGoanna::syncPluginRects() {
  // Kill switch for bisecting: this is the only path that forces a layout flush on the tick.
  static const bool kOff = getenv("JIHAD_NO_PLUGIN_RECTS") != nullptr;
  if (kOff) return;
  if (!mPage) return;

  // Cost gate. This runs from the ~10 ms tick, so it is rate-limited. On a page with no
  // plugin — which is nearly every page — the cost stops at one querySelectorAll that matches
  // nothing. Nothing on this path flushes layout: CollectPluginRects deliberately reads the
  // bounds through getBoundsWithoutFlushing, for the reason documented there.
  // Rate limit, with an explicit "never run" flag rather than a 0 sentinel. jihadNowMs()
  // returns `long`, which is 32 BITS on this ARM target, so tv_sec*1000 overflows and the
  // value is a wrapped (often negative) counter. Differences between two wrapped stamps are
  // still correct, which is why every other user of this clock works — but comparing a
  // wrapped stamp against a literal 0 is not, and it silently made this function return on
  // EVERY tick. Measured: three "enter" probes, zero past this line.
  int64_t now = jihadNowMs();
  if (mRectSyncStarted && (now - mLastRectSyncMs) < 500) return;
  mRectSyncStarted = true;
  mLastRectSyncMs = now;

  std::vector<GoannaRenderPage::PluginRect> rects;
  if (!mPage->CollectPluginRects(&rects)) return;

  // COORDINATE SPACE — defined by the CONSUMER, not by inverting one of our own functions.
  //
  // getBoundingClientRect gives VIEWPORT CSS px. The adapter tests these rects with
  // flashRectContainsPoint(m_penDownDoc), and it builds that point as
  // `(mScrollPos + eventPt) / mZoomLevel` — unzoomed DOCUMENT CSS px. So the target space is
  // CSS document px: viewport CSS plus the scroll offset, with NO zoom factor applied.
  //
  // Written from the adapter's formula rather than as the inverse of docToViewport, on
  // purpose. docToViewport divides its input by the zoom a second time, and the rest of the
  // daemon disagrees with itself about what space that leaves (the popup path converts the
  // same value back with `x/Z + mPanX`, i.e. treating it as card px). That tangle is a real
  // pre-existing question and it is deliberately NOT resolved here — but a rect derived by
  // inverting the disputed function would inherit the dispute, whereas the adapter's own
  // formula is not in doubt. If docToViewport is later corrected, this needs no change.
  double offX = 0, offY = 0;
  if (mZoom < 0.99 || mZoom > 1.01) {
    // Zoomed: the engine scroll is parked and the visual pan carries the offset, in CSS px.
    mPage->GetRenderPan(&offX, &offY);
  } else {
    int ex = 0, ey = 0;
    if (mPage->GetScrollXY(&ex, &ey, /*flushLayout*/false)) { offX = ex; offY = ey; }
  }

  std::map<int, FlashRect> want;
  for (const auto& pr : rects) {
    int id;
    auto it = mPluginRectIds.find(pr.key);
    if (it != mPluginRectIds.end()) {
      id = it->second;
    } else {
      // PROCESS-GLOBAL counter, not per-page. The adapter files every rect into ONE map
      // keyed by id, and the card can hold two pages at once across a navigation — with a
      // per-page counter both pages mint id=1, the second add silently loses to the first
      // (the adapter's insert does not overwrite), and one page's remove withdraws the
      // other's rect. Observed: two adds for id=1 with different rects and no remove
      // between them. A global counter makes the collision unrepresentable.
      static int& sNextFlashRectId = jihadInteractiveRectNextId();   // shared with the video strips (T-598)
      id = sNextFlashRectId++;
      mPluginRectIds[pr.key] = id;
    }
    FlashRect fr;
    fr.l = (int)((pr.left + offX) + 0.5);
    fr.t = (int)((pr.top + offY) + 0.5);
    fr.r = (int)((pr.left + pr.width + offX) + 0.5);
    fr.b = (int)((pr.top + pr.height + offY) + 0.5);
    want[id] = fr;
  }

  // Withdraw first, then announce. The adapter's add path is a map::insert, which does NOT
  // overwrite an existing key — so a moved plugin whose add is re-sent without a remove
  // keeps its OLD rect forever, silently. That is the single most likely way this feature
  // half-works, which is why the change case sends both messages rather than just an add.
  for (auto it = mEmittedFlashRects.begin(); it != mEmittedFlashRects.end(); ) {
    auto w = want.find(it->first);
    bool moved = (w != want.end()) &&
                 (w->second.l != it->second.l || w->second.t != it->second.t ||
                  w->second.r != it->second.r || w->second.b != it->second.b);
    if (w == want.end() || moved) {
      char buf[64];
      snprintf(buf, sizeof buf, "{\"id\":%d,\"type\":1}", it->first);
      mSink.msgRemoveFlashRects(buf);
      fprintf(stderr, "[jihad-bs] flashRect remove id=%d (%s)\n", it->first,
              (w == want.end()) ? "gone" : "moved");
      it = mEmittedFlashRects.erase(it);
    } else {
      ++it;
    }
  }
  for (const auto& kv : want) {
    if (mEmittedFlashRects.count(kv.first)) continue;
    // One rect per message, in an array, and type 1 (InteractiveRectPlugin) — byte-identical
    // to what BrowserPage::addInteractiveWidgetRect emits. Note right/bottom are absolute
    // EDGES, not extents. Type 0 is isis's selection markers, which this port does not have.
    char buf[192];
    snprintf(buf, sizeof buf,
             "[{\"id\":%d,\"left\":%d,\"top\":%d,\"right\":%d,\"bottom\":%d,\"type\":1}]",
             kv.first, kv.second.l, kv.second.t, kv.second.r, kv.second.b);
    mSink.msgAddFlashRects(buf);
    mEmittedFlashRects[kv.first] = kv.second;
    fprintf(stderr, "[jihad-bs] flashRect add id=%d %d,%d..%d,%d\n", kv.first,
            kv.second.l, kv.second.t, kv.second.r, kv.second.b);
  }

  // T-598: the native video controls' strips, the same way but type 0 (the adapter's default interactive rects): a drag
  // that starts on the scrubber or the volume slider goes to the page as a mouse drag instead of panning the card. The
  // ids come from the same process-global counter as the plugins' (one map in the adapter, keyed by id).
  std::vector<GoannaRenderPage::PluginRect> vrects;
  static const float kStripCss = 40.0f;   // the controls bar (28 px) and a finger's slop above it
  if (!mPage->CollectVideoControlRects(&vrects, kStripCss)) return;
  std::map<int, FlashRect> vwant;
  for (const auto& pr : vrects) {
    int id;
    auto it = mVideoRectIds.find(pr.key);
    if (it != mVideoRectIds.end()) id = it->second;
    else { static int& sNext = jihadInteractiveRectNextId(); id = sNext++; mVideoRectIds[pr.key] = id; }
    FlashRect fr;
    fr.l = (int)((pr.left + offX) + 0.5); fr.t = (int)((pr.top + offY) + 0.5);
    fr.r = (int)((pr.left + pr.width + offX) + 0.5); fr.b = (int)((pr.top + pr.height + offY) + 0.5);
    vwant[id] = fr;
  }
  for (auto it = mEmittedVideoRects.begin(); it != mEmittedVideoRects.end(); ) {
    auto w = vwant.find(it->first);
    const bool moved = w != vwant.end() && (w->second.l != it->second.l || w->second.t != it->second.t ||
                                            w->second.r != it->second.r || w->second.b != it->second.b);
    if (w == vwant.end() || moved) {
      char buf[64];
      snprintf(buf, sizeof buf, "{\"id\":%d,\"type\":0}", it->first);
      mSink.msgRemoveFlashRects(buf);
      fprintf(stderr, "[jihad-bs] videoRect remove id=%d (%s)\n", it->first, w == vwant.end() ? "gone" : "moved");
      it = mEmittedVideoRects.erase(it);
    } else {
      ++it;
    }
  }
  for (const auto& kv : vwant) {
    if (mEmittedVideoRects.count(kv.first)) continue;
    char buf[192];
    snprintf(buf, sizeof buf, "[{\"id\":%d,\"left\":%d,\"top\":%d,\"right\":%d,\"bottom\":%d,\"type\":0}]",
             kv.first, kv.second.l, kv.second.t, kv.second.r, kv.second.b);
    mSink.msgAddFlashRects(buf);
    mEmittedVideoRects[kv.first] = kv.second;
    fprintf(stderr, "[jihad-bs] videoRect add id=%d %d,%d..%d,%d\n", kv.first, kv.second.l, kv.second.t, kv.second.r, kv.second.b);
  }
}

void BrowserPageGoanna::emitScrollIfChanged() {
  if (!mPage) return;
  // When zoomed (>1) the authoritative visual scroll is the adapter's render-pan, not the engine
  // scroll (JihadRenderDocument ignores the engine scroll via RENDER_DOCUMENT_RELATIVE). Echoing
  // the engine scroll here would overwrite the adapter's horizontal pan and the vertical position
  // it is driving (Codex F2), so suppress the scrolled-to echo while zoomed.
  if (mZoom < 0.99 || mZoom > 1.01) return;
  // While the card is streaming positions (a drag, or a flick coasting: one every frame), nothing
  // is echoed: an echo resets the card's kinetic scroller, so a coast that ran past where the engine
  // stops (the page's end, or a page measured taller than it scrolls) would stop dead. Jihad's own
  // pages are drawn at zoom 1, the only zoom this echo runs at, and their flicks were reported to
  // stop dead (cavekit-chrome-look.md R3). The engine's position is not taken as seen meanwhile: once
  // the stream pauses (pump calls this every tick), a jump the page made in the window — a fragment,
  // a scrollIntoView, a focus scroll — is judged like any other (inspector 2026-10-12: taking it as
  // seen here lost it for good).
  if (jihadNowMs() - mLastScrollMs < 300) return;
  int sx = 0, sy = 0;
  if (mPage->GetScrollXY(&sx, &sy) &&
      (sx != mLastScrollX || sy != mLastScrollY)) {
    // Echo suppression ("scrolling is janky and skips around", device 2026-08-02): the
    // adapter's msgScrolledTo handler OVERWRITES its own pan position
    // (BrowserAdapter.cpp:4218 — mScrollPos + mScroller->scrollTo), and our engine scroll
    // CONVERGES on the adapter's setScrollPosition target 100-300 ms late (async
    // javascript: + pump cadence). Echoing that convergence yanked the view backwards to
    // where the finger was a beat ago, every beat. Only a scroll the PAGE initiated
    // (anchor jump, JS scrollTo, focus scroll) may drive the adapter — recognized as the
    // engine landing somewhere that is NOT near the adapter's own recent target. "Near"
    // is half a viewport: convergence chatter is always inside that; a real anchor jump
    // on any page worth jumping is not.
    double z = (mZoom >= 0.05 && mZoom <= 20.0) ? mZoom : 1.0;
    long dy = (long)sy - (long)((double)mAdapterScrollY / z); if (dy < 0) dy = -dy;
    long dx = (long)sx - (long)((double)mAdapterScrollX / z); if (dx < 0) dx = -dx;
    bool adapterDriven = (jihadNowMs() - mLastScrollMs) < 1500 &&
                         dy < (long)(mPage->Height() / 2) && dx < (long)(mPage->Width() / 2);
    // T-575: the movie moved out from under the keyboard (jihadPageCommands focusPlugin) just after the
    // card sent its position for the new size: not an echo of that, or the card never hears of it
    if (jihadNowMs() < mContentScrollUntilMs && (dx > 1 || dy > 1)) adapterDriven = false;
    if (!adapterDriven) {
      // The size first: the card clamps a scroll to the page size it knows, so a jump made while
      // the page loads (an anchor, a scrollIntoView at DOMContentLoaded) went past the window-high
      // page the card still had and stayed at the top (device 2026-10-12: about:settings'
      // #section=fonts, "scrolledTo 0,872" sent before "contentSize=768x2221"). Without a valid
      // size yet, the jump is not taken as seen and waits for the next tick.
      if (!emitGeometry()) return;
      fprintf(stderr, "[jihad-bs] scrolledTo -> card: %d,%d (content-initiated)\n", sx, sy);
      mSink.msgScrolledTo(sx, sy);   // R4: scrolled-to (content-initiated)
      mGpuEchoMs = jihadNowMs(); mGpuEchoX = sx; mGpuEchoY = sy;   // T-502: the card may follow it
    }
    mLastScrollX = sx; mLastScrollY = sy;
  }
}

void BrowserPageGoanna::pump(int msBudget, bool drainOnly) {
  if (!mPage) return;
  jihadLaneCpuGroupTick();
  // A measurement's switch (T-576, 2026-11-23). JIHAD_TICK_LONG_MS=N: a pump of N ms or more says where it went: the
  // queued input and commands before the engine's events, those events, and what comes after them, each with the
  // thread's own CPU time (run5: under taps a pump of 150 to 300 ms on 15 ms of CPU, at about every tap).
  // T-584 (2026-12-01): and the calls this thread made that waited for the other side's answer (the engine's own count,
  // ipc/glue/MessageChannel.cpp, jihad_ipc_waits): how many, how long, and the three message types that waited longest
  // (a first tap held this thread 40-60 ms on little CPU of its own)
  struct PumpParts {
    int64_t w[4] = {0, 0, 0, 0}, c[4] = {0, 0, 0, 0}; int at = 0, longMs = 0;
    void mark() {
      if (!longMs || at > 3) return;
      if (at == 0 && jihad_ipc_waits) jihad_ipc_waits(nullptr, 1);
      struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts); w[at] = (int64_t)ts.tv_sec * 1000000 + ts.tv_nsec / 1000;
      clock_gettime(CLOCK_THREAD_CPUTIME_ID, &ts); c[at] = (int64_t)ts.tv_sec * 1000000 + ts.tv_nsec / 1000; at++;
    }
    ~PumpParts() {
      if (!longMs || at < 3) return;
      mark();
      if (w[3] - w[0] >= (int64_t)longMs * 1000) {
        fprintf(stderr, "[jihad-bs] long pump: before the events %ld ms (cpu %ld), the events %ld ms (cpu %ld), after them %ld ms (cpu %ld)\n",
                (long)((w[1] - w[0]) / 1000), (long)((c[1] - c[0]) / 1000), (long)((w[2] - w[1]) / 1000), (long)((c[2] - c[1]) / 1000),
                (long)((w[3] - w[2]) / 1000), (long)((c[3] - c[2]) / 1000));
        uint32_t q[11] = {0};
        if (jihad_ipc_waits) jihad_ipc_waits(q, 0);
        if (q[0])
          fprintf(stderr, "[jihad-bs]   its waits on an answer (the player, the compositor): %u, %u ms; longest types 0x%x (%u, %u ms) 0x%x (%u, %u ms) 0x%x (%u, %u ms)\n",
                  q[0], q[1] / 1000, q[2], q[8], q[5] / 1000, q[3], q[9], q[6] / 1000, q[4], q[10], q[7] / 1000);
      }
    }
  } pumpParts;
  { static const int sLong = getenv("JIHAD_TICK_LONG_MS") ? atoi(getenv("JIHAD_TICK_LONG_MS")) : 0; pumpParts.longMs = sLong; }
  pumpParts.mark();
  JihadStallBracket(true);   // the sampler over the pump's own work before the engine's events
  if (!mHeldKeyUps.empty()) flushKeyUps(-1);
  // Fire the pending 'input' event for a keystroke edit FIRST — before the queued tap AND the Tab/Enter
  // queue below. It targets the element that was actually edited (mPendingInputEl). Flushing before the
  // tap matters when the user types then taps a submit/button or a link: a controlled/React handler must
  // observe the edited value before the click submits or navigates, and the event must dispatch on the
  // still-current document before openUrl swaps it out (Codex F-266/F-291). Runs here (guarded pump),
  // not in keyDown, since onChange/oninput run page JS.
  mPage->FlushPendingInputEvent();
  mPage->FlushPendingChangeEvent();
  // The keyboard went down over a focused field (setWindowSize): the field gives up the focus here,
  // after its input and change events, as a browser orders them. The change is forced: unforced it
  // waits for the field to lose the focus, which would put it after the blur (inspector, round 22).
  if (mBlurOwed) {
    mBlurOwed = false;
    mPage->FlushPendingChangeEvent(true);
    mPage->BlurFocusedEditable();
  }
  { std::string nw; if (mPage->TakeNewWindowUrl(&nw)) mSink.msgNewPageRequested(jihadBoundedUri(nw).c_str()); }
  // A menu that opened or closed since the last pump changes the picture without damaging the
  // page: it is its own display root, composited over the frame at paint time, and XUL opens it
  // ASYNCHRONOUSLY — after the tap that asked for it has already been painted. Measured on the
  // device 2026-10-01: about:addons' tools menu was open (`popups=1`) and four seconds later
  // nothing had been painted (`0 composites`); it appeared only when the next event forced a
  // frame. A finger sends several events per tap, which is presumably why this went unseen.
  { bool open = mPage->PopupsOpen();
    if (open != mPopupWasOpen) {
      mPopupWasOpen = open; mNeedsPaint = true; mDamageForceFull = true;
      // A popup that CLOSED leaves its pixels in every slot it was composited into, and the GPU
      // path's next frame rewrites only the rows the compositor changed — which, for a menu
      // whose item merely ran a command, is none ("rows new=0"), so the card kept showing the
      // menu (about:addons' tools menu after "Check for Updates", by finger 2026-10-25; even the
      // engine dirtying its whole content widget, patch 0062, changed nothing). As T-513's late
      // write: every slot painted whole again.
      if (!open) {
        // Both bookkeepings: the software path's slots (valid) and the GPU path's own
        // (mGpuSlotValid, the express snapshot) — the first try reset only the former and the
        // compositor went on building on the slot that still had the menu in it.
        mBufFull[0].valid = mBufFull[1].valid = mBufFull[2].valid = false;
        mDamageValid = false;
        mLatestSlot = -1; mGrowOwed = false; mSweepLeft = 0; mSweepRow = 0; gpuSlotsReset();
        fprintf(stderr, "[jihad-bs] popup closed: every slot painted whole again\n");
      }
    } }
  // Process a queued tap next — inside the tick's page-lifetime guard, and BEFORE
  // spending the pump budget so a link's load gets pumped this call (matters for
  // single-pump callers like link_test). ClickAt does the hit-test + activation +
  // mouse/DOMClick; for a link it records the href (TakeClickNav) instead of navigating.
  // Drain ALL queued input (F-9) in arrival order — raw mouse events and taps share one queue,
  // so a nested GLib loop entered by a page handler mid-drain can no longer invert a click ahead
  // of its own mouseup (see the PM_* comment in the header). Swap-and-clear, like
  // mPendingEditActions, so a handler that queues more input does not reenter this loop.
  if (!mPendingMouse.empty()) {
    std::vector<PendingMouse> evs;
    evs.swap(mPendingMouse);
    const unsigned gen = mNavGen;
    for (size_t i = 0; i < evs.size(); ++i) {
      // Stop on teardown OR on a navigation that happened during this drain: from here on the
      // remaining events belong to a document that is no longer current (F4). The queue itself
      // was already cleared by the navigation, but this batch is a local copy.
      if (!mPage || mNavGen != gen) break;
      PendingMouse e = evs[i];
      // A measurement's switch (T-576, 2026-11-23). JIHAD_TICK_LONG_MS: a queued input that took 20 ms or more says
      // its kind (at a tap the pump stood 140 ms here in pthread_cond_timedwait: which input waits).
      struct InputLap {
        int type; int64_t w = 0, c = 0; bool on;
        static void now(int64_t* w, int64_t* c) {
          struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts); *w = (int64_t)ts.tv_sec * 1000000 + ts.tv_nsec / 1000;
          clock_gettime(CLOCK_THREAD_CPUTIME_ID, &ts); *c = (int64_t)ts.tv_sec * 1000000 + ts.tv_nsec / 1000;
        }
        InputLap(int t, bool o) : type(t), on(o) { if (on) now(&w, &c); }
        ~InputLap() {
          if (!on) return;
          int64_t w1, c1; now(&w1, &c1);
          if (w1 - w >= 20000) fprintf(stderr, "[jihad-bs] long input: kind %d took %ld ms (cpu %ld)\n", type, (long)((w1 - w) / 1000), (long)((c1 - c) / 1000));
        }
      } inputLap(e.type, pumpParts.longMs > 0);
      // Double activation: the same finger also produced this pen event on a separate YAP
      // command. Checked HERE, on the still-document coordinates, because the touch anchor it
      // compares against is in document space too (docToViewport below would move one and not
      // the other). See touchSuppressesMouse for the rule.
      if (touchSuppressesMouse(e.type, e.x, e.y)) {
        fprintf(stderr, "[jihad-bs] touch consumed gesture — dropping mouse type=%d at doc %d,%d\n",
                e.type, e.x, e.y);
        if (e.type == PM_CLICK && mPage) mPage->DropHeldEditable();   // T-691: a tap the page took is a tap all the same
        continue;
      }
      // The queue holds the adapter's DOCUMENT coords; the engine dispatch below
      // (SendMouseEvent / ElementFromPoint) expects VIEWPORT-relative CSS px. One mapping,
      // here, for every input kind — measured wrong on device 2026-08-02 (contextmenu at
      // doc y=1488 reached the page at client y=1488 while scrolled to 909; the target sat
      // at client y=579). This also explains the 2026-07-17 "link taps below the fold show
      // the overlay but never navigate": the tap resolved a screenful low.
      docToViewport(&e.x, &e.y, e.type != PM_MOVE && e.type != PM_TOUCHMOVE);
      if (e.type == PM_CLICK) {
        fprintf(stderr, "[jihad-bs] clickAt %d,%d n=%d (doc %d,%d)\n", e.x, e.y, e.detail,
                evs[i].x, evs[i].y);
        mPage->ClickAt(e.x, e.y, e.detail);
        // VKB: the tap may have focused/blurred an editable field -> tell isis to raise/hide
        // the on-screen keyboard.
        bool efoc = false; int eft = 0, efa = 0;
        if (mPage->TakeEditorFocus(&efoc, &eft, &efa)) {
          fprintf(stderr, "[jihad-bs] editorFocused=%d fieldType=%d\n", (int)efoc, eft);
          mSink.msgEditorFocused(efoc, eft, efa);
        }
        std::string clickNav, clickRef; uint32_t clickPolicy = 0;
        if (mPage->TakeClickNav(&clickNav, &clickRef, &clickPolicy)) {
          // R6 (navigation-events): report the intercepted link activation, THEN navigate via
          // the load path. openUrl marks the load programmatic, so OnStateChange won't ALSO
          // flag it link-clicked — this msg is the single R6 notification for the tap.
          fprintf(stderr, "[jihad-bs] clickAt -> navigate %s\n", jihad::LogUri(clickNav).c_str());
          // Logged because this MESSAGE, not the navigation it precedes, is what the
          // contract owes the card (navigation-events R6) — and it is otherwise invisible.
          fprintf(stderr, "[jihad-bs] linkClicked -> card: %s\n", jihad::LogUri(clickNav).c_str());
          mSink.msgLinkClicked(jihadBoundedUri(clickNav).c_str());
          // The referrer the link's own rules give it (rel=noreferrer, its referrerpolicy, the
          // document's meta policy), as if the engine had followed it.
          openUrl(clickNav.c_str(), clickRef.c_str(), clickPolicy, /*fromPage*/true);   // bumps mNavGen -> the loop above stops next iteration
        }
        // A dropdown <select> tap queued a card-native popup instead of a click (Atlas model):
        // write the option data to a temp file and emit msgPopupMenuShow(id, file). The adapter
        // reads+unlinks the file and calls the card's showPopupMenu; the choice returns via
        // popupMenuSelect (asyncCmdPopupMenuSelect).
        emitSelectPopupIfPending();
        continue;
      }
      if (e.type == PM_TOUCHSTART || e.type == PM_TOUCHMOVE || e.type == PM_TOUCHEND) {
        const char* tt = e.type == PM_TOUCHSTART ? "touchstart"
                       : e.type == PM_TOUCHEND   ? "touchend" : "touchmove";
        bool consumed = false;
        if (e.pts.size() > 1) {
          std::vector<int> xs, ys;
          xs.reserve(e.pts.size()); ys.reserve(e.pts.size());
          for (auto& pt : e.pts) { xs.push_back(pt.first); ys.push_back(pt.second); }
          consumed = mPage->TouchEvent(tt, xs.data(), ys.data(), (int)xs.size());
        } else {
          consumed = mPage->TouchEvent(tt, e.x, e.y);
        }
        // Suppressor bookkeeping. The anchor is kept in DOCUMENT coords (evs[i], not the
        // viewport-mapped e) so it is comparable with the queued mouse events, which are
        // tested before their own mapping.
        const int64_t now = jihadNowMs();
        if (e.type == PM_TOUCHSTART) {
          mTouchSeqActive = true;
          mTouchSeqConsumed = consumed;
          mTouchSeqStartMs = now;
          mTouchAnchorX = evs[i].x; mTouchAnchorY = evs[i].y;
          if (consumed)
            fprintf(stderr, "[jihad-bs] touchstart consumed by page at doc %d,%d — suppressing "
                            "this gesture's mouse events\n", evs[i].x, evs[i].y);
        } else if (e.type == PM_TOUCHMOVE) {
          if (mTouchSeqActive) { mTouchAnchorX = evs[i].x; mTouchAnchorY = evs[i].y; }
        } else { // PM_TOUCHEND (also the adapter's TouchCancelled, type 3)
          if (mTouchSeqActive) { mTouchAnchorX = evs[i].x; mTouchAnchorY = evs[i].y; }
          // Rule 2: the pen-up and the synthesized click land just after this.
          mTouchSuppressUntilMs = (mTouchSeqActive && mTouchSeqConsumed) ? now + kTouchTailMs : 0;
          mTouchSeqActive = false;
          mTouchSeqConsumed = false;
        }
        continue;
      }
      // A finger moving over an OPEN menu highlights the row under it, exactly as a mouse
      // cursor would — and that highlight is also the selection indicator, so the user can
      // see what a lift would pick. The content document cannot hit-test a popup (separate
      // display root), so steer the move into the popup instead of dispatching it below.
      if (e.type == PM_MOVE) gJihadPressSent++;
      if (e.type == PM_MOVE && mPage->PopupHover(e.x, e.y)) {
        mNeedsPaint = true;
        continue;
      }
      const char* t = (e.type == PM_DOWN) ? "mousedown"
                    : (e.type == PM_UP)   ? "mouseup"
                    : (e.type == PM_MOVE) ? "mousemove" : "contextmenu";
      // A long press on the offered form values (T-679) is nothing of the page's: no contextmenu event for what lies
      // under the list, no menu from the card for it (the inspector's review, 2026-11-21, F-004).
      if (e.type == PM_CONTEXTMENU && mPage->FormFillTap(e.x, e.y, false)) continue;
      // The component listens for what the page does with its contextmenu event: a page
      // that claims it (preventDefault) has a menu of its own and gets no second one.
      if (e.type == PM_CONTEXTMENU) runPageCommand("holdArm");
      if (!mPage || mNavGen != gen) break;
      {
        const int64_t me0 = jihadNowMs();
        mPage->MouseEvent(t, e.x, e.y, e.detail);
        if (e.type == PM_MOVE) gJihadPressMoveMs += (int)(jihadNowMs() - me0);
      }
      if (e.type == PM_CONTEXTMENU) {
        // The long-press, after the page has had its contextmenu event. The card raises the
        // menu; what it offers depends on what is under the finger, which only this side
        // knows — so say. (The card claims links and images itself and never sends holdAt
        // for those, so this is plain content or a field.)
        if (!mPage || mNavGen != gen) break;      // the page's handler navigated
        bool focused = false, readOnly = false;
        const bool editable = mPage->EditableAt(e.x, e.y, &focused, &readOnly);
        if (editable && !focused) {
          // As a right-click does on a desktop: the field takes the focus and the caret goes
          // where the press was, so Paste has a target and the keyboard comes up.
          mPage->ClickAt(e.x, e.y, 1);
          bool efoc = false; int eft = 0, efa = 0;
          if (mPage->TakeEditorFocus(&efoc, &eft, &efa)) mSink.msgEditorFocused(efoc, eft, efa);
          if (!mPage || mNavGen != gen) break;
        }
        // T-691: after the hold's own click, which drops it; a hold on anything else ends what the one before kept
        if (editable && !readOnly) mPage->KeepHeldEditable(); else mPage->DropHeldEditable();
        char extra[128];
        snprintf(extra, sizeof extra, "\"x\":%d,\"y\":%d,\"editable\":%s,\"readOnly\":%s", e.x, e.y,
                 editable ? "true" : "false", readOnly ? "true" : "false");
        // the link or image this hold's hit test withheld (the page listens for contextmenu there): the card's own
        // menu for it, unless the page has just claimed the event
        std::string withHit = extra;
        const bool held = mHoldWithheld;
        if (held) withHit += ",\"hit\":true";
        mHoldWithheld = false;
        fprintf(stderr, "[jihad-bs] hold at %d,%d editable=%d wasFocused=%d%s\n", e.x, e.y,
                (int)editable, (int)focused, held ? " (a link or image the page listens for holds on)" : "");
        runPageCommand("hold", withHit);
      }
    }
    mNeedsPaint = true;
  }
  // Process a queued editing key (Tab/Enter) in the SAME page-lifetime guard — it runs page JS
  // that may move focus or submit a form (navigate), which is unsafe in the keyDown YAP callback
  // (Codex F-219). A form submit navigates via the engine and is completed by the TakeLinkClicked
  // re-drive below, exactly like any content-initiated navigation.
  // The long-press menu's page commands (selectAll / copy / cut), in the same guard and for
  // the same reason: the component may run page script. A navigation in the middle ends the
  // batch; a copy the adapter is waiting on is answered either way.
  if (!mPendingPageCmds.empty()) {
    std::vector<PendingPageCmd> cmds;
    cmds.swap(mPendingPageCmds);
    for (const PendingPageCmd& c : cmds) {
      // Asked of one document, run on that document or not at all: every navigation — back,
      // forward and reload included — moves mNavGen, and a Copy or a Cut that was queued
      // before it must not land on the page that replaced it.
      bool ok = false;
      if (mPage && mNavGen == c.navGen) ok = runPageCommand(c.cmd.c_str());
      if (c.queryNum >= 0) mSink.msgCopySuccessResponse(c.queryNum, ok);
    }
  }
  if (!mPendingInserts.empty()) {
    // T-691: text that arrived while no field had the focus and a hold's field was kept: that field first, then the
    // pieces in their order. A navigation by the page's focus handler ends it.
    std::vector<std::string> ins;
    ins.swap(mPendingInserts);
    const unsigned insGen = mNavGen;
    if (mPage) mPage->FocusHeldEditable();
    for (const std::string& t : ins) {
      if (!mPage || mNavGen != insGen) break;
      mPage->InsertText(t.c_str());
    }
    if (mPage) {
      bool efoc = false; int eft = 0, efa = 0;
      if (mPage->TakeEditorFocus(&efoc, &eft, &efa)) mSink.msgEditorFocused(efoc, eft, efa);
    }
    mNeedsPaint = true;
  }
  if (!mPendingEditActions.empty()) {
    // Process every queued Tab/Enter in press order (a swap-and-clear so a handler that queues more
    // doesn't reenter this loop). Stop early once an editable is gone (a submit navigated away).
    std::vector<int> acts;
    acts.swap(mPendingEditActions);
    for (int act : acts) {
      if (!mPage->HasFocusedEditable()) break;   // a prior Enter submitted + navigated
      // A form-submit attempt ends the drain so a second queued Enter can't double-submit — regardless
      // of whether the nav commits synchronously (which also clears the edit target) or asynchronously
      // (cleared next tick by the adopt/re-drive's BeginLoad) — Codex F-323/F-325.
      if (act == PEA_ENTER)         { if (mPage->HandleEnter()) break; }
      else if (act == PEA_TAB)      mPage->HandleTab(false);
      else if (act == PEA_TAB_BACK) mPage->HandleTab(true);
    }
    mNeedsPaint = true;
    // A form submit navigates away / Tab moves fields — keep the VKB state in sync if it changed.
    bool efoc = false; int eft = 0, efa = 0;
    if (mPage->TakeEditorFocus(&efoc, &eft, &efa)) mSink.msgEditorFocused(efoc, eft, efa);
  }
  // R6 link-clicked: detect + re-drive/adopt a content-initiated navigation BEFORE PumpFor, so the
  // re-driven (GET) or adopted (POST) load runs to completion within THIS tick's PumpFor and is
  // reported by the emitLoadAndLocation below. Doing this AFTER PumpFor raced: a fast POST that fired
  // STATE_START+STATE_STOP inside PumpFor was already done, and adopting it then reset mDone=false
  // after its only STOP — no completion until the 12 s watchdog (Codex F-323).
  std::string linkUrl, linkRef; bool linkIsPost = false; uint32_t linkPolicy = 0;
  if (mPage->TakeLinkClicked(&linkUrl, &linkIsPost, &linkRef, &linkPolicy)) {
    fprintf(stderr, "[jihad-bs] linkClicked -> card: %s\n", jihad::LogUri(linkUrl).c_str());
    mSink.msgLinkClicked(jihadBoundedUri(linkUrl).c_str());
    // Content-initiated navigation (JS `location.href`/`location.assign`, a form GET/POST,
    // meta-refresh, or a button onclick that sets location) STARTS but does NOT COMPLETE on its own
    // in this offscreen embedding (verified: it fires STATE_START for the target but never load-done).
    if (!linkIsPost) {
      // Re-drive a GET-class nav through the programmatic load path, which completes and supersedes
      // the stalled content load. openUrl marks the load programmatic so it won't re-trigger
      // TakeLinkClicked -> no loop.
      // With exactly the referrer the engine's own request carried (none if the page withheld
      // it): a plain openUrl sent none at all (device 2026-10-06), and a synthesised one would
      // ignore rel=noreferrer and the page's referrer policy (Codex 2026-10-06).
      fprintf(stderr, "[jihad-bs] content-nav re-drive GET -> %s (referrer %s)\n", jihad::LogUri(linkUrl).c_str(),
              linkRef.empty() ? "none" : "kept");
      openUrl(linkUrl.c_str(), linkRef.c_str(), linkPolicy, /*fromPage*/true);
    } else {
      // A POST content-nav (form submit) is NOT re-driven: the original request has already reached
      // STATE_START — the body may already be on the wire — so re-issuing it would DOUBLE the POST
      // (double login/charge, Codex F-262). Leave the request to the ENGINE, but ADOPT it as the
      // tracked load so the daemon still: shows the overlay + progress, arms the stall watchdog, and
      // (crucially) emits the completion + new location and schedules a repaint when the POST response
      // arrives — otherwise the response silently stays on the old frame (Codex F-289).
      fprintf(stderr, "[jihad-bs] content-nav POST (engine-driven) %s\n", jihad::LogUri(linkUrl).c_str());
      mPage->AdoptContentLoad();
      mWasSuppressed = false; mSuppressedSinceMs = 0;   // its own first-paint hold (see resetScrollForNavigation)
      // The card drops the old page's meta viewport at msgLoadStarted (below), so the result
      // page's must be sent afresh even when it declares the same one (inspector 2026-10-08).
      mViewportSent = false;
      mLoadWasDone = false;
      mNeedsPaint = false;
      mLastProgress = 0;
      mLoadStartMs = jihadNowMs();
      mSink.msgLoadStarted();
    }
  } else if (mLoadWasDone && mPage->TakeEndedInHandoff()) {
    // T-711, T-713: a page's own navigation ended in a handoff before this pump took it (its server's redirect to a
    // mailto:, tel: or sms: address, GoannaRenderPage's kNoContent): the card saw no load and the page stays; the
    // engine focus listener its start took off the page goes back on it (no-op when it is there)
    fprintf(stderr, "[jihad-bs] the page's own navigation ended in a handoff: no load for the card, the page stays\n");
    mPage->RegisterEngineFocusListener();
  }
  // JIHAD_PUMP_EACH_PLUGIN_FRAME=0: the pump as it was (it took the player's next frame over an unpainted one), for a
  // measurement
  static const bool sEachFrame = !(getenv("JIHAD_PUMP_EACH_PLUGIN_FRAME") && atoi(getenv("JIHAD_PUMP_EACH_PLUGIN_FRAME")) == 0);
  pumpParts.mark();
  JihadStallBracket(false);
  if (drainOnly) mPage->PumpReady(msBudget, sEachFrame && mLane.on); else mPage->PumpFor(msBudget);
  pumpParts.mark();
  // Engine-driven repaint (UXP patch 0012): PumpFor just ran layout/JS/imagelib work; if any of it
  // invalidated content (incremental page render, SPA/JS DOM update, async image decode, animation),
  // repaint. This is the frame-delivery loop the stock QtWebKit server got from Qt paint events —
  // without it the shared buffer goes stale until user input forces a paint (device T3: "the old page
  // sticks around until you tap or drag"). RATE-LIMITED (inspector P2): a page with a persistent
  // animation (CSS spinner, video, SPA churn) otherwise re-dirties EVERY tick, forcing a full-document
  // software render + 3 MB buffer copy at ~30 Hz on the single-core ARMv7 — input latency + battery
  // drain. Dirty-driven paints are capped at one per 150 ms (~6 fps for pure animation; latency the
  // user can't perceive on a spinner); input/load-driven paints stay immediate via their own
  // mNeedsPaint sets. The pending flag is sticky so a dirty burst still paints when the window opens.
  // Pan-cadence refresh: while a pan is active, repaint every ~250 ms even when the pan is
  // fully covered — position:fixed content is baked at the band position of the LAST frame,
  // and the coverage skip alone would let it drift up to a whole overscan before snapping
  // ("the fixed banner flies around", device 2026-08-02). One ~66 ms paint per 250 ms keeps
  // the drift to a beat while preserving the coverage skip's win for fixed-free stretches.
  {
    int64_t pnow = jihadNowMs();
    if ((pnow - mLastScrollMs) < 400 && (pnow - mLastPaintDoneMs) >= 250) mNeedsPaint = true;
  }
  if (mPage->TakeDirty()) { mDirtyPending = true; gJihadDirtyTrue++; mLane.pageDirty = true; }
  // T-502 (the GPU compositor spike): a compositor animates a transform or an opacity without
  // the main thread painting, so nothing marks the widget dirty and the daemon would never ask
  // for a frame. The real path will take the compositor's own "composite due" signal; for the
  // spike, JIHAD_GPU_FORCE_FPS asks for a frame every tick (the 33 ms floor below still holds).
  if (mPage->GpuPath()) {
    static const bool sForce = getenv("JIHAD_GPU_FORCE_FPS") != nullptr;
    const uint32_t seq = mPage->CompositorSeq();
    if (sForce || seq != mGpuSeq) { mGpuSeq = seq; mDirtyPending = true; }
  }
  {
    int dx = 0, dy = 0, dw = 0, dh = 0;
    if (mPage->TakeDirtyRect(&dx, &dy, &dw, &dh)) {
      // The engine reports damage in LAYOUT px; everything below — the margin, the per-buffer
      // boxes, the partial repaint — works in the buffer's px, which at any zoom but 1 are the
      // layout px scaled and shifted by the render pan (the engine scroll is parked at 0 then).
      // At zoom 1 the two are the same number, which is the only zoom the damage path had been
      // looked at with. Measured on the device 2026-10-01 at the 0.78 fit zoom of a page with
      // no viewport tag: a windowless plugin at layout 100,120 200x150 belongs at buffer
      // 78,94 157x118, was repainted through the UNSCALED box, and showed only the part of
      // itself inside it (x 101-234, y +120-+210 in the screenshot); the strip to its left and
      // above stayed whatever the last full frame had there. Any element away from the page
      // origin that changes by itself — a clock, a ticker, an animated image — is the same case.
      {
        const double zr = (mZoom >= 0.99 && mZoom <= 1.01) ? 1.0
                        : ((mZoom >= 0.05 && mZoom <= 20.0) ? mZoom : 1.0);
        if (zr != 1.0) {
          double px = 0, py = 0; mPage->GetRenderPan(&px, &py);
          const double x0 = (dx - px) * zr, y0 = (dy - py) * zr;
          const double x1 = (dx + dw - px) * zr, y1 = (dy + dh - py) * zr;
          const int ix0 = (int)x0 - (x0 < 0 ? 1 : 0), iy0 = (int)y0 - (y0 < 0 ? 1 : 0);
          dx = ix0; dy = iy0;
          dw = (int)(x1 + 0.999) - ix0; dh = (int)(y1 + 0.999) - iy0;
        }
      }
      // GROW THE BOX BY A MARGIN before trusting it for a damage-only repaint (2026-10-01).
      // The engine's rect is the bounding box of what it invalidated, and that is not always
      // everything that changed on screen: decoration that overflows the frame being updated
      // can be left out. Device-measured on an <audio controls> element — the scrubber's time
      // bubble sits ABOVE the 28 px control bar, every damage rect the engine reported started
      // at the bar's top edge (y=53, never above), so each buffer kept the bubble exactly
      // where its last FULL paint had drawn it: "0:00" pinned at the far left while the thumb
      // moved on, which is the user's "glitchy 0:00 stuck at the left of the scrubber".
      // (Unioning the controls' overflow into nsVideoFrame's was tried and changed nothing.)
      // A damage-only repaint re-renders its rect from the document, so a superset is always
      // correct; the margin only costs pixels. Not applied while a plugin is on the page: there
      // the box is the plugin's own rect, exact by construction, and the 30 fps path is priced
      // per pixel.
      if (mEmittedFlashRects.empty()) {
        const double z = (mZoom >= 0.05 && mZoom <= 20.0) ? mZoom : 1.0;
        const int m = (int)(kJihadDamageMarginCssPx * z + 0.5);
        dx -= m; dy -= m; dw += 2 * m; dh += 2 * m;   // clamped into the band by the partial path
      }
      // Union with anything not yet painted: several ticks of damage can accumulate behind
      // one paint, and repainting only the newest box would leave the older ones stale.
      if (mDamageValid) {
        int x0 = mDamageX < dx ? mDamageX : dx;
        int y0 = mDamageY < dy ? mDamageY : dy;
        int x1 = (mDamageX + mDamageW) > (dx + dw) ? (mDamageX + mDamageW) : (dx + dw);
        int y1 = (mDamageY + mDamageH) > (dy + dh) ? (mDamageY + mDamageH) : (dy + dh);
        mDamageX = x0; mDamageY = y0; mDamageW = x1 - x0; mDamageH = y1 - y0;
      } else {
        mDamageX = dx; mDamageY = dy; mDamageW = dw; mDamageH = dh;
        mDamageValid = true;
      }
      // AND into every buffer's own pending box — the global rect above is only the damage
      // since the LAST paint (any buffer); a buffer painted several frames ago needs the union
      // since ITS last paint or it repaints a stale frame minus one box (the scrubber-ghost bug).
      accumulateBufDamage(dx, dy, dw, dh);
    }
  }
  // T-576: with the plugin lane open a new plugin frame is a frame for the card, now. Its damage comes
  // later and coalesced, with the engine's next refresh: 27 cards a second for 36 plugin frames.
  if (mLane.on && mPage->PluginFrameSeq() != mLastPluginFrameSeq) {
    mLastPluginFrameSeq = mPage->PluginFrameSeq();
    mNeedsPaint = true;
    mLastDirtyPaintMs = jihadNowMs();
  }
  // Its close is decided in a paint, and a still movie asks for none: the express lane waits for it
  if (mLane.on) {
    const int64_t laneNow = jihadNowMs();
    if (xLeads(laneNow) || (mLane.proofDue == 0 && mPage->CompositorSeq() != mLane.seq) ||
        (mLane.proofDue != 0 && laneNow >= mLane.proofDue) || (mLane.lookUntil && laneNow >= mLane.lookNext))   // the review, F-5
      mNeedsPaint = true;
  }
  if (mDirtyPending) {
    int64_t dnow = jihadNowMs();
    // 33 ms, not 150. This cadence is what animated content actually runs at: every plugin
    // frame and every JS animation arrives as engine damage and is gated here, so 150 ms was a
    // hard 6.7 fps ceiling on the whole browser no matter how fast the source was. Measured
    // with a 30fps SWF: the plugin drew at 30fps and the parent received all of it, while the
    // card repainted 5 times in 25 seconds.
    // 33 ms is a FLOOR, not a promise — a paint that takes longer simply takes longer, and the
    // in-flight buffer guard above already refuses to start one while the adapter holds the
    // target. So this cannot spin: the cost of a frame throttles the next one.
    // A live plugin instance rides the paced grid (see jihadPluginFramePeriodMs); everything
    // else keeps the as-soon-as-possible floor. mEmittedFlashRects is the plugin-present
    // signal we already maintain for the adapter, so this costs one empty() test per tick.
    // Deferring here leaves mDirtyPending set, so the frame goes out on the first tick at or
    // after the deadline rather than being dropped.
    const int pacePeriod = mEmittedFlashRects.empty() ? 0 : jihadPluginFramePeriodMs();
    bool due;
    if (pacePeriod > 0) {
      // ONE CARD FRAME PER PLUGIN FRAME. The seq counter is the only signal in the pipeline
      // that distinguishes a new plugin frame from a repeat; the dirty flag cannot, because
      // the refresh driver and ordinary page damage set the same boolean. Gating on it makes
      // the publish rate EQUAL the plugin's delivery rate, which is what the stock host gets
      // for free by pulling the plugin inside its own page paint.
      //
      // Measured 2026-08-10, 30 fps SWF, and both alternatives are visibly wrong: publishing
      // on every dirty tick sent ~78 card frames for ~60 plugin frames (duplicates, and 22-44
      // deferred because the adapter could not drain that rate), while a fixed 33 ms grid sent
      // ~57 for ~68 and DROPPED frames, so the animation stepped two positions at once.
      const uint32_t seq = mPage->PluginFrameSeq();
      const bool haveSeq = (seq != 0);
      // The period is now a FLOOR, not a grid: it bounds how fast a pathological plugin can
      // drive the card, and it is what still paces things when the engine cannot report a seq.
      // T-502: the compositor path has no 33 ms floor; the frame's own cost paces it (a frame is
      // one composite plus one read, 8-20 ms, and the in-flight buffer guard above holds the next).
      const int64_t floorMs = mPage->GpuPath() ? 0 : kJihadDirtyPaintMinMs;
      const bool floorOk = (dnow - mLastDirtyPaintMs) >= floorMs;
      if (haveSeq) {
        // Damage on a plugin page is not necessarily the plugin's: a caret blink, an image
        // decode or chrome drawn over the embed all set the same flag, and gating those on a
        // plugin frame that may never come would freeze them for as long as the plugin is
        // idle. So a frame still goes out if damage has been waiting longer than the stale
        // bound, which is far above the plugin's own period and therefore never fires while
        // the plugin is animating.
        const bool stale = (dnow - mLastDirtyPaintMs) >= kJihadDirtyStaleMs;
        due = floorOk && ((seq != mLastPluginFrameSeq) || stale);
        if (due) mLastPluginFrameSeq = seq;
      } else {
        if (!mPaceDeadlineMs) mPaceDeadlineMs = dnow;
        due = dnow >= mPaceDeadlineMs;
        if (due) {
          mPaceDeadlineMs += pacePeriod;
          // Resync rather than chase: after a stall (a full repaint, a navigation, a frozen
          // card) the grid can be many periods in the past, and walking it forward one period
          // per frame would publish a burst at tick rate to "catch up" — the exact unevenness
          // this exists to remove.
          if (mPaceDeadlineMs <= dnow) mPaceDeadlineMs = dnow + pacePeriod;
        }
      }
    } else {
      mPaceDeadlineMs = 0;
      due = (dnow - mLastDirtyPaintMs) >= kJihadDirtyPaintMinMs;
    }
    if (due) {
      mNeedsPaint = true; mDirtyPending = false; mLastDirtyPaintMs = dnow;
      // A DOM change can change the SCROLLABLE SIZE, and until 2026-08-06 nothing re-measured
      // it: geometry was emitted only on load completion and on resize. So a page that grows
      // itself after load kept the adapter's original content size, and the adapter decides
      // whether there is anything to scroll from exactly that value — hence "I cant scroll
      // down in about:preferences", whose panes swap the whole content subtree with no load
      // and no resize (measured: Advanced overflows the viewport while the daemon still
      // reported contentSize == the window). Rides the dirty-paint cadence rather than the raw
      // tick because emitGeometry flushes layout; emitGeometry itself only emits on a real
      // change, so a page that dirties without resizing costs the flush and nothing more.
      // Re-measure the scrollable size — but NOT on every frame. This exists for pages that
      // grow themselves after load with no resize and no navigation (about:preferences swaps
      // its whole pane subtree), and emitGeometry FLUSHES LAYOUT. Setting it on every
      // damage-driven paint meant a full layout flush per animation frame, which on this
      // hardware costs more than the paint it was attached to: the animated-SWF pipeline sat
      // at 9 fps with 2 ms paints and no buffer contention, i.e. the flush WAS the frame time.
      // Twice a second catches a pane swap as promptly as anyone can notice.
      if (dnow - mLastGeomDirtyMs >= 500) { mGeometryDirty = true; mLastGeomDirtyMs = dnow; }
    }
  }
  // Engine-driven VKB sync (Atlas IM-context port, device T4): merge any focus/blur the engine
  // dispatched during PumpFor into the VKB state machine and emit the change. Script-driven focus
  // moves and blurs now raise/lower the keyboard without a tap; a wedged app-side state gets clean
  // false transitions to recover on.
  mPage->PollEngineFocus();
  { bool efoc = false; int eft = 0, efa = 0;
    if (mPage->TakeEditorFocus(&efoc, &eft, &efa)) {
      fprintf(stderr, "[jihad-bs] engine editorFocused=%d\n", (int)efoc);
      mSink.msgEditorFocused(efoc, eft, efa);
    } }
  // A lightweight theme ("persona") the page offers: the component asks the user and applies
  // it through the engine's LightweightThemeManager; the cards hear of the result on the
  // notification channel ("theme"). The JSON is content: escaped as one JSON string.
  if (!mThemePreviewDoc.empty()) {
    std::string now = mPage->CurrentUri();
    if (now.substr(0, now.find('#')) != mThemePreviewDoc) {
      mThemePreviewDoc.clear();
      fprintf(stderr, "[jihad-bs] theme: the previewing page is gone — preview reset\n");
      runPageCommand("theme", "\"kind\":\"reset\"");
    }
  }
  { std::string kind, tjson, origin, base;
    if (mPage->TakeThemeEvent(&kind, &tjson, &origin, &base)) {
      auto esc = [](const std::string& in) {
        std::string out; out.reserve(in.size() + 16);
        for (unsigned char c : in) {
          if (c == '"' || c == '\\') { out += '\\'; out += (char)c; }
          else if (c < 0x20) { char b[8]; snprintf(b, sizeof b, "\\u%04x", c); out += b; }
          else out += (char)c;
        }
        return out;
      };
      fprintf(stderr, "[jihad-bs] theme: page asks to %s a theme (%zu bytes)\n", kind.c_str(), tjson.size());
      // A preview belongs to the page that showed it: remembered here so that leaving that
      // page takes it off (below), as Firefox resets a preview when its page is hidden.
      mThemePreviewDoc = (kind == "preview") ? origin.substr(0, origin.find('#')) : std::string();
      runPageCommand("theme", "\"kind\":\"" + kind + "\",\"json\":\"" + esc(tjson) + "\",\"origin\":\"" + esc(origin) +
                     "\",\"base\":\"" + esc(base) + "\"");
    } }
  // A title the page changed after its load: the same message the load boundary sends, so the
  // card's title bar (and the tab strip to come) follows the page — not a location change,
  // nothing moved. History rows keep the title the page had when it finished loading. A page
  // can change its title on every frame (a ticker, a counter), so changes are coalesced: at
  // most one message per 500 ms, the latest title, nothing when it is the one last sent, and
  // a log line only when one is sent.
  if (mPage->TakeTitleChanged()) mTitleDirty = true;
  if (mTitleDirty && mLoadStartMs == 0 && jihadNowMs() - mLastTitleEmitMs >= 500) {   // during a load the boundary sends it
    mTitleDirty = false;
    std::string uri = jihadBoundedUri(mAliasUrl.empty() ? mPage->CurrentUri() : mAliasUrl);
    std::string title = jihadBoundedTitle(mPage->GetTitle());
    if (title.empty()) title = jihadBoundedTitle(uri);
    if (title != mLastTitleSent) {
      mLastTitleSent = title; mLastTitleEmitMs = jihadNowMs();
      fprintf(stderr, "[jihad-bs] title changed by the page: [%.120s]\n", title.c_str());
      mSink.msgTitleAndUrlChanged(title.c_str(), uri.c_str(), mPage->CanGoBack(), mPage->CanGoForward());
    }
  }
  // Emit deferred resize geometry now that PumpFor has let the reflow settle (review #7 P2).
  // emitGeometry itself guards against a still-degenerate 0x0 (P1), so a not-yet-settled
  // reflow just re-defers via the guard until a real size is available.
  // Retry until the reflow yields a valid size — but BOUNDED. emitGeometry() returns false on a
  // degenerate 0x0, which leaves the flag set, and it flushes layout on every call. That was
  // safe while only a RESIZE armed the flag (rare, and it settles); since a paint arms it too,
  // an unbounded retry would flush layout on every tick for as long as a page reports 0x0.
  // 20 ticks is far more than the handful a reflow needs, and the next paint re-arms it anyway.
  if (mGeometryDirty) {
    if (emitGeometry() || ++mGeometryTries >= 20) { mGeometryDirty = false; mGeometryTries = 0; }
  }
  emitLoadAndLocation();
  // T-680: the card's offer to save a login, after the load and the address above (the card names the site by the
  // address it shows). The word only: "save", "update" or "none".
  if (!mLoginOfferSay.empty()) {
    std::vector<std::string> say;
    say.swap(mLoginOfferSay);
    for (const std::string& w : say) {
      fprintf(stderr, "[jihad-bs] login offer: the card is told \"%s\"\n", w.c_str());
      mSink.msgActionData(kLoginOfferName, w.c_str());
    }
  }
  if (mGpuZoomHoldMs && jihadNowMs() - mGpuZoomHoldMs > 800) gpuZoomRelease("800 ms without a frame at the new zoom");
  if (mGpuCompositorScroll && !mGpuZoomHoldMs && !mGpuSettledShort && jihadNowMs() - mLastScrollMs > 300) gpuDisengage(true);   // T-502: the pan settled
  // T-502 round 118: a page that scrolls itself (script, smooth scroll, an anchor) gets the
  // displayport too, so its steps land in rows already painted instead of a repaint each
  if (mPage->GpuPath() && !mPage->GpuDisplayPortWanted()) {
    int ex = 0, ey = 0;
    if (mPage->GetScrollXY(&ex, &ey, /*flushLayout*/false) && (ex != 0 || ey != 0)) {
      const double z = (mZoom >= 0.05 && mZoom <= 20.0) ? mZoom : 1.0;
      mPage->WantGpuDisplayPort(z);
    }
  }
  emitScrollIfChanged();
  syncPluginRects();
  drainPluginSpotlight();
  if (mLoadStartMs > mLastNavMs) mLastNavMs = mLoadStartMs;   // the shedding stops the newest page first
  // Low-memory guardrail (512 MB Pre 3 floor): internally rate-limited /proc/meminfo poll; fires the
  // engine "memory-pressure" flush + malloc_trim when RAM runs short. Lives here (not the engine-
  // agnostic browserserver tick) so the daemon layer keeps zero engine includes.
  mHost.CheckMemoryPressure();
}

// Paint-pipeline counters, reported once every 2 s. Which of these three moves tells you where
// an animation is being lost: ticks that wanted a frame, frames refused because the adapter had
// not returned the buffer, and frames actually painted.
void BrowserPageGoanna::maybePaint() {
  if (!mGpuJobs.empty()) mGpuTrace[6]++;
  // T-541: the fling lead goes once the card has stopped streaming positions.
  if ((mGpuLeadUp != 0.0f || mGpuLeadDown != 0.0f) && mPage && jihadNowMs() - mLastScrollMs > 400) {
    mGpuLeadUp = mGpuLeadDown = 0.0f; mScrollVelY = 0.0; mVelN = 0; mPage->SetGpuLead(0.0f, 0.0f);
    fprintf(stderr, "[jihad-bs] fling lead: off\n");
  }
  if (jihad_offscreen_late_writes) {
    // T-513 (review): a GPU read given up past its bound came back and wrote into a slot the
    // software path may have painted (and the card may show): every slot painted whole again
    const uint32_t lw = jihad_offscreen_late_writes();
    if (lw != mLateWrites) {
      mLateWrites = lw;
      mBufFull[0].valid = mBufFull[1].valid = mBufFull[2].valid = false;
      mDamageValid = false; mDamageForceFull = true; mNeedsPaint = true;
    }
  }
  // T-515: an express frame at the held zoom is out (the main lane's own may be dropped for as long
  // as the page's script runs): the displayport and the anchor follow the zoom now
  if (mGpuZoomHoldMs && ((mXLastZoom > 0.0 && fabs(mXLastZoom - mGpuZoomHoldZ) < 1e-9) ||
                         (mXAdoptedZoom > 0.0 && fabs(mXAdoptedZoom - mGpuZoomHoldZ) < 1e-9)))
    gpuZoomRelease("the first frame at the new zoom is out (the express lane)");
  // T-527: or posted: the compositor thread composes it on the tree as it stands (the paint at the new
  // resolution reaches the compositor after it), so that paint can run while it is composed
  else if (mGpuZoomHoldMs && mXJob.on && fabs(mXJob.zoom - mGpuZoomHoldZ) < 1e-9)
    gpuZoomRelease("the first frame at the new zoom is posted (the express lane)");
  // T-527: the zoom's first paint is on the card: its margins now (2 s at most)
  if (mGpuCriticalMs && mGpuCriticalDone) gpuCriticalEnd("a frame of the paint is out");
  else if (mGpuCriticalMs && jihadNowMs() - mGpuCriticalMs > 2000) gpuCriticalEnd("2 s without a frame of the paint");
  {
    // T-502 device rounds: the cadence this page's paint driver is actually called at
    static int64_t sPrev = 0; static int sLogged = 0;
    const int64_t now = jihadNowMs();
    if (sPrev && sLogged < 80 && mPage && mPage->GpuPath() && mHadContent) {
      ++sLogged;
      JIHAD_GPU_LOG("[jihad-gpu] maybePaint +%ld ms (%d jobs, needsPaint %d, dirtyPending %d, seq %u/%u)\n",
              (long)(now - sPrev), (int)mGpuJobs.size(), (int)mNeedsPaint, (int)mDirtyPending,
              mPage->CompositorSeq(), mGpuSeq);
    }
    sPrev = now;
  }
  if (mGpuZoomHoldMs) {
    // T-504 diagnostic (JIHAD_GPU_ZOOMLOG=1): every tick of a zoom hold, what the paint path sees
    static const bool sZoomLog = getenv("JIHAD_GPU_ZOOMLOG") != nullptr;
    static int sZ = 0;
    if (sZoomLog && sZ++ < 200)
      JIHAD_GPU_LOG("[jihad-gpu] zoom hold tick +%ld ms: frozen=%d needsPaint=%d jobs=%zu suppressed=%d inflight=%d%d%d\n",
              (long)(jihadNowMs() - mGpuZoomHoldMs), (int)mFrozen, (int)mNeedsPaint, mGpuJobs.size(),
              (int)(mPage && mPage->PaintingSuppressed()), (int)mInFlight[0], (int)mInFlight[1], (int)mInFlight[2]);
  }
  if (mFrozen || mDisplayOff) return;       // card backgrounded or the screen off (T-632): don't paint
  if (jihadDrag565On()) {
    // T-637: the drag's end (no position for the hold), then the frame at rest in full colour: as a popup's close
    // and T-513's late write, every slot painted whole again, once, when 565 rows were read since the last time
    // (a job in flight composed as a drag's is drained or dropped by its generation: gpuSlotsReset)
    static const long sHold = getenv("JIHAD_GPU_DRAG565_HOLD_MS") ? atol(getenv("JIHAD_GPU_DRAG565_HOLD_MS")) : 250;
    if (gDrag565Active.load() && (uint32_t)((uint32_t)jihadNowMs() - gDrag565LastMs.load()) >= (uint32_t)(sHold > 0 ? sHold : 0)) {
      gDrag565Active.store(0);
      jihad_gpu_drag565(0);
    }
    if (!gDrag565Active.load() && mPage) {
      const uint32_t n = jihad_gpu_drag565_frames();
      if (n != mPage->mDrag565Seen) {
        const uint32_t was = mPage->mDrag565Seen;
        mPage->mDrag565Seen = n;
        if (mPage->GpuPath()) {
          mBufFull[0].valid = mBufFull[1].valid = mBufFull[2].valid = false;
          mDamageValid = false; mDamageForceFull = true; mNeedsPaint = true;
          mLatestSlot = -1; mGrowOwed = false; mSweepLeft = 0; mSweepRow = 0; gpuSlotsReset();
          JIHAD_GPU_LOG("[jihad-gpu] drag565: the drag ended after %u 565 reads: every slot painted whole again in full colour\n", n - was);
        }
      }
    }
  }
  // The engine's own first-paint gate (GoannaRenderPage::PaintingSuppressed). Our offscreen
  // render does not go through it, so a page could be drawn before its stylesheets applied —
  // and then nothing said it changed, so it stayed unstyled until a touch forced a paint
  // (device 2026-10-07). So: when the gate LIFTS, the whole page is repainted. And while it is
  // down, the last frame is held — but only for a second: in this embedding the engine lets
  // go only when the load ends (12 s on Wikipedia, at our load watchdog), and holding for
  // that long made every page slow to appear (owner 2026-10-08: "using the url bar to search
  // the web is slow"). After the second the page paints as it arrives, as before. Only once
  // a page has been shown (mHadContent): a first page has nothing behind it to hold.
  {
    const bool sup = mPage && mHadContent && mPage->PaintingSuppressed();
    const int64_t nowS = jihadNowMs();
    if (sup && !mWasSuppressed) mSuppressedSinceMs = nowS;
    if (mWasSuppressed && !sup) {
      fprintf(stderr, "[jihad-bs] first paint released — repainting the whole page\n");
      mNeedsPaint = true;
      mDamageValid = false; mDamageForceFull = true;
    }
    mWasSuppressed = sup;
    if (sup && nowS - mSuppressedSinceMs < 1000) return;   // mNeedsPaint stays set
  }
  gJihadTicks++;
  if (mNeedsPaint) {
    gJihadPaintWanted++;
    static int64_t sLast = 0;
    int64_t nowMs = jihadNowMs();
    if (!sLast) { sLast = nowMs; }
    else if (nowMs - sLast >= 2000) {
      fprintf(stderr, "[jihad-bs] paint pipeline: wanted=%u deferred=%u done=%u in %dms "
                      "(%.1f fps)\n",
              gJihadPaintWanted, gJihadPaintDeferInFlight, gJihadPaintDone,
              (int)(nowMs - sLast), gJihadPaintDone * 1000.0 / double(nowMs - sLast));
      fprintf(stderr, "[jihad-bs]   partial=%u (full: nodmg=%u force=%u slot=%u geom=%u small=%u) ticks=%u dirty=%u | frame gap ms "
                      "min=%u avg=%u max=%u\n",
              gJihadPaintPartial, gJihadPartialMiss[0], gJihadPartialMiss[1], gJihadPartialMiss[2],
              gJihadPartialMiss[3], gJihadPartialMiss[4], gJihadTicks, gJihadDirtyTrue,
              gJihadGapMin, gJihadGapN ? (uint32_t)(gJihadGapSum / gJihadGapN) : 0,
              gJihadGapMax);
      fprintf(stderr, "[jihad-bs]   gap hist ms %s=%u %s=%u %s=%u %s=%u %s=%u %s=%u\n",
              kGapLabels[0], gJihadGapHist[0], kGapLabels[1], gJihadGapHist[1],
              kGapLabels[2], gJihadGapHist[2], kGapLabels[3], gJihadGapHist[3],
              kGapLabels[4], gJihadGapHist[4], kGapLabels[5], gJihadGapHist[5]);
      gJihadTicks = gJihadDirtyTrue = 0;
      gJihadGapMin = gJihadGapMax = gJihadGapN = 0; gJihadGapSum = 0;
      for (int gi = 0; gi < kGapBuckets; ++gi) gJihadGapHist[gi] = 0;
      fflush(stderr);
      gJihadPaintPartial = 0;
      for (int mi = 0; mi < 5; ++mi) gJihadPartialMiss[mi] = 0;
      gJihadPaintWanted = gJihadPaintDeferInFlight = gJihadPaintDone = 0;
      sLast = nowMs;
    }
  }
  // The scroll-settle gate is GONE ("content doesn't stay consistently visible", device
  // 2026-08-02). It predates honest renderedX/Y: back then a mid-pan repaint mispositioned
  // the frame, so paints were held until the pan settled. Now a mid-pan frame is
  // positionally correct AND the coverage-aware skip means a paint request during a pan
  // exists precisely because the pan is about to run out of painted rows — holding it
  // until the fling ended guaranteed the white gap it was trying to avoid (every scroll
  // message reset the gate, so a continuous fling starved paints entirely).
  // MAINTENANCE FRAMES — asked for here, when nothing else wants a paint:
  //   grow   the region is smaller than it should be (it is built a step per frame);
  //   sweep  its off-screen rows may predate a change to the page; redraw the next few.
  // Growing waits only for the last frame to have been taken; sweeping waits for the page
  // to be loaded and still, and never runs during a pan — that is when the daemon's time
  // is worth most. A maintenance frame that could not run (the adapter still holds the
  // buffer) is simply asked for again on a later tick: mMaintenance still set means that.
  // A frame dump was asked for (<state>/dump-request, see the dump in paintToSharedBuffer):
  // paint one, so the dump is of the frame as it stands and not of whenever the page next
  // changes. Looked for twice a second, not every tick.
  if (!mNeedsPaint) {
    static int64_t sDumpLookMs = 0;
    const int64_t now = jihadNowMs();
    if (now - sDumpLookMs >= 500) {
      sDumpLookMs = now;
      static const std::string req = jihad::RuntimeStateDir().empty()
          ? std::string() : jihad::RuntimeStateDir() + "/dump-request";
      if (!req.empty() && access(req.c_str(), F_OK) == 0) mNeedsPaint = true;
    }
  }
  if (!mNeedsPaint && (mGrowOwed || mSweepLeft > 0)) {
    const int64_t now = jihadNowMs();
    int kind = 0;
    if (mGrowOwed && now - mLastPaintDoneMs >= 60) kind = 1;
    else if (mSweepLeft > 0 && mLoadWasDone && now >= mSweepNotBeforeMs &&
             now - mLastScrollMs >= 500 && now - mLastPaintDoneMs >= 250) kind = 2;
    if (kind) {
      mMaintenance = kind;
      mNeedsPaint = true;
      paintToSharedBuffer();
      if (mMaintenance) { mMaintenance = 0; mNeedsPaint = false; }
      return;
    }
  }
  if (mNeedsPaint) paintToSharedBuffer();    // only when there is a new frame
}

// ── PULL THE PLUGIN INSTEAD OF SAMPLING IT ───────────────────────────────────────────────
//
// Patch 0028 made delivery 1:1 (one card frame per plugin frame) but left TWO clocks running:
// the plugin child re-posts its own repaint task 16 ms after its work finishes, so its period
// is 16+work and drifts, while the daemon ticks on its own 16 ms timer. A frame that lands just
// after maybePaint() waits a whole tick, and because neither clock is locked to the other the
// wait varies frame to frame. Device-measured on the 30 fps SWF with 0028 alone: 1:1 delivery,
// deferred=0 and a healthy 29-32 fps average, but a gap spread of 9-62 ms around a 33 ms
// target — which is exactly the "smoother in the stock browser" report, and is invisible in
// the average.
//
// Stock has one clock: PluginViewPalm pulls the plugin inside the page paint. This is that,
// minus the blocking — the request is async because the synchronous shape out-of-process is
// intr NPP_HandleEvent, which would stall the daemon's tick and its YAP socket for an IPC
// round trip plus a Flash paint on every frame.
//
// ON THE TICK GRID, IN WHOLE TICKS — not on a wall-clock period, and not off the publish.
//
// A frame can only be PUBLISHED on a tick, so asking on any grid that is not a whole number of
// ticks guarantees a beat: with a 16 ms tick and a 33 ms request period the frame is ready
// either 2 or 3 ticks later depending on where in the tick the request fell, and the publish
// spacing alternates 32/48 ms. That is the same beat the 2026-08 note above records for a
// drifting floor, one layer up. Rounding the period to whole ticks removes it by construction:
// requests land ON ticks, the frame arrives a roughly constant time later, and the publish
// lands on a tick a fixed number of ticks after the request.
//
// NEVER STACK REQUESTS. If the previous request has not produced a frame yet, asking again
// would queue a draw the pipeline has no room for. Waiting for the seq to move instead is the
// backpressure the stock host gets from blocking the producer on the consumer — expressed here
// as "the consumer does not ask until the producer delivered". The child coalesces a stacked
// request anyway (mCurrentInvalidateTask), so this is belt and braces, but it also keeps the
// daemon from spending an IPC per tick on a plugin that is busy.
//
// The outstanding wait is BOUNDED. A plugin that dies mid-draw, or a frame lost to a torn-down
// actor, would otherwise mean we never ask again and the animation stops for good — silently,
// which is the failure mode PICKUP.md warns reads exactly like a pacing regression. After
// kJihadPluginReqTimeoutMs with no frame we ask again regardless.
static const int kJihadPluginReqTimeoutMs = 250;   // ~8 periods; cannot fire while animating

// The pull is a FALLBACK, not a clock (device 2026-10-06). Flash invalidates itself at its own
// content rate; asking for frames on top of that only adds draws of unchanged content that land
// between its own, which is exactly the beat the gap histogram showed (34 draws/s for a 30 fps
// SWF, spread from <16 to 55 ms; with the plugin alone, 28/s gathered at 32-39 ms). So the
// daemon asks only once the plugin has produced nothing for this long — a plugin that does
// not invalidate itself is still drawn (at about 1000/this per second), a still Flash movie
// costs a few draws a second, and a wedged plugin is re-driven exactly as before.
static int jihadPluginQuietMs() {
  static int s_ms = -1;
  if (s_ms < 0) {
    s_ms = 150;
    // A/B knob, like the ones above: 0 asks on every grid slot again (the pull as it was before
    // 2026-10-06), up to 1000.
    if (const char* e = getenv("JIHAD_PLUGIN_QUIET_MS")) {
      int v = atoi(e);
      if (v >= 0 && v <= 1000) s_ms = v;
      fprintf(stderr, "[jihad-bs] plugin pull after %d ms of plugin silence (JIHAD_PLUGIN_QUIET_MS)\n", s_ms);
    }
  }
  return s_ms;
}

// Disable the PULL ONLY, leaving the publish policy exactly as it is. $JIHAD_PLUGIN_PULL=0.
//
// This exists because the obvious way to A/B the pull — JIHAD_PLUGIN_FRAME_MS=0 — cannot answer
// the question. It stops the requests, but it ALSO drops the publish gate from "one card frame
// per plugin frame" to the bare 8 ms floor, so the run measures two changes at once and the
// histogram is unreadable. Worse, the child's lease then expires and its own timer takes over,
// which is patch 0026 behaviour: still two producers, just different ones.
//
// With this off and JIHAD_PLUGIN_FRAME_MS left at its normal value, the only producer left is the
// plugin invalidating ITSELF — measured at ~23/s against our ~26/s (see the R7 frame-rate
// criterion). That is the experiment that decides whether the host clock should exist at all for
// a self-invalidating plugin, or be deleted along with patch 0026's premise.
static bool jihadPluginPullEnabled() {
  static int s_on = -1;
  if (s_on < 0) {
    const char* e = getenv("JIHAD_PLUGIN_PULL");
    s_on = (e && *e && atoi(e) == 0) ? 0 : 1;   // default ON; only an explicit 0 disables
    if (!s_on) {
      fprintf(stderr, "[jihad-bs] plugin PULL disabled (JIHAD_PLUGIN_PULL=0) — the plugin's own "
                      "invalidations are the only frame source now\n");
      fflush(stderr);
    }
  }
  return s_on != 0;
}

// T-502: a frame in flight writes into a shared mapping from the compositor thread; before that
// mapping goes away (a reattach, a resize) the job is waited out (3 s at most) and forgotten.
// Every slot's record is dropped with it: the composite's damage went unrecorded.
void BrowserPageGoanna::gpuJobDrain() {
  FrameLockGuard frameLock;   // T-515
  for (XJob* xj : { &mXJob2, &mXJob }) {
    if (!xj->on || !mPage) continue;
    // the express lane's frames: the compositor writes into their slots until they are done
    const int64_t t0 = jihadNowMs();
    while (mPage->ComposePoll(xj->token, nullptr, nullptr) <= -2 && jihadNowMs() - t0 < 3000) usleep(2000);
    xForget(*xj);
  }
  if (mGpuJobs.empty()) return;
  {
    static uint32_t sN = 0;
    if (sN++ < 30) JIHAD_GPU_LOG("[jihad-gpu] jobs drained: %d in flight, every slot's record dropped\n", (int)mGpuJobs.size());
  }
  if (mPage) {
    for (const GpuJob& j : mGpuJobs) {
      const int64_t t0 = jihadNowMs();
      int r;
      while ((r = mPage->ComposePoll(j.token, nullptr, nullptr)) <= -2 && jihadNowMs() - t0 < 3000) usleep(2000);
      gpuForget(j);
    }
  }
  mGpuJobs.clear();
  for (int i = 0; i < 3; ++i) mGpuSlotValid[i] = false;
  mGpuLatestSlot = -1;   // round 113: no newest frame to build on
}

int BrowserPageGoanna::keyAfter(int key) const {
  if (mKey3) {
    if (key == mKey1) return mKey2 ? mKey2 : mKey3;
    if (key == mKey2) return mKey3;
    return mKey1;
  }
  return (key == mKey1 && mKey2) ? mKey2 : mKey1;
}

// T-502: start a frame into a slot. The read is the band that slot's frame has fallen behind by
// (every composite's change is added to the other slots), or the whole frame when the slot was
// composed for other geometry (a scroll, a zoom, a resize) or never.
// JIHAD_GPU_WHITE=1 (device rounds): the runs of pure-white rows of a frame (three samples a
// row; the page's own background is never pure white), to see where blank rows enter a slot
static std::string jihadWhiteRuns(const unsigned char* px, int w, int h) {
  std::string out; int n = 0;
  auto white = [&](int r) {
    const unsigned char* row = px + (size_t)r * w * 4;
    for (int x : { w / 8, w / 2, w - w / 8 }) { const unsigned char* p = row + (size_t)x * 4; if (!(p[0] == 255 && p[1] == 255 && p[2] == 255)) return false; }
    return true;
  };
  for (int r = 0; r < h; ) {
    if (!white(r)) { ++r; continue; }
    int r0 = r; while (r < h && white(r)) ++r;
    if (n++ < 6) { char b[32]; snprintf(b, sizeof b, " %d..%d", r0, r); out += b; }
  }
  if (!n) out = " none";
  return out;
}

// T-513: JIHAD_GPU_VERIFY's reference composites (gpuJobStart), every card's, under the frame lock.
// Each buffer is made once at the largest frame and never freed or resized: a given-up compose can
// still be read into its buffer late (the review's E5). One is taken again only once its reference was
// polled, or 5 s after it was given up (the engine's bound is 3 s); with none free a job gets no
// reference and the verify mode composes a late one as before.
namespace {
struct VerifyRef { std::vector<unsigned char> buf; bool busy = false; int64_t quarantineUntil = 0; };
VerifyRef sVerifyRef[6];
const size_t kVerifyRefBytes = (size_t)1024 * 1400 * 4;   // the widest card by the frame's row cap
int verifyRefAcquire(size_t bytes) {
  if (bytes > kVerifyRefBytes) return -1;
  const int64_t now = jihadNowMs();
  for (int i = 0; i < 6; ++i) {
    VerifyRef& v = sVerifyRef[i];
    if (v.busy || now < v.quarantineUntil) continue;
    if (v.buf.empty()) v.buf.resize(kVerifyRefBytes);
    v.busy = true;
    return i;
  }
  return -1;
}
void verifyRefRelease(int i, bool givenUp) {
  if (i < 0 || i >= 6) return;
  sVerifyRef[i].busy = false;
  if (givenUp) sVerifyRef[i].quarantineUntil = jihadNowMs() + 5000;
}
}  // namespace

bool BrowserPageGoanna::gpuJobStart(int slot, int key, unsigned char* pixels, size_t bytes, int x, int y, double zoom, int w, int h) {
  gpuSetView(zoom, mGpuViewRX, mGpuViewRY);   // T-505: the view's row in this frame (the compositor takes it at the start)
  // T-505: a frame without its parts (as the express lane's): every lane's frames of one kind, built only on frames of
  // that kind; the frame it is built on, for what lay beneath that frame's parts
  const bool co = cpuPartsFor();
  const int kindNow = co ? 1 : 0;
  int baseSlot = -1; long baseY = 0;
  long sLo = 0, sHi = h, s2Lo = 0, s2Hi = 0, shift = 0;   // whole, unless the slot's frame is still good
  long colX0 = 0, colX1 = -1;   // T-511: the bands' stale columns (-1: whole rows) for the column read
  static const bool sWhole = getenv("JIHAD_GPU_WHOLE") != nullptr;   // device rounds: every frame read whole
  // T-517, the frame window: pixels is the slot's raster start and bytes the raster (the trailer
  // left out). A frame written whole or copied from another slot goes in the middle (room both
  // ways); one built on the slot's own frame after a scroll moves the window by the scroll instead
  // of moving 3.7 MB of rows (winMoved)
  const size_t stride = (size_t)w * 4;
  const long capRows = stride ? (long)(bytes / stride) : 0;
  const bool winOn = windowsFor(key) && capRows >= h;
  const int winCentre = winOn ? (int)((capRows - h) / 2) : 0;
  int win = winCentre;
  bool winMoved = false;
  // Round 113: the kept rows come from the NEWEST finished frame (another slot), shifted by the
  // card's scroll since it; only what entered and the fixed rows are read. After a whole read
  // (an anchor move's transaction reports every row changed) the next frames build on it, where
  // each slot's own older content was stale whole and cost a whole read of its own.
  const unsigned char* src = nullptr;
  long srcYForEngine = 0;
  static const bool sNoLatest = getenv("JIHAD_GPU_NO_LATEST") != nullptr;
  // round 138: the engine reads the fixed and stuck layers as their columns (widened by the
  // shift) when the bands leave their rows out; JIHAD_GPU_NO_FIXED_COLS=1 asks for the whole rows
  static const bool sFixedCols = !getenv("JIHAD_GPU_NO_FIXED_COLS") && !getenv("JIHAD_GPU_READ_THREAD");
  // (T-505: not without the parts: the job in flight's frame gets its parts on this thread when it is polled, while the
  // compositor thread may be copying it for this one)
  // (review F4) and not on a frame without its parts either: the parts turned off between the two posts (a cover
  // refusal, the document's three misses) would copy a frame this thread dresses at its poll
  bool srcInFlight = false;   // the base is the job in flight (the previous composite): the engine's diff shift is exact
  if (!co && !sWhole && mGpuNextSecond && mGpuNextBaseKey && mGpuNextBaseKey != key && mGpuFixedHi >= mGpuFixedLo && !mGpuNextBaseContentOnly) {
    // round 130: the job in flight is the base (its frame is complete when this job runs)
    const long dy = (long)y - mGpuNextBaseY;
    unsigned char* bb = (dy > -h && dy < h) ? attachShm(mGpuNextBaseKey) : nullptr;
    if (bb) {
      srcInFlight = true;
      src = bb + sizeof(BrowserOffscreenInfo) + (size_t)mGpuNextBaseWin * stride;   // T-517: its window
      srcYForEngine = mGpuNextBaseY;
      shift = dy;
      long iv[2][2]; int n = 0;
      const long eLo = dy > 0 ? h - dy : 0, eHi = dy > 0 ? h : (dy < 0 ? -dy : 0);
      if (eHi > eLo) { iv[n][0] = eLo; iv[n][1] = eHi; n++; }
      if (!sFixedCols && dy != 0 && mGpuFixedHi > mGpuFixedLo) {
        // round 134: the rows the shift moved the fixed pixels into (above them on a scroll down,
        // below on a scroll up) are read too: they held the fixed element in the base frame
        const long fLo = std::max(0L, mGpuFixedLo - (dy > 0 ? dy : 0)), fHi = std::min((long)h, mGpuFixedHi + (dy < 0 ? -dy : 0));
        if (fHi > fLo) {
          if (n == 1 && fLo <= iv[0][1] && iv[0][0] <= fHi) { iv[0][0] = std::min(iv[0][0], fLo); iv[0][1] = std::max(iv[0][1], fHi); }
          else { iv[n][0] = fLo; iv[n][1] = fHi; n++; }
        }
      }
      if (n == 2 && iv[1][0] < iv[0][0]) { std::swap(iv[0][0], iv[1][0]); std::swap(iv[0][1], iv[1][1]); }
      sLo = n > 0 ? iv[0][0] : 0; sHi = n > 0 ? iv[0][1] : 0; s2Lo = n > 1 ? iv[1][0] : 0; s2Hi = n > 1 ? iv[1][1] : 0;
    }
  }
  // T-697 (JIHAD_GPU_OVERLAP): a frame posted while the one before it is composed builds on its own slot's frame in
  // place, at the same row as that one (no copy of 3.7 MB from another slot: under the overlap the compositor's time IS
  // the period), or is not posted. That one's change is not known until it is done: gpuOverlapTry adds the rows the
  // recent frames changed to the slot's stale rows, and gpuOverBaseOk keeps the frame only if every row that one
  // changed was read. Not the newest finished frame: it lacks that change too and is a copy. Nor a slot stale whole
  // (a whole read costs more than the copy it saves: the frame is left to the cycle as it was)
  if (mGpuOverNeedBase && !sWhole &&
      !(slot >= 0 && mGpuSlotValid[slot] && mSlotParts[slot].kind == kindNow && mGpuSlotX[slot] == x && mGpuSlotZoom[slot] == zoom &&
        mGpuSlotW[slot] == w && mGpuSlotH[slot] == h && mGpuSlotY[slot] == y && y == mGpuOverY &&
        (mGpuStaleHi[slot] - mGpuStaleLo[slot]) + (mGpuStale2Hi[slot] - mGpuStale2Lo[slot]) < h))
    return false;
  const int L = mGpuLatestSlot;
  int latestWhy = 0;   // T-505 diagnostic: 1 tried, 2 attached
  // the slot's own frame is the cheaper base when it is at this very scroll with little stale (an
  // animated page): no copy, only the changed rows read. T-511: little stale BEYOND the rows the
  // recent frames changed, which this frame likely reads either way: a 480 px WebGL canvas changes
  // 482 rows a frame, over a third of the frame, and each of its frames copied the whole frame from
  // the newest slot (5-21 ms of a core) to read the same 482 rows. The largest of the last three
  // frames' changes: a composite with no change between two of the canvas's frames is common
  const long ownStale = slot >= 0 ? (mGpuStaleHi[slot] - mGpuStaleLo[slot]) + (mGpuStale2Hi[slot] - mGpuStale2Lo[slot]) : h;
  const long recentInv = std::max(mGpuInvRows[0], std::max(mGpuInvRows[1], mGpuInvRows[2]));
  // T-505: never a slot stale whole: after a one-off whole change (a pan's settle, where the engine takes the scroll
  // over) the recent changes are whole too and the rule above called it cheap, a whole read where the newest frame
  // (that change's, read whole once) is fresh
  const bool ownNotWhole = ownStale < h;
  const bool ownCheap = slot >= 0 && mGpuSlotValid[slot] && mSlotParts[slot].kind == kindNow && mGpuSlotX[slot] == x && mGpuSlotZoom[slot] == zoom &&
      mGpuSlotW[slot] == w && mGpuSlotH[slot] == h && mGpuSlotY[slot] == y &&
      ownStale - std::min(ownStale, recentInv) < h / 3 && ownNotWhole;
  // T-517: after a scroll too, when the slot's window can move by it: no copy, the entering rows and
  // the slot's stale rows read
  // (review) not with fixed or stuck layers, now or in the slot's frame: the engine judges kept rects
  // and fixed columns against the previous composite, and this base is older
  const bool ownWin = winOn && slot >= 0 && mGpuSlotValid[slot] && mSlotParts[slot].kind == kindNow && mGpuSlotX[slot] == x && mGpuSlotZoom[slot] == zoom &&
      mGpuSlotW[slot] == w && mGpuSlotH[slot] == h && mGpuSlotY[slot] != y && labs((long)y - mGpuSlotY[slot]) < h / 2 &&
      ownStale - std::min(ownStale, recentInv) < h / 3 && ownNotWhole && mGpuFixedHi <= mGpuFixedLo && !mGpuSlotFixed[slot];
  if (!src && !sWhole && !sNoLatest && !ownCheap && !ownWin && !mGpuOverNeedBase && L >= 0 && L != slot && L < 3 && mGpuSlotValid[L] && mSlotParts[L].kind == kindNow && mGpuSlotX[L] == x &&
      mGpuSlotZoom[L] == zoom && mGpuSlotW[L] == w && mGpuSlotH[L] == h &&
      mGpuStaleHi[L] <= mGpuStaleLo[L] && mGpuStale2Hi[L] <= mGpuStale2Lo[L] && mGpuFixedHi >= mGpuFixedLo) {
    const long dy = (long)y - mGpuSlotY[L];
    unsigned char* lb = (dy > -h && dy < h) ? attachShm(mGpuLatestKey) : nullptr;
    latestWhy = lb ? 3 : 1;
    if (lb) {
      src = lb + sizeof(BrowserOffscreenInfo) + (size_t)mGpuSlotWin[L] * stride;   // T-517: its window
      srcYForEngine = mGpuSlotY[L];
      baseSlot = L; baseY = mGpuSlotY[L];   // T-505
      shift = dy;
      long iv[2][2]; int n = 0;
      const long eLo = dy > 0 ? h - dy : 0, eHi = dy > 0 ? h : (dy < 0 ? -dy : 0);
      if (eHi > eLo) { iv[n][0] = eLo; iv[n][1] = eHi; n++; }
      if (!sFixedCols && dy != 0 && mGpuFixedHi > mGpuFixedLo) {   // fixed rows move against the content only on a scroll
        const long fLo = std::max(0L, mGpuFixedLo - (dy > 0 ? dy : 0)), fHi = std::min((long)h, mGpuFixedHi + (dy < 0 ? -dy : 0));   // round 134
        if (fHi > fLo) {
          if (n == 1 && fLo <= iv[0][1] && iv[0][0] <= fHi) { iv[0][0] = std::min(iv[0][0], fLo); iv[0][1] = std::max(iv[0][1], fHi); }
          else { iv[n][0] = fLo; iv[n][1] = fHi; n++; }
        }
      }
      if (n == 2 && iv[1][0] < iv[0][0]) { std::swap(iv[0][0], iv[1][0]); std::swap(iv[0][1], iv[1][1]); }
      sLo = n > 0 ? iv[0][0] : 0; sHi = n > 0 ? iv[0][1] : 0; s2Lo = n > 1 ? iv[1][0] : 0; s2Hi = n > 1 ? iv[1][1] : 0;
      static uint32_t sN = 0;
      if (sN++ < 12 || (sN % 100) == 0)
        JIHAD_GPU_LOG("[jihad-gpu] slot %d from the newest slot %d (y %d -> %d, shift %ld); bands %ld..%ld and %ld..%ld\n",
                slot, L, mGpuSlotY[L], y, dy, sLo, sHi, s2Lo, s2Hi);
    }
  }
  if (!src && !sWhole && slot >= 0 && mGpuSlotValid[slot] && mSlotParts[slot].kind == kindNow && mGpuSlotX[slot] == x &&
      mGpuSlotZoom[slot] == zoom && mGpuSlotW[slot] == w && mGpuSlotH[slot] == h) {
    const long dy = (long)y - mGpuSlotY[slot];   // the card's scroll since this slot's frame, frame rows
    win = winOn ? mGpuSlotWin[slot] : 0;   // T-517: the slot's frame where it is
    if (dy == 0 || (dy > -h && dy < h && mGpuFixedHi >= mGpuFixedLo)) { baseSlot = slot; baseY = mGpuSlotY[slot]; }   // T-505
    if (dy == 0) {
      sLo = mGpuStaleLo[slot]; sHi = mGpuStaleHi[slot]; s2Lo = mGpuStale2Lo[slot]; s2Hi = mGpuStale2Hi[slot];
      // T-511: the columns they are stale in (none asked for: only the change is read)
      if (s2Hi > s2Lo || mGpuStaleX1[slot] <= mGpuStaleX0[slot]) { colX0 = 0; colX1 = -1; }
      else { colX0 = mGpuStaleX0[slot]; colX1 = mGpuStaleX1[slot]; }
      if (sHi <= sLo && s2Hi <= s2Lo) { colX0 = 0; colX1 = 0; }
    } else if (dy > -h && dy < h && mGpuFixedHi >= mGpuFixedLo) {
      // The compositor-side scroll moved the content by dy rows: shift the slot's rows the same
      // way in place, then read what entered, the rows fixed layers cover, and what was stale
      // (shifted along). Two bands at most: the hull when there would be more.
      shift = dy;   // the compositor thread moves the rows before its read
      if (winOn) {
        // T-517: the window moves by the scroll instead (the rows are then where the shift puts
        // them); near an end of the pixels the frame goes back to the middle first, one copy
        long nw = (long)mGpuSlotWin[slot] + dy;
        if (nw < 0 || nw + h > capRows) {
          const long to = (long)winCentre - dy;
          if (to >= 0 && to + h <= capRows) {
            mGpuSlotValid[slot] = false;   // (review) its rows move: no record of them holds until the publish
            memmove(pixels + (size_t)to * stride, pixels + (size_t)mGpuSlotWin[slot] * stride, (size_t)h * stride);
            nw = winCentre;
          } else {
            nw = -1;
          }
        }
        if (nw >= 0) { win = (int)nw; winMoved = true; }
      }
      long b[4][2] = { { dy > 0 ? h - dy : 0, dy > 0 ? h : -dy },
                       { sFixedCols ? 0 : mGpuFixedLo, sFixedCols ? 0 : mGpuFixedHi },
                       { mGpuStaleLo[slot] - dy, mGpuStaleHi[slot] - dy },
                       { mGpuStale2Lo[slot] - dy, mGpuStale2Hi[slot] - dy } };
      long iv[4][2]; int n = 0;
      for (int k = 0; k < 4; k++) {
        long a = b[k][0] < 0 ? 0 : b[k][0], c = b[k][1] > h ? h : b[k][1];
        if (c > a) { iv[n][0] = a; iv[n][1] = c; n++; }
      }
      for (bool merged = true; merged && n > 1;) {
        merged = false;
        for (int p2 = 0; p2 < n && !merged; p2++) for (int q = p2 + 1; q < n && !merged; q++)
          if (iv[p2][0] <= iv[q][1] && iv[q][0] <= iv[p2][1]) { iv[p2][0] = std::min(iv[p2][0], iv[q][0]); iv[p2][1] = std::max(iv[p2][1], iv[q][1]); iv[q][0] = iv[n-1][0]; iv[q][1] = iv[n-1][1]; n--; merged = true; }
      }
      while (n > 2) {
        int bi = 0, bj = 1; long best = LONG_MAX;   // was 1L << 40: past a 32-bit long (ARM)
        for (int p2 = 0; p2 < n; p2++) for (int q = p2 + 1; q < n; q++) { const long gap = std::max(iv[p2][0], iv[q][0]) - std::min(iv[p2][1], iv[q][1]); if (gap < best) { best = gap; bi = p2; bj = q; } }
        iv[bi][0] = std::min(iv[bi][0], iv[bj][0]); iv[bi][1] = std::max(iv[bi][1], iv[bj][1]); iv[bj][0] = iv[n-1][0]; iv[bj][1] = iv[n-1][1]; n--;
      }
      sLo = n > 0 ? iv[0][0] : 0; sHi = n > 0 ? iv[0][1] : 0; s2Lo = n > 1 ? iv[1][0] : 0; s2Hi = n > 1 ? iv[1][1] : 0;
      static uint32_t sN = 0;
      if (sN++ < 20 || (sN % 100) == 0)
        JIHAD_GPU_LOG("[jihad-gpu] slot %d shift of %ld rows asked; bands %ld..%ld and %ld..%ld\n", slot, dy, sLo, sHi, s2Lo, s2Hi);
    }
  }
  {
    static int64_t sWholeMs = 0;
    if (sHi - sLo >= h && jihadNowMs() - sWholeMs >= 500 && (sWholeMs = jihadNowMs()))
      JIHAD_GPU_LOG("[jihad-gpu] slot %d read whole: valid=%d x %d/%d y %d/%d zoom %.4f/%.4f w %d/%d h %d/%d fixed %ld..%ld, parts %d/%d, stale %ld..%ld %ld..%ld; newest %d (valid %d, parts %d, y %d, stale %ld..%ld %ld..%ld; taken %d, src %d, own %d%d, zoom %s, key %d)\n",
              slot, slot >= 0 ? (int)mGpuSlotValid[slot] : -1, x, slot >= 0 ? mGpuSlotX[slot] : -1, y, slot >= 0 ? mGpuSlotY[slot] : -1,
              zoom, slot >= 0 ? mGpuSlotZoom[slot] : 0.0, w, slot >= 0 ? mGpuSlotW[slot] : -1, h, slot >= 0 ? mGpuSlotH[slot] : -1,
              mGpuFixedLo, mGpuFixedHi, slot >= 0 ? mSlotParts[slot].kind : -9, kindNow,
              slot >= 0 ? mGpuStaleLo[slot] : 0L, slot >= 0 ? mGpuStaleHi[slot] : 0L, slot >= 0 ? mGpuStale2Lo[slot] : 0L, slot >= 0 ? mGpuStale2Hi[slot] : 0L,
              mGpuLatestSlot, mGpuLatestSlot >= 0 ? (int)mGpuSlotValid[mGpuLatestSlot] : -1, mGpuLatestSlot >= 0 ? mSlotParts[mGpuLatestSlot].kind : -9,
              mGpuLatestSlot >= 0 ? mGpuSlotY[mGpuLatestSlot] : 0,
              mGpuLatestSlot >= 0 ? mGpuStaleLo[mGpuLatestSlot] : 0L, mGpuLatestSlot >= 0 ? mGpuStaleHi[mGpuLatestSlot] : 0L,
              mGpuLatestSlot >= 0 ? mGpuStale2Lo[mGpuLatestSlot] : 0L, mGpuLatestSlot >= 0 ? mGpuStale2Hi[mGpuLatestSlot] : 0L,
              latestWhy, src ? 1 : 0, (int)ownCheap, (int)ownWin,
              (mGpuLatestSlot >= 0 && mGpuSlotZoom[mGpuLatestSlot] == zoom) ? "same" : "differs", mGpuLatestKey);
  }
  static const bool sWhiteLog = getenv("JIHAD_GPU_WHITE") != nullptr;
  if (sWhiteLog) JIHAD_GPU_LOG("[jihad-gpu] white before job: slot %d (y %d -> %d, shift %ld, bands %ld..%ld %ld..%ld): rows%s\n",
                         slot, slot >= 0 ? mGpuSlotY[slot] : -1, y, shift, sLo, sHi, s2Lo, s2Hi,
                         jihadWhiteRuns(pixels + (size_t)(winMoved ? mGpuSlotWin[slot] : win) * stride, w, h).c_str());
  // T-697: whole rows (no column read), so the rows it reads are whole and the check at its poll is by rows
  if (mGpuOverNeedBase) { colX0 = 0; colX1 = -1; }
  if (mGpuNextExtraHi > mGpuNextExtraLo && !(sLo == 0 && sHi >= h)) {
    // round 116: the rows the job in flight changed, into the two bands (the hull with the
    // nearer one when they do not touch and both are taken)
    const long a = mGpuNextExtraLo, b = mGpuNextExtraHi;
    auto touches = [&](long lo, long hi) { return hi > lo && a <= hi && lo <= b; };
    // T-511: their columns join the bands' (unknown ones make the read whole rows)
    if (mGpuNextExtraX1 <= mGpuNextExtraX0 || colX1 < 0) { colX0 = 0; colX1 = -1; }
    else if (colX1 <= colX0) { colX0 = mGpuNextExtraX0; colX1 = mGpuNextExtraX1; }
    else { colX0 = std::min(colX0, mGpuNextExtraX0); colX1 = std::max(colX1, mGpuNextExtraX1); }
    if (sHi <= sLo) { sLo = a; sHi = b; }
    else if (touches(sLo, sHi)) { sLo = std::min(sLo, a); sHi = std::max(sHi, b); }
    else if (s2Hi <= s2Lo) { s2Lo = a; s2Hi = b; }
    else if (touches(s2Lo, s2Hi)) { s2Lo = std::min(s2Lo, a); s2Hi = std::max(s2Hi, b); }
    else {
      const long d1 = std::max(sLo, a) - std::min(sHi, b), d2 = std::max(s2Lo, a) - std::min(s2Hi, b);
      if (d1 <= d2) { sLo = std::min(sLo, a); sHi = std::max(sHi, b); } else { s2Lo = std::min(s2Lo, a); s2Hi = std::max(s2Hi, b); }
    }
    if (s2Hi > s2Lo && sHi > sLo && s2Lo <= sHi && sLo <= s2Hi) { sLo = std::min(sLo, s2Lo); sHi = std::max(sHi, s2Hi); s2Lo = s2Hi = 0; }
    if (s2Hi > s2Lo && s2Lo < sLo) { std::swap(sLo, s2Lo); std::swap(sHi, s2Hi); }
  }
  // the diff's shift is exact when the base is the previous composite: the newest finished frame
  // for a first job, the job in flight for a second (round 130)
  // (2026-11-03) a second job whose in-flight base was refused (the parts on: review 2's F4) builds on the newest
  // finished frame, which is NOT the previous composite: the engine's diff shift (against the in-flight composite)
  // would be added to that base's top and the frame recorded 316 rows off, the next own-slot frames copying from the
  // wrong rows (v2-pp-wiki, 5 wrong frames); only a base taken from the job in flight is the previous composite
  const bool baseIsPrevious = src != nullptr && (!mGpuNextSecond || srcInFlight);
  // T-515: the layers painted already (the main lane's paint window, the frame lock let go of): the
  // compose posted on its own
  unsigned char* const winPixels = pixels + (size_t)win * stride;   // T-517
  const size_t winBytes = bytes - (size_t)win * stride;
  unsigned char* const pbuf = co ? partsBufTake() : nullptr;   // T-505 (E2): where its job reads the parts' picture
  uint32_t have[16]; const int nHave = co ? partsHaveList(have, 16) : -1;   // (per part) the pictures held
  const uint32_t token = mGpuPainted
      ? mPage->ComposePost(winPixels, winBytes, h, sLo, sHi, s2Lo, s2Hi, shift, src, srcYForEngine, baseIsPrevious, nullptr, colX0, colX1, winMoved,
                           false, false, false, false, co, pbuf, kPartsCap, partsHave(), have, nHave)
      : mPage->ComposeStart(winPixels, winBytes, sLo, sHi, s2Lo, s2Hi, shift, src, srcYForEngine, baseIsPrevious, false, colX0, colX1, winMoved,
                            co, pbuf, kPartsCap, partsHave(), have, nHave);
  partsBufLend(pbuf, token);
  if (token) mXLastPostToken = token;
  if (token && slot >= 0) mGpuSlotValid[slot] = false;   // T-517 (review): being written; its publish records it again
  if (!token) {
    // T-509: a compositor that takes no job (no GL context: EGL failed) — three in a row and the
    // daemon renders in software for good
    // (T-697: not an overlap post's: it is not tried again for the same frame in flight, and the next frame's own post
    // counts as before)
    if (!mGpuOverNeedBase && ++mGpuRefusals >= 3 && !mGpuNextSecond) gpuFallBack("the compositor took no frame three times");
    return false;
  }
  GpuJob j;
  j.token = token; j.slot = slot; j.key = key; j.x = x; j.y = y; j.zoom = zoom; j.w = w; j.h = h;
  j.t0 = jihadNowMs(); j.seq = mPage->CompositorSeq(); j.askLo = sLo; j.askHi = sHi; j.ask2Lo = s2Lo; j.ask2Hi = s2Hi; j.shift = shift;
  j.viewRow = mGpuViewRow;
  j.win = win;   // T-517
  j.xFrames = mXFrames;
  j.cmdDone = mXCmdDone;
  j.lostN = mGpuLostN;
  j.contentOnly = co; j.srcSlot = baseSlot; j.srcY = baseY;   // T-505
  if (mGpuOverNeedBase) { j.overBase = mGpuOverBaseToken; j.overY = y; }   // T-697: posted behind that job
  // T-513 (R2's fast flick): JIHAD_GPU_VERIFY's reference, the whole frame composed right behind this
  // job, on the same layer tree at the same view. Composed at the job's poll instead, it met a tree
  // the pan had moved on from (the displayport's tiles above the view dropped) and called the right
  // frames of a fast flick wrong. Its buffer is from a pool (sVerifyRef: never freed)
  static const bool sVerify = getenv("JIHAD_GPU_VERIFY") != nullptr;
  if (sVerify && (sHi - sLo < h || shift)) {
    const size_t refBytes = (size_t)w * h * 4;
    const int vb = verifyRefAcquire(refBytes);
    if (vb >= 0) {
      const uint32_t vt = mPage->ComposePost(sVerifyRef[vb].buf.data(), refBytes, h, 0, h, 0, 0, 0, nullptr, 0, false, nullptr, 0, -1, false, true);
      if (vt) { j.vToken = vt; j.vBuf = vb; mXLastPostToken = vt; }   // T-515: the newest composite is not a published frame
      else verifyRefRelease(vb, false);
    }
  }
  mGpuJobs.push_back(j);
  if (jihadExpressOn()) jihadExpressKick();   // T-527: the express lane watches it (the adoption in expressStep)
  return true;
}

// T-513: the buffer the card is told to show. The one it showed until now stays the adapter's until
// it has switched and returned it: its in-flight mark restarts here, or a mark older than the 2 s valve
// (a still page) would free it at once, while the adapter may still be blitting it (Codex 2026-10-24)
void BrowserPageGoanna::noteShown(int key) {
  const int prev = slotForKey(mShownKey);
  if (mShownKey && mShownKey != key && prev >= 0 && mInFlight[prev]) mPaintMs[prev] = jihadNowMs();
  mShownKey = key;
}

void BrowserPageGoanna::gpuForget(const GpuJob& j) {
  mPage->ComposeForget(j.token);
  pubDirtyAll();   // T-527: its change is not known
  if (j.vToken) { mPage->ComposeForget(j.vToken); verifyRefRelease(j.vBuf, true); }
}

// The frame after the one in flight, into the slot after it, while the read thread has the
// first: the compositor composes one frame while the other is read back.
int BrowserPageGoanna::gpuJobStartNext(int x, int y, double zoom, int w, int h, size_t segSize, size_t hdr) {
  if (mLane.drain) return 5;   // T-576: the plugin lane opens when these run out
  // A job started before the one in flight finished must read that job's changed rows (its base
  // frame and its stale bands predate them: mGpuNextExtra, round 116) and builds on a frame that is
  // not the previous composite, so it takes no shift from the diff (mGpuNextSecond).
  static const bool sOneDeep = getenv("JIHAD_GPU_ONE_DEEP") != nullptr;   // round 116: on again, made correct
  if (sOneDeep) return 5;
  if (mGpuJobs.size() != 1) return 5;
  static uint32_t sWhy[5] = {0, 0, 0, 0, 0};
  static int64_t sLastWhy = 0;
  // Any slot the adapter does not hold, other than the job's: the publish order follows the
  // jobs (mActiveKey is set from the oldest job on publish), not the fixed rotation, so the
  // slot the adapter returns last is not waited for while another is free.
  int key2 = keyAfter(mGpuJobs[0].key);
  int slot2 = slotForKey(key2);
  if (key2 == mShownKey) { key2 = keyAfter(key2); slot2 = slotForKey(key2); }   // T-513 (review): never the shown buffer
  if (slot2 >= 0 && mInFlight[slot2] && jihadNowMs() - mPaintMs[slot2] < 2000) {
    const int key3 = keyAfter(key2), slot3 = slotForKey(key3);
    if (slot3 >= 0 && key3 != mGpuJobs[0].key && !(mInFlight[slot3] && jihadNowMs() - mPaintMs[slot3] < 2000)) { key2 = key3; slot2 = slot3; }
  }
  int why = -1;
  unsigned char* buf2 = nullptr;
  // T-697 (JIHAD_GPU_OVERLAP): nor a slot the express lane composes into now (its frame is published from it)
  const bool xSlot = mGpuOverNeedBase && slot2 >= 0 && ((mXJob.on && mXJob.slot == slot2) || (mXJob2.on && mXJob2.slot == slot2));
  if (slot2 < 0 || key2 == mGpuJobs[0].key || key2 == mShownKey || xSlot) why = 0;
  else if (mInFlight[slot2] && jihadNowMs() - mPaintMs[slot2] < 2000) why = 1;   // the adapter holds it
  else if (!(buf2 = attachShm(key2))) why = 2;
  else if (segSize < hdr + (size_t)w * h * 4) why = 3;
  else if (!gpuJobStart(slot2, key2, buf2 + hdr, segSize - hdr, x, y, zoom, w, h)) why = 4;
  if (why >= 0) {
    ++sWhy[why];
    const int64_t now = jihadNowMs();
    if (now - sLastWhy >= 2000) {
      sLastWhy = now;
      JIHAD_GPU_LOG("[jihad-gpu] second frame not started: no slot %u, adapter holds it %u, no buffer %u, too small %u, start failed %u\n",
              sWhy[0], sWhy[1], sWhy[2], sWhy[3], sWhy[4]);
    }
  }
  return why;
}

// T-697 (lever 2, JIHAD_GPU_OVERLAP=1). The main lane's frame cycle was one job at a time: a job posted, composed and read
// on the compositor thread (21-33 ms a 480-row video frame), the done pipe waking the tick, the tick's pump, the poll,
// the publish, and only then the next job posted (15-20 ms): the compositor idle while the main thread turned round.
// Here, at a poll that finds the job still composed, the next job is posted at once when the compositor has asked for
// another frame since (a video's next picture), so the compositor thread reaches it the moment the first is done.
// It builds on its own slot's frame in place, at the same row as the first (gpuJobStart: no copy from another slot,
// whose 3.7 MB on the compositor thread would be most of the period). That frame lacks the rows changed since it was
// made: the slot's record holds those up to the composite before the first; the first's own change is not known until
// it is done, so the rows the last eight frames changed at this row are read too (a video's box, a player's clock), and
// the first's poll hands its change to the second (overNeed*). The second is kept only if it read every one of those
// rows (gpuOverBaseOk), else it is dropped at its poll as an express-lane drop is (its slot's record with it). What else
// that asks for:
//   - the first is the newest composite posted (its verify reference after it changes no baseline), and the express lane
//     has no frame in flight and no card waiting or moving: every earlier composite's change is in the slot's record,
//     and the engine's diff for the second is against the first;
//   - a free buffer for the second: never the card's (shown or not yet returned), the first's, or one the express lane
//     composes into (gpuJobStartNext); with none free it waits, and the next poll (a tick, or the card's return of a
//     buffer, returnBuffer) tries again;
//   - the layers painted with the frame lock let go of (as the main lane's first job), then all of it checked again;
//   - a video plays on the page or in one of its frames (read once a second), so pages and their animations keep the
//     cycle as it was.
// The first's slot is not read, so nothing written into it at its poll (its dress, a popup) touches the second. The
// publish order is the jobs' order (the second's slot is the active key once the first is out, or once the first is
// dropped); the express lane never adopts a second (its check needs the poll's rows), and a first it adopts hands its
// change over as the main lane's poll does (xPoll); the plugin lane gets none.
void BrowserPageGoanna::gpuOverlapTry(const GpuJob& oldest, int x, int y, double zoom, int w, int h, size_t segSize, size_t hdr) {
  if (!mPage || mGpuJobs.size() != 1 || mLane.on || mLane.drain) return;
  if (mGpuOverNoBaseToken == oldest.token) return;   // refused once behind this job (no base, or the compositor): not every tick
  if (mPage->CompositorSeq() == oldest.seq) return;   // nothing asked for since it was posted
  // the express lane's rules: while the card moves or waits, or the lane has a frame in flight, the main lane posts
  // nothing beside its own job (the express lane makes those frames)
  auto expressBusy = [&]() {
    if (!jihadExpressOn()) return false;
    if (mXJob.on || mXJob2.on || xLeads(jihadNowMs())) return true;
    std::lock_guard<std::mutex> l(jihadWantLock());
    return mXWaitSinceMs != 0;
  };
  if (expressBusy()) return;
  const int64_t now = jihadNowMs();
  if (now - mGpuOverVideoMs >= 1000) { mGpuOverVideoMs = now; mGpuOverVideo = mPage->VideoPlayingInFrames(); }
  if (!mGpuOverVideo) return;
  auto newest = [&]() { return mXLastPostToken == oldest.token || (oldest.vToken && mXLastPostToken == oldest.vToken); };
  auto refused = [&]() { mGpuOverNoBaseToken = oldest.token; ++mGpuOverN.noBase; };
  // of one kind (with or without its parts): the first's change is reported for its kind's composite
  if (!newest() || oldest.slot < 0 || oldest.w != w || oldest.h != h || oldest.y != y || oldest.zoom != zoom ||
      cpuPartsFor() != oldest.contentOnly) { refused(); return; }
  bool painted = false;
  if (mPage->ExpressReady()) {
    { const int64_t p0 = jihadNowMs(); FrameLockRelease unlocked; painted = mPage->PaintLayers(); jihadTimelineMain("layer paint (overlap)", (long)(jihadNowMs() - p0)); }
    // the frame lock was let go of: the express lane may have posted, adopted or given up a frame meanwhile
    if (mGpuJobs.size() != 1 || mGpuJobs[0].token != oldest.token || mLane.on || mLane.drain || expressBusy()) return;
    if (!newest()) { refused(); return; }
  }
  // the rows the last frames changed at this row and zoom: the guess at the first's change
  long pLo = 0, pHi = 0;
  for (const OverChg& c : mGpuOverChg) {
    if (c.hi <= c.lo || c.y != y || c.zoom != zoom) continue;
    if (pHi <= pLo) { pLo = c.lo; pHi = c.hi; } else { pLo = std::min(pLo, c.lo); pHi = std::max(pHi, c.hi); }
  }
  mGpuNextExtraLo = pLo; mGpuNextExtraHi = pHi; mGpuNextExtraX0 = mGpuNextExtraX1 = 0;   // whole rows
  mGpuOverBaseToken = oldest.token; mGpuOverY = oldest.y;
  mGpuOverNeedBase = true; mGpuPainted = painted;   // painted: posted without a second paint (ComposePost)
  const int why = gpuJobStartNext(x, y, zoom, w, h, segSize, hdr);
  mGpuOverNeedBase = false; mGpuPainted = false;
  mGpuNextExtraLo = mGpuNextExtraHi = 0; mGpuNextExtraX0 = mGpuNextExtraX1 = 0; mGpuOverBaseToken = 0;
  if (why < 0) ++mGpuOverN.posted;
  else if (why == 1) { if (mGpuOverWaitToken != oldest.token) { mGpuOverWaitToken = oldest.token; ++mGpuOverN.waits; } }
  else refused();
}

bool BrowserPageGoanna::gpuOverBaseOk(const GpuJob& j, const GoannaRenderPage::ComposeResult* cr) const {
  if (!j.overBase) return true;   // not posted behind a job in flight
  if (!cr || !j.overSeen || !j.overOk) return false;   // that job's change not known (failed, given up, adopted)
  const long a = std::max(0L, j.overNeedLo), b = std::min((long)j.h, j.overNeedHi);
  if (b <= a) return true;   // it changed nothing
  return (cr->readLo <= a && b <= cr->readHi) || (cr->read2Lo <= a && b <= cr->read2Hi);   // whole rows (gpuJobStart)
}

void BrowserPageGoanna::gpuOverlapNote() {
  if (++mGpuOverN.frames < 150) return;
  fprintf(stderr, "[jihad-gpu] T-697 overlap: of the last %u frames %u were posted while the one before was composed; "
                  "%u waited for a buffer the card had not returned, %u dropped at their poll (the frame under them not out as "
                  "built on), %u not posted (no exact base, or no slot but the card's and the express lane's)\n",
          mGpuOverN.frames, mGpuOverN.posted, mGpuOverN.waits, mGpuOverN.dropped, mGpuOverN.noBase);
  mGpuOverN = decltype(mGpuOverN)();
}

// T-515, the express lane (JihadFrameLock.h). The main lane makes the frames as before; when the
// card has waited JIHAD_GPU_EXPRESS_MS (45) for one and the main lane has published nothing for as
// long (its thread is in the page's script, or paints a displayport move), the express thread
// composes the layer tree as it stands at the card's newest scroll and zoom, from its own reading
// of the card's commands (the YAP reader thread), and publishes it. Its frames build on the newest
// composite when that is intact in a slot (the shift and the bands as the main lane's "newest
// slot" rule), else they are read whole; the main lane's next frame builds on the express lane's.
// What it does not do: move the engine (the anchor, the displayport, the resolution: the main
// thread's), draw popups, or make frames for anything but the card's moves.

// The geometry and the buffers of the main lane's GPU frame (its view's overscan included).
void BrowserPageGoanna::xSnapshot(int w, int h, int frameH, int os, size_t hdr) {
  XSnap& S = mXSnap;
  const int keys[3] = { mKey1, mKey2, mKey3 };
  if (!S.ok || S.w != w || S.h != h || S.frameH != frameH || S.os != os ||
      S.keys[0] != keys[0] || S.keys[1] != keys[1] || S.keys[2] != keys[2]) {
    // new geometry or buffers: a frame in flight and the base are of the old ones, and the main
    // lane's first frame of them comes first
    ++mXGeomGen; mXPub = XPub(); mXMainPubMs = 0;
    for (int i = 0; i < 3; ++i) {
      S.keys[i] = keys[i]; S.base[i] = nullptr; S.seg[i] = 0;
      if (!keys[i]) continue;
      const int id = jihadShmResolve(keys[i]);
      struct shmid_ds ds;
      if (id < 0 || shmctl(id, IPC_STAT, &ds) != 0) continue;
      S.seg[i] = ds.shm_segsz > kJihadReservedBytes ? ds.shm_segsz - kJihadReservedBytes : 0;   // T-517/T-544/T-568: not the trailer, the stuck block or the beneath area
      S.base[i] = attachShm(keys[i]);
    }
  }
  S.w = w; S.h = h; S.frameH = frameH; S.os = os; S.hdr = hdr; S.contentH = mLastContentH;
  S.ok = true;
}

void BrowserPageGoanna::expressDetach() {
  if (!jihadExpressOn()) return;
  FrameLockGuard frameLock;
  if (gXPages) gXPages->erase(this);
  overviewForget();   // T-504
  cpuPartsForget();   // T-505
  gpuJobDrain();   // the express lane's frames too: the compositor writes into their slots until done
}

// The YAP reader thread, the want lock held: a scroll (hasZoom false: the zoom the card last asked
// for) or a zoom. Only the want's fields: the frame lock is not held.
// T-516 (the owner's call, 2026-10-26): the TouchPad unplugs its second core after a couple of idle seconds,
// and a gesture's first frame then reads back and converts its rows on one core shared with the page's script
// (a double tap in 276-301 ms where it is 60-100). The card's zoom or pan brings the core back at once (the
// kernel's hotplug interface; it unplugs it again by its own rule). Only a write of 1 where it reads 0, at
// most every 500 ms; never the governor (a governor write once wedged the TouchPad).
// JIHAD_NO_CPU_UP=1 turns it off.
// The write itself on a thread of its own (T-584, 2026-12-01): bringing a core on line holds the writer in the kernel
// 100-270 ms (synchronize_sched, kthread_create), and the main thread (the core hold) and the card's reader thread (this
// gesture path) did it themselves: a first press's frames waited behind it (docs/rounds/t584-2026-11-27, probe47).
namespace {
std::mutex gCoreUpLock;
std::condition_variable gCoreUpWake;
bool gCoreUpWanted = false;   // under gCoreUpLock
}
void jihadCoreUpAsync() {
  static std::once_flag sStart;
  std::call_once(sStart, [] {
    std::thread([] {
      pthread_setname_np(pthread_self(), "JihadCoreUp");
      for (;;) {
        { std::unique_lock<std::mutex> l(gCoreUpLock); gCoreUpWake.wait(l, [] { return gCoreUpWanted; }); gCoreUpWanted = false; }
        const int fd = open("/sys/devices/system/cpu/cpu1/online", O_RDWR | O_CLOEXEC);
        if (fd < 0) continue;
        char c = 0;
        if (read(fd, &c, 1) == 1 && c == '0') { lseek(fd, 0, SEEK_SET); (void)!write(fd, "1", 1); }
        close(fd);
      }
    }).detach();
  });
  { std::lock_guard<std::mutex> l(gCoreUpLock); gCoreUpWanted = true; }
  gCoreUpWake.notify_one();
}

namespace { std::atomic<int64_t> gCardInputMs{0}; }
int64_t jihadCardInputMs() { return gCardInputMs.load(std::memory_order_relaxed); }
void jihadCardInputNote() { gCardInputMs.store(jihadMonoMs(), std::memory_order_relaxed); }

static void jihadSecondCoreUp() {
  static const bool sOff = getenv("JIHAD_NO_CPU_UP") != nullptr;
  static int64_t sLastMs = 0;
  if (sOff) return;
  const int64_t now = jihadNowMs();
  if (now - sLastMs < 500) return;
  sLastMs = now;
  const int fd = open("/sys/devices/system/cpu/cpu1/online", O_RDONLY | O_CLOEXEC);
  if (fd < 0) return;
  char c = 0;
  const bool off = read(fd, &c, 1) == 1 && c == '0';
  close(fd);
  if (off) {
    jihadCoreUpAsync();
    static uint32_t sN = 0;
    if (sN++ < 5 || (sN % 100) == 0) fprintf(stderr, "[jihad-bs] the second core asked on line for the card's gesture (%u so far)\n", sN);
  }
}

void BrowserPageGoanna::expressWant(int x, int y, double zoom, bool hasZoom, uint32_t tag) {
  const int64_t now = jihadNowMs();
  // the card following a scroll the page made (our own msgScrolledTo, setScrollPosition's rule): not
  // a move (the echo's fields are the main thread's, read racily: a heuristic)
  if (!hasZoom && now - mGpuEchoMs < 1500 && std::abs(x - mGpuEchoX) <= 2 && std::abs(y - mGpuEchoY) <= 2) return;
  jihadDrag565Move();   // T-637
  double z = hasZoom ? zoom : (mXWant.seq ? mXWant.zoom : mXZoomNow);
  if (!(z >= 0.05 && z <= 20.0)) z = (mXZoomNow >= 0.05 && mXZoomNow <= 20.0) ? mXZoomNow : 1.0;
  if (hasZoom && z != mXWant.zoom) { mXZoomWantMs = now; ++mXZoomDumpN; }
  jihadSecondCoreUp();   // T-516: the gesture's frames on two cores
  jihadCardInputNote();   // T-584: the core hold's "a person is at the card"
  {
    // T-527: the card's scroll speed from its positions (a kinetic coast sends one every few ms)
    const int64_t dt = now - mXWant.ms;
    if (z != mXWant.zoom || x != mXWant.x || !mXWant.seq || dt > 100) { mXWant.velY = 0.0; mXWant.velMs = now; mXWant.velAtY = y; }
    else if (now - mXWant.velMs >= 30) {
      // over 30 ms at least: the reader thread reads queued commands a ms or two apart (review 2026-10-25)
      const double v = (double)(y - mXWant.velAtY) / (double)(now - mXWant.velMs);
      mXWant.velY = mXWant.velY == 0.0 ? v : 0.5 * mXWant.velY + 0.5 * v;
      mXWant.velMs = now; mXWant.velAtY = y;
    }
  }
  mXWant.x = x; mXWant.y = y; mXWant.zoom = z; mXWant.ms = now; ++mXWant.seq; mXWant.cmdSeq = tag;
  if (!mXWaitSinceMs) mXWaitSinceMs = now;
  jihadExpressKick();
}

// The YAP reader thread: a buffer the adapter returned, free for the express lane at once
// (returnBuffer, on the main loop later, skips the clear it already made).
void BrowserPageGoanna::expressReturn(int sharedBufferKey) {
  const int s = slotForKey(sharedBufferKey);
  if (s >= 0 && mInFlight[s]) { mInFlight[s] = false; ++mXConsumed[s]; jihadExpressKick(); }
}

// While the card moves (its last scroll or zoom within JIHAD_GPU_EXPRESS_LEAD_MS, 120), the express
// lane makes every frame, the main lane none: the express thread polls its frame every 3 ms and
// publishes at once, where the main lane's frames wait for its tick (the publish chain cost ~10 ms a
// frame on desktop Wikipedia) and for the page's script. The main lane keeps the engine half: the
// card's commands (the anchor, the zoom), the layer paint. 0 turns the lead off (the express lane
// then only fills the main thread's stalls).
bool BrowserPageGoanna::xLeads(int64_t now) {
  static const long sLead = getenv("JIHAD_GPU_EXPRESS_LEAD_MS") ? atol(getenv("JIHAD_GPU_EXPRESS_LEAD_MS")) : 120;
  if (sLead <= 0 || !mPage || !mPage->GpuPath() || !mPage->ExpressReady() || mFrozen || mDisplayOff || !mXSnap.ok || mXSnap.popups ||
      mXFailures >= 3 || !mXMainPubMs)
    return false;
  int64_t wantMs;
  { std::lock_guard<std::mutex> l(jihadWantLock()); wantMs = mXWant.seq ? mXWant.ms : 0; }
  return wantMs && now - wantMs < sLead;
}

bool BrowserPageGoanna::expressStep(int64_t now) {
  // T-576: the compositor's copy of the plugin is as old as the lane, and the main thread is about to
  // close it (maybePaint): a frame now would put an old movie frame on the card
  if (mLane.on) return false;
  if (mXJob.on) {
    xPoll(now);
    // the next frame while this one is read (handed to the read thread: a whole read), built on it,
    // while the card moves (the main lane's round 130 rule). Posted earlier, right behind it, the
    // frames came no faster on desktop Wikipedia (the compositor thread's ~45 ms a frame is the
    // floor) and each was older when it came (round 266): JIHAD_GPU_EXPRESS_EARLY=1 does that.
    static const bool sEarly = getenv("JIHAD_GPU_EXPRESS_EARLY") != nullptr;
    if (mXJob.on && (mXJob.composed || sEarly) && !mXJob2.on && mXJob.gen == mXGeomGen && xLeads(now)) {
      XWant want; int64_t waitSince;
      { std::lock_guard<std::mutex> l(jihadWantLock()); want = mXWant; waitSince = mXWaitSinceMs; }
      const double Z = (want.zoom >= 0.99 && want.zoom <= 1.01) ? 1.0 : want.zoom;
      if (want.seq && !(mXJob.x == want.x && mXJob.cardY == want.y && mXJob.zoom == Z) && !xUnderHalf(Z)) {
        if (!xStart(now, Z, want, waitSince, &mXJob)) jihadXNote("the second frame cannot build on the first");
      }
    } else if (mXJob.on && !mXJob.composed && xLeads(now)) {
      jihadXNote("its frame is being composed");
    }
    return true;
  }
  if (!mPage || !mPage->GpuPath() || !mPage->ExpressReady() || mFrozen || mDisplayOff || !mXSnap.ok || mXSnap.popups || mXFailures >= 3) {
    jihadXNote("not ready (no snapshot, popups, frozen or failed)");
    return false;
  }
  XWant want; int64_t waitSince;
  { std::lock_guard<std::mutex> l(jihadWantLock()); want = mXWant; waitSince = mXWaitSinceMs; }
  if (!want.seq) return false;
  const double Z = (want.zoom >= 0.99 && want.zoom <= 1.01) ? 1.0 : want.zoom;   // the paint path's rule
  // T-527 (R6): a zoom in that will raise the resolution, seen before the main thread handles it: the frame on
  // the card is kept for the zoom back, before this lane publishes at the new zoom (review 2026-10-26)
  if (mXTreeRes <= 1.0005 && GoannaRenderPage::GpuResolutionFor(Z) > 1.0005f) zoomBackKeep(Z);
  static const long sAway = getenv("JIHAD_GPU_EXPRESS_AWAY_MS") ? atol(getenv("JIHAD_GPU_EXPRESS_AWAY_MS")) : 15;
  // T-527: a main-lane frame composed while the main thread is away in the engine waits for it to
  // come back and poll. After a double tap on desktop Wikipedia the repaint at the new resolution was
  // composed 1.37 s after the tap and published at 2.21 s, behind an 1145 ms pump of the page's script.
  // The express lane composes the card's view again on the same tree and publishes it (the main lane
  // drops the older job at its poll); once per main-lane job (its xFrames is the count at its post).
  // JIHAD_GPU_EXPRESS_TAKEOVER_MS=<ms> (40): how long the main thread has been away first; 0 turns it off.
  static const long sTakeover = getenv("JIHAD_GPU_EXPRESS_TAKEOVER_MS") ? atol(getenv("JIHAD_GPU_EXPRESS_TAKEOVER_MS")) : 40;
  // The main lane's oldest job is read into its slot already: the express lane publishes that slot (its
  // own frames' publish, xPoll) and takes the job off the main lane's list. A second job, built on it,
  // is left to the main lane (dropped at its poll: the express lane published since).
  if (sTakeover > 0 && mXMainPubMs && !mGpuJobs.empty()) {
    const int64_t away = jihadFrameLock().awaySinceMs();
    const GpuJob& gj = mGpuJobs[0];
    const XSnap& S = mXSnap;
    if (away && now - away >= sTakeover && gj.xFrames == mXFrames && !gj.vToken && gj.slot >= 0 && gj.slot < 3 &&
        mLoadWasDone && gj.lostN == mGpuLostN &&
        gj.w == S.w && gj.h == S.frameH && gj.viewRow == S.os && S.base[gj.slot] && S.keys[gj.slot] == gj.key &&
        gpuOverBaseOk(gj, nullptr) &&   // T-697: never a job posted behind another (its check is its poll's)
        mPage->ComposePeek(gj.token) == 1) {
      XJob& j = mXJob;
      j = XJob();
      j.on = true; j.token = gj.token; j.gen = mXGeomGen; j.slot = gj.slot; j.key = gj.key;
      j.x = gj.x; j.y = gj.y; j.w = gj.w; j.h = gj.h; j.os = gj.viewRow; j.zoom = gj.zoom; j.shift = gj.shift;
      j.t0 = gj.t0; j.wantMs = want.ms; j.waitMs = waitSince ? waitSince : now; j.whole = false;
      j.pixels = S.base[gj.slot] + S.hdr + (size_t)gj.win * S.w * 4; j.win = gj.win; j.kind = 0; j.cardY = gj.y + gj.viewRow;
      j.adopted = true; j.cmdDone = gj.cmdDone;
      j.contentOnly = gj.contentOnly; j.srcSlot = gj.srcSlot; j.srcY = gj.srcY;   // T-505
      mGpuJobs.erase(mGpuJobs.begin());
      ++mXAdopted;
      static uint32_t sTkN = 0;
      if (sTkN++ < 20 || (sTkN % 50) == 0)
        JIHAD_GPU_LOG("[jihad-gpu] express lane publishes main-lane frame %u for it: composed while the main thread is away (%ld ms), posted %ld ms ago\n",
                mXAdopted, (long)(now - away), (long)(now - gj.t0));
      xPoll(now);
      return true;
    }
  }
  // served: the express lane's newest frame is at the card's position, or the main lane's newest
  // frame took up the card's newest command (its position is the engine's: clamped, rounded)
  // T-527: while the main lane has a frame in flight the thread looks again in 3 ms (it slept up to a
  // second, and a frame composed in a long pump waited that long for the adoption above)
  const bool mainInFlight = sTakeover > 0 && !mGpuJobs.empty();
  if (mXLastXPubMs ? (mXPub.slot >= 0 && mXPub.cardX == want.x && mXPub.cardY == want.y && mXPub.zoom == Z)
                   : (mXPub.slot >= 0 && mXCmdPub >= want.cmdSeq)) {
    jihadXNote("the card is served");
    return mainInFlight;
  }
  if (!waitSince) { jihadXNote("the main lane served the card"); return mainInFlight; }   // the main lane published since the card's last move
  if (!mXMainPubMs) { jihadXNote("no main-lane frame of this geometry yet"); return false; }   // the main lane's first frame of this geometry and document is not out
  // the main lane's frames in flight: they serve the card while the compositor has them; once
  // composed, the express lane's frame may follow (the main lane drops them as older at its poll:
  // its thread can sit in the page's script a long while before it looks)
  for (const GpuJob& j : mGpuJobs) if (mPage->ComposePeek(j.token) == 0) { jihadXNote("a main-lane frame is being composed"); return true; }
  // T-527: no frame that draws the painted tiles at under half their size: the main thread's paint at
  // the new resolution comes first (the card scales its last frame meanwhile)
  if (xUnderHalf(Z)) {
    if (zoomBackPublish(now, Z, want)) return true;   // T-527 (R6): the frame kept at the zoom in, when it is this zoom's
    jihadXNote("a zoom out under half the painted resolution");
    return true;
  }
  if (xLeads(now)) return xStart(now, Z, want, waitSince);   // the card is moving: every frame
  static const long sGrace = getenv("JIHAD_GPU_EXPRESS_MS") ? atol(getenv("JIHAD_GPU_EXPRESS_MS")) : 45;
  if (now - waitSince < sGrace || now - mXMainPubMs < sGrace) { jihadXNote("the grace (the main lane may serve it)"); return true; }
  // only while the main thread is away in the engine (its pump, a layer paint) for a while: back
  // in its tick (or idle between ticks) it makes the frame itself, and the express lane, stepping
  // every 3 ms, would otherwise take every frame from it (its frames do the engine's half: the
  // anchor, the zoom's release)
  const int64_t away = jihadFrameLock().awaySinceMs();
  if (!away || now - away < sAway) { jihadXNote("the main thread is in its tick"); return true; }
  return xStart(now, Z, want, waitSince);
}

// aBase: the express frame in flight, composed: the compositor thread takes the jobs in order, so
// its frame is complete when this one is read (the main lane's round 130 rule), and this one reads
// the rows it changed too (round 116). Else the base is the newest composite, intact in its slot.
bool BrowserPageGoanna::xStart(int64_t now, double Z, const XWant& want, int64_t waitSince, const XJob* aBase) {
  const XSnap& S = mXSnap;
  const int w = S.w, H = S.frameH, os = S.os;
  // T-527: while the card coasts, the frame is composed where the card will be when it is shown (its
  // speed times JIHAD_GPU_EXPRESS_PREDICT_MS, 80: the express frame's usual age at the card's blit), so
  // the card does not slide an older frame past its rows (a flick on the long page showed the lower
  // third grey and the fixed header gone for ~0.4 s). The header says where the frame is. At most the
  // overscan rows, so the frame still covers the card where it is now (a drag stopped with the finger
  // down, a fling's end at the page's bottom) and counts as serving it: a card's height of lead left up
  // to 70% of the card grey for 120 ms and more (review 2026-10-25); a lead of os still covers a move of
  // 2 os before the card shows it. Not above the page's top nor past its end; 0 turns it off.
  static const long sPredictMs = getenv("JIHAD_GPU_EXPRESS_PREDICT_MS") ? atol(getenv("JIHAD_GPU_EXPRESS_PREDICT_MS")) : 80;
  int lead = 0;
  if (sPredictMs > 0 && now - want.ms < 60 && want.velY != 0.0) {
    const double l = want.velY * (double)sPredictMs;
    const double cap = (double)os;
    lead = (int)(l > cap ? cap : (l < -cap ? -cap : l));
    if (want.y + lead < 0) lead = -want.y;
    const long endY = S.contentH > 0 ? (long)((double)S.contentH * Z) - S.h : -1;   // the card's lowest top
    if (lead > 0 && endY >= 0 && want.y + lead > endY) lead = want.y < endY ? (int)(endY - want.y) : 0;
  }
  const int x = want.x, y = want.y + lead - os;   // the frame's top: the view sits os rows down it (T-505)
  const size_t need = S.hdr + (size_t)w * H * 4;
  // the base: the newest composite, intact in its slot, at this x, zoom and size (the engine's
  // diff is against it, so the shift is exact: the main lane's round 115 rule)
  const int b = aBase ? aBase->slot : mXPub.slot;
  const int baseY = aBase ? (aBase->composed ? aBase->composedY : aBase->y) : mXPub.y;
  bool base;
  if (aBase) {
    base = b >= 0 && b < 3 && aBase->x == x && aBase->zoom == Z && aBase->w == w && aBase->h == H &&
           mXPub.fixedHi >= mXPub.fixedLo && aBase->token == mXLastPostToken;
  } else {
    base = b >= 0 && b < 3 && mXPub.token && mXPub.token == mXLastPostToken && mXPub.x == x && mXPub.zoom == Z &&
           mXPub.w == w && mXPub.h == H && mXPub.fixedHi >= mXPub.fixedLo && S.base[b] && mXPub.key == S.keys[b];
  }
  // T-505: a frame without its parts; it builds only on a frame of its kind (the parts drawn over it on the CPU, what
  // lay beneath them kept), and a frame of the other kind on its own. Not a second frame on the first in flight
  // without the parts (review C1): the first's pixels are dressed on this thread while the compositor copies them
  const bool co = cpuPartsFor();
  // (2026-11-03) the second frame on the first without its parts again, behind JIHAD_GPU_EXPRESS_SECOND_PARTS=1 (or
  // <state>/express-second-parts): its dress puts back what lay beneath the first's parts AND beneath the first's
  // base's parts (cpuPartsDress, twoDeep), so the copy may catch the first's dress anywhere; both frames of one kind
  static const bool sSecondParts = [] {
    const char* e = getenv("JIHAD_GPU_EXPRESS_SECOND_PARTS");
    if (e) return strcmp(e, "0") != 0;
    const std::string sd = jihad::RuntimeStateDir();
    return !sd.empty() && access((sd + "/express-second-parts").c_str(), F_OK) == 0;
  }();
  if (base) {
    // (review F1) never on a first frame that is itself two deep: its copy may hold ITS base's base's parts, which a
    // restore two records deep would not reach (the chain would grow without bound)
    if (aBase) { if (co != aBase->contentOnly || (co && (!sSecondParts || aBase->twoDeep))) base = false; }
    else if (mSlotParts[b].kind != (co ? 1 : 0)) base = false;
  }
  const long dy = base ? (long)y - baseY : 0;
  if (base && !(dy > -H && dy < H)) base = false;
  if (aBase && !base) return false;   // the second frame only builds on the first
  // the slot: not the adapter's, not the main lane's paint's, not the base; the active key's only
  // when no other is free (the main lane's next frame goes there)
  int slot = -1;
  for (int pass = 0; pass < 2 && slot < 0; ++pass) {
    for (int t = 0; t < 3 && slot < 0; ++t) {
      if (!S.keys[t] || !S.base[t] || S.seg[t] < need) continue;
      if (mInFlight[t] && now - mPaintMs[t] < 2000) continue;
      // T-513 (review): never the buffer the card shows. The adapter keeps it until the next frame's
      // message, and an aged in-flight mark (a page still for 2 s) or the adapter returning its own
      // current buffer made it look free: a zoom's frame was composed into the buffer on screen
      if (S.keys[t] == mShownKey) continue;
      if (t == mXMainSlot || (base && t == b) || (mXJob.on && t == mXJob.slot)) continue;
      bool mainJob = false;   // T-517 (review): a main-lane frame is still composed or read into it
      for (const GpuJob& gj : mGpuJobs) if (gj.slot == t) mainJob = true;
      if (mainJob) continue;
      if (S.keys[t] == mActiveKey && (pass == 0 || mXMainWindow)) continue;
      slot = t;
    }
  }
  if (slot < 0) {   // a return frees one (the hook kicks)
    if (jihadTimelineOn()) {
      static char sWhy[160];
      snprintf(sWhy, sizeof sWhy, "no slot: in flight %d%d%d, shown %d, main %d, base %d, active %d, main jobs %zu",
               (int)mInFlight[0], (int)mInFlight[1], (int)mInFlight[2], slotForKey(mShownKey), mXMainSlot, base ? b : -1,
               slotForKey(mActiveKey), mGpuJobs.size());
      jihadXNote(sWhy);
    }
    return true;
  }
  // T-504: a frame at a new zoom goes ahead of the main lane's frames at the old one that have not
  // been composed yet: they would be dropped at their poll once this one is out, and the compositor
  // thread takes jobs in order (on Wikipedia after its load the first double tap's frame waited
  // 144 ms behind one). Not a failure of theirs; their slots' records go (one may have begun)
  if (!aBase && !mGpuJobs.empty()) {
    int superseded = 0;
    for (size_t k = 0; k < mGpuJobs.size();) {
      if (mGpuJobs[k].zoom != Z && mPage->ComposePeek(mGpuJobs[k].token) == 0) {
        gpuForget(mGpuJobs[k]);
        mGpuJobs.erase(mGpuJobs.begin() + k);
        ++superseded;
      } else {
        ++k;
      }
    }
    if (superseded) {
      gpuSlotsLost();
      mNeedsPaint = true;   // the main lane's own frame at the new zoom, later
      static uint32_t sSupN = 0;
      if (sSupN++ < 20 || (sSupN % 50) == 0)
        JIHAD_GPU_LOG("[jihad-gpu] express frame at zoom %.4f goes first: %d main-lane frame(s) at the old zoom not yet composed given up\n", Z, superseded);
    }
  }
  long lo = 0, hi = H, lo2 = 0, hi2 = 0;
  const unsigned char* src = nullptr;
  long srcY = 0;
  const size_t xStride = (size_t)w * 4;   // T-517
  // T-517: the frame in the middle of the slot's pixels (copied from the base, or read whole); or
  // the slot's own frame with its window moved by the scroll since (no 3.7 MB copy from the base:
  // the rows that entered and the slot's stale rows are read, the main lane's own-slot rule).
  // JIHAD_GPU_EXPRESS_NO_OWN=1: always the copy, as before
  static const bool sNoOwn = getenv("JIHAD_GPU_EXPRESS_NO_OWN") != nullptr;
  const long xCap = (long)((S.seg[slot] - S.hdr) / xStride);
  const bool xWinOn = windowsFor(S.keys[slot]) && xCap >= H;
  int xWin = xWinOn ? (int)((xCap - H) / 2) : 0;
  bool own = false, xMoved = false;
  long ownDy = 0;
  // (review) only when every composite is in the slots' records (no main-lane job composed and not
  // yet polled), and with no fixed or stuck layers then or in the slot's frame (the engine judges
  // those against the previous composite, not an older base)
  if (!aBase && xWinOn && !sNoOwn && mGpuJobs.empty() && mGpuSlotValid[slot] && mGpuSlotX[slot] == x && mGpuSlotZoom[slot] == Z &&
      mGpuSlotW[slot] == w && mGpuSlotH[slot] == H && mGpuFixedHi <= mGpuFixedLo && !mGpuSlotFixed[slot] &&
      mSlotParts[slot].kind == (co ? 1 : 0)) {   // T-505: its own frame of this kind
    const long d = (long)y - mGpuSlotY[slot];
    const long stale = (mGpuStaleHi[slot] - mGpuStaleLo[slot]) + (mGpuStale2Hi[slot] - mGpuStale2Lo[slot]);
    // the faster kind by measurement, when there is a copy to compare with (a base)
    bool preferOwn = true;
    if (base) {
      const bool explore = (++mXChoiceN % 16) == 0;
      if (mXOwnMs <= 0.0) preferOwn = true;
      else if (mXCopyMs <= 0.0) preferOwn = false;
      else preferOwn = mXOwnMs <= mXCopyMs + 1.0;
      if (explore) preferOwn = !preferOwn;
    }
    if (preferOwn && d > -H / 2 && d < H / 2 && stale < H / 2) {
      int nw = mGpuSlotWin[slot];
      bool ok = true;
      if (d) {
        long n = (long)mGpuSlotWin[slot] + d;
        if (n < 0 || n + H > xCap) {   // near an end: the frame back to the middle first, one copy
          const long c = (xCap - H) / 2, to = c - d;
          if (to >= 0 && to + H <= xCap) {
            mGpuSlotValid[slot] = false;   // (review) its rows move: no record of them holds until the publish
            memmove(S.base[slot] + S.hdr + (size_t)to * xStride, S.base[slot] + S.hdr + (size_t)mGpuSlotWin[slot] * xStride,
                    (size_t)H * xStride);
            n = c;
          } else {
            ok = false;
          }
        }
        nw = (int)n;
      }
      if (ok) {
        own = true; ownDy = d; xWin = nw; xMoved = d != 0;
        static const bool sFixedColsOwn = !getenv("JIHAD_GPU_NO_FIXED_COLS") && !getenv("JIHAD_GPU_READ_THREAD");
        const long bands[4][2] = { { d > 0 ? H - d : 0, d > 0 ? H : (d < 0 ? -d : 0) },
                                   { (!sFixedColsOwn && d) ? mGpuFixedLo : 0, (!sFixedColsOwn && d) ? mGpuFixedHi : 0 },
                                   { mGpuStaleLo[slot] - d, mGpuStaleHi[slot] - d },
                                   { mGpuStale2Lo[slot] - d, mGpuStale2Hi[slot] - d } };
        long iv[4][2]; int n = 0;
        for (int k = 0; k < 4; k++) {
          const long a = bands[k][0] < 0 ? 0 : bands[k][0], c = bands[k][1] > H ? H : bands[k][1];
          if (c > a) { iv[n][0] = a; iv[n][1] = c; n++; }
        }
        for (bool merged = true; merged && n > 1;) {
          merged = false;
          for (int p2 = 0; p2 < n && !merged; p2++) for (int q = p2 + 1; q < n && !merged; q++)
            if (iv[p2][0] <= iv[q][1] && iv[q][0] <= iv[p2][1]) { iv[p2][0] = std::min(iv[p2][0], iv[q][0]); iv[p2][1] = std::max(iv[p2][1], iv[q][1]); iv[q][0] = iv[n-1][0]; iv[q][1] = iv[n-1][1]; n--; merged = true; }
        }
        while (n > 2) {
          int bi = 0, bj = 1; long best = LONG_MAX;
          for (int p2 = 0; p2 < n; p2++) for (int q = p2 + 1; q < n; q++) { const long gap = std::max(iv[p2][0], iv[q][0]) - std::min(iv[p2][1], iv[q][1]); if (gap < best) { best = gap; bi = p2; bj = q; } }
          iv[bi][0] = std::min(iv[bi][0], iv[bj][0]); iv[bi][1] = std::max(iv[bi][1], iv[bj][1]); iv[bj][0] = iv[n-1][0]; iv[bj][1] = iv[n-1][1]; n--;
        }
        if (n == 2 && iv[1][0] < iv[0][0]) { std::swap(iv[0][0], iv[1][0]); std::swap(iv[0][1], iv[1][1]); }
        lo = n > 0 ? iv[0][0] : 0; hi = n > 0 ? iv[0][1] : 0; lo2 = n > 1 ? iv[1][0] : 0; hi2 = n > 1 ? iv[1][1] : 0;
        static uint32_t sOwnN = 0;
        if (sOwnN++ < 12 || (sOwnN % 100) == 0)
          JIHAD_GPU_LOG("[jihad-gpu] express frame on its slot's own frame %u: slot %d, window %d -> %d (moved %ld rows), bands %ld..%ld and %ld..%ld\n",
                  sOwnN, slot, mGpuSlotWin[slot], xWin, d, lo, hi, lo2, hi2);
      }
    }
  }
  if (base && !own) {
    src = S.base[b] + S.hdr + (size_t)(aBase ? aBase->win : mGpuSlotWin[b]) * xStride; srcY = baseY;   // T-517: its window
    lo = dy > 0 ? H - dy : 0; hi = dy > 0 ? H : (dy < 0 ? -dy : 0);   // what the shift brings in
    static const bool sFixedCols = !getenv("JIHAD_GPU_NO_FIXED_COLS") && !getenv("JIHAD_GPU_READ_THREAD");
    if (!sFixedCols && dy != 0 && mXPub.fixedHi > mXPub.fixedLo) {
      // the rows the shift moved the fixed pixels into (round 134)
      const long fLo = std::max(0L, mXPub.fixedLo - (dy > 0 ? dy : 0)), fHi = std::min((long)H, mXPub.fixedHi + (dy < 0 ? -dy : 0));
      if (fHi > fLo) {
        if (hi <= lo) { lo = fLo; hi = fHi; }
        else if (fLo <= hi && lo <= fHi) { lo = std::min(lo, fLo); hi = std::max(hi, fHi); }
        else { lo2 = fLo; hi2 = fHi; if (lo2 < lo) { std::swap(lo, lo2); std::swap(hi, hi2); } }
      }
    }
    if (aBase && aBase->composed && aBase->invHi > aBase->invLo) {
      // the rows the base's composite changed, in this frame: scrolled content dy rows up, fixed
      // content where it was; the daemon cannot tell which, so the hull of both (round 116)
      const long a = std::max(0L, std::min(aBase->invLo, aBase->invLo - dy)), c = std::min((long)H, std::max(aBase->invHi, aBase->invHi - dy));
      if (c > a) {
        if (hi <= lo) { lo = a; hi = c; }
        else if (a <= hi && lo <= c) { lo = std::min(lo, a); hi = std::max(hi, c); }
        else if (hi2 <= lo2) { lo2 = a; hi2 = c; }
        else { lo2 = std::min(lo2, a); hi2 = std::max(hi2, c); }   // the hull with the second band
        if (hi2 > lo2 && lo2 <= hi && lo <= hi2) { lo = std::min(lo, lo2); hi = std::max(hi, hi2); lo2 = hi2 = 0; }
        if (hi2 > lo2 && lo2 < lo) { std::swap(lo, lo2); std::swap(hi, hi2); }
      }
    }
  }
  unsigned char* pixels = S.base[slot] + S.hdr + (size_t)xWin * xStride;   // T-517: the frame's window
  // the main lane's view for a compositor-side scroll: the card's zoom, the overscan's offset, the
  // card's scroll in CSS px (gpuScrollTo, gpuSetView)
  const double zr = (want.zoom >= 0.05 && want.zoom <= 20.0) ? want.zoom : 1.0;
  // T-527: the predicted position; a document with no root scroll frame is moved by the view offset
  const double view[5] = { Z, mGpuRootless ? want.x / zr : 0.0, (mGpuRootless ? (want.y + lead) / zr : 0.0) - (double)os / Z,
                           want.x / zr, (want.y + lead) / zr };
  // T-516 (JIHAD_GPU_NO_ZOOM_VIEW_FIRST=1 turns it off): the first frame at a new zoom reads the card's view alone
  // (its readback ran 200+ ms on one core with the second unplugged after a pause, 1224 rows read and converted);
  // the overscan rows are filled white and the frame is no base for either lane
  static const bool sViewFirst = getenv("JIHAD_GPU_NO_ZOOM_VIEW_FIRST") == nullptr;   // shipped (the owner, 2026-10-26)
  const bool viewOnly = sViewFirst && !aBase && !base && !own && (mXPub.slot < 0 || fabs(mXPub.zoom - Z) > 1e-9) &&
                        os > 0 && os + S.h <= H;
  if (viewOnly) { lo = os; hi = os + S.h; lo2 = hi2 = 0; }
  // JIHAD_GPU_VERIFY (device rounds): the whole frame composed right BEFORE this job, on the same tree at the same view
  // (a verify composite leaves the diff baseline alone; posted after, as the main lane's, its token would bar the second
  // frame on this one: aBase->token == mXLastPostToken); compared at the poll (verifyCompare)
  static const bool sVerify = getenv("JIHAD_GPU_VERIFY") != nullptr;
  uint32_t vToken = 0; int vBuf = -1;
  if (sVerify && !viewOnly && (hi - lo < H || (own ? ownDy : (base ? dy : 0)) != 0)) {
    const size_t refBytes = (size_t)w * H * 4;
    vBuf = verifyRefAcquire(refBytes);
    if (vBuf >= 0) {
      vToken = mPage->ComposePost(sVerifyRef[vBuf].buf.data(), refBytes, H, 0, H, 0, 0, 0, nullptr, 0, false, view, 0, -1, false, true);
      if (!vToken) { verifyRefRelease(vBuf, false); vBuf = -1; }
    }
  }
  unsigned char* const pbuf = (co && !viewOnly) ? partsBufTake() : nullptr;   // T-505 (E2)
  uint32_t have[16]; const int nHave = pbuf ? partsHaveList(have, 16) : -1;   // (per part) the pictures held
  const uint32_t token = mPage->ComposePost(pixels, S.seg[slot] - S.hdr - (size_t)xWin * xStride, H, lo, hi, lo2, hi2,
                                            own ? ownDy : (base ? dy : 0), src, srcY, base && !own, view, 0, -1, xMoved,
                                            false, viewOnly, false, false, co && !viewOnly, pbuf, kPartsCap, partsHave(), have, nHave);
  partsBufLend(pbuf, token);
  if (!token) {
    if (vToken) { mPage->ComposeForget(vToken); verifyRefRelease(vBuf, true); }
    if (++mXFailures >= 3) fprintf(stderr, "[jihad-gpu] express lane off for this page: the compositor took no frame three times\n");
    return false;
  }
  mXLastPostToken = token;
  mGpuSlotValid[slot] = false;   // T-517 (review): being written; its publish records it again
  XJob& j = aBase ? mXJob2 : mXJob;
  j = XJob();
  j.on = true; j.token = token; j.gen = mXGeomGen; j.slot = slot; j.key = S.keys[slot];
  j.x = x; j.y = y; j.w = w; j.h = H; j.os = os; j.zoom = Z; j.shift = own ? ownDy : (base ? dy : 0);
  j.t0 = now; j.wantMs = want.ms; j.waitMs = waitSince; j.whole = !base && !own; j.pixels = pixels; j.win = xWin;
  j.kind = own ? 1 : (base ? 2 : 0);
  j.cardY = want.y;
  j.viewOnly = viewOnly;
  j.contentOnly = co && !viewOnly;   // T-505
  j.srcSlot = own ? slot : (base ? b : -1);
  j.srcY = own ? mGpuSlotY[slot] : (base ? baseY : 0);
  j.twoDeep = aBase != nullptr && j.contentOnly;   // the first's dress may run while the compositor copies it
  j.vToken = vToken; j.vBuf = vBuf; j.askLo = lo; j.askHi = hi; j.ask2Lo = lo2; j.ask2Hi = hi2;
  return true;
}

// T-605: a verify pair whose reference was composed on a newer layer tree than the frame (a content transaction
// came between them) compares two different pages: logged and counted, not compared
void BrowserPageGoanna::verifyNotComparable(const char* lane, int slot, int y, uint32_t frameSeq, uint32_t refSeq) {
  static unsigned sSkipped = 0;
  ++sSkipped;
  JIHAD_GPU_LOG("[jihad-gpu] verify %sslot %d (y %d): not comparable, the tree changed between the frame and its reference (transactions %u -> %u; %u such)\n",
                lane, slot, y, frameSeq, refSeq, sSkipped);
}

// JIHAD_GPU_VERIFY: the frame against its whole composite (the main lane's T-503/T-513 compare, out of its poll on
// 2026-11-03 so the express lane's frames — the second frame on the first in flight — are checked the same way)
void BrowserPageGoanna::verifyCompare(const char* lane, int slot, int y, long shift, long askLo, long askHi, long ask2Lo, long ask2Hi,
                                      const unsigned char* pixels, const unsigned char* refPx, int w, int h, int pageLo, int pageHi) {
  const size_t bytes = (size_t)w * h * 4;
  std::string runs; int nRuns = 0, bad = 0;
  for (int r = pageLo; r < pageHi; ) {   // T-505: the page's rows (the rest is filled white)
    if (memcmp(pixels + (size_t)r * w * 4, refPx + (size_t)r * w * 4, (size_t)w * 4) == 0) { ++r; continue; }
    int r0 = r;
    while (r < pageHi && memcmp(pixels + (size_t)r * w * 4, refPx + (size_t)r * w * 4, (size_t)w * 4) != 0) ++r;
    bad += r - r0;
    if (nRuns++ < 8) { char b[48]; snprintf(b, sizeof b, " %d..%d", r0, r); runs += b; }
  }
  // T-503: rows that are WRONG, not just resampled. A scroll by a fractional device pixel
  // (the card's zoom) samples the text at another phase than the shifted frame: up to
  // ~24 levels on glyph edges and single pixels at tile seams. A wrong shift, a missing
  // band or a doubled header puts many pixels far off in a row.
  std::string wrongRuns; int nWrong = 0, wrongRows = 0;
  auto rowWrong = [&](int r) {
    const unsigned char* a = pixels + (size_t)r * w * 4;
    const unsigned char* b = refPx + (size_t)r * w * 4;
    int far = 0;
    for (int x = 0; x < w && far <= 4; x++, a += 4, b += 4) {
      if (abs(a[0] - b[0]) > 64 || abs(a[1] - b[1]) > 64 || abs(a[2] - b[2]) > 64) far++;
    }
    return far > 4;
  };
  for (int r = pageLo; r < pageHi; ) {
    if (!rowWrong(r)) { ++r; continue; }
    int r0 = r;
    while (r < pageHi && rowWrong(r)) ++r;
    wrongRows += r - r0;
    if (nWrong++ < 8) { char b[48]; snprintf(b, sizeof b, " %d..%d", r0, r); wrongRuns += b; }
  }
  {
    // T-503: the first frame with many wrong rows, dumped with its whole composite
    static bool sDumpedWrong = false;
    if (wrongRows > 50 && !sDumpedWrong && getenv("JIHAD_GPU_VERIFY_DUMP_WRONG")) {
      sDumpedWrong = true;
      FILE* f1 = fopen("/tmp/vw-slot.raw", "wb"); if (f1) { fwrite(pixels, 1, bytes, f1); fclose(f1); }
      FILE* f2 = fopen("/tmp/vw-whole.raw", "wb"); if (f2) { fwrite(refPx, 1, bytes, f2); fclose(f2); }
      JIHAD_GPU_LOG("[jihad-gpu] verify: the first wrong frame dumped (/tmp/vw-slot.raw, /tmp/vw-whole.raw)\n");
    }
  }
  // Structural errors, by blocks of 16 rows: a block whose content sits better at another
  // row offset (-3..3) than at its own (misplaced: a wrong shift, a doubled header), or
  // that differs heavily at every offset (missing or stale content). A sharp page at a
  // fractional zoom resamples text by a sub-pixel phase between frames: best at offset
  // 0, a mean difference of a few levels.
  int structural = 0;
  // The blocks as runs (blocks that touch are one run), every run named up to 240 characters and " ..." after
  // them when there were more: the first form named nine blocks of sixteen rows and stopped without a word, and a
  // reader of the line could not place the rows it did not name (the review of 2026-11-24, F-001).
  std::string structRuns; int runLo = -1, runHi = -1; bool structCut = false;
  auto runOut = [&]() {
    if (runLo < 0) return;
    if (structRuns.size() < 240) { char t[32]; snprintf(t, sizeof t, " %d..%d", runLo, runHi); structRuns += t; }
    else structCut = true;
    runLo = runHi = -1;
  };
  auto blockMean = [&](int r0, int r1, int off) {
    long long sum = 0, n = 0;
    for (int r = r0; r < r1; r++) {
      const int rr = r + off;
      if (rr < 0 || rr >= h) continue;
      const unsigned char* a = pixels + (size_t)r * w * 4;
      const unsigned char* b = refPx + (size_t)rr * w * 4;
      for (int x = 0; x < w; x++, a += 4, b += 4) sum += abs(a[0] - b[0]) + abs(a[1] - b[1]) + abs(a[2] - b[2]);
      n += w * 3;
    }
    return n ? (double)sum / n : 0.0;
  };
  for (int b0 = pageLo; b0 < pageHi; b0 += 16) {
    const int b1 = std::min(pageHi, b0 + 16);
    bool any = false;
    for (int r = b0; r < b1 && !any; r++) any = rowWrong(r);
    if (!any) continue;
    const double m0 = blockMean(b0, b1, 0);
    double best = m0;
    for (int off = -3; off <= 3; off++) if (off) best = std::min(best, blockMean(b0, b1, off));
    if ((best < 0.6 * m0 && m0 > 2.0) || best > 24.0) {
      structural += b1 - b0;
      if (runHi == b0) runHi = b1; else { runOut(); runLo = b0; runHi = b1; }
    }
  }
  runOut();
  if (structCut) structRuns += " ...";
  {
    static bool sDumpedStruct = false;
    if (structural > 0 && !sDumpedStruct && getenv("JIHAD_GPU_VERIFY_DUMP_WRONG")) {
      sDumpedStruct = true;
      FILE* f1 = fopen("/tmp/vs-slot.raw", "wb"); if (f1) { fwrite(pixels, 1, bytes, f1); fclose(f1); }
      FILE* f2 = fopen("/tmp/vs-whole.raw", "wb"); if (f2) { fwrite(refPx, 1, bytes, f2); fclose(f2); }
      JIHAD_GPU_LOG("[jihad-gpu] verify: the first structurally wrong frame dumped (/tmp/vs-slot.raw, /tmp/vs-whole.raw)\n");
    }
  }
  JIHAD_GPU_LOG("[jihad-gpu] verify %sslot %d (y %d, shift %ld, bands %ld..%ld %ld..%ld): %d rows differ in %d runs:%s%s; %d rows wrong:%s%s; %d rows structurally wrong:%s\n",
          lane, slot, y, shift, askLo, askHi, ask2Lo, ask2Hi, bad, nRuns, runs.c_str(), nRuns > 8 ? " ..." : "",
          wrongRows, wrongRuns.c_str(), nWrong > 8 ? " ..." : "", structural, structRuns.c_str());
}

void BrowserPageGoanna::xVerifyDrop(XJob& j) {
  if (!j.vToken) return;
  if (mPage) mPage->ComposeForget(j.vToken);
  if (j.vBuf >= 0) verifyRefRelease(j.vBuf, true);
  j.vToken = 0; j.vBuf = -1;
}

bool BrowserPageGoanna::xPoll(int64_t now) {
  if (!mPage) { xVerifyDrop(mXJob); mXJob.on = false; return false; }
  const bool genOk = mXJob.gen == mXGeomGen && mPage->GpuPath();
  GoannaRenderPage::ComposeResult cr;
  const int r = mPage->ComposePoll(mXJob.token, genOk ? mXJob.pixels : nullptr, &cr);
  if (r == -2 || r == -3) {
    if (now - mXJob.t0 > 3000) {
      xForget(mXJob2); xForget(mXJob);   // the second builds on the first
      if (++mXFailures >= 3) fprintf(stderr, "[jihad-gpu] express lane off for this page: three frames not composed in 3 s\n");
      return false;
    }
    if (r == -3 && !mXJob.composed) {
      mXJob.composedMs = now;
      mXJob.composed = true; mXJob.invLo = cr.invLo; mXJob.invHi = cr.invHi;
      mXJob.composedY = cr.frameYValid ? (int)cr.frameY : mXJob.y;
    }
    return true;
  }
  // T-505 (E2): done or failed, its parts buffer back to the pool once this poll is through with it
  struct PartsBack { BrowserPageGoanna* p; uint32_t t; ~PartsBack() { p->partsBufReturn(t); } } partsBack{this, mXJob.token};
  if (!genOk || r < 0) {
    // the buffers or the geometry changed under it, or it failed: dropped, and the one built on it
    pubDirtyAll();   // T-527
    const bool adopted = mXJob.adopted;
    xVerifyDrop(mXJob);
    mXJob = XJob(); xForget(mXJob2);
    gpuSlotsLost();   // T-517: its change is in no slot's record
    // T-527 (review): an adopted main-lane job's failure is the main lane's (its count of three gives the
    // GPU path up at its next failure, on the main thread)
    if (adopted) { if (genOk) ++mGpuRefusals; }
    else if (genOk && ++mXFailures >= 3) fprintf(stderr, "[jihad-gpu] express lane off for this page: three frames failed\n");
    return true;
  }
  if (mXJob.adopted) mGpuRefusals = 0; else mXFailures = 0;
  const int s = mXJob.slot, H = mXJob.h, w = mXJob.w;
  unsigned char* pixels = mXJob.pixels;
  if (!mXJob.contentOnly) cr.holdKnown = false;   // T-505: the hold set is a frame without its parts' only
  const int frameY = cr.frameYValid ? (int)cr.frameY : mXJob.y;   // round 115: where the engine composed it
  if (mXJob.adopted && !mGpuJobs.empty() && mGpuJobs[0].overBase && mGpuJobs[0].overBase == mXJob.token) {
    // T-697: a main-lane job adopted with one posted behind it (JIHAD_GPU_OVERLAP): its change for that one's check, as
    // the main lane's poll hands it over
    GpuJob& q = mGpuJobs[0];
    q.overSeen = true;
    q.overOk = frameY == q.overY && mXJob.x == q.x && mXJob.zoom == q.zoom && H == q.h;
    q.overNeedLo = cr.invLo; q.overNeedHi = cr.invHi;
  }
  if (mXJob.shift) mPage->CleanRows(pixels, 0, H);   // the shifted rows: the compositor thread's writes
  // the frame's rows outside the page white, as the main lane does (T-505)
  const long pageEnd = mXSnap.contentH > 0 ? (long)((double)mXSnap.contentH * mXJob.zoom) - frameY : (long)H;
  const long above = std::min((long)H, std::max(0L, -(long)frameY));
  if (above > 0) memset(pixels, 0xff, (size_t)above * w * 4);
  if (pageEnd < H && pageEnd >= 0) memset(pixels + (size_t)pageEnd * w * 4, 0xff, (size_t)(H - pageEnd) * w * 4);
  if (mXJob.viewOnly) {
    // T-516: only the card's view was read: the overscan rows (an older frame's) white, the frame whole to the card
    const long vlo = mXJob.os, vhi = std::min((long)H, (long)mXJob.os + mXSnap.h);
    if (vlo > 0) memset(pixels, 0xff, (size_t)vlo * w * 4);
    if (vhi < H) memset(pixels + (size_t)vhi * w * 4, 0xff, (size_t)(H - vhi) * w * 4);
    pubDirtyAll();
  }
  // T-505: a frame without its parts: drawn over it on the CPU from the picture of its own signature, or not shown
  if (mXJob.contentOnly) {
    const int outcome = cpuPartsDress(s, pixels, cr, H, w, mXJob.srcSlot, mXJob.srcY, mXJob.y, partsBufOf(mXJob.token), mXJob.twoDeep);
    if (outcome != kPartsDressed) {
      cpuPartsRefused(outcome, cr.nStuck);
      xVerifyDrop(mXJob);
      mXJob = XJob(); xForget(mXJob2);
      gpuSlotsLost();   // every slot's kind unknown (this one's pixels are half made)
      return true;
    }
    pubDirtyAll();   // the parts and what lay beneath them changed on the CPU
  } else {
    mSlotParts[s].kind = 0;
  }
  if (mXJob.vToken) {   // JIHAD_GPU_VERIFY: the frame as published against its whole composite
    unsigned char* ref = sVerifyRef[mXJob.vBuf].buf.data();
    GoannaRenderPage::ComposeResult vr;
    int r2 = -1;
    const int64_t t0 = jihadNowMs();
    while ((r2 = mPage->ComposePoll(mXJob.vToken, ref, &vr)) <= -2 && jihadNowMs() - t0 < 800) usleep(1000);
    if (r2 >= 0 && cr.treeSeqKnown && vr.treeSeqKnown && cr.treeSeq != vr.treeSeq) {
      verifyNotComparable("express ", s, mXJob.y, cr.treeSeq, vr.treeSeq);
    } else if (r2 >= 0) {
      const int pageLo = (int)above, pageHi = (int)std::max(above, std::min((long)H, pageEnd));
      verifyCompare(mXJob.twoDeep ? "express (two deep) " : "express ", s, mXJob.y, mXJob.shift, mXJob.askLo, mXJob.askHi, mXJob.ask2Lo, mXJob.ask2Hi,
                    pixels, ref, w, H, pageLo, pageHi);
    } else {
      JIHAD_GPU_LOG("[jihad-gpu] verify: the express reference did not finish (%d)\n", r2);
      if (r2 <= -2) mPage->ComposeForget(mXJob.vToken);
    }
    verifyRefRelease(mXJob.vBuf, r2 <= -2);
    mXJob.vToken = 0; mXJob.vBuf = -1;
  }
  BrowserOffscreenInfo* oi = (BrowserOffscreenInfo*)mXSnap.base[s];   // T-517: the segment's start, not the window's
  oi->bufferWidth = w; oi->bufferHeight = H;
  oi->contentZoom = mXJob.zoom;
  oi->renderedX = mXJob.x; oi->renderedY = frameY;
  oi->renderedWidth = w; oi->renderedHeight = H;
  {
    // T-517: the frame's window; T-527: what changed since the frame before (main-lane jobs posted
    // before this one and not yet polled: not known)
    pubDirtyAdd(cr.invLo, cr.invHi, cr.invX0, cr.invX1, cr.invXKnown, mXJob.x, frameY, w, H, mXJob.zoom);
    bool earlier = false;
    for (const GpuJob& gj : mGpuJobs) if ((int32_t)(gj.token - mXJob.token) < 0) earlier = true;
    long dirty[4];
    const bool partial = pubDirtyTake(mXJob.x, frameY, w, H, mXJob.zoom, mXSnap.contentH, false, earlier, dirty);
    publishWindow(mXJob.key, mXJob.win, partial ? dirty : nullptr, &cr, mXJob.os, mXJob.contentOnly ? s : -1);   // T-568: its dress's beneath
  }
  if (mXJob.kind) {
    // T-517: the frame's time, into its kind's running average
    double& avg = mXJob.kind == 1 ? mXOwnMs : mXCopyMs;
    const double ms = (double)(now - mXJob.t0);
    avg = avg <= 0.0 ? ms : avg * 0.8 + ms * 0.2;
    static uint32_t sAvgN = 0;
    if ((sAvgN++ % 50) == 0)
      JIHAD_GPU_LOG("[jihad-gpu] express frame times: on the slot's own frame %.1f ms, copied from the base %.1f ms\n", mXOwnMs, mXCopyMs);
  }
  if (!jihadNoPublish()) {
    mSink.msgPainted(mXJob.key); noteShown(mXJob.key);
    mInFlight[s] = true; mPaintMs[s] = now;
  }
  jihadTimelinePublish("express", mXJob.t0, frameY, mXJob.zoom);
  if (jihadTimelineOn()) {
    // T-515 device rounds: the clocks the frame was made at
    char f0[16] = "?", f1[16] = "?";
    // cpu0's alone: cpu1's cpufreq files read while it goes off line deadlock this kernel (2026-11-29; see the clock hold)
    strcpy(f1, "not read");
    for (int c = 0; c < 1; ++c) {
      char p[80]; snprintf(p, sizeof p, "/sys/devices/system/cpu/cpu%d/cpufreq/scaling_cur_freq", c);
      FILE* f = fopen(p, "r");
      if (f) { char* d = c ? f1 : f0; if (!fgets(d, 16, f)) strcpy(d, "?"); d[strcspn(d, "\n")] = 0; fclose(f); }
      else strcpy(c ? f1 : f0, "off");
    }
    fprintf(stderr, "[jihad-tl] t=%lld express frame clocks: cpu0 %s kHz, cpu1 %s kHz\n", (long long)now, f0, f1);
  }
  if (!mXMainWindow && mActiveKey == mXJob.key) mActiveKey = keyAfter(mXJob.key);
  // T-527 (review): an adopted job's next publish is the main lane's next job's slot, as the main lane
  // sets it (keyAfter put a second job in another slot "moved under the jobs" and drained them)
  if (mXJob.adopted && !mXMainWindow && !mGpuJobs.empty()) mActiveKey = mGpuJobs[0].key;
  // the main lane's records: this slot is the newest frame; T-517: the other slots keep theirs,
  // this composite's change added to their stale rows (they used to be dropped, and every slot
  // after an express frame was read whole or copied from the newest)
  gpuStaleAdd(s, cr.invLo, cr.invHi, cr, frameY, mXJob.x, mXJob.zoom, w, H);
  mGpuSlotValid[s] = true;
  mGpuSlotX[s] = mXJob.x; mGpuSlotY[s] = frameY; mGpuSlotZoom[s] = mXJob.zoom; mGpuSlotW[s] = w; mGpuSlotH[s] = H;
  mGpuStaleLo[s] = mGpuStaleHi[s] = mGpuStale2Lo[s] = mGpuStale2Hi[s] = 0;
  mGpuStaleX0[s] = mGpuStaleX1[s] = 0;
  mGpuSlotWin[s] = mXJob.win;   // T-517
  mGpuSlotFixed[s] = cr.fixedHi > cr.fixedLo;   // (review)
  mGpuLatestSlot = s; mGpuLatestKey = mXJob.key;
  mGpuFixedLo = cr.fixedLo; mGpuFixedHi = cr.fixedHi;
  mBufFull[s].valid = false;
  mGpuJobX = mXJob.x; mGpuJobY = frameY; mGpuJobZoom = mXJob.zoom; mGpuJobViewRow = mXJob.os;
  if (mGpuCriticalPaintMs && mXJob.t0 >= mGpuCriticalPaintMs) mGpuCriticalDone = true;   // T-527: the zoom's first paint is out
  mPaintedX = mXJob.x; mPaintedW = w; mPaintedLo = frameY; mPaintedHi = (long)frameY + H; mPaintedZoom = mXJob.zoom;
  mLastPaintDoneMs = now; gJihadPaintDone++; JihadRecordFrameGap(now);
  mXPub.token = mXJob.token; mXPub.slot = s; mXPub.key = mXJob.key; mXPub.x = mXJob.x; mXPub.y = frameY;
  mXPub.w = w; mXPub.h = H; mXPub.zoom = mXJob.zoom; mXPub.fixedLo = cr.fixedLo; mXPub.fixedHi = cr.fixedHi;
  mXPub.cardX = mXJob.x; mXPub.cardY = mXJob.cardY; mXPub.ms = now;
  if (mXJob.viewOnly) {
    // T-516: not a whole frame of the tree: no lane builds on it (the next one reads whole); served all the same
    mGpuSlotValid[s] = false;
    if (mGpuLatestSlot == s) mGpuLatestSlot = -1;
    mXPub.token = 0;   // no base (its token is what the base test needs); its slot stays for the served test
  }
  mNeedsPaint = true;   // the main lane's next frame: its engine half (the anchor, the zoom's release) and the newest move
  if (mXJob.adopted) {
    // T-527 (review): a main-lane frame: the main lane's bookkeeping, as its poll would have done it (the
    // express lane's would hold the main lane's next frame up to 300 ms for a zoom it is newer than, and
    // drop the main lane's second job, built on this one)
    mXMainPubMs = now; mXLastXPubMs = 0; mXCmdPub = mXJob.cmdDone; mXAdoptedZoom = mXJob.zoom;
    std::lock_guard<std::mutex> l(jihadWantLock());
    if (!mXWant.seq || mXCmdPub >= mXWant.cmdSeq) mXWaitSinceMs = 0;
  } else {
    ++mXFrames;
    mXLastZoom = mXJob.zoom;
    mXLastXPubMs = now;
  }
  static const char* sZoomDump = getenv("JIHAD_GPU_ZOOM_DUMP");
  if (sZoomDump) {
    // T-504 device rounds: the express lane's frames at a new zoom in the 3 s after it, as the
    // adapter reads them, to <path>.x<n> (n: the zoom's number as the reader thread counted it)
    int64_t zMs; int zN; double zWant;
    { std::lock_guard<std::mutex> l(jihadWantLock()); zMs = mXZoomWantMs; zN = mXZoomDumpN; zWant = mXWant.zoom; }
    const double zEff = (zWant >= 0.99 && zWant <= 1.01) ? 1.0 : zWant;
    if (zN >= 1 && zN <= (strcmp(sZoomDump, "log") ? 6 : 60) && now - zMs < 3000 && fabs(mXJob.zoom - zEff) < 1e-6) {
      char path[512];
      snprintf(path, sizeof path, "%s.x%d", sZoomDump, zN);
      jihadZoomDumpSeq(path, sizeof path, 'x', zN);   // T-527: JIHAD_GPU_ZOOM_DUMP_SEQ=1
      const bool logOnly = strcmp(sZoomDump, "log") == 0;   // the timeline only
      FILE* f = logOnly ? nullptr : fopen(path, "wb");
      if (f) { fwrite(pixels, 1, (size_t)w * H * 4, f); fclose(f); }
      if (f || logOnly) {
               JIHAD_GPU_LOG("[jihad-gpu] zoom frame written (express): %s (%dx%d at zoom %.4f, %ld ms after the zoom, x %d y %d)\n",
                       path, w, H, mXJob.zoom, (long)(now - zMs), mXJob.x, frameY); }
    }
  }
  if (mXFrames <= 30 || (mXFrames % 50) == 0)
    JIHAD_GPU_LOG("[jihad-gpu] express frame %u: slot %d %s (shift %ld, read %ld..%ld), zoom %.4f y %d, %ld ms after the card's"
                    " move, %ld ms after the card began to wait, composed and read in %ld ms, the main lane quiet %ld ms\n",
            mXFrames, s, mXJob.whole ? "whole" : "from the newest", mXJob.shift, cr.readLo, cr.readHi, mXJob.zoom, frameY,
            (long)(now - mXJob.wantMs), (long)(now - mXJob.waitMs), (long)(now - mXJob.t0),
            mXMainPubMs ? (long)(now - mXMainPubMs) : -1L);
  if (gJihadInputMarkMs && cr.invHi > cr.invLo) {
    JIHAD_GPU_LOG("[jihad-gpu] input latency: the first changed frame (rows %ld..%ld, express) out %ld ms after the input\n",
            cr.invLo, cr.invHi, (long)(now - gJihadInputMarkMs));
    gJihadInputMarkMs = 0;
  }
  mXJob = mXJob2;   // the second frame, if any, is the oldest now
  mXJob2 = XJob();
  return true;
}

bool BrowserPageGoanna::isBusy() const {
  if (!mPage) return false;
  // Engine media is playing somewhere in this process: its main-thread events (timeupdate,
  // buffering, the state machine's hops through the main thread) ride the pump.
  if (jihad_pulse_active_streams && jihad_pulse_active_streams() > 0) return true;
  // A backgrounded card paints nothing (maybePaint returns early), and mNeedsPaint can stay set
  // for as long as it is frozen — which must not hold the fast tick for a card nobody can see.
  if (mFrozen || mDisplayOff) return false;
  if (mNeedsPaint || mDirtyPending || mGeometryDirty || mBlankRetryAtMs) return true;
  // T-502: the compositor asked for a composite that has not been pulled yet (a layer update,
  // an animation): the fast tick, or an animated page pulls once a second.
  if (mPage->GpuPath() && mPage->CompositorSeq() != mGpuSeq) return true;
  if (!mGpuJobs.empty()) return true;   // T-502: frames in flight; the next tick polls them
  // Maintenance frames (maybePaint). A sweep that is only waiting out its pause does not
  // need the fast tick; any tick after the pause finds it.
  if (mGrowOwed || (mSweepLeft > 0 && mLoadWasDone && jihadNowMs() >= mSweepNotBeforeMs)) return true;
  if (mLoadStartMs != 0 && !mLoadWasDone) return true;            // a load is running
  if (mBlurOwed || !mPendingMouse.empty() || !mPendingEditActions.empty() || !mPendingPageCmds.empty() || !mPendingInserts.empty()) return true;
  if (!mEmittedFlashRects.empty()) return true;                   // plugin: the pull needs the grid
  const int64_t now = jihadNowMs();
  // Stay fast for a moment after the last paint or scroll: animation and panning arrive as a
  // stream of small events, and dropping to the quiet period between two of them would put
  // every other frame up to a quiet period late. 200 ms spans the gap between frames of
  // anything animating at 5 fps or more; a page that changes once a second is allowed to go
  // quiet in between.
  return (now - mLastPaintDoneMs) < 200 || (now - mLastScrollMs) < 200;
}

void BrowserPageGoanna::requestNextPluginFrame() {
  if (!mPage) return;
  if (!jihadPluginPullEnabled()) return;
  const int period = jihadPluginFramePeriodMs();
  if (period <= 0) return;            // JIHAD_PLUGIN_FRAME_MS=0 disables the pull with the pacer

  // DELIBERATELY NOT GATED ON mEmittedFlashRects. That map is the plugin-present signal used by
  // the publish policy, but it is refreshed only every 500 ms and — the reason this matters — it
  // is exactly what goes EMPTY when the plugin wedges: syncPluginRects logs "flashRect remove
  // id=N (gone)" and erases it. Gating here would stop asking at the one moment the plugin most
  // needs re-driving, turning a recoverable wedge into a permanent one. The engine-side call is
  // already the cheapest possible no-op with no plugin (a null weak symbol, or an empty list),
  // so paying it per grid slot on every page costs less than the gate would.
  const int tick = jihadPluginTickPeriodMs();       // the period the tick runs at with a plugin
  int ticksPerFrame = (period + tick / 2) / tick;   // whole ticks, nearest
  if (ticksPerFrame < 1) ticksPerFrame = 1;

  // Count EVERY tick, before any early return. Counting only the ticks that got as far as the
  // grid check would stall the counter for as long as a request is outstanding, and the request
  // period would then be (round trip + grid) instead of the grid — drifting with draw time,
  // which is the defect this replaces rather than a fix for it.
  ++mPluginReqTicks;

  const uint32_t seq = mPage->PluginFrameSeq();
  const int64_t now = jihadNowMs();
  if (seq != mLastRequestedSeq) {
    mPluginReqOutstanding = false;    // the frame we asked for arrived
    mLastRequestedSeq = seq;
    mPluginLastFrameMs = now;         // ...or the plugin drew on its own: it needs no asking
  }
  if (mPluginReqTicks < ticksPerFrame) return;
  if (now - mPluginLastFrameMs < jihadPluginQuietMs()) { mPluginReqTicks = 0; return; }

  if (mPluginReqOutstanding && (now - mPluginReqMs) < kJihadPluginReqTimeoutMs) {
    // The plugin still owes us a frame, so it is drawing slower than the grid. SKIP this slot
    // and stay on the grid (reset the counter) rather than firing the instant the frame lands:
    // sending off-grid is how an evenly-produced stream becomes unevenly delivered, and a plugin
    // that cannot hold 1/period should fall to a clean 1/2period, not to a drifting rate.
    mPluginReqTicks = 0;
    return;
  }
  mPluginReqTicks = 0;

  if (mPage->RequestPluginFrame() > 0) {
    mPluginReqOutstanding = true;
    mPluginReqMs = now;
  }
}

// T-576: THE PLUGIN LANE. A plugin frame on the GPU path was copied into a texture client, uploaded,
// composed with the page and read back: Bloxorz, 550x300, 39 ms of the daemon's CPU for each, on a
// device with no CPU left, for pixels that are the plugin's own. When the plugin is the only damage,
// at zoom 1, and nothing lies over it (the engine's proof, asked once at the start), its frame goes
// straight into the slot: no paint, no compositor. Every slot takes the newest whole frame at its first
// turn; after that they differ only in the plugin's rect, which is what the frame's dirty rect tells
// the card. Anything else that changes closes the lane, and the normal path's first frame into each
// slot reads it whole, because the slots' records were dropped when the lane opened.
// $JIHAD_PLUGIN_LANE=0 keeps it shut, for A/B runs.
// T-584 (2026-12-02): a published lane frame's signature, a 16 x 16 sample of the movie's rect in the card's buffer, with
// JIHAD_FRAME_GAP_MS's stamp: legs.py takes the first publish whose picture changed after a pen down as the reaction's
// (the next publish need not be it: Codex's read of 2026-12-02)
static uint32_t jihadLaneSig(const unsigned char* rows, size_t stride, int cw, int ch) {
  uint32_t h = 2166136261u;
  if (cw <= 0 || ch <= 0) return 0;
  for (int j = 0; j < 16; j++) {
    const uint32_t* r = (const uint32_t*)(rows + (size_t)(j * ch / 16) * stride);
    for (int i = 0; i < 16; i++) h = (h ^ r[i * cw / 16]) * 16777619u;
  }
  return h;
}

void BrowserPageGoanna::pluginLaneClose(const char* why) {
  fprintf(stderr, "[jihad-bs] plugin lane closed after %ld frames: %s (damage %d,%d %dx%d valid %d) at %lld\n", mLane.frames, why, mDamageX, mDamageY, mDamageW, mDamageH, (int)mDamageValid, (long long)jihadNowMs());
  if (mLane.keptInside) fprintf(stderr, "[jihad-bs] plugin lane: kept open %u times for a composite a paint of the plugin's own rect explained\n", mLane.keptInside);
  mLane.keptInside = 0; mLane.lookUntil = 0;
  mLane.on = false;
  mLane.byBeat = false;   // the beat's own close says so after this
  gJihadLanesOpen--;
  mLane.lastNo = why;
  // How soon the lane may open again. It was half a second whatever shut it, and on a page that changes four times a
  // second beside a video the lane was then shut more than it was open: half the video's frames went the compositor's
  // way, which holds the player at two frames in flight (T-578, docs/rounds/t578-lane-2026-11-22: H.264 at 360 rows
  // dropped 44 to 56 frames of 480 on such a page and 0 to 5 on a still one). After a change of the page's the lane
  // now waits only for the one frame of the normal path that shows it, as after its own beat, when it had lasted;
  // while each lane is shut again as soon as it opens (an animation beside the movie) the wait doubles, back up to
  // the half second. "Lasted" is counted from the end of the tenth of a second in which a lane cannot be shut for a
  // composite (the review of 2026-11-22: counted from its opening, a page changing every 100 to 150 ms never reached
  // the half second). Damage of the widget's outside the plugin is a change of the page's like the other three.
  // JIHAD_PLUGIN_LANE_RETRY_MS: a fixed wait, for a measurement.
  static const int64_t sRetryMs = getenv("JIHAD_PLUGIN_LANE_RETRY_MS") ? atol(getenv("JIHAD_PLUGIN_LANE_RETRY_MS")) : -1;
  const int64_t now = jihadNowMs();
  const bool changed = !strncmp(why, "the page changed", 16) || !strcmp(why, "damage outside the plugin");
  int64_t gap = 500;
  if (sRetryMs >= 0) gap = sRetryMs;
  else if (changed)
    gap = now - mLane.openMs >= 250 ? 0 : std::min<int64_t>(500, std::max<int64_t>(60, mLane.retryGapMs * 2));
  // The lane that opens after this one is looked at again soon (its beat, below): a second change that follows the
  // first inside that lane's blind tenth of a second would stay off the card for the whole beat otherwise, and a
  // change of the page's is seldom alone (a transition's last frames, two updates in a row). The old half second
  // kept the blind time away from the change; a fixed wait is that old behaviour and needs no look.
  mLane.afterChange = changed && sRetryMs < 0;
  if (strcmp(why, "the time is up")) mLane.retryGapMs = gap;   // the beat's own close is no reading of how long a lane lasts
  mLane.retryMs = now + gap;
  if (mPage) mPage->PluginLaneSet(0, mLane.lastRows, mLane.lastStride);
  mLane.lastRows = nullptr;
  pubDirtyAll();
}

// T-584: how long a composite asked is looked into for the paint that explains it (the engine's fallback timer tells
// of a paint some 100 ms after it), and how often the component is asked meanwhile
static const int64_t kLaneLookMs = 200;
static const int64_t kLaneLateLookMs = 3000;   // after the blind time (1000 until 2026-12-06: with the beat at two to ten minutes a paint told later than the look stays off the card that long; the review of probe80's change, F-6)
static const int64_t kLaneAskMs = 40;

bool BrowserPageGoanna::pluginLaneFrame(unsigned char* buf, size_t segSize, size_t hdr, int w, int h, double Zeff) {
  static const bool sOff = getenv("JIHAD_PLUGIN_LANE") && atoi(getenv("JIHAD_PLUGIN_LANE")) == 0;
  static const int64_t sBeatMs = getenv("JIHAD_PLUGIN_LANE_BEAT_MS") ? atol(getenv("JIHAD_PLUGIN_LANE_BEAT_MS")) : 5000;
  mLane.drain = false;
  // A measurement's switch (T-576, 2026-11-22): the player's frames as the daemon has them, every so many ms on the
  // kernel's own clock (/proc/uptime's), so a round can count them over any stretch it timed: taken from the player,
  // carried by the lane, and every publish to the card (the lane's frames among them).
  // "plugin count: <ms> <taken> <lane> <published> <lost held> <lost late> <put off>": the player's frames that no
  // lane frame carried (the taken count went on by more than one between two carried), with a paint put off for a
  // buffer the card still held in between (the card's hold) and without one (this thread came late); and those
  // put-off paints themselves.
  static const int64_t sCountMs = getenv("JIHAD_PLUGIN_COUNT_MS") ? atol(getenv("JIHAD_PLUGIN_COUNT_MS")) : 0;
  if (sCountMs > 0) {
    struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
    const int64_t up = (int64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
    if (up - mLane.countMs >= sCountMs) {
      mLane.countMs = up;
      fprintf(stderr, "[jihad-bs] plugin count: %lld %u %llu %u %llu %llu %llu\n", (long long)up, mPage->PluginFrameSeq(),
              (unsigned long long)mLane.framesAll, mPubSeq, (unsigned long long)mLane.skipDefer,
              (unsigned long long)mLane.skipLate, (unsigned long long)mLane.deferAll);
    }
  }
  if (sOff || !mPage->GpuPath() || mEmittedFlashRects.empty()) {
    if (mLane.on) pluginLaneClose("no plugin");
    mPage->PaintWatchOff();   // the engine's paints are not listened for on a page with no movie (the review, F-6)
    return false;
  }
  const int64_t now = jihadNowMs();
  const char* no = nullptr;
  int fw = 0, fh = 0, ex = 0, ey = 0;
  const FlashRect r = mEmittedFlashRects.begin()->second;
  if (Zeff != 1.0) no = "zoomed";
  else if (mFrozen || !mThumbPath.empty()) no = "frozen or thumbnail";
  else if (mEmittedFlashRects.size() != 1) no = "several plugins";
  else if (xLeads(now)) no = "the card is moving";
  else if (mPage->PopupsOpen()) no = "a popup is open";
  else if (mDamageForceFull) no = "a whole frame is owed";
  else if (!mPage->GetScrollXY(&ex, &ey, /*flushLayout*/false)) no = "no scroll";
  // No damage at all is a frame asked for by the compositor's own count: every composite moves it,
  // so the normal path asks again after each of its frames. It is not a change on the card
  else if (mDamageValid && (mDamageX < r.l - ex || mDamageY < r.t - ey ||
           mDamageX + mDamageW > r.r - ex || mDamageY + mDamageH > r.b - ey)) no = "damage outside the plugin";
  else if (!mPage->PluginLaneInfo(&fw, &fh)) no = "no opaque frame";
  else if (fw != r.r - r.l || fh != r.b - r.t) no = "the frame is not 1:1";
  // The last test, so the normal path's frames drain only when the lane could open: under a steady
  // stream of plugin frames they never run out by themselves (gpuJobStartNext)
  if (!no && (!mGpuJobs.empty() || mXJob.on || mXJob2.on)) {
    no = "frames in flight";
    mLane.drain = !mLane.on && now >= mLane.retryMs;
    if (mLane.drain) {
      if (mLane.on) pluginLaneClose(no);
      return false;
    }
  }
  if (mLane.on && !no) {
    // The plugin marks nothing damaged while the lane is open, so any damage is the page's. What the
    // plugin marked just before is still on its way for a refresh or two: inside its rect for that long
    // it passes, and the proof is asked again when the time is up, which sees anything that came then.
    // On the GPU path the page paints its layers by itself at the engine's refresh, and what the daemon
    // sees of that is the compositor's count of requests, not the widget's mark. The plugin's frames move
    // that count too, but not while it marks nothing.
    // which of the three said so is in the log: they have different causes (T-576, 2026-11-21: a drag on the movie shut
    // the lane every time, and its frames went the compositor's way for the half second after)
    const uint32_t seqNow = mPage->CompositorSeq();
    const bool rects = mPage->PaintRectsOn();
    if (mLane.proofDue == 0 && mDamageValid) no = "the page changed (damage)";
    else if (mLane.proofDue == 0 && mLane.pageDirty) no = "the page changed (marked)";
    else if (mLane.proofDue == 0 && seqNow != mLane.seq) {
      // T-584, with the engine's paint rects (GoannaRenderPage::PaintedOutside): a composite asked is a change of the
      // page's unless a paint the engine tells of explains it, inside the plugin's own rect alone with nothing over
      // the plugin. The engine tells of a paint by its fallback timer, some 100 ms after it, while this daemon pulls
      // no composite: so the request is looked into for LANE_LOOK_MS, and one that nothing painted explains by then (a
      // video's frame, an animation the compositor runs) shuts the lane (the review of 2026-12-01, F-1).
      if (rects) {
        mLane.seq = seqNow;
        mLane.explained = false;
        mLane.lookUntil = now + kLaneLookMs;
        if (mLane.lookNext < now) mLane.lookNext = now;
      } else no = "the page changed (a composite asked)";
    }
    else if (mLane.proofDue != 0 && now >= mLane.proofDue) {
      mLane.proofDue = 0;
      mLane.pageDirty = false;
      mLane.seq = seqNow;
      int px, py, pw, ph;
      if (mPage->PluginLaneProof(&px, &py, &pw, &ph) != 1) no = "something lies over the plugin";
      // what was painted in the blind time, and told a little after it, is asked in a look (F-2). A second of it, not
      // the 200 ms a composite's look takes: the engine tells of a paint by its 100 ms timer, on a device with no
      // core free some hundreds of ms late, and with the beat at 30 s (the rects on) a paint told after the look
      // would stay off the card until the beat (the review of 2026-12-01, the second one, finding 1)
      else if (rects) { mLane.explained = true; mLane.lookUntil = now + kLaneLateLookMs; mLane.lookNext = now; }
    }
    // the look: at most every LANE_ASK_MS (F-7)
    if (!no && mLane.proofDue == 0 && mLane.lookUntil && now >= mLane.lookNext) {
      const int p = mPage->PaintedOutside(r.l - ex, r.t - ey, r.r - ex, r.b - ey, true);
      mLane.lookNext = now + kLaneAskMs;
      int px, py, pw, ph;
      if (p == 2) no = "the page changed (painted outside the plugin)";
      else if (p == 1) {
        if (mPage->PluginLaneProof(&px, &py, &pw, &ph) != 1) no = "something lies over the plugin";
        else if (!mLane.explained) { mLane.explained = true; mLane.keptInside++; }
      }
      if (!no && now >= mLane.lookUntil) {
        if (!mLane.explained) no = "the page changed (a composite nothing painted explains)";
        mLane.lookUntil = 0;
      }
    }
    // What came in that first time is taken for the plugin's own, and a change of the page's among it
    // would stay off the card for as long as nothing else changed. So the lane does not stay open long:
    // the normal path's frame, with all the page has, every few seconds
    if (!no && now - mLane.openMs >= (mLane.beatMs > 0 ? mLane.beatMs : sBeatMs)) no = "the time is up";
  }
  if (mLane.on && !no) {
    if (w != mLane.w || h != mLane.h) no = "resized";
    else if (mAdapterScrollX != mLane.adapterX || mAdapterScrollY != mLane.adapterY) no = "scrolled";
    else if (r.l != mLane.rect.l || r.t != mLane.rect.t || r.r != mLane.rect.r || r.b != mLane.rect.b) no = "the plugin moved";
    else if (mPubSeq != mLane.pubSeq) no = "another lane published";
  }
  if (no) {
    if (mLane.on) {
      pluginLaneClose(no);
      mLane.byBeat = !strcmp(no, "the time is up");
      if (mLane.byBeat) { mLane.retryMs = now; mLane.beatCloseMs = now; }   // one frame of the normal path, and back
    } else if (no != mLane.lastNo) {
      fprintf(stderr, "[jihad-bs] plugin lane: not open: %s (damage %d,%d %dx%d valid %d)\n", no, mDamageX, mDamageY, mDamageW, mDamageH, (int)mDamageValid);
      mLane.lastNo = no;
    }
    return false;
  }
  const int slot = slotForKey(mActiveKey);
  if (slot < 0) return false;
  if (!mLane.on) {
    if (now < mLane.retryMs) return false;
    mLane.retryMs = now + std::max<int64_t>(120, mLane.retryGapMs);   // an attempt that does not open: not at every frame
    const int L = mGpuLatestSlot;
    if (L < 0 || L == slot || !mGpuSlotValid[L] || !mShmBuf[L] || mGpuSlotZoom[L] != 1.0 || mGpuSlotW[L] != w ||
        mAdapterScrollX != mGpuSlotX[L] || mAdapterScrollY - mGpuSlotY[L] != mGpuViewRow) {
      if (mLane.lastNo != "base") {
        fprintf(stderr, "[jihad-bs] plugin lane: not open: no base frame (latest %d slot %d, adapter %d,%d frame %d,%d view row %d)\n",
                L, slot, mAdapterScrollX, mAdapterScrollY, L >= 0 ? mGpuSlotX[L] : -1, L >= 0 ? mGpuSlotY[L] : -1, mGpuViewRow);
        mLane.lastNo = "base";
      }
      return false;
    }
    // The compositor's count moves with every plugin frame, so it says nothing here. An animation
    // says so at the composite before this: the lane stays shut, its frames are the compositor's.
    // One that starts while the lane is open starts with a paint of the page, which is damage.
    int px = 0, py = 0, pw = 0, ph = 0;
    const int proof = mPage->CompositorAnimating() ? -4 : mPage->PluginLaneProof(&px, &py, &pw, &ph);
    if (proof != 1) {
      // an animation beside the movie says no at every attempt: twice a second as before, whatever the wait after a close is
      mLane.retryMs = now + 500;
      fprintf(stderr, "[jihad-bs] plugin lane: not open: the proof says %d\n", proof);
      return false;
    }
    // The record of the plugin's place is up to 500 ms old, and a layout shift moves it
    if (abs(px - (r.l - ex)) > 1 || abs(py - (r.t - ey)) > 1 || abs(pw - fw) > 1 || abs(ph - fh) > 1) {
      fprintf(stderr, "[jihad-bs] plugin lane: not open: the plugin is at %d,%d %dx%d, the record says %d,%d %dx%d\n",
              px, py, pw, ph, r.l - ex, r.t - ey, fw, fh);
      return false;
    }
    PluginLane& P = mLane;
    P.base = L; P.synced = 1u << L;
    P.w = w; P.h = h; P.rows = mGpuSlotH[L]; P.win = mGpuSlotWin[L]; P.x = mGpuSlotX[L]; P.y = mGpuSlotY[L];
    P.viewRow = mGpuViewRow; P.adapterX = mAdapterScrollX; P.adapterY = mAdapterScrollY;
    P.rect = r; P.frames = 0;
    P.info.assign(mShmBuf[L], mShmBuf[L] + sizeof(BrowserOffscreenInfo));
    P.stuck.clear();
    if (const JihadStuckBlock* st = shmStuck(mGpuLatestKey)) {
      if (st->magic) P.stuck.assign((const unsigned char*)st, (const unsigned char*)st + sizeof(JihadStuckBlock));
    }
    gpuSlotsLost();
    pubDirtyAll();
    P.on = true; P.lastNo = nullptr;
    gJihadLanesOpen++;
    P.pubSeq = mPubSeq;
    // The time in which what moves the compositor's count is taken for the plugin's own. After the beat's own close it
    // is longer: the lane that opened after a beat was shut again 226 to 459 ms on by "a composite asked" in every
    // case of a clip's run (late.sh, 2026-11-30: the whole frame's own aftermath, later than 100 ms on a device with
    // no core free), which was read as a change of the page's, put the next whole frame 800 ms on and the one after
    // at the first value: thirteen closes in 28 s where the page never changed, each some 100 to 500 ms of frames by
    // the compositor's slower way, and a picture 93 ms late in one of them. The beat that follows covers the longer
    // time as it covers the shorter. JIHAD_PLUGIN_LANE_BEAT_BLIND_MS: that time after a beat.
    // Only while the beat's aftermath can still come: a lane that opens a second or more after the beat's close
    // (its first attempts refused for a change of the page's) has the short blind time (the review, F-8).
    static const int64_t sBeatBlindMs = getenv("JIHAD_PLUGIN_LANE_BEAT_BLIND_MS") ? atol(getenv("JIHAD_PLUGIN_LANE_BEAT_BLIND_MS")) : 500;
    const bool afterBeat = P.byBeat && now - P.beatCloseMs < 1000;
    P.proofDue = now + (afterBeat ? std::max<int64_t>(100, sBeatBlindMs) : 100);
    mPage->PaintedOutside(0, 0, 0, 0, false);   // what was painted before this lane is not its concern (and the watch begins, when it is on)
    // the first asking of a page begins the watch and is answered nothing; the second is answered. Asked here so a
    // page's FIRST lane knows its paints too: it took the five-second beat else (every first lane of probe80's nine
    // runs: "5000 ms (the first value)"), a stall some five seconds after a movie's first frames (the review, F-5)
    if (!mPage->PaintRectsOn()) mPage->PaintedOutside(0, 0, 0, 0, false);
    P.lookUntil = 0; P.lookNext = 0; P.explained = true;
    P.openMs = now;
    P.pageDirty = false;
    P.lastRows = nullptr;
    // Direct when the frame holds the plugin whole: its rows are the frame to go back to at the close
    P.direct = r.l - P.x >= 0 && r.t - P.y >= 0 && r.l - P.x + fw <= w && r.t - P.y + fh <= P.rows;
    mPage->PluginLaneSet(P.direct ? 2 : 1, nullptr, 0);
    // The beat: what this base frame holds outside the plugin against what the last one held. The same, after a close
    // that was the beat's own: the page stood still for a whole beat, and the next one may come later. Anything else
    // (another shape, another picture, a close for a change of the page's): the first value again.
    {
      static const int64_t sBeatCapMs = getenv("JIHAD_PLUGIN_LANE_BEAT_CAP_MS") ? atol(getenv("JIHAD_PLUGIN_LANE_BEAT_CAP_MS")) : 40000;
      const int geom[9] = { w, P.rows, P.win, P.x, P.y, r.l, r.t, fw, fh };
      const unsigned char* base = mShmBuf[L] + hdr + (size_t)P.win * (size_t)w * 4;
      int c0 = r.l - P.x, r0 = r.t - P.y, c1 = c0 + fw, r1 = r0 + fh;
      if (c0 < 0) c0 = 0; if (r0 < 0) r0 = 0; if (c1 > w) c1 = w; if (r1 > P.rows) r1 = P.rows;
      uint64_t hsh = 1469598103934665603ULL;
      for (int y = 0; y < P.rows; y++) {
        const uint32_t* px = (const uint32_t*)(base + (size_t)y * (size_t)w * 4);
        const bool in = y >= r0 && y < r1;
        for (int x = 0; x < w; x++) {
          if (in && x == c0 && c1 > c0) { x = c1 - 1; continue; }
          hsh = (hsh ^ px[x]) * 1099511628211ULL;
        }
      }
      // A lane that opens straight after a change of the page's has a short beat, the look: one whole frame most of
      // a second on, which shows whatever followed the change in this lane's blind time. A look that finds the
      // page other than this base is a change too and is followed by another; one that finds it the same goes back
      // to the first value. The look is later than a busy page's next change, which shuts the lane and shows all
      // there is by itself: at a third of a second it came just before each change of a page that changes three
      // times a second and cost a video there a fifth of its frames (docs/rounds/review-2026-11-22: 15.6 and 17.5
      // shown a second where the lane without a look had 19.1 and 19.3).
      // JIHAD_PLUGIN_LANE_LOOK_MS: that time; 0 for none.
      //
      // WITH THE PAINT RECTS (T-584, 2026-12-01) the lane learns of each change of the page's by the engine's own
      // paints, the blind time's too (a second's look after it), and of a composite no paint explains: the beat is
      // then a backstop only (for a change the compositor alone makes inside the blind time, which no paint tells), and each beat was a picture or two late by the compositor's way (h264y: one 218 ms late, 196
      // ms after the lane opened again from a beat). Its first value was 30 s then (two minutes now, below) and the look is not taken
      // (JIHAD_PLUGIN_LANE_BEAT_MS and JIHAD_PLUGIN_LANE_LOOK_MS still set them).
      //
      // AND RARER STILL (T-584, 2026-12-05, probe77 and probe78): a beat shuts the lane for 200 to 380 ms (the whole
      // frame by the compositor's way, then the lane's opening again), and at 30 s and every 40 s after it was a
      // movie's stall of that length for as long as it played; every script's first tap on a still movie, some 30 s
      // after its lane opened, fell into the first one (the lane "closed: the time is up" 100 to 400 ms before the
      // pen down in each run kept, the tap's picture then 110 to 157 ms after it where 45 is usual). What the beat
      // is a backstop for is narrow: a change the compositor alone makes and ends inside a lane's blind tenth of a
      // second (half a second after a beat), with no paint and no composite after it. So with the paint rects its
      // first value is two minutes and it doubles to ten while the page stands still, not to 40 s
      // (JIHAD_PLUGIN_LANE_BEAT_MS and JIHAD_PLUGIN_LANE_BEAT_CAP_MS set them as before).
      const bool rectsKnow = mPage->PaintRectsOn();
      const int64_t beat0 = (rectsKnow && !getenv("JIHAD_PLUGIN_LANE_BEAT_MS")) ? 120000 : sBeatMs;
      const int64_t beatCap = (rectsKnow && !getenv("JIHAD_PLUGIN_LANE_BEAT_CAP_MS")) ? 600000 : sBeatCapMs;
      static const int64_t sLookMs = getenv("JIHAD_PLUGIN_LANE_LOOK_MS") ? atol(getenv("JIHAD_PLUGIN_LANE_LOOK_MS")) : 800;
      const int64_t lookMs = (rectsKnow && !getenv("JIHAD_PLUGIN_LANE_LOOK_MS")) ? 0 : sLookMs;
      const bool same = P.byBeat && hsh == P.baseHash && !memcmp(geom, P.hashGeom, sizeof(geom));
      const bool look = lookMs > 0 && (P.afterChange || (P.byBeat && P.look && !same));
      const int64_t was = P.beatMs;
      if (look) P.beatMs = std::min<int64_t>(lookMs, beat0);
      else P.beatMs = (same && !P.look && P.beatMs > 0) ? std::max<int64_t>(beat0, std::min<int64_t>(P.beatMs * 2, std::max<int64_t>(beatCap, beat0))) : beat0;   // never under the first value (a lane begun on five seconds doubled from there: F-5)
      P.baseHash = hsh; memcpy(P.hashGeom, geom, sizeof(geom)); P.byBeat = false; P.look = look; P.afterChange = false;
      if (P.beatMs != was) fprintf(stderr, "[jihad-bs] plugin lane: the next whole frame in %lld ms (%s)\n", (long long)P.beatMs, look ? "a look after a change of the page's" : same ? "the page stood still" : "the first value");
    }
    fprintf(stderr, "[jihad-bs] plugin lane open: %dx%d at %d,%d of a frame %dx%d, window %d, at %lld\n", fw, fh, r.l - P.x, r.t - P.y, w, P.rows, P.win, (long long)now);
  }
  const uint32_t frameSeq = mPage->PluginFrameSeq();
  if (mLane.frames > 0 && !mDamageValid && frameSeq == mLane.frameSeq) {
    mNeedsPaint = false;   // nothing new to show
    return true;
  }
  if (mLane.frames > 0 && frameSeq - mLane.frameSeq > 1)
    (mLane.deferAll != mLane.deferMark ? mLane.skipDefer : mLane.skipLate) += frameSeq - mLane.frameSeq - 1;
  mLane.deferMark = mLane.deferAll;
  mLane.frameSeq = frameSeq;
  const size_t stride = (size_t)w * 4;
  if (segSize < hdr + ((size_t)mLane.win + mLane.rows) * stride) { pluginLaneClose("the segment"); return false; }
  unsigned char* frame = buf + hdr + (size_t)mLane.win * stride;
  if (!(mLane.synced & (1u << slot))) {
    memcpy(frame, mShmBuf[mLane.base] + hdr + (size_t)mLane.win * stride, (size_t)mLane.rows * stride);
    mLane.synced |= 1u << slot;
    mPage->CleanRows(frame, 0, mLane.rows);   // a cached mapping, where the kernel refused write-through
  }
  // The plugin's rect in the frame's rows; the rows the frame does not hold are left out
  int col = r.l - mLane.x, row = r.t - mLane.y, sx = 0, sy = 0, cw = fw, ch = fh;
  if (col < 0) { sx = -col; cw += col; col = 0; }
  if (row < 0) { sy = -row; ch += row; row = 0; }
  if (col + cw > w) cw = w - col;
  if (row + ch > mLane.rows) ch = mLane.rows - row;
  // A measurement's switch (T-576, 2026-11-23). JIHAD_TICK_LONG_MS=N: a lane frame that took N ms or more says where:
  // the wall time and this thread's own CPU time of the copy from the player's surface, of the rows' cleaning, and of
  // the publish with the card's message (run5: nearly every lane frame's paint lasted 15 to 45 ms on 4 to 10 ms of
  // CPU; which part waits).
  static const int sLongMs = getenv("JIHAD_TICK_LONG_MS") ? atoi(getenv("JIHAD_TICK_LONG_MS")) : 0;
  auto stamp = [](int64_t* wall, int64_t* cpu) {
    struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts); *wall = (int64_t)ts.tv_sec * 1000000 + ts.tv_nsec / 1000;
    clock_gettime(CLOCK_THREAD_CPUTIME_ID, &ts); *cpu = (int64_t)ts.tv_sec * 1000000 + ts.tv_nsec / 1000;
  };
  int64_t lw[4] = {0, 0, 0, 0}, lc[4] = {0, 0, 0, 0};
  if (sLongMs > 0) stamp(&lw[0], &lc[0]);
  const int copied = (cw > 0 && ch > 0) ? mPage->PluginLaneCopy(frame + (size_t)row * stride + (size_t)col * 4, (int)stride, sx, sy, cw, ch) : 0;
  if (sLongMs > 0) stamp(&lw[1], &lc[1]);
  if (copied == 2) {
    mNeedsPaint = false;   // the newest frame is on the card
    return true;
  }
  if (copied != 1) {
    pluginLaneClose("the copy");
    return false;
  }
  mPage->CleanRows(frame, row, row + ch);
  if (sLongMs > 0) stamp(&lw[2], &lc[2]);
  mLane.lastRows = frame + (size_t)row * stride + (size_t)col * 4;
  mLane.lastStride = (int)stride;
  memcpy(buf, mLane.info.data(), mLane.info.size());
  const long dirty[4] = { col, row, col + cw, row + ch };
  publishWindow(mActiveKey, mLane.win, dirty, nullptr, mLane.viewRow, -1);
  {
    // T-584: JIHAD_FRAME_GAP_MS=N, a gap of N ms or more between two of the lane's publishes, with the wall clock (the
    // engine logs its own stages alike: the player's show, the daemon's receipt)
    static const int sGapMs = getenv("JIHAD_FRAME_GAP_MS") ? atoi(getenv("JIHAD_FRAME_GAP_MS")) : 0;
    if (sGapMs > 0) {
      struct timeval tv; gettimeofday(&tv, nullptr);
      const int64_t wall = (int64_t)tv.tv_sec * 1000 + tv.tv_usec / 1000;
      if (mLane.lastPubWall && wall - mLane.lastPubWall >= sGapMs)
        fprintf(stderr, "[jihad-frame] the lane's publish gap %lld ms at %lld sig %08x\n", (long long)(wall - mLane.lastPubWall), (long long)wall,
                jihadLaneSig(frame + (size_t)row * stride + (size_t)col * 4, stride, cw, ch));
      mLane.lastPubWall = wall;
    }
  }
  if (!mLane.stuck.empty()) {
    if (JihadStuckBlock* sb = shmStuck(mActiveKey)) {
      const JihadStuckBlock* from = (const JihadStuckBlock*)mLane.stuck.data();
      memcpy(sb, from, sizeof(JihadStuckBlock));
      sb->beneathMagic = 0;   // the area of what lay beneath is the base slot's
      sb->seq = mPubSeq;
    }
  }
  mLane.pubSeq = mPubSeq;
  mLane.frames++;
  mLane.framesAll++;
  jihadTimelineFirstPainted();
  // Tools count these lines to know a page has frames; one per frame is a write per frame
  if (mLane.frames <= 30 || (mLane.frames % 32) == 0) {
    fprintf(stderr, "[jihad-bs] painted shmid=0x%x bytes=%ld (%dx%d top=%d band=%d left=%d) mZoom=%.4f contentZoom=%.4f ms=0 rows new=%d copied=0 (the plugin lane, frame %ld)\n",
            (unsigned)mActiveKey, (long)ch * cw * 4, w, mLane.rows, mLane.y, mLane.adapterY, mLane.x, mZoom, Zeff, ch, mLane.frames);
  }
  mLastPaintDoneMs = jihadNowMs();
  gJihadPaintDone++;
  gJihadPaintPartial++;
  JihadRecordFrameGap(mLastPaintDoneMs);
  mDamageValid = false; mDamageX = mDamageY = mDamageW = mDamageH = 0;
  clearBufDamage(slot);
  mSink.msgPainted(mActiveKey); noteShown(mActiveKey);
  if (sLongMs > 0) {
    stamp(&lw[3], &lc[3]);
    if (lw[3] - lw[0] >= (int64_t)sLongMs * 1000)
      fprintf(stderr, "[jihad-bs] long lane frame: copy %ld ms (cpu %ld), clean %ld ms (cpu %ld), publish and message %ld ms (cpu %ld), %dx%d\n",
              (long)((lw[1] - lw[0]) / 1000), (long)((lc[1] - lc[0]) / 1000), (long)((lw[2] - lw[1]) / 1000), (long)((lc[2] - lc[1]) / 1000),
              (long)((lw[3] - lw[2]) / 1000), (long)((lc[3] - lc[2]) / 1000), cw, ch);
  }
  mInFlight[slot] = true; mPaintMs[slot] = jihadNowMs();
  mActiveKey = nextBufferKey();
  mNeedsPaint = false;
  return true;
}

// T-584 (2026-12-01): THE LANE'S FRAMES OFF THE MAIN THREAD. A movie's frame waited for the main thread 33-141 ms at a
// page's first tap (the DOM's first press, a GC slice, the JIT; later taps 0-21: docs/rounds/t584-2026-11-27, probe42).
// The engine's link thread notes each of the lane's frames as it arrives (jihad_plugin_offmain_*), and here, on the
// express thread with the frame lock (so the main thread is away in the engine or between ticks), one that has waited
// JIHAD_PLUGIN_LANE_OFFMAIN_MS (15 by default; 0 turns it off) goes to the card: its rect copied from the player's surface into the next buffer and
// published, as pluginLaneFrame does. No engine call from here: what the lane may do is the main thread's last word
// (open, direct, its geometry; no other publish since, the beat not due), and the main
// thread's next look sees whatever changed meanwhile. The buffer's damage, mNeedsPaint and mDamage* are left alone (the
// pump writes them without the lock). The engine answers the frame when the main thread gets to it, and never shows
// a frame older than one on the card.
bool BrowserPageGoanna::laneOffMainStep(int64_t now) {
  static const int sOffMs = getenv("JIHAD_PLUGIN_LANE_OFFMAIN_MS") ? atoi(getenv("JIHAD_PLUGIN_LANE_OFFMAIN_MS")) : 15;   // 0: off
  // nothing painted with the screen off (T-632) or for a thumbnail (the review of 2026-12-01, F-4)
  if (sOffMs <= 0 || !jihad_plugin_offmain_copy || !mPage || !mLane.on || !mLane.direct || mFrozen || mDisplayOff ||
      !mThumbPath.empty()) { mOffSeenMs = 0; return false; }
  int fullW = 0, fullH = 0;
  if (jihad_plugin_offmain_copy(nullptr, 0, 0, 0, 0, 0, &fullW, &fullH) != 1) { mOffSeenMs = 0; return false; }
  if (!mOffSeenMs) mOffSeenMs = now;
  if (now - mOffSeenMs < sOffMs) return true;   // the main thread may take it yet: looked at again in 3 ms
  const FlashRect r = mLane.rect;
  const int fw = r.r - r.l, fh = r.b - r.t;
  if (fullW != fw || fullH != fh) return false;
  // a look or the blind time after an open running is no bar: the main thread publishes the lane's frames through both
  // and shuts the lane only on what the engine tells it, which it still does (a first tap's focus repaint starts a
  // look, and its reaction frame waited 57 ms for the main thread behind that bar: probe52)
  if (mPubSeq != mLane.pubSeq || xLeads(now) ||
      mAdapterScrollX != mLane.adapterX || mAdapterScrollY != mLane.adapterY ||
      now - mLane.openMs >= (mLane.beatMs > 0 ? mLane.beatMs : 5000))
    return false;
  const int slot = slotForKey(mActiveKey);
  if (slot < 0) return false;
  if (mInFlight[slot] && now - mPaintMs[slot] < 2000) return true;   // the card holds it: once it is back
  const int id = jihadShmResolve(mActiveKey);
  if (id < 0) return false;
  struct shmid_ds ds; size_t segSize = (size_t)mBufSize;
  if (shmctl(id, IPC_STAT, &ds) == 0 && ds.shm_segsz > 0) segSize = ds.shm_segsz;
  if (segSize > kJihadReservedBytes + sizeof(BrowserOffscreenInfo)) segSize -= kJihadReservedBytes;
  unsigned char* buf = attachShm(mActiveKey);
  if (!buf) return false;
  const int w = mLane.w;
  const size_t hdr = sizeof(BrowserOffscreenInfo), stride = (size_t)w * 4;
  if (w <= 0 || segSize < hdr + ((size_t)mLane.win + mLane.rows) * stride) return false;
  unsigned char* frame = buf + hdr + (size_t)mLane.win * stride;
  if (!(mLane.synced & (1u << slot))) {
    memcpy(frame, mShmBuf[mLane.base] + hdr + (size_t)mLane.win * stride, (size_t)mLane.rows * stride);
    mLane.synced |= 1u << slot;
    mPage->CleanRows(frame, 0, mLane.rows);
  }
  int col = r.l - mLane.x, row = r.t - mLane.y, sx = 0, sy = 0, cw = fw, ch = fh;
  if (col < 0) { sx = -col; cw += col; col = 0; }
  if (row < 0) { sy = -row; ch += row; row = 0; }
  if (col + cw > w) cw = w - col;
  if (row + ch > mLane.rows) ch = mLane.rows - row;
  if (cw <= 0 || ch <= 0) return false;
  if (jihad_plugin_offmain_copy(frame + (size_t)row * stride + (size_t)col * 4, (int)stride, sx, sy, cw, ch, nullptr, nullptr) != 1)
    return false;
  mOffSeenMs = 0;
  mPage->CleanRows(frame, row, row + ch);
  mLane.lastRows = frame + (size_t)row * stride + (size_t)col * 4;
  mLane.lastStride = (int)stride;
  memcpy(buf, mLane.info.data(), mLane.info.size());
  const long dirty[4] = { col, row, col + cw, row + ch };
  publishWindow(mActiveKey, mLane.win, dirty, nullptr, mLane.viewRow, -1);
  {
    static const int sGapMs = getenv("JIHAD_FRAME_GAP_MS") ? atoi(getenv("JIHAD_FRAME_GAP_MS")) : 0;
    if (sGapMs > 0) {
      struct timeval tv; gettimeofday(&tv, nullptr);
      const int64_t wall = (int64_t)tv.tv_sec * 1000 + tv.tv_usec / 1000;
      if (mLane.lastPubWall && wall - mLane.lastPubWall >= sGapMs)
        fprintf(stderr, "[jihad-frame] the lane's publish (off the main thread) gap %lld ms at %lld sig %08x\n", (long long)(wall - mLane.lastPubWall), (long long)wall,
                jihadLaneSig(frame + (size_t)row * stride + (size_t)col * 4, stride, cw, ch));
      mLane.lastPubWall = wall;
    }
  }
  if (!mLane.stuck.empty()) {
    if (JihadStuckBlock* sb = shmStuck(mActiveKey)) {
      memcpy(sb, mLane.stuck.data(), sizeof(JihadStuckBlock));
      sb->beneathMagic = 0;
      sb->seq = mPubSeq;
    }
  }
  mLane.pubSeq = mPubSeq;
  mLane.frames++;
  mLane.framesAll++;
  // counted as the main thread's lane frames are (the review of 2026-12-01, F-5: the frame-gap histogram and the paint rate)
  mLastPaintDoneMs = jihadNowMs();
  gJihadPaintDone++;
  gJihadPaintPartial++;
  JihadRecordFrameGap(mLastPaintDoneMs);
  static uint32_t sOff = 0;
  if (++sOff <= 10 || (sOff % 50) == 0) {
    uint32_t st[4] = {0, 0, 0, 0};
    if (jihad_plugin_offmain_stats) jihad_plugin_offmain_stats(st);
    fprintf(stderr, "[jihad-bs] plugin lane: a frame off the main thread (%u so far; it was away %lld ms; noted %u, copied %u, answered as shown %u, unpaired %u)\n",
            sOff, (long long)(jihadFrameLock().awaySinceMs() ? now - jihadFrameLock().awaySinceMs() : -1), st[0], st[1], st[2], st[3]);
  }
  mSink.msgPainted(mActiveKey); noteShown(mActiveKey);
  mInFlight[slot] = true; mPaintMs[slot] = jihadNowMs();
  mActiveKey = nextBufferKey();
  return true;
}

void BrowserPageGoanna::paintToSharedBuffer() {
  if (!mGpuJobs.empty()) mGpuTrace[0]++;
  if (!mPage || !mActiveKey) { if (!mGpuJobs.empty()) mGpuTrace[1]++; return; }
  // A frame just refused as blank-over-good is retried on a grid, not every tick (see the
  // blank-settle block below). mNeedsPaint stays set, so nothing is lost by waiting.
  if (mBlankRetryAtMs && jihadNowMs() < mBlankRetryAtMs) { if (!mGpuJobs.empty()) mGpuTrace[2]++; return; }
  // T-515: the express lane's frame is in flight (its composite is the newest, and the next frame
  // builds on it): this one after it
  if (mXJob.on) { mNeedsPaint = true; return; }
  // Flow control (F-211): never overwrite a buffer the adapter still holds. If the target buffer
  // was msgPainted but not yet returned, defer this paint (mNeedsPaint stays set, so the next
  // pump tick / returnBuffer retries) — the typed text is already in the DOM, only the frame is
  // delayed. A timeout valve reclaims the buffer if a return was lost so painting can't stall.
  {
    int gs = slotForKey(mActiveKey);
    if (gs >= 0 && mInFlight[gs]) {
      // 2000 ms, was 250: with overscan the header GEOMETRY (renderedY) varies per frame,
      // so overwriting a buffer the adapter still holds no longer just tears pixels — a
      // blit straddling the write reads old geometry against new pixels and mispositions
      // the whole frame (review 2026-08-02 F7). A lost returnBuffer is rare; waiting 2 s
      // for it shrinks the torn-geometry window to near-nothing. The real fix is a frame
      // sequence number in the header + an adapter-side re-read guard — that needs an
      // adapter rebuild, queued for the next adapter change.
      if (jihadNowMs() - mPaintMs[gs] < 2000) { gJihadPaintDeferInFlight++; mLane.deferAll++; if (!mGpuJobs.empty()) mGpuTrace[3]++; return; }  // adapter may still hold it
      mInFlight[gs] = false;                            // stale: assume the return was lost, reclaim
    }
  }
  int id = jihadShmResolve(mActiveKey);       // shmid (isis) or key->shmid (test adapter)
  if (id < 0) { perror("[BrowserPageGoanna] shm resolve"); return; }
  struct shmid_ds ds; size_t segSize = (size_t)mBufSize;
  if (shmctl(id, IPC_STAT, &ds) == 0 && ds.shm_segsz > 0) segSize = ds.shm_segsz;
  if (segSize > kJihadReservedBytes + sizeof(BrowserOffscreenInfo)) segSize -= kJihadReservedBytes;   // T-517/T-544/T-568: the trailer's, the stuck block's and the beneath area's
  unsigned char* buf = attachShm(mActiveKey);   // cached attach — no per-paint shmat/shmdt (~400ms)
  if (!buf) { if (!mGpuJobs.empty()) mGpuTrace[4]++; return; }

  // isis BrowserOffscreen shmem layout: [BrowserOffscreenInfo header][ARGB32 pixels].
  // The real BrowserAdapter reads header() at the base and rasterBuffer() at
  // base+sizeof(BrowserOffscreenInfo); it bails if renderedWidth<=0. So populate the
  // header and write pixels AFTER it (previously we wrote raw pixels at offset 0 with
  // no header -> the adapter read a garbage geometry and blitted nothing = white).
  int w = mPage->Width(), h = mPage->Height();
  const size_t hdr = sizeof(BrowserOffscreenInfo);
  if (w <= 0 || h <= 0 || segSize < hdr + (size_t)w * h * 4) { if (!mGpuJobs.empty()) mGpuTrace[4]++; return; }
  // From here the paint runs. maybePaint reads mMaintenance == 0 as "it ran".
  const int maintenanceKind = mMaintenance; mMaintenance = 0;
  BrowserOffscreenInfo* oi = (BrowserOffscreenInfo*)buf;
  unsigned char* pixels = buf + hdr;

  // The EFFECTIVE scale the render runs at, so the adapter's blit (invScale =
  // contentZoom/mZoomLevel) AND its screen->content click mapping stay consistent with the
  // pixels. A near-1 fit-zoom (|mZoom-1|<=1%, the is-zoomed threshold) renders at 1x on the
  // engine-scroll path; reporting mZoom there desynced display from click coords (R5).
  double Zeff = (mZoom >= 0.99 && mZoom <= 1.01) ? 1.0
              : ((mZoom >= 0.05 && mZoom <= 20.0) ? mZoom : 1.0);
  bool zoomed = (Zeff != 1.0);
  if (pluginLaneFrame(buf, segSize, hdr, w, h, Zeff)) return;

  // --- Overscan geometry (scroll pan headroom, 2026-08-02). The adapter pans locally
  // inside the painted region between repaints; a viewport-exact paint has zero headroom,
  // so one pixel of pan exposed undrawn grey ("I scroll down into a grey area"). The shm
  // segment is 4x the screen (BrowserOffscreen::create), so paint viewport + overscan and
  // report the REAL painted geometry — the adapter's blit pans anywhere inside
  // renderedWidth/Height (baseY = srcTop - renderedY, FILL outside) and holds only on a
  // WIDTH mismatch, so a taller-than-window buffer is safe on both composite paths.
  long maxRows = (long)((segSize - hdr) / ((size_t)w * 4));
  // The whole segment is the budget. Until 2026-10-05 this was capped at 2048 rows, on the
  // worry (review 2026-08-02 F1) that the adapter's PGSurface wrap of the region might be a
  // GPU texture and the SGX540's limit is 2048. It is not a texture: JIHAD_REGION_ROWS_CAP
  // unset, a 4096-row portrait region wraps and blits on the device. The variable stays as
  // the way back (a number of rows) if some configuration ever disagrees.
  {
    static const long kRowsCap = getenv("JIHAD_REGION_ROWS_CAP") ? atol(getenv("JIHAD_REGION_ROWS_CAP")) : 0;
    if (kRowsCap >= (long)h && maxRows > kRowsCap) maxRows = kRowsCap;
  }

  // Where the viewport-relative band actually is, in ZOOMED px. At z~1 the engine scroll
  // is authoritative for Y (ScrollTo is an async javascript: — it can lag the adapter's
  // pan); when zoomed the band is the CLAMPED render pan. Stamping renderedY from the raw
  // adapter scroll while the frame was rendered elsewhere was itself a source of
  // mispositioned frames ("content moves without me touching it").
  // If the engine scroll is UNREADABLE at z~1, take the viewport-exact fallback instead of
  // stamping a geometry we cannot know (review F9: mixed coordinate spaces with an
  // honest-looking header). flushLayout=false — the renders below flush anyway (F4).
  // ── DAMAGE-ONLY REPAINT (the 30 fps path) ──────────────────────────────────────────────
  //
  // A whole-viewport software render costs ~40 ms on this hardware — measured p50 38 ms for
  // 1024x686 — which caps ANY animation at ~20 fps however fast its source runs. A plugin
  // animating inside a 320x240 box does not need the other 90% of the screen re-rasterised.
  //
  // The frozen adapter contract forbids simply reporting a smaller region: its blit FILLs
  // anything outside the painted rect, so a partial paint that ADMITTED to being partial
  // would blank the rest of the card. The way through is to repaint only the damaged rows
  // but keep reporting the geometry the buffer already holds — which is sound exactly when
  // this buffer already contains a full frame of that same geometry, and everything that has
  // changed since is inside the damage box. Both conditions are checked, and anything that
  // fails one takes the full path below.
  //
  // Buffers alternate, so "this buffer's last full frame" is two frames old. That is the
  // reason the eligibility test is per-buffer state rather than a single global flag.
  // ON by default; JIHAD_NO_PARTIAL_PAINT falls back to whole-frame repaints.
  //
  // The gate exists because this path is the one place that ships a frame the renderer did
  // not draw in full, so there has to be a way to take it out of the picture when diagnosing
  // anything that looks like a stale or torn frame. It is on by default because it is both
  // faster and STEADIER: a plugin frame costs ~2 ms here against 34-60 ms for a full repaint,
  // and it is that variance, not the mean, that shows up as uneven motion — measured, the
  // full-frame path delivered 12-25 fps swinging frame to frame while this one held 19 fps
  // flat.
  static const bool kPartialPaint = getenv("JIHAD_NO_PARTIAL_PAINT") == nullptr;
  // ── DID THE ENGINE SCROLL SINCE THE LAST FULL FRAME? ────────────────────────────────────
  // Asked HERE, not once per pump tick, and only when a damage-only repaint is actually on the
  // table — which is the only moment the answer can change a decision. Measured cost of getting
  // this wrong: probing every tick dropped the daemon tick from ~48/s to ~40/s, because at
  // fit-zoom (the normal state for a desktop-width page) emitScrollIfChanged used to return
  // before touching the engine at all.
  //
  // An engine scroll — anchor jump, window.scrollTo, scroll-into-view on focus, find-in-page,
  // or just the 100-300 ms convergence on the adapter's last target — changes NONE of the
  // things the eligibility test below checks: w, h, zoom and mAdapterScrollX/Y are all
  // identical across it. Meanwhile the damage box is relative to the NEW scroll and the buffer
  // holds the OLD one, so the partial branch would blit the plugin at the wrong rows forever.
  //
  // flushLayout=false is REQUIRED: the 2-arg default flushes, and a layout flush from the tick
  // reflows the plugin frame, reallocates its async surface under the child and kills it.
  // Its own last-seen pair, because mLastScrollX/Y belong to the adapter echo and are
  // deliberately not maintained while zoomed.
  if (kPartialPaint && mDamageValid && !mDamageForceFull && mPage) {
    int ex = 0, ey = 0;
    if (mPage->GetScrollXY(&ex, &ey, /*flushLayout*/false) &&
        (ex != mDamageScrollX || ey != mDamageScrollY)) {
      mDamageScrollX = ex; mDamageScrollY = ey;
      mDamageForceFull = true;
    }
  }
  if (kPartialPaint) {
    if (!mDamageValid) gJihadPartialMiss[0]++;
    else if (mDamageForceFull) gJihadPartialMiss[1]++;
    else {
      int ms = slotForKey(mActiveKey);
      if (ms < 0 || !mBufFull[ms].valid || !mBufFull[ms].dmgValid) gJihadPartialMiss[2]++;
      else if (mBufFull[ms].w != w || mBufFull[ms].h != h || mBufFull[ms].zeff != Zeff ||
               mBufFull[ms].stripGen != mStripGen || mBufFull[ms].scrollX != mAdapterScrollX ||
               mBufFull[ms].scrollY != mAdapterScrollY) gJihadPartialMiss[3]++;
    }
  }
  if (kPartialPaint && mDamageValid && !mDamageForceFull) {
    int slot = slotForKey(mActiveKey);
    if (slot >= 0 && mBufFull[slot].valid && mBufFull[slot].dmgValid &&
        mBufFull[slot].w == w && mBufFull[slot].h == h &&
        mBufFull[slot].zeff == Zeff &&
        mBufFull[slot].stripGen == mStripGen &&      // its off-screen rows are the newest there are
        mBufFull[slot].scrollX == mAdapterScrollX &&
        mBufFull[slot].scrollY == mAdapterScrollY) {
      const BufFrame& bf = mBufFull[slot];
      // The buffer's rows are pw px wide (the region's width: w, or more when zoomed in) and
      // the viewport starts bandCol px into each.
      const long pw = bf.paintedW > 0 ? (long)bf.paintedW : (long)w;
      // The damage box arrives in VIEWPORT device px; the buffer's rows are the painted
      // band, whose first visible row is bandRow. Clamp into the visible band and bail to
      // the full path on anything degenerate rather than guessing. Use THIS buffer's own
      // accumulated damage (bf.dmg*), not the global since-last-paint rect — see
      // accumulateBufDamage — so a buffer painted several frames ago repaints everything it
      // missed, not just the newest box.
      long dTop = (long)bf.bandRow + bf.dmgY;
      long dLeft = (long)bf.dmgX;
      long dW = bf.dmgW, dH = bf.dmgH;
      if (dLeft < 0) { dW += dLeft; dLeft = 0; }
      if (dTop < bf.bandRow) { dH -= (bf.bandRow - dTop); dTop = bf.bandRow; }
      if (dLeft + dW > w) dW = w - dLeft;
      if (dTop + dH > (long)bf.bandRow + h) dH = (long)bf.bandRow + h - dTop;
      // A damage box that covers essentially the whole viewport saves nothing over painting
      // the viewport...
      bool worthIt = dW > 0 && dH > 0 && (double)(dW * dH) < 0.6 * (double)(w * h);
      // ...but the region is usually far more than the viewport (the whole page, or every
      // row the segment holds), and re-rendering all of it because the SCREEN changed is
      // what made a page that animates, or one still loading, cost 100-250 ms a frame.
      // BAND-ONLY: redraw the visible rows, exactly as the full path draws them, and keep
      // the rest of this buffer's frame. Sound for the reason the small box is: the buffer
      // holds a complete frame of this geometry at this scroll. What it gives up is the
      // freshness of the rows nobody is looking at, which the idle sweep (mSweepLeft) pays
      // back once the page is still.
      const bool bandOnly = !worthIt && dW > 0 && dH > 0 && mThumbPath.empty() &&
                            bf.paintedH > h && bf.bandRow + (long)h <= (long)bf.paintedH &&
                            bf.bandCol + (long)w <= pw;
      if (!worthIt && !bandOnly) gJihadPartialMiss[4]++;
      if (worthIt || bandOnly) {
        int64_t pt0 = jihadNowMs();
        bool ok = false;
        if (worthIt) {
          ok = mPage->RenderRegion(pixels + ((size_t)dTop * pw + bf.bandCol + dLeft) * 4, (int)pw * 4,
                                   (int)dW, (int)dH,
                                   (double)(bf.paintedX + bf.bandCol + dLeft) / Zeff,
                                   (double)(bf.paintedTop + dTop) / Zeff, Zeff);
        } else {
          if (!zoomed) {
            // Viewport-relative, so position:fixed content and the caret are where the user
            // sees them. A blank read is a mid-reflow white: not published; the full path
            // below repaints the buffer and applies its own blank rules.
            ok = mPage->ReadPixels(pixels + (size_t)bf.bandRow * w * 4, (size_t)w * h * 4) > 0;
          } else {
            ok = mPage->RenderRegion(pixels + ((size_t)bf.bandRow * pw + bf.bandCol) * 4, (int)pw * 4,
                                     w, h, (double)(bf.paintedX + bf.bandCol) / Zeff,
                                     (double)(bf.paintedTop + bf.bandRow) / Zeff, Zeff);
          }
          if (ok) {
            mPage->CompositePopups(pixels, (int)pw * 4, (int)pw, bf.paintedH,
                                   (double)bf.paintedX / Zeff, (double)bf.paintedTop / Zeff, Zeff);
            dLeft = 0; dTop = bf.bandRow; dW = w; dH = h;
            // The off-screen rows now predate a change this big: sweep them when idle.
            mSweepLeft = bf.paintedH;
            // Enough changed to have changed the page's size too (see the full path).
            mGeometryDirty = true;
          }
        }
        if (ok) {
          // Re-stamp the SAME geometry the buffer was last fully painted with. The pixels
          // outside the damage box are that frame's and are still current, which is the
          // whole premise checked above.
          oi->bufferWidth = w; oi->bufferHeight = bf.paintedH;
          oi->contentZoom = Zeff;
          oi->renderedX = bf.paintedX; oi->renderedY = bf.paintedTop;
          oi->renderedWidth = (int)pw; oi->renderedHeight = bf.paintedH;
          mPaintedX = bf.paintedX; mPaintedW = (int)pw; mPaintedLo = bf.paintedTop;
          mPaintedHi = (long)bf.paintedTop + bf.paintedH; mPaintedZoom = Zeff;
          mLastPaintDoneMs = jihadNowMs();
          gJihadPaintDone++;
          gJihadPaintPartial++;
          JihadRecordFrameGap(mLastPaintDoneMs);
          mDamageValid = false; mDamageX = mDamageY = mDamageW = mDamageH = 0;
          // This buffer is now current through its accumulated damage; drop its pending box so
          // the next partial into it starts from the damage that arrives AFTER this frame.
          clearBufDamage(slot);
          {
            static int64_t sLastP = 0;
            int64_t nowP = jihadNowMs();
            if (nowP - sLastP >= 2000) {
              sLastP = nowP;
              fprintf(stderr, "[jihad-bs] %s paint %ldx%ld at %ld,%ld in %dms\n",
                      bandOnly ? "band-only" : "partial", dW, dH, dLeft, dTop, (int)(nowP - pt0));
              fflush(stderr);
            }
          }
          mLatestSlot = slot;
          { const int ps = slotForKey(mActiveKey); if (ps >= 0) mSlotParts[ps].kind = -1; }   // T-505: a software frame
          publishWindow(mActiveKey, 0);   // T-517: the software path's frames start at the pixels' start
          pubDirtyAll(); mPubZoom = -1.0;   // T-527: the next GPU frame is drawn whole
          mSink.msgPainted(mActiveKey); noteShown(mActiveKey);
          {
            int ps = slotForKey(mActiveKey);
            if (ps >= 0) { mInFlight[ps] = true; mPaintMs[ps] = jihadNowMs(); }
          }
          mActiveKey = nextBufferKey();
          mNeedsPaint = false;
          return;
        }
      }
    }
  }
  // Anything known to have changed on screen since the last frame? A maintenance paint
  // (maybePaint: growing the region, or sweeping its off-screen rows) is one that was asked
  // for when nothing had.
  const bool hadDamage = mDamageValid || mDamageForceFull;
  const int  maintKind = hadDamage ? 0 : maintenanceKind;
  // A change the engine could put a small box round (a caret, a spinner) is not a reason to
  // think the rest of the page moved; anything bigger, or of unknown extent, is.
  const bool smallDamage = mDamageValid && !mDamageForceFull &&
                           (double)mDamageW * (double)mDamageH < 0.6 * (double)w * (double)h;
  mDamageValid = false; mDamageForceFull = false;

  long bandX = mAdapterScrollX, bandY = mAdapterScrollY;
  bool bandKnown = true;
  if (mGpuCompositorScroll || (mGpuRootless && mPage->GpuPath())) {
    // T-502: the frame is composed at the card's own scroll (the compositor applies it; the
    // engine's scroll is the anchor, the render pan is parked at 0), at any zoom; T-527: so is a
    // document with no root scroll frame's (the world offset is the card's scroll)
    bandX = mAdapterScrollX; bandY = mAdapterScrollY;
  } else if (mPage->GpuPath() && !getenv("JIHAD_GPU_OLD_SCROLL")) {
    // T-502: no pan in flight: the frame is at the engine's own scroll (the GPU path scrolls the
    // engine at every zoom; the render pan stays 0), in card px
    int ex = 0, ey = 0;
    if (mPage->GetScrollXY(&ex, &ey, /*flushLayout*/false)) { bandX = (long)(ex * Zeff + 0.5); bandY = (long)(ey * Zeff + 0.5); }
    else bandKnown = false;
  } else if (zoomed) {
    double px = 0, py = 0; mPage->GetRenderPan(&px, &py);
    bandX = (long)(px * Zeff + 0.5); bandY = (long)(py * Zeff + 0.5);
  } else {
    int ex = 0, ey = 0;
    if (mPage->GetScrollXY(&ex, &ey, /*flushLayout*/false)) { bandY = ey; (void)ex; }
    else bandKnown = false;
  }
  // Horizontally the region is exactly one viewport wide (no x overscan), so keep the
  // pre-change identity: render AND stamp at the adapter's own x. Stamping the engine's
  // lagging x would turn every horizontal pan into a transient white column (review F6);
  // the transient CONTENT lag during a horizontal pan is the pre-existing behavior.
  // (When zoomed, bandX is the clamped pan — the render x — which is exact.)
  if (!zoomed) bandX = mAdapterScrollX;

  // Columns [loX, loX+regW). One viewport wide unless ZOOMED IN on content wider than the
  // screen — the one case where there is anything to the left or right. There the region
  // was one viewport wide too, so every sideways pan exposed an undrawn column and waited
  // for a repaint (owner, 2026-10-05: "if I scroll … left, or right, the page is grey").
  // Now it is the content's width, up to two viewports, centred on the view; the rows it can
  // have shrink in proportion, since the segment is what it is. The adapter is told the
  // viewport width in bufferWidth and the region's in renderedWidth (its rotation guard
  // compares the former; an adapter older than 2026-10-05 compares the latter and holds the
  // frame, so the two ship together).
  long regW = w, loX = bandX;
  if (zoomed) {
    long contentCols = (mLastContentW > 0) ? (long)((double)mLastContentW * Zeff) : 0;
    // The band was clamped to the content in css px and scaled; this is the same number
    // rounded the other way. At the content's right edge that came out one px short of the
    // band (1387 against a band ending at 1388, measured), and the band-inside-region test
    // below then threw the wide region away exactly where a sideways pan ends. The band is
    // inside the content by construction: let it say how wide the content is. The adapter's
    // own x may round the same way, by a pixel or two; past that it is a real overshoot, left
    // to the clamps below.
    if (contentCols > 0) {
      long edge = bandX + (long)w;
      const long adEdge = (long)mAdapterScrollX + (long)w;
      if (adEdge > edge && adEdge <= edge + 2) edge = adEdge;
      if (contentCols < edge) contentCols = edge;
    }
    if (contentCols > (long)w) {
      regW = contentCols < 2L * w ? contentCols : 2L * w;
      const long adX = (long)mAdapterScrollX;
      loX = bandX - (regW - (long)w) / 2;
      if (adX < loX) loX = adX;                                  // the adapter's own view…
      if (adX + (long)w > loX + regW) loX = adX + (long)w - regW;  // …stays inside
      if (loX + regW > contentCols) loX = contentCols - regW;
      if (loX < 0) loX = 0;
      if (bandX < loX || bandX + (long)w > loX + regW) { regW = w; loX = bandX; }
      const long rowsFor = (long)((segSize - hdr) / ((size_t)regW * 4));
      if (rowsFor < (long)h) { regW = w; loX = bandX; }          // no room: one viewport wide
      else if (rowsFor < maxRows) maxRows = rowsFor;
      // One line when the WIDTH decision changes (a zoom, or the content's width), with the
      // numbers behind it — the decision was invisible, and a wrong one looked like a slow
      // sweep. Not on every left edge: a sideways pan of content wider than two viewports
      // moves loX every frame, and a line per frame is how the log once filled /var.
      if (regW != mRegionColsLogged) {
        mRegionColsLogged = regW;
        fprintf(stderr, "[jihad-bs] region columns: content %ld px wide at zoom %.4f, band x=%ld, adapter x=%d -> [%ld, +%ld), rows up to %ld\n",
                contentCols, Zeff, bandX, (int)mAdapterScrollX, loX, regW, maxRows);
      }
    }
  }

  // Painted rows [lo, hi): cover the band AND the adapter's pan target, plus overscan
  // (half a viewport above, one below — scrolling down dominates), bounded by the segment
  // and the content height (mLastContentH is css px; unknown 0 = don't bound).
  long contentRows = (mLastContentH > 0) ? (long)((double)mLastContentH * Zeff) : 0;
  long adY = (long)mAdapterScrollY;
  // Bias the headroom toward the pan DIRECTION ("content blips in and out when I scroll",
  // device 2026-08-02): the strip behind the pan is dead weight; the strip ahead is what
  // the user is about to expose. Direction from the adapter scroll delta since last paint.
  //
  // HOW MUCH (owner, 2026-10-05: "pages only load when observed … the entire page should
  // stay rendered at once unless it's very long"). The headroom used to be a fraction of the
  // VIEWPORT (half above, one below), whatever the buffer could hold — so a page a screen
  // and a half long was painted as a window that followed the finger, repainted on the way,
  // and showed undrawn rows whenever the finger won. Now the whole row budget is spent:
  //   - a page that fits the budget is painted WHOLE, top to bottom. Nothing is ever
  //     uncovered and a scroll needs no repaint at all (setScrollPosition's coverage test
  //     finds every position covered) — the adapter just pans the frame it has;
  //   - a longer page gets the full budget around the viewport, most of it ahead of the pan.
  long slackRows = maxRows - (long)h; if (slackRows < 0) slackRows = 0;
  long ovAbove = slackRows / 3, ovBelow = slackRows - slackRows / 3;
  const int panDir = (adY > mPrevPaintScrollY + 8) ? 1 : (adY < mPrevPaintScrollY - 8) ? -1 : 0;
  if (panDir > 0)      { ovAbove = slackRows / 6; ovBelow = slackRows - ovAbove; }
  else if (panDir < 0) { ovBelow = slackRows / 6; ovAbove = slackRows - ovBelow; }
  mPrevPaintScrollY = adY;
  long lo = (bandY < adY ? bandY : adY) - ovAbove;
  long hi = (bandY > adY ? bandY : adY) + h + ovBelow;
  if (contentRows > 0 && contentRows <= maxRows) {
    lo = 0; hi = contentRows;                 // the whole page
  } else {
    // Headroom that falls off one end of the page is given to the other end.
    if (lo < 0) { hi -= lo; lo = 0; }
    if (contentRows > 0 && hi > contentRows) { lo -= (hi - contentRows); hi = contentRows; if (lo < 0) lo = 0; }
  }
  if (hi < lo + h) hi = lo + h;               // never less than one viewport
  if (hi - lo > maxRows) {                    // over budget: trim overscan…
    lo = bandY - (maxRows - (long)h) / 3;     // keep ~2/3 of the slack below the band
    if (lo < 0) lo = 0;
    hi = lo + maxRows;
    // …but the ADAPTER's viewport is what gets composited, so it must stay inside the
    // region (review F5: an engine parked at 0 by overflow:hidden while the adapter
    // flings to adY leaves the visible viewport past hi → a persistent white card).
    if (adY + h > hi) {
      hi = adY + h; lo = hi - maxRows; if (lo < 0) { lo = 0; hi = maxRows; }
    }
    // Re-apply the content bound after the re-anchors (review F10) — never below one
    // viewport though.
    if (contentRows > 0 && hi > contentRows) hi = contentRows;
    if (hi < lo + h) hi = lo + h;
  }
  // ── BUILD ON THE FRAME ALREADY PAINTED (2026-10-05) ─────────────────────────────────────
  //
  // [lo, hi) above is the region this page SHOULD have: all of it, or as many rows as the
  // segment holds. Rendering that whole region for every frame is what the paint used to
  // do, and it does not survive the region getting big: 4096 rows of a real page measured
  // 300-1400 ms on this hardware, with the daemon deaf to input for the duration, to redraw
  // rows that had not changed. So a frame is now COMPOSED:
  //
  //   - rows the most recent frame already holds (same document, zoom, width and columns)
  //     are COPIED from its buffer — a memcpy of a few MB, tens of ms at worst;
  //   - rows it does not hold are rendered, at most kGrowRows of them per frame, so the
  //     region reaches its full size over a few frames instead of in one long one
  //     (mGrowOwed asks maybePaint for the next step);
  //   - the visible band is drawn as it always was (viewport-relative at z~1);
  //   - at z~1 the band of the frame copied FROM carries viewport-relative content (a fixed
  //     header, the caret) that is wrong anywhere but under the viewport, so where that band
  //     is no longer this one's it is redrawn from the document.
  //
  // What a copy cannot know is whether the page changed somewhere nobody was looking — the
  // engine reports damage for the viewport only. So after any frame that reacted to a change
  // the off-screen rows are owed a SWEEP (mSweepLeft): redrawn kSweepRows at a time, by
  // maintenance frames, once the page has been still for a moment.
  const long kInitialRows = (long)h * 5 / 2;      // with nothing to build on: what a first frame is worth
  const long kGrowRows = 768;
  const long kSweepRows = mSweepStep;             // adapts to what a step costs on this page
  const int      xs = slotForKey(mActiveKey);
  const uint64_t docId = mPage->CurrentDocId();
  const BufFrame* src = nullptr; const unsigned char* srcPix = nullptr;
  if (bandKnown && docId != 0 && mLatestSlot >= 0 && mLatestSlot != xs) {
    const BufFrame& y = mBufFull[mLatestSlot];
    const int ykey = mLatestSlot == 0 ? mKey1 : (mLatestSlot == 1 ? mKey2 : mKey3);
    if (ykey && y.valid && !y.overlay && y.docId == docId && y.w == w && y.h == h &&
        y.zeff == Zeff && y.paintedW == (int)regW && y.paintedX == (int)loX && y.paintedH > 0) {
      if (unsigned char* yb = attachShm(ykey)) { src = &y; srcPix = yb + hdr; }
    }
  }
  bool growOwed = false;
  {
    const long mustLo = (bandY < adY ? bandY : adY);            // the band and the adapter's
    const long mustHi = (bandY > adY ? bandY : adY) + h;        // own viewport: never optional
    long cLo = lo, cHi = hi;
    if (src) {
      const long sLo = src->paintedTop, sHi = sLo + src->paintedH;
      const long needAbove = sLo > mustLo ? sLo - mustLo : 0;
      const long needBelow = mustHi > sHi ? mustHi - sHi : 0;
      // The viewport has left what that frame holds by more than a couple of steps (a jump
      // to an anchor, a long fling): bridging the gap would mean rendering all of it.
      if (needAbove + needBelow > 2 * kGrowRows || sHi <= lo || sLo >= hi) src = nullptr;
    }
    if (src) {
      const long sLo = src->paintedTop, sHi = sLo + src->paintedH;
      long newAbove = sLo > lo ? sLo - lo : 0, newBelow = hi > sHi ? hi - sHi : 0;
      long allowAbove, allowBelow;
      if (panDir < 0) {
        allowAbove = newAbove < kGrowRows ? newAbove : kGrowRows;
        allowBelow = newBelow < kGrowRows - allowAbove ? newBelow : kGrowRows - allowAbove;
      } else {
        allowBelow = newBelow < kGrowRows ? newBelow : kGrowRows;
        allowAbove = newAbove < kGrowRows - allowBelow ? newAbove : kGrowRows - allowBelow;
      }
      if (sLo - allowAbove > cLo) cLo = sLo - allowAbove;
      if (sHi + allowBelow < cHi) cHi = sHi + allowBelow;
    } else if (hi - lo > kInitialRows) {
      cLo = mustLo - (kInitialRows - (mustHi - mustLo)) / 3;
      if (cLo < lo) cLo = lo;
      cHi = cLo + kInitialRows;
      if (cHi > hi) { cHi = hi; cLo = cHi - kInitialRows; if (cLo < lo) cLo = lo; }
    }
    if (mustLo < cLo) cLo = mustLo < lo ? lo : mustLo;
    if (mustHi > cHi) cHi = mustHi > hi ? hi : mustHi;
    if (cHi < cLo + h) { cHi = cLo + h; if (cHi > hi) { cHi = hi; cLo = cHi - h; } }
    growOwed = (cLo > lo || cHi < hi);
    lo = cLo; hi = cHi;
  }
  int tallH = (int)(hi - lo);
  if (!bandKnown) tallH = h;                  // F9: unknown band → viewport-exact fallback
  if (mPage->GpuPath()) {
    // T-502: the compositor composes the viewport whole every frame; the overscan region, its
    // row copies between the rotating buffers and the band reuse are the software path's. With
    // them, the first (empty) frames were copied forward over fresh content for ever.
    tallH = h; lo = bandY; hi = bandY + h; regW = w;
  }

  int64_t paintT0 = jihadNowMs();
  int64_t gpuT[3] = {0, 0, 0};   // T-502 timing points
  // NO fling-mode fast path (tried 2026-08-02, removed the same day): skipping the band
  // overlay during flings painted position:fixed content at its DOCUMENT position in
  // those frames while full frames painted it at the viewport — two models alternating,
  // so a fixed banner "flew around" mid-scroll (user report). Fixed content bakes at the
  // band position each frame, swims with the pan between paints, snaps per paint — the
  // classic webOS-era behavior.
  long nb = -1;
  bool gpuFinished = false;      // T-502: this paint publishes a frame started on an earlier tick
  bool gpuPartsCpu = false;      // T-505: and its parts were drawn on the CPU
  int pubWin = 0;                // T-517: the published frame's window (0: the software path's frames)
  bool gpuRestart = false;       // T-502: the compositor asked again while that frame was in flight
  int paintedX = (int)bandX, paintedTop = (int)bandY, paintedH = h;
  int paintedW = w;                           // the buffer's row stride in px
  long bandCol = 0;                           // where the viewport starts in each row
  bool region = false;
  bool fresh = false;                         // every row of the region was rendered now
  bool stripsChanged = false;                 // rows outside the band differ from the source's
  long rowsRendered = 0, rowsCopied = 0;
  long bandRow = bandY - lo;
  if (bandRow < 0) bandRow = 0;
  if (bandRow > (long)tallH - h) bandRow = (long)tallH - h;
  if (tallH > h || regW > (long)w) {
    const size_t stride = (size_t)regW * 4;
    const double dX = (double)loX / Zeff;     // css px; loX == bandX unless zoomed and wide
    const long bandLo = bandRow, bandHi = bandRow + h;
    // Region rows [r0, r1), straight from the document (docY css px = zoomed px / Zeff).
    auto rows = [&](long r0, long r1) -> bool {
      if (r0 < 0) r0 = 0;
      if (r1 > (long)tallH) r1 = tallH;
      if (r1 <= r0) return true;
      rowsRendered += r1 - r0;
      return mPage->RenderRegion(pixels + (size_t)r0 * stride, (int)stride, (int)regW,
                                 (int)(r1 - r0), dX, (double)(lo + r0) / Zeff, Zeff);
    };
    // The same, less the visible band: at z~1 those rows come from the viewport-relative
    // overlay below, and rendering them here too is pure duplicate work.
    auto strips = [&](long r0, long r1) -> bool {
      if (zoomed) return rows(r0, r1);
      return rows(r0, r1 < bandLo ? r1 : bandLo) && rows(r0 > bandHi ? r0 : bandHi, r1);
    };
    bool ok = true;
    long a = 0, b = 0;                        // document rows [a, b) the source can give
    if (src) {
      const long sLo = src->paintedTop, sHi = sLo + src->paintedH;
      a = lo > sLo ? lo : sLo; b = hi < sHi ? hi : sHi;
      if (b <= a) src = nullptr;
    }
    if (!src) {
      fresh = true;
      ok = strips(0, tallH);
    } else {
      const long sLo = src->paintedTop;
      memcpy(pixels + (size_t)(a - lo) * stride, srcPix + (size_t)(a - sLo) * stride,
             (size_t)(b - a) * stride);
      rowsCopied = b - a;
      const long before = rowsRendered;
      ok = strips(0, a - lo) && strips(b - lo, tallH);          // rows it did not have
      if (ok && !zoomed) {
        // Its band, where that is not this frame's band (see the header comment).
        const long ob0 = (sLo + src->bandRow) - lo, ob1 = ob0 + h;
        if (ob0 != bandLo) {
          long c0 = ob0 > a - lo ? ob0 : a - lo, c1 = ob1 < b - lo ? ob1 : b - lo;
          if (c1 > c0) ok = strips(c0, c1);
        }
      }
      if (ok && maintKind == 2) {
        // One step of the sweep.
        long s0 = mSweepRow; if (s0 >= (long)tallH || s0 < 0) s0 = 0;
        long s1 = s0 + kSweepRows; if (s1 > (long)tallH) s1 = tallH;
        ok = strips(s0, s1);
        mSweepRow = (s1 >= (long)tallH) ? 0 : s1;
        mSweepLeft -= (s1 - s0);
        if (mSweepLeft < 0) mSweepLeft = 0;
      }
      stripsChanged = (rowsRendered != before);
    }
    region = ok;
    if (region) {
      paintedTop = (int)lo; paintedH = tallH;
      paintedX = (int)loX; paintedW = (int)regW; bandCol = bandX - loX;
    }
  }
  // The band a maintenance frame copied is still the screen: nothing has changed on it.
  const bool bandSame = region && src && !fresh && maintKind != 0 &&
                        (long)src->paintedTop + src->bandRow == lo + bandRow &&
                        (long)src->paintedX + src->bandCol == loX + bandCol &&
                        src->paintedTop <= lo + bandRow &&
                        (long)src->paintedTop + src->paintedH >= lo + bandRow + h;
  if (region && zoomed && !fresh && !bandSame) {
    // Zoomed: the copied rows under the viewport may predate what is on screen now.
    rowsRendered += h;
    if (!mPage->RenderRegion(pixels + ((size_t)bandRow * paintedW + bandCol) * 4, paintedW * 4,
                             w, h, (double)bandX / Zeff, (double)(lo + bandRow) / Zeff, Zeff)) {
      region = false; paintedX = (int)bandX; paintedW = w; bandCol = 0;
    }
  }
  if (region && !zoomed) {
    // Overlay the viewport-relative band over the visible rows so position:fixed/sticky
    // and the caret stay correct on screen; the doc-relative strips around it only show
    // transiently mid-pan. ReadPixels renders v2 (viewport-relative at z~1) + readback,
    // forces alpha and returns the nonblank count — same "did it render" signal as before.
    if (bandSame) nb = 1;
    else nb = mPage->ReadPixels(pixels + (size_t)bandRow * w * 4, (size_t)w * h * 4);
  } else if (region) {
    // Zoomed: the region render IS the frame (pure visual viewport; fixed content already
    // doc-positioned when zoomed). Count nonblank over the visible band only.
    nb = 0;
    for (long y = bandRow; y < bandRow + h && !bandSame; ++y) {
      unsigned char* row = pixels + ((size_t)y * paintedW + bandCol) * 4;
      for (int x = 0; x < w; ++x) {
        unsigned char* p = row + (size_t)x * 4;
        if (!(p[0] > 240 && p[1] > 240 && p[2] > 240)) ++nb;
      }
    }
    if (bandSame) nb = 1;
  } else {
    // Region render unavailable (old libxul: weak symbol absent / render failed / no room
    // for overscan): the previous viewport-exact paint, stamped at the band's true position.
    // T-505: on the GPU path the frame carries rows above and below the view (0.15 of the card's
    // height each side, JIHAD_GPU_OVERSCAN=<fraction of the height>, 0 for none: a quarter cost
    // 15-18% of the pan rate on every page measured, 0.15 about half that, round 201) once the
    // page has been panned: the card pans the frame it has between frames and while the main
    // thread is busy, and showed grey past a view-sized frame's edges (the owner's finger test,
    // 2026-10-18). The view sits the same rows down every frame, at the page's ends too (the frame
    // then starts above the page or ends below it: rows the card does not show, the adapter's
    // placement is signed): the compositor's row shift between frames is the scroll's, and a view
    // row that moved with the frame read every frame whole (round 192).
    int gpuFrameH = h; long gpuLo = bandY;
    if (mPage->GpuPath() && mPage->ComposeAsync()) {
      static const double sOverscan = getenv("JIHAD_GPU_OVERSCAN") ? atof(getenv("JIHAD_GPU_OVERSCAN")) : 0.15;
      int os = (sOverscan > 0.0 && mPage->GpuDisplayPortWanted()) ? (int)(h * sOverscan) : 0;
      // no taller than the compositor's first pbuffer (1400 rows, CompositorOGL.cpp): a 1412-row
      // frame read its top 12 rows from the bottom ones, flipped (round 197)
      if (h + 2 * os > 1400) os = std::max(0, (1400 - h) / 2);
      if (os > 0 && segSize < hdr + (size_t)w * (h + 2 * os) * 4) os = 0;
      gpuFrameH = h + 2 * os;
      gpuLo = bandY - os;
      mGpuViewRow = os;
      mPage->SetGpuFrameHeight(gpuFrameH);
      mPage->SetGpuOverscan(os, Zeff);
      if (jihadExpressOn()) xSnapshot(w, h, gpuFrameH, os, hdr);   // T-515: what the express lane composes into
    }
    paintedTop = (int)gpuLo; paintedH = gpuFrameH;
    fresh = true; growOwed = false;
    gpuT[0] = jihadNowMs();
    if (!mGpuJobs.empty()) mGpuTrace[5]++;
    if (mPage->ComposeAsync()) {
      // T-502: the frame in two halves, up to two in flight. A tick with no job starts one into
      // this slot (the layers are painted now, the compose and the read run on the compositor
      // and read threads) and leaves; a tick with jobs polls the oldest, starts the next into
      // the slot after it once the oldest is composed (the read thread has it), and finishes
      // the publish below once the oldest is in. Each composite's change is added to the other
      // slots' stale rows; a slot composed for other geometry is read whole.
      const int h = gpuFrameH;   // T-505: below, the frame's rows (the view's and the overscan)
      const int gslot = slotForKey(mActiveKey);
      if (!mGpuJobs.empty() && mGpuJobs[0].slot != gslot) gpuJobDrain();   // the slot moved under the jobs
      if (mGpuZoomHoldMs && getenv("JIHAD_GPU_ZOOMLOG")) JIHAD_GPU_LOG("[jihad-gpu] zoom hold: GPU branch, slot %d, jobs %zu, zoom %.4f\n", gslot, mGpuJobs.size(), Zeff);
      if (mGpuJobs.empty() && jihadExpressOn() && mXLastXPubMs && fabs(mXLastZoom - Zeff) > 1e-6 &&
          jihadNowMs() - mXLastXPubMs < 300) {
        // T-515: the express lane's newest frame is at a zoom this lane has not taken up yet (its
        // thread came back from the page's script with the card's zoom still queued): a frame now
        // would put the old zoom back on the card. The queued command comes first (300 ms at most).
        mNeedsPaint = true;
        return;
      }
      if (mGpuJobs.empty() && jihadExpressOn() && xLeads(jihadNowMs())) {
        // T-515: the card is moving and the express lane makes its frames: this lane paints the
        // layers (the displayport an anchor move asks for, the page's changes), at most every 40 ms,
        // with the frame lock let go of, and posts no frame of its own
        const int64_t now = jihadNowMs();
        if (now - mXMainPaintMs >= 40) {
          mXMainPaintMs = now;
          mXMainSlot = gslot; mXMainWindow = true;
          { FrameLockRelease unlocked; mPage->PaintLayers(); jihadTimelineMain("layer paint (the express lane leads)", (long)(jihadNowMs() - now)); }
          if (mGpuCriticalMs && !mGpuCriticalPaintMs) mGpuCriticalPaintMs = jihadNowMs();   // T-527
          mXTreeRes = mPage->GpuResolutionNow();   // T-527
          if (mXTreeRes <= 1.0005 && GoannaRenderPage::GpuResolutionFor(mZoom) <= 1.0005f && mZoomBack.ok) zoomBackDrop();   // (review)
          mXMainWindow = false; mXMainSlot = -1;
        }
        mNeedsPaint = true;   // its own frame once the card stops
        return;
      }
      if (mGpuJobs.empty()) {
        if (jihadExpressOn() && mPage->ExpressReady()) {
          // T-515: the layers painted with the frame lock let go of, so the express lane can make
          // frames from the layer tree as it stands while this paint runs (a displayport move's
          // paint is 60-120 ms on desktop Wikipedia). It keeps off this slot and the active key;
          // the bands below are worked out after the paint, from the slots as they are then.
          mXMainSlot = gslot; mXMainWindow = true;
          bool painted;
          { const int64_t p0 = jihadNowMs(); FrameLockRelease unlocked; painted = mPage->PaintLayers(); jihadTimelineMain("layer paint", (long)(jihadNowMs() - p0)); }
          if (mGpuCriticalMs && !mGpuCriticalPaintMs) mGpuCriticalPaintMs = jihadNowMs();   // T-527
          mXTreeRes = mPage->GpuResolutionNow();   // T-527
          if (mXTreeRes <= 1.0005 && GoannaRenderPage::GpuResolutionFor(mZoom) <= 1.0005f && mZoomBack.ok) zoomBackDrop();   // (review)
          mXMainWindow = false; mXMainSlot = -1;
          if (mXJob.on) { mNeedsPaint = true; return; }   // its frame went first: this one on the next tick
          mGpuPainted = painted;
        }
        const bool started = gpuJobStart(gslot, mActiveKey, pixels, segSize - hdr, (int)bandX, (int)gpuLo, Zeff, w, h);
        mGpuPainted = false;
        if (!started) {
          nb = -1;
        } else {
          mGpuJobPolls = 0;
          mNeedsPaint = true;   // the next tick polls
          return;
        }
      } else {
        const GpuJob oldest = mGpuJobs[0];
        if (oldest.h != h || oldest.w != w) {
          // T-513 (review): composed at another frame size (the overscan turned on at a document's
          // first scroll while it was in flight): published at this tick's size its rows would not
          // match the header. Given up; the next tick composes at this size
          for (const GpuJob& j : mGpuJobs) gpuForget(j);   // a second job builds on it
          mGpuJobs.clear();
          gpuSlotsLost();
          mNeedsPaint = true;
          return;
        }
        // T-517: the frame is in its window: every row this tick writes or reads is the window's
        pixels += (size_t)oldest.win * (size_t)w * 4;
        GoannaRenderPage::ComposeResult cr;
        const int r = mPage->ComposePoll(oldest.token, pixels, &cr);
        const long il = cr.invLo, ih = cr.invHi;
        // T-509: no GPU wait unbounded: a frame not composed within the bound (3 s by default,
        // JIHAD_GPU_JOB_BOUND_MS) is given up with the GPU path; the next tick paints in software
        static const long sBoundMs = getenv("JIHAD_GPU_JOB_BOUND_MS") ? atol(getenv("JIHAD_GPU_JOB_BOUND_MS")) : 3000;
        if ((r == -2 || r == -3) && jihadNowMs() - oldest.t0 > sBoundMs) {
          char why[96];
          snprintf(why, sizeof why, "a frame not composed in %ld ms", (long)(jihadNowMs() - oldest.t0));
          gpuFallBack(why);
          return;
        }
        // a compositor that takes jobs and composes nothing (no GL: the engine fell back to its
        // software compositor, round 229) fails every one; three in a row without a good one between
        if (r == -1) gpuSlotsLost();   // T-517 (review): it may have been composed: its change is in no record
        if (r == -1 && ++mGpuRefusals >= 3) { gpuFallBack("the compositor failed three frames"); return; }
        if (r >= 0) mGpuRefusals = 0;
        if (r == -2 || r == -3) {
          // round 130: the next job as soon as this one is composed, built on THIS job's frame
          // (its slot, its position): exact while scrolling too (round 116 allowed it only when
          // nothing scrolled, building on the older newest-finished frame)
          static const bool sStillOnly = getenv("JIHAD_GPU_TWO_DEEP_STILL") != nullptr;
          if (r == -3 && (!sStillOnly || (oldest.shift == 0 && gpuLo == oldest.y && !mGpuCompositorScroll))) {
            mGpuNextBaseKey = oldest.key;
            mGpuNextBaseWin = oldest.win;   // T-517
            mGpuNextBaseContentOnly = oldest.contentOnly;   // (review F4)
            mGpuNextBaseY = cr.frameYValid ? (int)cr.frameY : oldest.y;
            // the composed job's changed rows are in ITS frame; the next job is at bandY: the hull
            // of both readings (scrolled and fixed content), as the stale rule does
            if (cr.invHi > cr.invLo) {
              const long off = gpuLo - oldest.y;
              mGpuNextExtraLo = std::max(0L, std::min(cr.invLo, cr.invLo - off));
              mGpuNextExtraHi = std::min((long)h, std::max(cr.invHi, cr.invHi - off));
              const bool cols = cr.invXKnown && cr.invX1 > cr.invX0;   // T-511
              mGpuNextExtraX0 = cols ? cr.invX0 : 0; mGpuNextExtraX1 = cols ? cr.invX1 : 0;
            } else {
              mGpuNextExtraLo = mGpuNextExtraHi = 0;
              mGpuNextExtraX0 = mGpuNextExtraX1 = 0;
            }
            mGpuNextSecond = true;
            gpuJobStartNext((int)bandX, (int)gpuLo, Zeff, w, h, segSize, hdr);
            mGpuNextSecond = false; mGpuNextExtraLo = mGpuNextExtraHi = 0; mGpuNextBaseKey = 0;
            mGpuNextExtraX0 = mGpuNextExtraX1 = 0;
          }
          // T-697 (JIHAD_GPU_OVERLAP=1): still being composed, and the compositor asked for another frame since it was
          // posted (a video's next picture): the next job behind it now, so the compositor goes on to it while this
          // thread publishes this one
          static const bool sOverlap = jihadGpuOverlapOn();
          if (sOverlap && r == -2) gpuOverlapTry(oldest, (int)bandX, (int)gpuLo, Zeff, w, h, segSize, hdr);
          ++mGpuJobPolls; mNeedsPaint = true;
          return;
        }
        mGpuJobs.erase(mGpuJobs.begin());
        // T-697 (JIHAD_GPU_OVERLAP): the job posted behind this one on its own slot must have read every row this one
        // changed (in its frame: the same row, zoom and column); and the rows it changed, the next ones' guess
        if (!mGpuJobs.empty() && mGpuJobs[0].overBase && mGpuJobs[0].overBase == oldest.token) {
          GpuJob& q = mGpuJobs[0];
          const int fy = cr.frameYValid ? (int)cr.frameY : oldest.y;
          q.overSeen = true;
          q.overOk = r >= 0 && fy == q.overY && oldest.x == q.x && oldest.zoom == q.zoom && oldest.h == q.h;
          q.overNeedLo = il; q.overNeedHi = ih;
        }
        if (r >= 0 && jihadGpuOverlapOn()) {
          OverChg& c = mGpuOverChg[mGpuOverChgAt];
          mGpuOverChgAt = (mGpuOverChgAt + 1) % 8;
          c.lo = il; c.hi = ih; c.y = cr.frameYValid ? (int)cr.frameY : oldest.y; c.zoom = oldest.zoom;
        }
        // T-513: its verify reference's buffer goes back to the pool when this tick is done with it
        // (given up, and kept aside a while, unless the verify below polled it complete)
        struct VerifyRefForget {
          GoannaRenderPage* p; uint32_t t; int b; bool taken;
          ~VerifyRefForget() {
            if (!t) return;
            if (taken) { verifyRefRelease(b, false); return; }
            p->ComposeForget(t);
            verifyRefRelease(b, true);
          }
        } vrf{mPage, oldest.vToken, oldest.vBuf, false};
        nb = r;
        // T-515: the express lane published after this job was posted: its frames are newer and its
        // composite the newest; this one is dropped (its slot's record with it)
        // T-697: and a job posted behind the one before it that did not read every row that one changed (or that one's
        // change is not known: failed, given up, adopted)
        const bool overLost = r >= 0 && !gpuOverBaseOk(oldest, &cr);
        const bool xDropped = r >= 0 && (oldest.xFrames != mXFrames || overLost);
        // T-527: its composite's change, into the change since the last published frame
        // T-505 (E2): its parts buffer back to the pool once this poll is through; the hold set its kind's only
        struct PartsBack { BrowserPageGoanna* p; uint32_t t; ~PartsBack() { p->partsBufReturn(t); } } partsBack{this, oldest.token};
        if (!oldest.contentOnly) cr.holdKnown = false;
        if (r >= 0) pubDirtyAdd(cr.invLo, cr.invHi, cr.invX0, cr.invX1, cr.invXKnown, oldest.x,
                                cr.frameYValid ? (int)cr.frameY : oldest.y, oldest.w, oldest.h, oldest.zoom);
        else pubDirtyAll();
        if (xDropped) {
          if (gslot >= 0) mGpuSlotValid[gslot] = false;
          // T-517: its composite happened: its change goes into the other slots' records (the
          // express lane keeps them now, where it used to drop them all on its publish)
          gpuStaleAdd(gslot, il, ih, cr, cr.frameYValid ? (int)cr.frameY : oldest.y, oldest.x, oldest.zoom, w, h);
          static uint32_t sXD = 0;
          if (overLost) {
            // T-697: its slot's frame lacks rows (its record goes, above); its own change is known and in the other
            // slots' records and the card's next update, as any dropped frame's
            ++mGpuOverN.dropped;
          } else if (sXD++ < 20 || (sXD % 50) == 0)
            JIHAD_GPU_LOG("[jihad-gpu] main lane's frame dropped: the express lane published %u frame(s) since it was posted\n",
                    mXFrames - oldest.xFrames);
          nb = -1;
          mNeedsPaint = true;
        }
        if (gJihadInputMarkMs && r >= 0 && !xDropped && cr.invHi > cr.invLo) {
          JIHAD_GPU_LOG("[jihad-gpu] input latency: the first changed frame (rows %ld..%ld) out %ld ms after the input\n",
                  cr.invLo, cr.invHi, (long)(jihadNowMs() - gJihadInputMarkMs));
          gJihadInputMarkMs = 0;
        }
        {
          static const bool sWhiteLog2 = getenv("JIHAD_GPU_WHITE") != nullptr;
          if (sWhiteLog2 && r >= 0) JIHAD_GPU_LOG("[jihad-gpu] white after job: slot %d (y %d, shift %ld, read %ld..%ld %ld..%ld): rows%s\n",
                                            gslot, oldest.y, oldest.shift, cr.readLo, cr.readHi, cr.read2Lo, cr.read2Hi, jihadWhiteRuns(pixels, w, h).c_str());
        }
        if (oldest.shift && r >= 0) mPage->CleanRows(pixels, 0, h);   // the shifted rows: the compositor thread's writes
        mGpuDoneMs = jihadNowMs();
        // A request that arrived while the frame was in flight (the animation asking for its
        // next composite, a page change) is the NEXT frame's, and so is a job already queued:
        // without this the publish below (mNeedsPaint cleared) consumed it.
        gpuRestart = (mPage->CompositorSeq() != oldest.seq) || !mGpuJobs.empty();
        {
          static uint32_t sN = 0;
          if (sN++ < 30 || (sN % 50) == 0)
            JIHAD_GPU_LOG("[jihad-gpu] job done %ld ms after its start, %d pending polls, read %ld..%ld and %ld..%ld, changed %ld..%ld, fixed %ld..%ld%s%s, nb=%d, %d still in flight\n",
                    (long)(mGpuDoneMs - oldest.t0), mGpuJobPolls, cr.readLo, cr.readHi, cr.read2Lo, cr.read2Hi, il, ih, cr.fixedLo, cr.fixedHi,
                    cr.scrollOnly ? " (scroll only)" : "", oldest.contentOnly ? " (without its parts: drawn on the CPU)" : "", r, (int)mGpuJobs.size());
          for (int ti = 0; ti < 8; ++ti) mGpuTrace[ti] = 0;
          mGpuJobPolls = 0;
          paintT0 = oldest.t0;   // the painted line's ms= is then start-to-publish
        }
        // T-505: a frame without its parts gets them here; one a part the picture lacks is not adopted (as a dropped
        // one: its change into the other slots' records)
        bool partsMiss = false;
        if (r >= 0 && gslot >= 0 && !xDropped && oldest.contentOnly) {
          {
            // (review C10) the rows outside the page white first, as the express lane does, so what lies beneath the
            // parts is kept as shown (the adoption below fills them again: the same pixels)
            const int fy = cr.frameYValid ? (int)cr.frameY : oldest.y;
            const long pe = (mLastContentH > 0) ? (long)((double)mLastContentH * oldest.zoom) - fy : (long)h;
            const long ab = std::min((long)h, std::max(0L, -(long)fy));
            if (ab > 0) memset(pixels, 0xff, (size_t)ab * w * 4);
            if (pe < h && pe >= 0) memset(pixels + (size_t)pe * w * 4, 0xff, (size_t)(h - pe) * w * 4);
          }
          {
            static uint32_t sPollN = 0;
            if (sPollN++ < 80 || (sPollN % 50) == 0)
              JIHAD_GPU_LOG("[jihad-gpu] cpu parts: poll slot %d (key 0x%x) job y %d win %d (the slot's %d), base slot %d y %ld\n",
                            gslot, (unsigned)oldest.key, oldest.y, oldest.win, gslot >= 0 ? mGpuSlotWin[gslot] : -1, oldest.srcSlot, oldest.srcY);
          }
          const int outcome = cpuPartsDress(gslot, pixels, cr, h, w, oldest.srcSlot, oldest.srcY, oldest.y, partsBufOf(oldest.token));
          if (outcome == kPartsDressed) {
            gpuPartsCpu = true;
          } else {
            partsMiss = true;
            cpuPartsRefused(outcome, cr.nStuck);
            mGpuSlotValid[gslot] = false; mSlotParts[gslot].kind = -1;
            gpuStaleAdd(gslot, il, ih, cr, cr.frameYValid ? (int)cr.frameY : oldest.y, oldest.x, oldest.zoom, w, h);
            nb = -1;
            mNeedsPaint = true;
          }
        }
        if (xDropped && gslot >= 0 && oldest.contentOnly) mSlotParts[gslot].kind = -1;   // its pixels lack the parts
        if (r >= 0 && gslot >= 0 && !xDropped && !partsMiss) {
          mGpuSlotValid[gslot] = true;
          if (!gpuPartsCpu) mSlotParts[gslot].kind = 0;   // (review C7) the kind with the record, not at the publish
          // round 115: the position the engine composed it at, when a scroll of the page's own moved it
          const int frameY = cr.frameYValid ? (int)cr.frameY : oldest.y;
          mGpuSlotX[gslot] = oldest.x; mGpuSlotY[gslot] = frameY; mGpuSlotZoom[gslot] = oldest.zoom;
          mGpuSlotW[gslot] = oldest.w; mGpuSlotH[gslot] = oldest.h;
          mGpuStaleLo[gslot] = mGpuStaleHi[gslot] = 0;   // everything the slot lacked was read
          mGpuStaleX0[gslot] = mGpuStaleX1[gslot] = 0;
          mGpuLatestSlot = gslot; mGpuLatestKey = oldest.key;   // round 113: the newest frame
          if (jihadExpressOn()) {
            // T-515: the express lane's base, if this is the newest composite; the card served
            mXPub.token = oldest.token; mXPub.slot = gslot; mXPub.key = oldest.key; mXPub.x = oldest.x;
            mXPub.y = cr.frameYValid ? (int)cr.frameY : oldest.y; mXPub.w = oldest.w; mXPub.h = oldest.h;
            mXPub.zoom = oldest.zoom; mXPub.fixedLo = cr.fixedLo; mXPub.fixedHi = cr.fixedHi;
            mXPub.cardX = oldest.x; mXPub.cardY = oldest.y + oldest.viewRow; mXPub.ms = jihadNowMs();
            mXMainPubMs = mXPub.ms;
            mXLastXPubMs = 0;
            mXCmdPub = oldest.cmdDone;
            {
              // the card's wait ends with a frame that took up its newest command (a frame from before
              // a zoom the main loop had not handled yet leaves the express lane to serve it)
              std::lock_guard<std::mutex> l(jihadWantLock());
              if (!mXWant.seq || mXCmdPub >= mXWant.cmdSeq) mXWaitSinceMs = 0;
              mXZoomNow = mZoom;
            }
          }
          mGpuStale2Lo[gslot] = mGpuStale2Hi[gslot] = 0;
          mGpuFixedLo = cr.fixedLo; mGpuFixedHi = cr.fixedHi;
          mGpuInvRows[mGpuInvRowsAt] = ih > il ? ih - il : 0;   // T-511: what the next frames likely change too
          mGpuInvRowsAt = (mGpuInvRowsAt + 1) % 3;
          // The other slots: the rows this frame's tree change touched are stale in them too
          // (gpuStaleAdd; round 91 made every tree change stale-whole, so an animated page read
          // whole frames every frame)
          gpuStaleAdd(gslot, il, ih, cr, frameY, oldest.x, oldest.zoom, w, h);
          gpuFinished = true;
          pubWin = oldest.win;   // T-517
          mGpuSlotWin[gslot] = oldest.win;
          mGpuSlotFixed[gslot] = cr.fixedHi > cr.fixedLo;   // (review)
          gpuT[0] = oldest.t0;
          mGpuJobX = oldest.x; mGpuJobY = frameY; mGpuJobZoom = oldest.zoom;
          mGpuJobViewRow = oldest.viewRow;   // T-507: where the card's view sits in this frame
          mGpuJobCr = cr;                    // T-544: its stuck rects, for the publish
          mGpuPubToken = oldest.token;   // T-527: the published job (earlier-posted express jobs not yet polled)
          if (mGpuCriticalPaintMs && oldest.t0 >= mGpuCriticalPaintMs) mGpuCriticalDone = true;   // T-527
          // T-505: the frame's rows outside the page (the overscan above the page's top or below its
          // end) white, as the adapter fills what is past a frame: nothing is drawn there, and a whole
          // composite left some of them the cleared black (a bounce at the top showed them)
          const long pageEnd = (mLastContentH > 0) ? (long)((double)mLastContentH * oldest.zoom) - frameY : (long)h;
          const long above = std::min((long)h, std::max(0L, -(long)frameY));
          if (above > 0) memset(pixels, 0xff, (size_t)above * w * 4);
          if (pageEnd < h && pageEnd >= 0) memset(pixels + (size_t)pageEnd * w * 4, 0xff, (size_t)(h - pageEnd) * w * 4);
          const int pageLo = (int)above, pageHi = (int)std::max(above, std::min((long)h, pageEnd));
          // JIHAD_GPU_VERIFY=1 (device rounds): after a partial job, the same frame composed whole
          // into scratch and compared row by row; the runs of rows that differ are logged, so a
          // wrong shift, band or header shows as such
          static const bool sVerify = getenv("JIHAD_GPU_VERIFY") != nullptr;
          // (a late reference, composed here, not of a frame made at another zoom than the card's
          // now: it uses the current view, so a frame from before a zoom change would compare as all
          // wrong; the reference composed behind the job has the job's own view)
          // (T-697: no late reference with a job posted behind this one: it would be composed after that one, on its tree)
          if (sVerify && (oldest.askHi - oldest.askLo < h || oldest.shift) && (oldest.vToken || oldest.zoom == mZoom) &&
              (oldest.vToken || mGpuJobs.empty() || !mGpuJobs[0].overBase)) {
            static std::vector<unsigned char> sScratch;
            const size_t bytes = (size_t)w * h * 4;
            const unsigned char* refPx = nullptr;
            int r2 = -1;
            const double vz = (mZoom >= 0.05 && mZoom <= 20.0) ? mZoom : 1.0;
            const int viewRowNow = mGpuViewRow;   // T-505: the job's own view row for its composite
            if (oldest.vToken) {
              // T-513: the reference composed right behind the job, on its layer tree (gpuJobStart)
              unsigned char* ref = sVerifyRef[oldest.vBuf].buf.data();
              GoannaRenderPage::ComposeResult vr;
              const int64_t t0 = jihadNowMs();
              while ((r2 = mPage->ComposePoll(oldest.vToken, ref, &vr)) <= -2 && jihadNowMs() - t0 < 800) usleep(1000);
              if (r2 > -2) vrf.taken = true;   // done: back to the pool once compared (vrf)
              refPx = ref;
              // T-605: a reference composed on a newer tree (a layer transaction between the job and it) is not this
              // frame's: the page's load made such pairs at the top of desktop Wikipedia, read as ~790 wrong rows
              if (r2 >= 0 && cr.treeSeqKnown && vr.treeSeqKnown && cr.treeSeq != vr.treeSeq) {
                verifyNotComparable("", gslot, oldest.y, cr.treeSeq, vr.treeSeq);
                r2 = -10;   // compared no further (below: not counted as a frame verified)
              }
            } else {
              if (sScratch.size() < bytes) sScratch.resize(bytes);
              refPx = sScratch.data();
              // the whole composite at the JOB's scroll (the pan has moved on since), then the
              // card's current scroll again
              mGpuViewRow = oldest.viewRow; gpuSetView(vz, mGpuViewRX, mGpuViewRY);
              mPage->SetGpuScroll(oldest.x / vz, (oldest.y + oldest.viewRow) / vz, true);
              const uint32_t vt = mPage->ComposeStart(sScratch.data(), bytes, 0, h, 0, 0, 0, nullptr, 0, false, true);   // T-503: a verify composite
              if (vt) mXLastPostToken = vt;   // T-515: the newest composite is not a published frame
              if (vt) {
                GoannaRenderPage::ComposeResult vr;
                const int64_t t0 = jihadNowMs();
                while ((r2 = mPage->ComposePoll(vt, sScratch.data(), &vr)) <= -2 && jihadNowMs() - t0 < 800) usleep(1000);
                if (r2 <= -2) mPage->ComposeForget(vt);
              }
              mPage->SetGpuScroll(mAdapterScrollX / vz, mAdapterScrollY / vz, true);
              mGpuViewRow = viewRowNow; gpuSetView(vz, mGpuViewRX, mGpuViewRY);
            }
            if (r2 >= 0) {
              verifyCompare("", gslot, oldest.y, oldest.shift, oldest.askLo, oldest.askHi, oldest.ask2Lo, oldest.ask2Hi, pixels, refPx, w, h, pageLo, pageHi);
            } else if (r2 == -10) {
              // T-605: skipped, logged by verifyNotComparable
            } else {
              JIHAD_GPU_LOG("[jihad-gpu] verify: the whole composite did not finish (%d)\n", r2);
            }
            // verify 2: the compositor against itself. The whole frame at (y - shift), shifted
            // by the job's shift the way the slot was, against the whole frame at y: equal rows
            // mean the content moves one frame row per card px, so a slot shifted right would
            // match; rows that differ mean the compositor's scroll is not the card's. (T-513: with
            // the late reference only: its own composite is late too, and the two compare alike)
            if (r2 >= 0 && !oldest.vToken && oldest.shift > 0 && oldest.shift < h) {
              static std::vector<unsigned char> sBefore;
              if (sBefore.size() < bytes) sBefore.resize(bytes);
              mGpuViewRow = oldest.viewRow; gpuSetView(vz, mGpuViewRX, mGpuViewRY);
              mPage->SetGpuScroll(oldest.x / vz, (oldest.y + oldest.viewRow - oldest.shift) / vz, true);
              const uint32_t vt2 = mPage->ComposeStart(sBefore.data(), bytes, 0, h, 0, 0, 0, nullptr, 0, false, true);
              if (vt2) mXLastPostToken = vt2;   // T-515
              int r3 = -1;
              if (vt2) {
                GoannaRenderPage::ComposeResult vr2;
                const int64_t t0 = jihadNowMs();
                while ((r3 = mPage->ComposePoll(vt2, sBefore.data(), &vr2)) <= -2 && jihadNowMs() - t0 < 800) usleep(1000);
                if (r3 <= -2) mPage->ComposeForget(vt2);
              }
              mPage->SetGpuScroll(mAdapterScrollX / vz, mAdapterScrollY / vz, true);
              mGpuViewRow = viewRowNow; gpuSetView(vz, mGpuViewRX, mGpuViewRY);
              if (r3 >= 0) {
                const size_t stride = (size_t)w * 4;
                std::string runs; int nRuns = 0, bad = 0;
                for (int r = 0; r + oldest.shift < h; ) {
                  if (memcmp(sBefore.data() + (size_t)(r + oldest.shift) * stride, refPx + (size_t)r * stride, stride) == 0) { ++r; continue; }
                  int r0 = r;
                  while (r + oldest.shift < h && memcmp(sBefore.data() + (size_t)(r + oldest.shift) * stride, refPx + (size_t)r * stride, stride) != 0) ++r;
                  bad += r - r0;
                  if (nRuns++ < 8) { char b[48]; snprintf(b, sizeof b, " %d..%d", r0, r); runs += b; }
                }
                JIHAD_GPU_LOG("[jihad-gpu] verify2 (whole at %d shifted %ld vs whole at %d): %d rows differ in %d runs:%s%s\n",
                        oldest.y - (int)oldest.shift, oldest.shift, oldest.y, bad, nRuns, runs.c_str(), nRuns > 8 ? " ..." : "");
                // JIHAD_GPU_VERIFY_DUMP=<n>: the nth pair written raw (BGRA) for a look by eye
                static const long sDumpAt = getenv("JIHAD_GPU_VERIFY_DUMP") ? atol(getenv("JIHAD_GPU_VERIFY_DUMP")) : 0;
                static long sPair = 0;
                if (sDumpAt > 0 && ++sPair == sDumpAt) {
                  FILE* f1 = fopen("/tmp/v2-before.raw", "wb"); if (f1) { fwrite(sBefore.data(), 1, bytes, f1); fclose(f1); }
                  FILE* f2 = fopen("/tmp/v2-at.raw", "wb"); if (f2) { fwrite(refPx, 1, bytes, f2); fclose(f2); }
                  FILE* f3 = fopen("/tmp/v2-slot.raw", "wb"); if (f3) { fwrite(pixels, 1, bytes, f3); fclose(f3); }
                  JIHAD_GPU_LOG("[jihad-gpu] verify2 pair %ld dumped: whole at %d, whole at %d, the slot (shift %ld)\n", sPair, oldest.y - (int)oldest.shift, oldest.y, oldest.shift);
                }
              }
            }
          }
        }
      }
    } else {
      nb = mPage->ReadPixels(pixels, segSize - hdr);
    }
    gpuT[1] = jihadNowMs();
  }

  // A XUL popup (about:addons tools menu, a context menu) is a SEPARATE display root,
  // so nothing above can have drawn it — composite any open one over the frame we just
  // painted, at the same origin/zoom. Costs one popup-manager query when none is open,
  // which is the normal case. Must come AFTER the band overlay: that overlay rewrites
  // the visible rows and would erase a popup drawn before it.
  int popupsDrawn = 0;
  if (nb >= 0) {
    gpuT[2] = jihadNowMs();
    // T-507: a GPU frame was composed at its job's position and zoom (the tick's may have moved on)
    const double pz = gpuFinished ? mGpuJobZoom : Zeff;
    const int px = gpuFinished ? mGpuJobX : paintedX, py = gpuFinished ? mGpuJobY : paintedTop;
    int popups = mPage->CompositePopups(pixels, paintedW * 4, paintedW, paintedH,
                                        (double)px / pz, (double)py / pz, pz);
    popupsDrawn = popups;
    mXSnap.popups = popups > 0;   // T-515: the express lane draws no popups: none while one is open
    if (popups > 0) {
      fprintf(stderr, "[jihad-bs] composited %d popup(s) over the frame\n", popups);
      // A popup is content: an otherwise-blank frame carrying one must not be
      // suppressed as "blank over good" below.
      if (nb == 0) nb = 1;
    }
  }

  oi->bufferWidth = w; oi->bufferHeight = paintedH;     // bufferWidth: the VIEWPORT's width
  oi->contentZoom = Zeff;
  oi->renderedX = paintedX; oi->renderedY = paintedTop;
  oi->renderedWidth = paintedW; oi->renderedHeight = paintedH;
  // Record the painted region for the coverage-aware repaint skip (setScrollPosition).
  mPaintedX = paintedX; mPaintedW = paintedW;
  mPaintedLo = paintedTop; mPaintedHi = (long)paintedTop + paintedH;
  mPaintedZoom = Zeff;
  if (gpuFinished) {
    // T-502: the frame was composed for the geometry the job STARTED with; a scroll or zoom
    // since then belongs to the next frame, and the adapter places this one by these values.
    oi->contentZoom = mGpuJobZoom;
    oi->renderedX = mGpuJobX; oi->renderedY = mGpuJobY;
    mPaintedX = mGpuJobX; mPaintedLo = mGpuJobY; mPaintedHi = (long)mGpuJobY + paintedH;
    mPaintedZoom = mGpuJobZoom;
  }
  // NB: what this buffer now holds is recorded LOWER DOWN, past the blank-over-good
  // suppression — see the comment there. Recording it here marked a frame that is about to
  // be REJECTED as blank as "holds a complete frame", and the next tick's damage-only
  // repaint then blitted one live rectangle into that white buffer and published it,
  // laundering the exact white flash the suppression exists to prevent.
  mLastPaintDoneMs = jihadNowMs();   // pan-cadence refresh reference
  gJihadPaintDone++;
  JihadRecordFrameGap(mLastPaintDoneMs);
  static const char* sZoomDump = getenv("JIHAD_GPU_ZOOM_DUMP");
  if (sZoomDump && nb > 0 && mPage->GpuPath() && mGpuZoomDumpN >= 1 && mGpuZoomDumpN <= (strcmp(sZoomDump, "log") ? 6 : 60) &&
      jihadNowMs() - mGpuZoomCmdMs < 3000 && fabs(oi->contentZoom - mGpuZoom) < 1e-6) {
    // T-504 device rounds (JIHAD_GPU_ZOOM_DUMP=<path>): every frame at the new zoom published in the
    // 3 s after a zoom, as the adapter will read it, rewritten to <path>.<n> (n: the zoom's number,
    // up to six): the file ends as the frame the card shows at rest, and the log says when it came
    // (cavekit-gpu-rendering R6: the card covered within 500 ms of the gesture)
    char path[512];
    snprintf(path, sizeof path, "%s.%d", sZoomDump, mGpuZoomDumpN);
    jihadZoomDumpSeq(path, sizeof path, 'm', mGpuZoomDumpN);   // T-527: JIHAD_GPU_ZOOM_DUMP_SEQ=1
    // T-515: with the express lane, also from when the card's zoom ARRIVED (the reader thread): the
    // main loop may have taken it up only after the page's script let go
    char arrived[64] = "";
    if (jihadExpressOn()) {
      int64_t zMs; { std::lock_guard<std::mutex> l(jihadWantLock()); zMs = mXZoomWantMs; }
      if (zMs) snprintf(arrived, sizeof arrived, ", %ld ms after it arrived", (long)(jihadNowMs() - zMs));
    }
    // JIHAD_GPU_ZOOM_DUMP=log: the timeline only (a frame is 3-4 MB of the device's 40 MB /tmp)
    const bool logOnly = strcmp(sZoomDump, "log") == 0;
    FILE* f = logOnly ? nullptr : fopen(path, "wb");
    if (f) { fwrite(pixels, 1, (size_t)paintedW * paintedH * 4, f); fclose(f); }
    if (f || logOnly) {
             JIHAD_GPU_LOG("[jihad-gpu] zoom frame written: %s (%dx%d at zoom %.4f, %ld ms after the zoom%s, x %d y %d)\n",
                     path, paintedW, paintedH, oi->contentZoom, (long)(jihadNowMs() - mGpuZoomCmdMs), arrived, oi->renderedX, oi->renderedY); }
  }
  if (nb >= 0 && mPage->GpuPath()) {
    // T-502 device rounds: the buffer as the adapter will read it (JIHAD_GPU_DUMP2=<path>, the 5th frame)
    static const char* sDump2 = getenv("JIHAD_GPU_DUMP2");
    static bool sDumped2 = false;
    if (sDump2 && !sDumped2 && nb > 0) {
      sDumped2 = true;
      FILE* f = fopen(sDump2, "wb");
      if (f) { fwrite(pixels, 1, (size_t)paintedW * paintedH * 4, f); fclose(f);
               JIHAD_GPU_LOG("[jihad-gpu] frame dumped before painted: %s (%dx%d, key 0x%x)\n", sDump2, paintedW, paintedH, (unsigned)mActiveKey); }
    }
  }
  if (nb >= 0) {
    jihadTimelineFirstPainted();
    // The new page's first content frame, timed from the load's start (the card's open, back,
    // forward or reload): what "slow to appear" is, read by the suite (cavekit-mojo-ui.md R6).
    if (nb > 0 && mNavPaintOwed) {
      mNavPaintOwed = false;
      fprintf(stderr, "[jihad-bs] nav: first paint %ld ms after the load started\n", (long)(jihadNowMs() - mNavStartMs));
    }
    fprintf(stderr, "[jihad-bs] painted shmid=0x%x bytes=%ld (%dx%d top=%d band=%ld left=%d) mZoom=%.4f contentZoom=%.4f ms=%ld"
                    " rows new=%ld copied=%ld%s\n",
            (unsigned)mActiveKey, nb, paintedW, paintedH, paintedTop, bandY, paintedX, mZoom,
            oi->contentZoom, (long)(jihadNowMs() - paintT0), rowsRendered, rowsCopied,
            maintKind == 1 ? " (grow)" : maintKind == 2 ? " (sweep)" : "");
    if (mPage->GpuPath() && gpuT[0]) {
      // T-502: where the frame's time goes on the compositor path (every 50th frame)
      static uint32_t sN = 0;
      if ((sN++ % 50) == 0)
        JIHAD_GPU_LOG("[jihad-gpu] daemon frame: before read %ld ms, read (compose) %ld ms, between %ld ms, popups+publish %ld ms\n",
                (long)(gpuT[0] - paintT0), (long)(gpuT[1] - gpuT[0]), (long)(gpuT[2] - gpuT[1]), (long)(jihadNowMs() - gpuT[2]));
    }
    // Debug: dump each NON-EMPTY painted frame to a PPM so we can see exactly what
    // the engine rendered (text vs blank) independent of the adapter's blit. The
    // first paint after connect is empty (nb==0, blank buffer); guarding on nb>0
    // (not a once-only flag) makes frame.ppm hold the latest real content frame &mdash;
    // including repaints after in-page JS runs (e.g. navigator.userAgent). Env-gated.
    // $JIHAD_DUMP: unset = off (the default; a dump costs ~2.2 MB of fputc per
    // paint). "1" writes <state>/frame.ppm — /var/palm/jihad/$V/frame.ppm on the
    // device, NEVER the old /media/internal/jihad/frame.ppm (T-057, R8: the user's
    // vfat volume is not ours to write). Resolved once: getenv + the state-dir
    // derivation must not run on every paint.
    // A thumbnail someone asked for (requestThumbnail): the part of this frame the card is
    // showing — the viewport band, not the off-screen strips — scaled down and written as a
    // PNG. Taken from a real, non-empty frame, so it is what the user was looking at.
    if (!mThumbPath.empty() && nb > 0) {
      // T-507: on the GPU path the view sits mGpuJobViewRow rows down the frame (the overscan)
      const long tr = region ? bandRow : (gpuFinished ? (long)mGpuJobViewRow : 0);
      long rows = (long)paintedH - tr; if (rows > h) rows = h;
      const std::string out = mThumbPath; mThumbPath.clear();
      bool ok = false;
      if (rows > 0 && paintedW == w) {
        ok = writeThumbnail(pixels + (size_t)tr * w * 4, w, (int)rows, out);
      } else if (rows > 0) {
        // A region wider than the viewport: the thumbnail writer reads w-wide rows, so give
        // it the visible columns on their own.
        std::vector<unsigned char> band((size_t)w * rows * 4);
        for (long y = 0; y < rows; ++y)
          memcpy(&band[(size_t)y * w * 4], pixels + ((size_t)(tr + y) * paintedW + bandCol) * 4, (size_t)w * 4);
        ok = writeThumbnail(band.data(), w, (int)rows, out);
      }
      fprintf(stderr, "[jihad-bs] thumbnail %s -> %s\n", ok ? "written" : "FAILED", out.c_str());
    }
    static const std::string dumpPath = jihad::RuntimeResolvePath(getenv("JIHAD_DUMP"), "frame.ppm");
    // ...or ONE frame, on request: create <state>/dump-request and the next non-empty frame
    // is written to /tmp (RAM — a 4096-row frame is 9 MB and /var is a 62 MB partition) and
    // the request removed. This is how a composed frame's OFF-SCREEN rows are looked at: no
    // screenshot shows them, and the environment variable means editing a generated job on
    // the root filesystem. The request lives in the state directory, which only root writes.
    static const std::string dumpReq = jihad::RuntimeStateDir().empty()
        ? std::string() : jihad::RuntimeStateDir() + "/dump-request";
    bool dumpOnce = nb > 0 && !dumpReq.empty() && access(dumpReq.c_str(), F_OK) == 0;
    if (dumpOnce) {
      // /tmp is a 40 MB RAM disk the whole system uses (it was filled once by dumps left
      // lying there, and nothing on the device could write a temporary file until they
      // were removed). Replace the previous dump, and refuse unless what is free afterwards
      // is twice what this one needs.
      unlink(dumpReq.c_str());
      unlink("/tmp/jihad-frame.ppm");
      struct statvfs vfs;
      const unsigned long long need = (unsigned long long)paintedW * paintedH * 3 + 32;
      if (statvfs("/tmp", &vfs) != 0 || (unsigned long long)vfs.f_bavail * vfs.f_frsize < 2 * need) {
        fprintf(stderr, "[jihad-bs] frame dump refused: /tmp has too little room for %llu bytes\n", need);
        dumpOnce = false;
      }
    }
    const std::string outPath = dumpOnce ? std::string("/tmp/jihad-frame.ppm") : dumpPath;
    if (!outPath.empty() && nb > 0) {
      int dfd = open(outPath.c_str(), O_WRONLY | O_CREAT | O_TRUNC | O_NOFOLLOW, 0644);
      FILE* f = dfd >= 0 ? fdopen(dfd, "wb") : nullptr;
      if (!f && dfd >= 0) close(dfd);
      if (f) {
        fprintf(f, "P6\n%d %d\n255\n", paintedW, paintedH);     // buffer is BGRA -> write RGB
        std::vector<unsigned char> line((size_t)paintedW * 3);
        for (long y = 0; y < (long)paintedH; ++y) {
          const unsigned char* p = pixels + (size_t)y * paintedW * 4;
          for (int x = 0; x < paintedW; ++x) {
            line[(size_t)x * 3] = p[(size_t)x * 4 + 2];
            line[(size_t)x * 3 + 1] = p[(size_t)x * 4 + 1];
            line[(size_t)x * 3 + 2] = p[(size_t)x * 4];
          }
          fwrite(line.data(), 1, line.size(), f);
        }
        fclose(f);
        // Pin 0644 rather than inherit the daemon's umask (T-057 (d): root-owned
        // 0755 dirs / 0644 files — never a world-writable artifact).
        chmod(outPath.c_str(), 0644);
        fprintf(stderr, "[jihad-bs] dumped frame -> %s (%dx%d top=%d left=%d bandRow=%ld bandCol=%ld)\n",
                outPath.c_str(), paintedW, paintedH, paintedTop, paintedX, region ? bandRow : 0L,
                region ? bandCol : 0L);
      }
    }
  }
  // Every path that returns WITHOUT publishing must also drop this slot's frame record.
  // Otherwise a record from two frames ago keeps the slot eligible for a damage-only
  // repaint into a buffer whose current contents we did not write.
  // T-697: a frame not published with a job posted behind it on its own slot (JIHAD_GPU_OVERLAP): that job's slot is
  // the active key now, so its poll takes it (kept or dropped by its own check) instead of the slot test draining it
  auto overNext = [&]() { if (!mGpuJobs.empty() && mGpuJobs[0].overBase) mActiveKey = mGpuJobs[0].key; };
  if (nb < 0) { invalidateBufRecord(); overNext(); return; }
  // Blank-over-good suppression (review #7 P1): a mid-reflow render fills the target white
  // (nb==0). Do NOT push that over a previously-good frame — keep the last valid frame on
  // screen and retry next tick (leave mNeedsPaint set, do NOT flip the active buffer). This
  // removes the resize/rotation/navigation white-flash. Only a genuinely-never-rendered page
  // (mHadContent==false) blits a blank frame.
  if (nb == 0 && region && mHadContent) {
    // The visible band is blank but the strips may carry real content (scrolled into a
    // white gap / white footer). Suppressing on the band alone would re-render the full
    // tall region every tick forever and publish none of them (review 2026-08-02 F8) —
    // sample the strips (every 8th row, every 4th px) and publish if anything is there.
    for (long y = 0; y < (long)paintedH && nb == 0; y += 8) {
      if (y >= bandRow && y < bandRow + h) continue;    // the band was already counted
      unsigned char* row = pixels + (size_t)y * paintedW * 4;
      for (int x = 0; x < paintedW; x += 4) {
        unsigned char* p = row + (size_t)x * 4;
        if (!(p[0] > 240 && p[1] > 240 && p[2] > 240)) { nb = 1; break; }
      }
    }
  }
  // A GENUINELY blank page must settle (cavekit-offscreen-rendering.md R8, 2026-10-01).
  //
  // The suppression above is right about a blank that is TRANSIENT — a mid-load or mid-reflow
  // render over a good frame — and it used to assume every blank was: it returned with
  // mNeedsPaint still set, unconditionally, so the next tick re-rendered the whole viewport and
  // refused it again. On a document that is blank on purpose that never ends: device-measured
  // on about:blank, 663 full ~35 ms paints in 30 s, forever, each logging a line (~210 MB/day
  // into a 62 MB /var). about:blank is an allowlisted home page, so a user setting selects it.
  //
  // Two changes, and the white-flash protection survives both:
  //  - A blank is transient only WHILE THE LOAD IS RUNNING. Once the load is done and the frame
  //    has stayed blank for kJihadBlankSettleMs, the blank IS the page: publish it once and
  //    stop. A blank arriving during a load is still never published over the good frame.
  //  - While it is still being suppressed, retry on a kJihadBlankRetryMs grid rather than every
  //    tick — a load stalled on a blank document must not cost a full render per tick either.
  if (nb > 0) {
    mHadContent = true;
    mBlankSinceMs = 0; mBlankRetryAtMs = 0;
  } else if (nb == 0 && mHadContent) {
    const int64_t now = jihadNowMs();
    if (!mLoadWasDone) mBlankSinceMs = 0;            // still loading: transient by definition
    else if (!mBlankSinceMs) mBlankSinceMs = now;
    if (!(mBlankSinceMs && now - mBlankSinceMs >= kJihadBlankSettleMs)) {
      // mNeedsPaint stays true -> retried until content lands or the blank settles. The record
      // must go too: this buffer holds white, and a damage-only repaint into it would publish
      // that white.
      invalidateBufRecord();
      overNext();   // T-697
      mBlankRetryAtMs = now + kJihadBlankRetryMs;
      return;
    }
    fprintf(stderr, "[jihad-bs] blank frame settled after %lld ms — publishing it (the page is blank)\n",
            (long long)(now - mBlankSinceMs));
    mBlankSinceMs = 0; mBlankRetryAtMs = 0;
  }

  // Record what this buffer now holds, so a later damage-only repaint can prove it is
  // painting into a complete frame of the same geometry. Deliberately HERE — past every
  // early return above — so only a frame that is actually about to be published can become
  // the base for a partial paint.
  //
  // valid = (nb > 0), not (nb >= 0): the only nb==0 frames that reach this point are the
  // genuinely-never-rendered first one (mHadContent still false) and a settled blank page
  // (above). Both are blank buffers and must never be a partial-paint base.
  //
  // bandRow only means anything when the tall-region render ran. In the fallback the frame
  // was read to buffer row 0 (ReadPixels(pixels, ...)) while bandRow still holds the tall
  // computation, and recording that would offset every later damage rect by it.
  {
    int fs = slotForKey(mActiveKey);
    if (fs >= 0) {
      mBufFull[fs].valid = (nb > 0) && pubWin == 0;   // T-517: a GPU frame in a window is no software repaint's base
      mBufFull[fs].w = w; mBufFull[fs].h = h; mBufFull[fs].zeff = Zeff;
      mBufFull[fs].scrollX = mAdapterScrollX; mBufFull[fs].scrollY = mAdapterScrollY;
      mBufFull[fs].paintedX = paintedX; mBufFull[fs].paintedTop = paintedTop;
      mBufFull[fs].paintedH = paintedH; mBufFull[fs].bandRow = region ? bandRow : 0;
      mBufFull[fs].paintedW = paintedW; mBufFull[fs].bandCol = region ? bandCol : 0;
      mBufFull[fs].docId = docId;
      // A popup drawn over this frame is in its pixels, band and strips alike, and a later
      // frame must not copy it: such a frame is nobody's source.
      mBufFull[fs].overlay = popupsDrawn > 0;
      // Off-screen rows identical to the source's keep its generation, so three buffers
      // that were copied one from another all count as current (the fast path's test). A
      // frame with NO off-screen rows (the viewport only: a page no taller than the screen)
      // renders no strips, so it makes nobody's strips older — it must not bump the
      // generation. It did, on every frame, and so on a short page with a plugin every frame
      // took the full path: the other buffers always looked stale (device 2026-10-06,
      // jihad-anim.swf: partial=0 of 32 frames, paint ~25 ms, 15-16 fps).
      mBufFull[fs].stripGen = !region ? mStripGen
                            : (src && !fresh && !stripsChanged) ? src->stripGen : ++mStripGen;
      mLatestSlot = (nb > 0) ? fs : -1;
      // Another step is owed only if this frame can be built on — otherwise each "step"
      // would be a first frame again, for ever.
      mGrowOwed = growOwed && nb > 0 && docId != 0 && !mBufFull[fs].overlay &&
                  !(maintKind == 1 && rowsCopied == 0);
      if (fresh) { mSweepLeft = 0; mSweepRow = 0; }                 // nothing here is old
      // Owed a sweep: a frame that reacted to a change of unknown or large extent. Not one
      // that was painted only because the viewport moved — nothing changed for that.
      else if (maintKind == 0 && hadDamage && !smallDamage) mSweepLeft = paintedH;
      if (maintKind == 2) {
        // Keep a sweep step short: the daemon hears nothing while it renders. And once a
        // sweep has gone all the way round, leave the page alone for a while — one that
        // changes every few seconds must not be swept continuously.
        const long took = (long)(jihadNowMs() - paintT0);
        if (took > 200 && mSweepStep > 128) mSweepStep /= 2;
        else if (took < 70 && mSweepStep < 1024) mSweepStep *= 2;
        if (mSweepLeft <= 0) mSweepNotBeforeMs = jihadNowMs() + 8000;
      }
      // A full paint repainted the whole band: this buffer is completely current, so it has no
      // pending per-buffer damage. (dmgValid is cleared even when valid=false — a blank buffer
      // has nothing to catch up either.)
      clearBufDamage(fs);
    }
  }

  // T-504: a GPU frame made for an older zoom than the card's now (a job already in flight when
  // the zoom came) does not settle the paint: one at the new zoom is still owed. Clearing it here
  // left a zoom out with no frame until something else asked for one (975 ms on Wikipedia).
  {
    // the effective zoom the jobs run at (a near-1 fit renders at 1x: see Zeff in the paint)
    const double zNow = (mZoom >= 0.99 && mZoom <= 1.01) ? 1.0 : ((mZoom >= 0.05 && mZoom <= 20.0) ? mZoom : 1.0);
    mNeedsPaint = mPage && mPage->GpuPath() && fabs(mGpuJobZoom - zNow) > 1e-6;
  }
  // Anything that changed the pixels may have changed the SCROLLABLE SIZE too, and until
  // 2026-08-06 only a load completion or a resize ever re-measured it. A page that rebuilds
  // its own content after load — about:preferences swapping panes is the case that was
  // reported, but any script-driven show/hide does it — kept the adapter's original content
  // size, and the adapter decides from that whether there is anything to scroll. The dirty
  // flag is NOT a reliable trigger here (measured: the pane swap repaints without it), so
  // this hangs off the paint, which by definition happened. Drained on the next pump tick,
  // and emitGeometry only emits when the size really changed.
  mGeometryDirty = true;
  {
    // T-502 device rounds: the publish tick's time after the frame came in, around the message
    const int64_t a = jihadNowMs();
    {
      // T-517: the frame's window (a GPU frame's; the software path's start at 0); T-527: and what
      // changed since the frame before, when every composite since is known
      long dirty[4];
      const bool earlier = (mXJob.on && (int32_t)(mXJob.token - mGpuPubToken) < 0) ||
                           (mXJob2.on && (int32_t)(mXJob2.token - mGpuPubToken) < 0);
      const bool partial = gpuFinished &&
          pubDirtyTake(mGpuJobX, mGpuJobY, paintedW, paintedH, mGpuJobZoom, mLastContentH, popupsDrawn > 0, earlier, dirty);
      if (!gpuFinished) { pubDirtyAll(); mPubZoom = -1.0; }
      // T-544: a GPU frame of the view's width and no popup over it says what is stuck in it
      const bool stuckOk = gpuFinished && paintedW == w && popupsDrawn == 0;
      publishWindow(mActiveKey, pubWin, partial ? dirty : nullptr, stuckOk ? &mGpuJobCr : nullptr, mGpuJobViewRow,
                    gpuPartsCpu ? slotForKey(mActiveKey) : -1);   // T-568: its dress's beneath
    }
    { const int ps = slotForKey(mActiveKey); if (ps >= 0) mSlotParts[ps].kind = gpuFinished ? (gpuPartsCpu ? 1 : 0) : -1; }   // T-505: whose parts
    if (!(gpuFinished && jihadNoPublish())) { mSink.msgPainted(mActiveKey); noteShown(mActiveKey); }
    if (gpuFinished && jihadGpuOverlapOn()) gpuOverlapNote();   // T-697: the rate-limited line
    const int64_t b = jihadNowMs();
    jihadTimelinePublish("main", gpuFinished ? paintT0 : 0, gpuFinished ? mGpuJobY : paintedTop, oi->contentZoom);
    static int sN = 0;
    if (mGpuDoneMs && sN++ < 40)
      JIHAD_GPU_LOG("[jihad-gpu] publish: %ld ms from the frame's arrival to the message, msgPainted %ld ms\n",
              (long)(a - mGpuDoneMs), (long)(b - a));
    mGpuDoneMs = 0;
  }
  if (mGpuZoomHoldMs && mPage && mPage->GpuPath() && mGpuJobZoom == mGpuZoomHoldZ) gpuZoomRelease("the first frame at the new zoom is out");
  // This buffer is now the adapter's until it returns it (F-211). Mark it in flight so a
  // subsequent paint won't overwrite it mid-blit, and record when for the timeout valve.
  {
    int ps = slotForKey(mActiveKey);
    if (ps >= 0) { mInFlight[ps] = true; mPaintMs[ps] = jihadNowMs(); }
  }
  // Double buffer: next paint targets the other segment. The adapter holds one buffer at a
  // time and returns the previous one on the next msgPainted, so alternating keeps a free
  // buffer available; the in-flight gate above blocks reuse until that return arrives.
  mActiveKey = nextBufferKey();
  if (gpuFinished && !mGpuJobs.empty()) mActiveKey = mGpuJobs[0].key;   // T-502: the next publish is the next job's slot
  if (gpuRestart) {
    // T-502: start the next frame on this tick, into the next slot (or on the adapter's
    // return if that slot is still out), instead of a tick later.
    mNeedsPaint = true;
    if (!mGpuRestarting) {
      mGpuRestarting = true;
      paintToSharedBuffer();
      mGpuRestarting = false;
    }
  }
}

} // namespace jihad
