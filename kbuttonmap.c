#include <errno.h>
#include <fcntl.h>
#include <linux/input.h>
#include <linux/uinput.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

#define PRGM_NAME "kbuttonmap"

#define MAX_KEYCODE 1024

// default config file path
#define CONFIG_PATH "/mnt/us/keyfilter.conf"

// input devices

#define INPUT_TEQ_KEYPAD "/dev/input/event0"
#define INPUT_FIVEWAY "/dev/input/event1"

// key codes

#define KEYCODE_LEFT_PAGE_PREV 193
#define KEYCODE_LEFT_PAGE_NEXT 104
#define KEYCODE_RIGHT_PAGE_PREV 109
#define KEYCODE_RIGHT_PAGE_NEXT 191
#define KEYCODE_BACK 158
#define KEYCODE_KEYB 29
#define KEYCODE_MENU 139
#define KEYCODE_HOME 102

// meta key codes
#define KEYCODE_META_START 4
#define KEYCODE_META_END 0

/**
 * Array of boolean bit switches. Index is keycode.
 */
static unsigned char blocked[MAX_KEYCODE];
/**
 * Update `blocked` for each bit switch index in given config file path.
 */
static void load_blocklist(const char *path)
{
  FILE *f = fopen(path, "r");
  if (!f)
  {
    fprintf(stderr, "No config at %s (ok). Using empty blocklist.\n", path);
    return;
  }

  char line[256];
  while (fgets(line, sizeof(line), f))
  {
    // strip comments
    char *hash = strchr(line, '#');
    if (hash) *hash = '\0';

    // parse integer
    char *end = NULL;
    long code = strtol(line, &end, 10);

    if (end == line) continue; // no number

    if (code >= 0 && code < MAX_KEYCODE) blocked[code] = 1;
  }

  fclose(f);
}

/**
 * Whether given key code is blocked.
 */
static int is_blocked(unsigned int code)
{
  return (code < MAX_KEYCODE) ? blocked[code] : 0;
}

/**
 * Create virtual input device that receives the non captured source input events. 
 * 
 * **DEPRECATED** Input events are instead remapped through same physical input device.
 */
static int setup_uinput_keyboard(void)
{
  int ufd = open("/dev/uinput", O_WRONLY | O_NONBLOCK);
  if (ufd < 0) ufd = open("/dev/input/uinput", O_WRONLY | O_NONBLOCK);
  if (ufd < 0)
  {
    perror("failed to open uinput");
    return -1;
  }

  // Enable what we will emit
  if (ioctl(ufd, UI_SET_EVBIT, EV_KEY) < 0) perror("UI_SET_EVBIT EV_KEY");
  if (ioctl(ufd, UI_SET_EVBIT, EV_SYN) < 0) perror("UI_SET_EVBIT EV_SYN");

  // Optional: forward scan codes if your system cares (safe to enable)
  ioctl(ufd, UI_SET_EVBIT, EV_MSC);
  ioctl(ufd, UI_SET_MSCBIT, MSC_SCAN);

  // Enable a reasonable set of keys.
  // TODO refine keyset enable by querying source device EVIOCGBIT
  // TODO explain 256,512 with named refs
  for (int k = 0; k < 256; k++) ioctl(ufd, UI_SET_KEYBIT, k);
  for (int k = 256; k < 512; k++) ioctl(ufd, UI_SET_KEYBIT, k);

  struct uinput_user_dev uidev;
  memset(&uidev, 0, sizeof(uidev));
  // create virtual input device
  snprintf(uidev.name, UINPUT_MAX_NAME_SIZE, PRGM_NAME);
  uidev.id.bustype = BUS_HOST;
  uidev.id.vendor = 0x1;
  uidev.id.product = 0x1;
  uidev.id.version = 1;

  if (write(ufd, &uidev, sizeof(uidev)) < 0)
  {
    perror("write uinput_user_dev");
    close(ufd);
    return -1;
  }
  if (ioctl(ufd, UI_DEV_CREATE) < 0)
  {
    perror("UI_DEV_CREATE");
    close(ufd);
    return -1;
  }

  usleep(200 * 1000);
  return ufd;
}

static int write_ev(int fd, const struct input_event *ev)
{
  ssize_t n = write(fd, ev, sizeof(*ev));
  return (n == (ssize_t)sizeof(*ev)) ? 0 : -1;
}

static int parse_u32(const char *s, unsigned int *out) {
  char *end = NULL;
  errno = 0;
  unsigned long v = strtoul(s, &end, 0); // accepts 0x.. or decimal
  if (errno || end == s || *end != '\0' || v > 0xFFFFFFFFUL) return -1;
  *out = (unsigned int) v;
  return 0;
}

static int get_keycode(int fd, unsigned int scancode, unsigned int *keycode_out) {
  int map[2];
  map[0] = (int)scancode;
  map[1] = 0;
  if (ioctl(fd, EVIOCGKEYCODE, map) < 0) return -1;
  *keycode_out = (unsigned int) map[1];
  return 0;
}

static int set_keycode(int fd, unsigned int scancode, unsigned int keycode) {
  int map[2];
  map[0] = (int)scancode;
  map[1] = (int)keycode;
  if (ioctl(fd, EVIOCSKEYCODE, map) < 0) return -1;
  return 0;
}

int main(int argc, char **argv)
{
  /**
   * Index of next command argument to parse.
   */
  int arg_idx = 1;

  /**
   * Whether to capture uinput events.
   */
  int capture = 1;
  if (argc >= arg_idx && strcmp(argv[arg_idx], "--") == 0) {
    arg_idx++;
    fprintf(stderr, "disable capture-event\n");
    capture = 0;
  }

  // verbose mode
  int verbose = 0;
  if (argc >= arg_idx && strcmp(argv[arg_idx], "--verbose") == 0) {
    arg_idx++;
    fprintf(stderr, "log all events\n");
    verbose = 1;
  }

  // input device
  const char *src = (argc > arg_idx) ? argv[arg_idx++] : INPUT_TEQ_KEYPAD;
  // path to config file
  const char *cfg = (argc > arg_idx) ? argv[arg_idx++] : CONFIG_PATH;

  load_blocklist(cfg);

  int sfd = open(src, O_RDONLY);
  if (sfd < 0)
  {
    perror("open source");
    return 1;
  }

  if (ioctl(sfd, EVIOCGRAB, &capture) < 0)
  {
    perror("EVIOCGRAB");
    fprintf(stderr, "continue without capture (may not actually disable keys).\n");
  }

  int ufd = setup_uinput_keyboard();
  if (ufd < 0) return 1;

  struct input_event ev;
  while (1)
  {
    ssize_t r = read(sfd, &ev, sizeof(ev));
    if (r < 0)
    {
      // interrupt to quit program
      if (errno == EINTR) continue;
      
      perror("event read error");
      // skip to next input event
      break;
    }

    // what is this scenario?
    if (r != (ssize_t)sizeof(ev)) {
      if (verbose) {
        char skip_msg[64];
        snprintf(skip_msg, sizeof(skip_msg), "skip uinput of unknown structure type=%u code=%u\n", ev.type, ev.code);
        fprintf(stderr, skip_msg);
      }
      continue;
    }

    if (ev.type == EV_KEY && is_blocked(ev.code))
    {
      // capture event
      if (verbose) {
        char capture_msg[64];
        snprintf(capture_msg, sizeof(capture_msg), "capture uinput event code=%u\n", ev.code);
        fprintf(stderr, capture_msg);
      }
      continue;
    }

    // echo event to system
    if (write_ev(ufd, &ev) < 0)
    {
      // echo fail
      char err_msg[64];
      snprintf(err_msg, sizeof(err_msg), "failed to echo uinput event code=%u", ev.code);
      perror(err_msg);
      break;
    }
    else if (verbose)
    {
      // echo pass
      char write_msg[64];
      snprintf(write_msg, sizeof(write_msg), "echo uinput event code=%u\n", ev.code);
      fprintf(stderr, write_msg);
    }
  }

  // clean resources
  ioctl(ufd, UI_DEV_DESTROY);
  close(ufd);
  close(sfd);
  return 0;
}
