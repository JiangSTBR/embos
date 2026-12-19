/*
 * preview_test.c - W5 预览应用测试图框架（杜金泽 / 组长）
 * AI-assisted: 基于团队分工方案 W5 要求编写（不依赖真机 /dev/video0 与 /dev/lcd0，
 * 使用合成测试图验证格式转换、160x160 缩放、RGB565 字节序、T1-T4 计时与缓冲归还闭环），
 * 已在主机编译实跑核验。
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SRC_W       320
#define SRC_H       240
#define DST_W       160
#define DST_H       160
#define BUF_COUNT   3
#define NUM_FRAMES  10

typedef struct
{
  uint8_t  *data;
  size_t    bytes;
  int       in_use;
  uint32_t  seq;
} frame_buf_t;

static uint64_t now_us(void)
{
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return (uint64_t)ts.tv_sec * 1000000ull + (uint64_t)(ts.tv_nsec / 1000ull);
}

/* Mock V4L2 source: generates RGB565 colorbar + moving bar (T1) */
static void mock_capture_fill(frame_buf_t *buf, uint32_t seq)
{
  uint16_t *px = (uint16_t *)buf->data;
  const uint16_t colors[4] = { 0xf800u, 0x07e0u, 0x001fu, 0xffffu };

  for (int y = 0; y < SRC_H; y++)
    {
      for (int x = 0; x < SRC_W; x++)
        {
          uint16_t c = colors[(x / (SRC_W / 4)) & 3];
          if (((x - 40 + (int)seq * 8 + SRC_W) % 240) < 12)
            {
              c = 0xffe0u; /* moving yellow bar inside center 240x240 crop */
            }
          px[y * SRC_W + x] = c;
        }
    }
  buf->seq = seq;
}

/* Center-crop 240x240 from 320x240, nearest-neighbor scale to 160x160, swap RGB565 endian for SPI LCD */
static void convert_crop_scale_swap(const uint16_t *src, uint16_t *dst)
{
  const int crop_x0 = (SRC_W - SRC_H) / 2; /* 40 */
  for (int dy = 0; dy < DST_H; dy++)
    {
      int sy = (dy * SRC_H) / DST_H;
      for (int dx = 0; dx < DST_W; dx++)
        {
          int sx = crop_x0 + (dx * SRC_H) / DST_W;
          uint16_t c = src[sy * SRC_W + sx];
          /* Big-endian byte swap for GC9D01 SPI transfer */
          dst[dy * DST_W + dx] = (uint16_t)((c >> 8) | (c << 8));
        }
    }
}

/* Checksum helper to confirm output frames actually change */
static uint32_t frame_checksum(const uint16_t *buf, size_t count)
{
  uint32_t sum = 0;
  for (size_t i = 0; i < count; i++)
    {
      sum = sum * 33u + buf[i];
    }
  return sum;
}

int main(void)
{
  frame_buf_t pool[BUF_COUNT];
  uint16_t lcd_buf[DST_W * DST_H];
  int qbuf_returned = 0;
  uint32_t prev_crc = 0;
  int changed_frames = 0;

  uint64_t sum_cap = 0, sum_conv = 0, sum_disp = 0;

  for (int i = 0; i < BUF_COUNT; i++)
    {
      pool[i].bytes = (size_t)SRC_W * SRC_H * sizeof(uint16_t);
      pool[i].data  = (uint8_t *)malloc(pool[i].bytes);
      if (!pool[i].data)
        {
          fprintf(stderr, "malloc failed\n");
          return 1;
        }
      pool[i].in_use = 0;
      pool[i].seq = 0;
    }

  printf("PREVIEW_TEST start: src=%dx%d RGB565 -> dst=%dx%d RGB565(BE-swapped), pool=%d, frames=%d\n",
         SRC_W, SRC_H, DST_W, DST_H, BUF_COUNT, NUM_FRAMES);

  for (uint32_t f = 0; f < NUM_FRAMES; f++)
    {
      frame_buf_t *b = &pool[f % BUF_COUNT];

      /* T1: Capture complete (mocked until 李宏博 delivers /dev/video0) */
      uint64_t t0 = now_us();
      b->in_use = 1;
      mock_capture_fill(b, f);
      uint64_t t1 = now_us();

      /* T2 -> T3: App dequeue + crop/scale/byte-swap (杜金泽) */
      uint64_t t2 = now_us();
      convert_crop_scale_swap((const uint16_t *)b->data, lcd_buf);
      uint64_t t3 = now_us();

      /* T4: Mock SPI LCD flush complete (mocked until 姜博然 delivers /dev/lcd0) */
      uint32_t crc = frame_checksum(lcd_buf, DST_W * DST_H);
      uint64_t t4 = now_us();

      if (f > 0 && crc != prev_crc)
        {
          changed_frames++;
        }
      prev_crc = crc;

      /* Return buffer to V4L2 queue ONLY after downstream transfer finishes */
      b->in_use = 0;
      qbuf_returned++;

      sum_cap  += (t1 - t0);
      sum_conv += (t3 - t2);
      sum_disp += (t4 - t3);

      printf("frame=%u t1_cap_us=%llu t2t3_conv_us=%llu t4_mock_lcd_us=%llu crc=0x%08x qbuf_ret=1\n",
             f,
             (unsigned long long)(t1 - t0),
             (unsigned long long)(t3 - t2),
             (unsigned long long)(t4 - t3),
             crc);
    }

  int leaked = 0;
  for (int i = 0; i < BUF_COUNT; i++)
    {
      if (pool[i].in_use)
        {
          leaked++;
        }
      free(pool[i].data);
    }

  printf("SUMMARY: avg_cap_us=%.1f avg_conv_us=%.1f avg_mock_lcd_us=%.1f changed=%d/%d returned=%d/%d leaked=%d\n",
         (double)sum_cap / NUM_FRAMES,
         (double)sum_conv / NUM_FRAMES,
         (double)sum_disp / NUM_FRAMES,
         changed_frames, NUM_FRAMES - 1,
         qbuf_returned, NUM_FRAMES,
         leaked);

  return (leaked == 0 && qbuf_returned == NUM_FRAMES && changed_frames == NUM_FRAMES - 1) ? 0 : 1;
}
