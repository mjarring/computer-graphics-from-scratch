#pragma once

#include <cstdint>
#include <vector>

#include "color.h"

//! A canvas to use for drawing
struct Canvas {
  //! Width of the canvas
  uint32_t width_;
  //! Height of the canvas
  uint32_t height_;
  //! @brief The pixels of the canvas
  std::vector<Color> pixels_;
  //! @brief The depth of each pixel of the canvas
  std::vector<double> depth_buffer_;

  Canvas(uint32_t width, uint32_t height, Color background) {
    this->width_ = width;
    this->height_ = height;
    this->pixels_ = std::vector<Color>(width * height, background);
    this->depth_buffer_ = std::vector<double>(width * height, 0);
  }

  //! Puts a color in a specific pixel
  //! X and Y are assumed to be in canvas coordinates
  //! and will be converted to screen coordinates
  void put_pixel(int32_t x, int32_t y, const Color& color) {
    int32_t canvas_width = static_cast<int32_t>(this->width_);
    int32_t canvas_height = static_cast<int32_t>(this->height_);
    int32_t screen_x = canvas_width / 2 + x;
    // subtract 1 below since the y axis is flipped
    int32_t screen_y = canvas_height / 2 - y - 1;

    // Check if the pixel is off screen, and if so don't do anything
    if (screen_x < 0 || screen_x >= canvas_width || screen_y < 0 ||
        screen_y >= canvas_height) {
      return;
    }

    this->pixels_[static_cast<uint32_t>(screen_y) * this->width_ +
                  static_cast<uint32_t>(screen_x)] = color;
  }

  size_t get_depth_buffer_index(int32_t x, int32_t y) {
    int32_t canvas_width = static_cast<int32_t>(this->width_);
    int32_t canvas_height = static_cast<int32_t>(this->height_);
    int32_t screen_x = canvas_width / 2 + x;
    // subtract 1 below since the y axis is flipped
    int32_t screen_y = canvas_height / 2 - y - 1;

    // Check if the pixel is off screen, and if so don't do anything
    if (screen_x < 0 || screen_x >= canvas_width || screen_y < 0 ||
        screen_y >= canvas_height) {
      return 0;
    }

    return static_cast<uint32_t>(screen_y) * this->width_ +
           static_cast<uint32_t>(screen_x);
  }
};
