#include "wallpaper.h"
#include "bootlogo.h"
#include "display.h"

static uint8_t wallpaper_packed[6400];
static uint16_t wallpaper_palette[16];
static uint16_t wallpaper_line[160];
static uint8_t wallpaper_ready;
static uint8_t wallpaper_inverted;

void wallpaper_set_invert(uint8_t invert)
{
  wallpaper_inverted = (invert != 0U) ? 1U : 0U;
}

uint8_t wallpaper_prepare(void)
{
  wallpaper_ready = bootlogo_copy_image(wallpaper_packed,
                                        sizeof(wallpaper_packed),
                                        wallpaper_palette);
  return wallpaper_ready;
}

uint8_t wallpaper_is_available(void)
{
  return (wallpaper_ready != 0U) ? 1U : wallpaper_prepare();
}

static void wallpaper_blit_ex(uint16_t x, uint16_t y, uint16_t w, uint16_t h,
                              uint8_t invert)
{
  uint16_t row;
  uint16_t col;
  uint16_t bit;
  uint8_t index;
  uint16_t px;
  uint16_t py;
  uint16_t tx;
  uint16_t ty;
  uint16_t tw;
  uint16_t th;

  if((w == 0U) || (h == 0U) || (x >= 160U) || (y >= 80U))
  {
    return;
  }

  if((x + w) > 160U)
  {
    w = (uint16_t)(160U - x);
  }
  if((y + h) > 80U)
  {
    h = (uint16_t)(80U - y);
  }

  if(wallpaper_ready == 0U)
  {
    display_fill_rect(x, y, w, h, 0x0000U);
    return;
  }

  /*
   * 180° 旋转时，MADCTL 的 MV/MX 组合会让超大窗口在边界处回卷，
   * 表现为壁纸倾斜/拉伸。按 32x8 小块绘制，和图表的小窗口路径一致。
   */
  for(ty = 0U; ty < h; ty += 8U)
  {
    th = (uint16_t)((h - ty) > 8U ? 8U : (h - ty));

    for(tx = 0U; tx < w; tx += 32U)
    {
      tw = (uint16_t)((w - tx) > 32U ? 32U : (w - tx));

      display_set_window((uint16_t)(x + tx), (uint16_t)(y + ty), tw, th);
      display_begin_pixel_stream();

      for(row = 0U; row < th; row++)
      {
        py = (uint16_t)(y + ty + row);
        for(col = 0U; col < tw; col++)
        {
          px = (uint16_t)(x + tx + col);
          bit = (uint16_t)(py * 160U + px);
          index = wallpaper_packed[bit >> 1];
          index = ((bit & 1U) == 0U) ?
                  (uint8_t)(index >> 4) : (uint8_t)(index & 0x0FU);
          wallpaper_line[col] = wallpaper_palette[index];
          /* OFF 绘制与启动 Logo 完全相同的原图；ON 只做 RGB565 按位取反。 */
          if(invert != 0U)
          {
            wallpaper_line[col] = (uint16_t)(wallpaper_line[col] ^ 0xFFFFU);
          }
        }

        display_write_pixel_stream_raw(wallpaper_line, tw);
      }

      display_end_pixel_stream();
    }
  }
}

void wallpaper_blit(uint16_t x, uint16_t y, uint16_t w, uint16_t h)
{
  wallpaper_blit_ex(x, y, w, h, wallpaper_inverted);
}

void wallpaper_blit_original(uint16_t x, uint16_t y, uint16_t w, uint16_t h)
{
  /* 启动 Logo 使用原图，不跟随温度主界面的壁纸反色开关。 */
  wallpaper_blit_ex(x, y, w, h, 0U);
}

void wallpaper_draw(void)
{
  if(wallpaper_ready == 0U)
  {
    (void)wallpaper_prepare();
  }

  wallpaper_blit(0U, 0U, 160U, 80U);
}
