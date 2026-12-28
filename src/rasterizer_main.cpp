#include <SDL3/SDL.h>

#include <cstdint>
#include <vector>

#include "camera.h"
#include "canvas.h"
#include "color.h"
#include "object.h"
#include "scene.h"
#include "src/matrix.h"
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

/*
//! @brief Draw a filled triangle
static void draw_filled_triangle(Canvas* canvas, Vec2 point_zero,
                                 Vec2 point_one, Vec2 point_two,
                                 Color fill_color) {
  // for each horizontal line y between the triangle's top and bottom

  // sort points by y values
  if (point_one.y_ < point_zero.y_) {
    Vec2::swap(&point_one, &point_zero);
  }
  if (point_two.y_ < point_zero.y_) {
    Vec2::swap(&point_two, &point_zero);
  }
  if (point_two.y_ < point_one.y_) {
    Vec2::swap(&point_two, &point_one);
  }

  //  compute x_left and x_right for this y
  std::vector<double> x01 =
      interpolate(static_cast<int32_t>(point_zero.y_), point_zero.x_,
                  static_cast<int32_t>(point_one.y_), point_one.x_);
  std::vector<double> x12 =
      interpolate(static_cast<int32_t>(point_one.y_), point_one.x_,
                  static_cast<int32_t>(point_two.y_), point_two.x_);
  std::vector<double> x02 =
      interpolate(static_cast<int32_t>(point_zero.y_), point_zero.x_,
                  static_cast<int32_t>(point_two.y_), point_two.x_);
  // Remove repeated value between x01 and x12
  x01.pop_back();
  // Concatenate x01 and x02 in x012
  std::vector<double> x012;
  x012.reserve(x01.size() + x12.size());
  x012.insert(x012.end(), x01.begin(), x01.end());
  x012.insert(x012.end(), x12.begin(), x12.end());
  // determine which is x_left and which is x_right
  const std::vector<double>* x_left = nullptr;
  const std::vector<double>* x_right = nullptr;
  size_t middle = x012.size() / 2;
  if (x02[middle] < x012[middle]) {
    x_left = &x02;
    x_right = &x012;
  } else {
    x_left = &x012;
    x_right = &x02;
  }

  // draw each horizontal segment
  for (int32_t y = static_cast<int32_t>(point_zero.y_); y <= point_two.y_;
       ++y) {
    for (int32_t x = static_cast<int32_t>((*x_left)[static_cast<size_t>(
             y - static_cast<int32_t>(point_zero.y_))]);
         x <= (*x_right)[static_cast<size_t>(
                  y - static_cast<int32_t>(point_zero.y_))];
         ++x) {
      canvas->put_pixel(x, y, fill_color);
    }
  }
}

struct ShadedPoint {
  Vec2 position_;
  double intensity_;

  static void swap(ShadedPoint* one, ShadedPoint* two) {
    ShadedPoint temp = *one;
    *one = *two;
    *two = temp;
  }
};

//! @brief Draw a shaded triangle
static void draw_shaded_triangle(Canvas* canvas, ShadedPoint point_zero,
                                 ShadedPoint point_one, ShadedPoint point_two,
                                 Color fill_color) {
  // for each horizontal line y between the triangle's top and bottom

  // sort points by y values
  if (point_one.position_.y_ < point_zero.position_.y_) {
    ShadedPoint::swap(&point_one, &point_zero);
  }
  if (point_two.position_.y_ < point_zero.position_.y_) {
    ShadedPoint::swap(&point_two, &point_zero);
  }
  if (point_two.position_.y_ < point_one.position_.y_) {
    ShadedPoint::swap(&point_two, &point_one);
  }

  // Compute the x coordinates and h values of the triangle edges
  std::vector<double> x01 = interpolate(
      static_cast<int32_t>(point_zero.position_.y_), point_zero.position_.x_,
      static_cast<int32_t>(point_one.position_.y_), point_one.position_.x_);
  std::vector<double> h01 = interpolate(
      static_cast<int32_t>(point_zero.position_.y_), point_zero.intensity_,
      static_cast<int32_t>(point_one.position_.y_), point_one.intensity_);

  std::vector<double> x12 = interpolate(
      static_cast<int32_t>(point_one.position_.y_), point_one.position_.x_,
      static_cast<int32_t>(point_two.position_.y_), point_two.position_.x_);
  std::vector<double> h12 = interpolate(
      static_cast<int32_t>(point_one.position_.y_), point_one.intensity_,
      static_cast<int32_t>(point_two.position_.y_), point_two.intensity_);

  std::vector<double> x02 = interpolate(
      static_cast<int32_t>(point_zero.position_.y_), point_zero.position_.x_,
      static_cast<int32_t>(point_two.position_.y_), point_two.position_.x_);
  std::vector<double> h02 = interpolate(
      static_cast<int32_t>(point_zero.position_.y_), point_zero.intensity_,
      static_cast<int32_t>(point_two.position_.y_), point_two.intensity_);

  // Concatenate the short sides
  // Remove repeated value between x01 and x12
  x01.pop_back();
  // Concatenate x01 and x02 in x012
  std::vector<double> x012;
  x012.reserve(x01.size() + x12.size());
  x012.insert(x012.end(), x01.begin(), x01.end());
  x012.insert(x012.end(), x12.begin(), x12.end());

  h01.pop_back();
  std::vector<double> h012;
  h012.reserve(h01.size() + h12.size());
  h012.insert(h012.end(), h01.begin(), h01.end());
  h012.insert(h012.end(), h12.begin(), h12.end());

  // determine which is left and which is right
  const std::vector<double>* x_left = nullptr;
  const std::vector<double>* x_right = nullptr;
  const std::vector<double>* h_left = nullptr;
  const std::vector<double>* h_right = nullptr;
  size_t middle = x012.size() / 2;
  if (x02[middle] < x012[middle]) {
    x_left = &x02;
    h_left = &h02;

    x_right = &x012;
    h_right = &h012;
  } else {
    x_left = &x012;
    h_left = &h012;

    x_right = &x02;
    h_right = &h02;
  }

  // draw each horizontal segment
  for (int32_t y = static_cast<int32_t>(point_zero.position_.y_);
       y <= point_two.position_.y_; ++y) {
    int32_t x_l = static_cast<int32_t>((*x_left)[static_cast<size_t>(
        y - static_cast<int32_t>(point_zero.position_.y_))]);
    int32_t x_r = static_cast<int32_t>((*x_right)[static_cast<size_t>(
        y - static_cast<int32_t>(point_zero.position_.y_))]);

    std::vector<double> h_segment = interpolate(
        x_l, (*h_left)[static_cast<size_t>(y - point_zero.position_.y_)], x_r,
        (*h_right)[static_cast<size_t>(y - point_zero.position_.y_)]);
    for (int32_t x = x_l; x <= x_r; ++x) {
      Color shaded_color = fill_color * h_segment[static_cast<size_t>(x - x_l)];
      canvas->put_pixel(x, y, shaded_color);
    }
  }
}
*/

//! Convert viewport coordinates to canvas coordinates
//! @param x The x coordinate of the viewport in scene space
//! @param y The y coordinate of the viewport in scene space
//! @return Vec2 containing the canvas coordinate
static Vec2 viewport_to_canvas(double x, double y, Canvas* canvas,
                               Scene* scene) {
  return Vec2(x * canvas->width_ / scene->viewport_width_,
              y * canvas->height_ / scene->viewport_height_);
}

//! Project a Vec4 homogeneous vertex to a Vec2 point on the canvas
//! @param vertex The vertex to project
//! @return Vec2 containing the canvas coordinate
static Vec2 project_vertex(Vec4 vertex, Canvas* canvas, Scene* scene) {
  return viewport_to_canvas(vertex.x_ * scene->viewport_distance_ / vertex.z_,
                            vertex.y_ * scene->viewport_distance_ / vertex.z_,
                            canvas, scene);
}

//! @brief Render a triangle
//! @param triangle The triangle to render as vertices in world space
//! @param projected A list of vertices of the triangle projected to the
//! viewport
static void render_triangle(Canvas* canvas, Triangle triangle,
                            std::vector<Vec2> projected) {
  draw_wireframe_triangle(canvas, projected[triangle.a_],
                          projected[triangle.b_], projected[triangle.c_],
                          triangle.color_);
}

//! @brief Render a model in the scene using transformation matrix
//! @param scene The scene containing the model
//! @param canvas The canvas to draw onto
//! @param model The model to draw
//! @param transform The transformation matrix to apply to the model
static void render_model(Scene* scene, Canvas* canvas, const ObjectModel& model,
                         const Mat4x4& transform) {
  std::vector<Vec2> projected;
  for (const Vec3& v : model.vertices_) {
    const Vec4 v_h = {v.x_, v.y_, v.z_, 1};
    const Vec4 v_prime = transform.multiply(v_h);
    projected.push_back(project_vertex(v_prime, canvas, scene));
  }
  for (const Triangle& t : model.triangles_) {
    render_triangle(canvas, t, projected);
  }
}

//! @brief Render a scene
//! @param scene The scene to render
//! @param canvas The canvas to draw to
//! @param camera The camera used to view the scene
static void render_scene(Scene* scene, Canvas* canvas, Camera* camera) {
  Mat4x4 m_camera = Mat4x4::multiply(
      camera->orientation_.transpose(),
      Mat4x4::create_translation_matrix(camera->position_ * -1));
  for (const ObjectInstance& i : scene->instances_) {
    Mat4x4 m = Mat4x4::multiply(m_camera, i.transform());
    render_model(scene, canvas, *i.model_, m);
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

  // Draw stuff here
  // Create the scene
  Scene scene = {};
  scene.viewport_distance_ = 1;
  scene.viewport_height_ = 1;
  scene.viewport_width_ = 1;

  Camera camera = {};
  camera.position_ = {5, 0, 0};
  camera.orientation_ = Mat4x4::create_rotation_OY(30);

  // A cube model
  ObjectModel cube{};
  cube.vertices_.push_back(Vec3(1, 1, 1));
  cube.vertices_.push_back(Vec3(-1, 1, 1));
  cube.vertices_.push_back(Vec3(-1, -1, 1));
  cube.vertices_.push_back(Vec3(1, -1, 1));
  cube.vertices_.push_back(Vec3(1, 1, -1));
  cube.vertices_.push_back(Vec3(-1, 1, -1));
  cube.vertices_.push_back(Vec3(-1, -1, -1));
  cube.vertices_.push_back(Vec3(1, -1, -1));
  cube.triangles_.push_back(Triangle(0, 1, 2, Color::Red()));
  cube.triangles_.push_back(Triangle(0, 2, 3, Color::Red()));
  cube.triangles_.push_back(Triangle(4, 0, 3, Color::Green()));
  cube.triangles_.push_back(Triangle(4, 3, 7, Color::Green()));
  cube.triangles_.push_back(Triangle(5, 4, 7, Color::Blue()));
  cube.triangles_.push_back(Triangle(5, 7, 6, Color::Blue()));
  cube.triangles_.push_back(Triangle(1, 5, 6, Color::Yellow()));
  cube.triangles_.push_back(Triangle(1, 6, 2, Color::Yellow()));
  cube.triangles_.push_back(Triangle(4, 5, 1, Color::Magenta()));
  cube.triangles_.push_back(Triangle(4, 1, 0, Color::Magenta()));
  cube.triangles_.push_back(Triangle(2, 6, 7, Color::Cyan()));
  cube.triangles_.push_back(Triangle(2, 7, 3, Color::Cyan()));

  // Create instances of objects
  ObjectInstance instance = ObjectInstance(&cube);
  instance.position_ = Vec3(-1.5, 0, 7);
  instance.orientation_ = Mat4x4::create_rotation_OY(45);
  instance.scale_ = 1.0;
  scene.instances_.push_back(instance);
  instance.position_ = Vec3(1.25, 2, 7.5);
  instance.orientation_ = Mat4x4::identity();
  instance.scale_ = 0.5;
  scene.instances_.push_back(instance);

  render_scene(&scene, &canvas, &camera);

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
