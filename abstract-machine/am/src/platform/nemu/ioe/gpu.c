#include <am.h>
#include <nemu.h>
#include <klib.h>

#define SYNC_ADDR (VGACTL_ADDR + 4)

static int w, h = 0;
static uint32_t *fb = (uint32_t * )(uintptr_t)
FB_ADDR;

void __am_gpu_init() {
  uint32_t config = inl(VGACTL_ADDR + 0);
  h = config & 0xffff;
  w = config >> 16;
  outl(SYNC_ADDR, 1);
}

void __am_gpu_config(AM_GPU_CONFIG_T *cfg) {
  *cfg = (AM_GPU_CONFIG_T) {.present = true, .has_accel = false, .width = w, .height = h, .vmemsz = 0};
}

void __am_gpu_fbdraw(AM_GPU_FBDRAW_T *ctl) {
  if (ctl->sync) {
    outl(SYNC_ADDR, 1);
  } else {
    for (int j = 0; j < ctl->h; j++) {
      for (int i = 0; i < ctl->w; i++) {
        int fb_index = (ctl->y + j) * w + (ctl->x + i);
        int src_index = j * ctl->w + i;
        fb[fb_index] = ((uint32_t *) ctl->pixels)[src_index];
      }
    }
  }
}

void __am_gpu_status(AM_GPU_STATUS_T *status) {
  status->ready = true;
}
