#include <SDL3/SDL.h>

#include <cstdint>

#include "canvas.h"
#include "color.h"
#include "vector.h"

constexpr int SCREEN_WIDTH = 600;
constexpr int SCREEN_HEIGHT = 600;

static void draw_line(Canvas* canvas, Vec2 point_zero, Vec2 point_one,
                      Color line_color) {
  // Make sure x0 > x1
  if (point_zero.x_ > point_one.x_) {
    Vec2::swap(&point_zero, &point_one);
  }
  double a = static_cast<double>(point_one.y_ - point_zero.y_) /
             static_cast<double>(point_one.x_ - point_zero.x_);
  double y = point_zero.y_;
  for (int32_t x = static_cast<int32_t>(point_zero.x_);
       x <= static_cast<int32_t>(point_one.x_); ++x) {
    canvas->put_pixel(x, static_cast<int32_t>(y), line_color);
    y = y + a;
  }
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

  Vec2 point_zero = Vec2(240, 120);
  Vec2 point_one = Vec2(-200, -100);
  Color line_color = Color(0, 0, 0, 255);
  draw_line(&canvas, point_zero, point_one, line_color);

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
