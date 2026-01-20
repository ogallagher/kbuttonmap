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

#define MAX_LEN 1024

// default config file path
#define CONFIG_PATH "/mnt/us/kbuttonmap.conf"

// input devices

/**
 * Tequila keypad. Does emit scan codes that can be remapped to custom key codes.
 */
#define INPUT_TEQ_KEYPAD "/dev/input/event0"
/**
 * Fiveway d-pad. Does **not** emit scan codes that can be remapped to custom key codes.
 */
#define INPUT_FIVEWAY "/dev/input/event1"

// key scan codes

#define SCANCODE_LEFT_PAGE_PREV 4
#define SCANCODE_LEFT_PAGE_NEXT 5
#define SCANCODE_RIGHT_PAGE_PREV 2
#define SCANCODE_RIGHT_PAGE_NEXT 3
#define SCANCODE_BACK 7
#define SCANCODE_KEYB 0
#define SCANCODE_MENU 1
#define SCANCODE_HOME 6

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
#define KEYCODE_RESERVED 0

typedef struct {
  unsigned int scancode;
  unsigned int keycode;
} keymap_item;

/**
 * List of custom source scan codes and target key codes.
 */
static keymap_item keymap[MAX_LEN];
static unsigned int keymap_len = 0;

#define DEFAULT_KEYMAP_LEN 8
/**
 * List of default source scan codes and target key codes.
 */
static const keymap_item default_keymap[DEFAULT_KEYMAP_LEN] = {
  { SCANCODE_LEFT_PAGE_PREV, KEYCODE_LEFT_PAGE_PREV },
  { SCANCODE_LEFT_PAGE_NEXT, KEYCODE_LEFT_PAGE_NEXT },
  { SCANCODE_RIGHT_PAGE_PREV, KEYCODE_RIGHT_PAGE_PREV },
  { SCANCODE_RIGHT_PAGE_NEXT, KEYCODE_RIGHT_PAGE_NEXT },
  { SCANCODE_BACK, KEYCODE_BACK },
  { SCANCODE_KEYB, KEYCODE_KEYB },
  { SCANCODE_MENU, KEYCODE_MENU },
  { SCANCODE_HOME, KEYCODE_HOME },
};

static int parse_u32(const char *s, unsigned int *out) {
  char *end = NULL;
  errno = 0;
  unsigned long v = strtoul(s, &end, 0); // accepts 0x.. or decimal
  if (errno || end == s || *end != '\0' || v > 0xFFFFFFFFUL) return -1;
  *out = (unsigned int) v;
  return 0;
}

/**
 * Update `keymap` for each `scancode=keycode` in the given config file path.
 */
static void load_keymap(const char *path) {
  FILE *f = fopen(path, "r");
  if (!f)
  {
    printf("No config at %s (ok). Using empty blocklist.\n", path);
    return;
  }

  char line[256];
  while (fgets(line, sizeof(line), f))
  {
    // skip comments
    char *hash = strchr(line, '#');
    if (hash) continue;

    // parse line of integers with `=` delimiter
    char scanstr[128];
    char keystr[128];
    if (!(sscanf(line, "%127[^=]=%127s", &scanstr, &keystr) == 2)) {
      printf("keymap parse fail line=%s", line);
    }

    unsigned int scancode;
    unsigned int keycode;
    if (parse_u32(scanstr, &scancode) < 0) {
      char err_msg[64];
      snprintf(err_msg, sizeof(err_msg), "scan code parse fail of %s", scanstr);
      perror(err_msg);
    }
    if (parse_u32(keystr, &keycode) < 0) {
      char err_msg[64];
      snprintf(err_msg, sizeof(err_msg), "key code parse fail of %s", keystr);
      perror(err_msg);
    }

    keymap[keymap_len++] = (keymap_item){
      scancode,
      keycode
    };
  }

  fclose(f);
}

/**
 * Create virtual input device that receives the filtered source input events.
 */
static int setup_uinput_keyboard(void) {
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

static int write_ev(int fd, const struct input_event *ev) {
  ssize_t n = write(fd, ev, sizeof(*ev));
  return (n == (ssize_t)sizeof(*ev)) ? 0 : -1;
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

static int apply_keymap(int fd, const keymap_item *_keymap, unsigned int len, int verbose) {
  const keymap_item *it = _keymap;
  for (unsigned int idx = 0; idx < len; idx++, it++) {
    unsigned int source_keycode;
    if (get_keycode(fd, it->scancode, &source_keycode) < 0) {
      perror("EVIOCGKEYCODE");
      return -1;
    }
    if (set_keycode(fd, it->scancode, it->keycode) < 0) {
      perror("EVIOCSKEYCODE");
      return -1;
    }

    if (verbose) {
      printf("map scancode 0x%x=[%u -> %u]\n", it->scancode, source_keycode, it->keycode);
    }
  }
  return 0;
}

int main(int argc, char **argv) {
  /**
   * Index of next command argument to parse.
   */
  int arg_idx = 1;

  /**
   * Whether to capture all uinput events and pipe to a virtual device.
   */
  int pipe_to_virtual_device = 1;
  if (argc > arg_idx && strcmp(argv[arg_idx], "--pipe") == 0) {
    arg_idx++;
    printf("enable pipe to virtual device\n");
    pipe_to_virtual_device = 0;
  }

  // verbose mode
  int verbose = 0;
  if (argc > arg_idx && strcmp(argv[arg_idx], "--verbose") == 0) {
    arg_idx++;
    printf("log all events\n");
    verbose = 1;
  }

  // source input device
  const char *src = (argc > arg_idx) ? argv[arg_idx++] : INPUT_TEQ_KEYPAD;
  // path to config file
  const char *cfg = (argc > arg_idx) ? argv[arg_idx++] : CONFIG_PATH;

  // define keymap
  load_keymap(cfg);

  // open source input device
  int sfd = open(src, O_RDONLY);
  if (sfd < 0) {
    perror("open source input device");
    return 1;
  }

  // apply default keymap
  printf("set default keymap\n");
  if (apply_keymap(sfd, default_keymap, DEFAULT_KEYMAP_LEN, verbose) < 0) {
    close(sfd);
    return 1;
  }

  // apply custom keymap to input device
  printf("set custom keymap\n");
  if (apply_keymap(sfd, keymap, keymap_len, verbose) < 0) {
    close(sfd);
    return 1;
  }

  if (!pipe_to_virtual_device) return 0;

  // pipe to virtual device
  if (ioctl(sfd, EVIOCGRAB, &pipe_to_virtual_device) < 0) {
    perror("EVIOCGRAB");
    printf("continue without capture (may not actually disable keys).\n");
  }

  int ufd = setup_uinput_keyboard();
  if (ufd < 0) return 1;

  /* // TODO fix pipe to virtual device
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
        printf("skip uinput of unknown structure type=%u code=%u\n", ev.type, ev.code);
      }
      continue;
    }

    if (ev.type == EV_KEY && is_blocked(ev.code))
    {
      // capture event
      if (verbose) {
        printf("capture uinput event code=%u\n", ev.code);
      }
      continue;
    }

    // echo event to system
    if (write_ev(ufd, &ev) < 0)
    {
      // echo fail
      char err_msg[64];
      printf("failed to echo uinput event code=%u", ev.code);
      break;
    }
    else if (verbose)
    {
      // echo pass
      printf("echo uinput event code=%u\n", ev.code);
    }
  }
  */

  // clean resources
  ioctl(ufd, UI_DEV_DESTROY);
  close(ufd);
  close(sfd);
  return 0;
}
