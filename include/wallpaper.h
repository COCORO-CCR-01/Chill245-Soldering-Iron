#ifndef __WALLPAPER_H
#define __WALLPAPER_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/**
  * @brief  是否存在可用壁纸（与启动 Logo 共用同一张 8 KB 图片）
  */
uint8_t wallpaper_is_available(void);

/**
  * @brief  把图片解码到 RAM 缓存，供脏刷新复用
  */
uint8_t wallpaper_prepare(void);

/**
  * @brief  设置温度主界面壁纸是否反色
  * @param  invert: 1=反色，0=原色（默认）
  * @note   OFF 时温度主界面与启动 Logo 使用完全相同的原图绘制路径；ON 时
  *         仅对 RGB565 像素按位取反。只影响 wallpaper_draw()/wallpaper_blit()；
  *         启动 Logo 使用的
  *         wallpaper_blit_original() 始终绘制原图，不读取此设置。
  */
void wallpaper_set_invert(uint8_t invert);

/**
  * @brief  按当前反色开关绘制 160x80 壁纸
  */
void wallpaper_draw(void);

/**
  * @brief  重绘一个壁纸矩形，用于脏刷新前恢复背景
  */
void wallpaper_blit(uint16_t x, uint16_t y, uint16_t w, uint16_t h);
void wallpaper_blit_original(uint16_t x, uint16_t y, uint16_t w, uint16_t h);

#ifdef __cplusplus
}
#endif

#endif
