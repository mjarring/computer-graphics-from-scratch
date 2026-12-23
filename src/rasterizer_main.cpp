#include <SDL3/SDL.h>

#include <cstdint>

#include "canvas.h"
#include "color.h"
#include "vector.h"

constexpr int SCREEN_WIDTH = 600;
constexpr int SCREEN_HEIGHT = 600;

//! @brief Return real values interpolated between independent_zero and
//! independent_one
static std::vector<double> interpolate(int32_t independent_zero,
                                       double dependent_zero,
                                       int32_t independent_one,
                                       double dependent_one) {
  std::vector<double> values;

  // Handle special case for single value of i
  if (independent_zero == independent_one) {
    values.push_back(dependent_zero);
    return values;
  }

  double a = (dependent_one - dependent_zero) /
             static_cast<double>(independent_one - independent_zero);
  double d = dependent_zero;
  for (int32_t i = independent_zero; i <= independent_one; ++i) {
    values.push_back(d);
    d += a;
  }
  return values;
}

//! @brief Draw a line between point_zero and point_one
static void draw_line(Canvas* canvas, Vec2 point_zero, Vec2 point_one,
                      Color line_color) {
  if (std::abs(point_one.x_ - point_zero.x_) >
      std::abs(point_one.y_ - point_zero.y_)) {
    // Line is horizontal-ish
    // Make sure x0 < x1
    if (point_zero.x_ > point_one.x_) {
      Vec2::swap(&point_zero, &point_one);
    }
    std::vector<double> y_values =
        interpolate(static_cast<int32_t>(point_zero.x_), point_zero.y_,
                    static_cast<int32_t>(point_one.x_), point_one.y_);
    for (int32_t x = static_cast<int32_t>(point_zero.x_);
         x <= static_cast<int32_t>(point_one.x_); ++x) {
      int32_t y = static_cast<int32_t>(y_values[static_cast<size_t>(
          x - static_cast<int32_t>(point_zero.x_))]);
      canvas->put_pixel(x, y, line_color);
    }
  } else {
    // Line is vertical-ish
    // Make sure y0 < y1
    if (point_zero.y_ > point_one.y_) {
      Vec2::swap(&point_zero, &point_one);
    }
    std::vector<double> x_values =
        interpolate(static_cast<int32_t>(point_zero.y_), point_zero.x_,
                    static_cast<int32_t>(point_one.y_), point_one.x_);
    for (int32_t y = static_cast<int32_t>(point_zero.y_);
         y <= static_cast<int32_t>(point_one.y_); ++y) {
      int32_t x = static_cast<int32_t>(x_values[static_cast<size_t>(
          y - static_cast<int32_t>(point_zero.y_))]);
      canvas->put_pixel(x, y, line_color);
    }
  }
}

//! @brief Draw a wireframe triangle
static void draw_wireframe_triangle(Canvas* canvas, Vec2 point_zero,
                                    Vec2 point_one, Vec2 point_two,
                                    Color line_color) {
  draw_line(canvas, point_zero, point_one, line_color);
  draw_line(canvas, point_one, point_two, line_color);
  draw_line(canvas, point_two, point_zero, line_color);
}

int main(void) {
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("SDL_Init failed: %s", SDL_GetError());
    return 1;
  }

  SDL_Window* window =
      SDL_CreateWindow("Rasterizer", SCREEN_WIDTH, SCREEN_HEIGHT, 0);
  if (!window) {
    SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
    SDL_Quit();
    return 1;
  }

  Color background = Color(255, 255, 255, 255);
  Canvas canvas = Canvas(SCREEN_WIDTH, SCREEN_HEIGHT, background);
  SDL_Surface* canvas_surface = SDL_CreateSurfaceFrom(
      SCREEN_WIDTH, SCREEN_HEIGHT, SDL_PIXELFORMAT_ABGR8888,
      canvas.pixels_.data(),
      static_cast<int32_t>(canvas.width_ * sizeof(Color)));
  if (!canvas_surface) {
    SDL_Log("SDL_CreateSurfaceFrom failed: %s", SDL_GetError());
    SDL_Quit();
    return 1;
  }

  // Fetch the window surface outside the loop since it cannot be re-sized
  SDL_Surface* window_surface = SDL_GetWindowSurface(window);
  if (!window_surface) {
    SDL_Log("SDL_GetWindowSurface failed: %s", SDL_GetError());
    SDL_Quit();
    return 1;
  }

  // Draw stuff here
  Vec2 point_zero = Vec2(-200, -250);
  Vec2 point_one = Vec2(200, 50);
  Vec2 point_two = Vec2(20, 250);
  Color line_color = Color(0, 0, 0, 255);
  draw_wireframe_triangle(&canvas, point_zero, point_one, point_two,
                          line_color);

  if (!SDL_BlitSurface(canvas_surface, nullptr, window_surface, nullptr)) {
    SDL_Log("SDL_BlitSurface failed: %s", SDL_GetError());
    SDL_Quit();
    return 1;
  }
  if (!SDL_UpdateWindowSurface(window)) {
    SDL_Log("SDL_UpdateWindowSurface failed: %s", SDL_GetError());
    SDL_Quit();
    return 1;
  }

  bool running = true;
  SDL_Event event;

  while (running) {
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) {
        running = false;
      }
    }
  }

  SDL_DestroySurface(canvas_surface);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}
