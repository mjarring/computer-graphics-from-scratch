#include <SDL3/SDL.h>

#include <cstdint>
#include <vector>

#include "camera.h"
#include "canvas.h"
#include "color.h"
#include "matrix.h"
#include "object.h"
#include "scene.h"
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

/*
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
*/

//! @brief Draw a filled triangle
static void draw_filled_triangle(Canvas* canvas, Vec3 point_zero,
                                 Vec3 point_one, Vec3 point_two,
                                 Color fill_color) {
  // for each horizontal line y between the triangle's top and bottom

  // sort points by y values
  if (point_one.y_ < point_zero.y_) {
    Vec3::swap(&point_one, &point_zero);
  }
  if (point_two.y_ < point_zero.y_) {
    Vec3::swap(&point_two, &point_zero);
  }
  if (point_two.y_ < point_one.y_) {
    Vec3::swap(&point_two, &point_one);
  }

  //  compute x_left and x_right for this y
  //  along with other left to right interpolated values
  std::vector<double> x01 =
      interpolate(static_cast<int32_t>(point_zero.y_), point_zero.x_,
                  static_cast<int32_t>(point_one.y_), point_one.x_);
  std::vector<double> z01 =
      interpolate(static_cast<int32_t>(point_zero.y_), 1.0 / point_zero.z_,
                  static_cast<int32_t>(point_one.y_), 1.0 / point_one.z_);

  std::vector<double> x12 =
      interpolate(static_cast<int32_t>(point_one.y_), point_one.x_,
                  static_cast<int32_t>(point_two.y_), point_two.x_);
  std::vector<double> z12 =
      interpolate(static_cast<int32_t>(point_one.y_), 1.0 / point_one.z_,
                  static_cast<int32_t>(point_two.y_), 1.0 / point_two.z_);

  std::vector<double> x02 =
      interpolate(static_cast<int32_t>(point_zero.y_), point_zero.x_,
                  static_cast<int32_t>(point_two.y_), point_two.x_);
  std::vector<double> z02 =
      interpolate(static_cast<int32_t>(point_zero.y_), 1.0 / point_zero.z_,
                  static_cast<int32_t>(point_two.y_), 1.0 / point_two.z_);

  // Remove repeated values between 01 and 12
  x01.pop_back();
  z01.pop_back();

  // Concatenate 01 and 02 in 012
  std::vector<double> x012;
  x012.reserve(x01.size() + x12.size());
  x012.insert(x012.end(), x01.begin(), x01.end());
  x012.insert(x012.end(), x12.begin(), x12.end());

  std::vector<double> z012;
  z012.reserve(z01.size() + z12.size());
  z012.insert(z012.end(), z01.begin(), z01.end());
  z012.insert(z012.end(), z12.begin(), z12.end());

  // determine which is left and which is right
  size_t middle = x012.size() / 2;
  const bool compare_middle = x02[middle] < x012[middle];
  const std::vector<double>& x_left = compare_middle ? x02 : x012;
  const std::vector<double>& x_right = compare_middle ? x012 : x02;
  const std::vector<double>& z_left = compare_middle ? z02 : z012;
  const std::vector<double>& z_right = compare_middle ? z012 : z02;

  // draw each horizontal segment
  for (int32_t y = static_cast<int32_t>(point_zero.y_); y <= point_two.y_;
       ++y) {
    int32_t x_l = static_cast<int32_t>(
        x_left[static_cast<size_t>(y - static_cast<int32_t>(point_zero.y_))]);
    int32_t x_r = static_cast<int32_t>(
        x_right[static_cast<size_t>(y - static_cast<int32_t>(point_zero.y_))]);

    std::vector<double> z_segment =
        interpolate(x_l, z_left[static_cast<size_t>(y - point_zero.y_)], x_r,
                    z_right[static_cast<size_t>(y - point_zero.y_)]);
    for (int32_t x = x_l; x <= x_r; ++x) {
      double z = z_segment[static_cast<size_t>(x - x_l)];

      double& depth_of_pixel =
          canvas->depth_buffer_[canvas->get_depth_buffer_index(x, y)];
      if (z > depth_of_pixel) {
        canvas->put_pixel(x, y, fill_color);
        depth_of_pixel = z;
      }
    }
  }
}

/*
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
//! @return Vec3 containing the canvas coordinate
static Vec3 viewport_to_canvas(Canvas* canvas, Scene* scene, double x, double y,
                               double z) {
  return {x * canvas->width_ / scene->viewport_width_,
          y * canvas->height_ / scene->viewport_height_, z};
}

//! Project a vertex to a Vec3 point on the canvas
//! @param vertex The vertex to project
//! @return Vec3 containing the canvas coordinate
static Vec3 project_vertex(Vec3 vertex, Canvas* canvas, Scene* scene) {
  return viewport_to_canvas(
      canvas, scene, vertex.x_ * scene->viewport_distance_ / vertex.z_,
      vertex.y_ * scene->viewport_distance_ / vertex.z_, vertex.z_);
}

namespace {
struct ProjectedVec3 {
  bool projected_ = false;
  Vec3 vector_ = {};
};
}  // namespace

//! @brief Render a triangle
//! @param triangle The triangle to render as vertices in world space
//! @param projected A list of vertices of the triangle projected to the
//! viewport
static void render_triangle(Canvas* canvas, Triangle triangle,
                            const std::vector<ProjectedVec3>& projected) {
  draw_filled_triangle(canvas, projected[triangle.a_].vector_,
                       projected[triangle.b_].vector_,
                       projected[triangle.c_].vector_, triangle.color_);
}

//! @brief Render a model in the scene using transformation matrix
//! @param scene The scene containing the model
//! @param canvas The canvas to draw onto
//! @param model The model to draw
static void render_model(Scene* scene, Canvas* canvas,
                         const ObjectModel& model) {
  std::vector<ProjectedVec3> projected;
  projected.resize(model.vertices_.size());
  for (const Triangle& t : model.triangles_) {
    // Cull back face triangles by skipping them
    Vec3 v1 = model.vertices_[t.b_] - model.vertices_[t.a_];
    Vec3 v2 = model.vertices_[t.c_] - model.vertices_[t.a_];
    const Vec3 origin = {0, 0, 0};
    Vec3 camera_to_v1 = origin - model.vertices_[t.a_];
    Vec3 normal = Vec3::cross(v1, v2);
    if (Vec3::dot(normal, camera_to_v1) <= 0) {
      // Back facing, skip it
      continue;
    }

    if (!projected[t.a_].projected_) {
      projected[t.a_] = {true,
                         project_vertex(model.vertices_[t.a_], canvas, scene)};
    }
    if (!projected[t.b_].projected_) {
      projected[t.b_] = {true,
                         project_vertex(model.vertices_[t.b_], canvas, scene)};
    }
    if (!projected[t.c_].projected_) {
      projected[t.c_] = {true,
                         project_vertex(model.vertices_[t.c_], canvas, scene)};
    }
    render_triangle(canvas, t, projected);
  }
}

// @brief Computes the intersection of segment v0v1 with a plane
static Vec3 intersection(const Vec3& v0, const Vec3& v1,
                         const ClippingPlane& plane) {
  const double t =
      (-plane.d_ - Vec3::dot(plane.normal_, v0)) /
      (Vec3::dot(plane.normal_, v1) - Vec3::dot(plane.normal_, v0));
  return {v0.x_ + t * (v1.x_ - v0.x_), v0.y_ + t * (v1.y_ - v0.y_),
          v0.z_ + t * (v1.z_ - v0.z_)};
}

// @brief Clips a triangle against a plane. Adds output to triangles and
// vertices
static void clip_triangle(Triangle triangle, ClippingPlane plane,
                          std::vector<Triangle>& triangles,
                          std::vector<Vec3>& vertices) {
  const Vec3 v0 = vertices[triangle.a_];
  const Vec3 v1 = vertices[triangle.b_];
  const Vec3 v2 = vertices[triangle.c_];

  const bool in0 = Vec3::dot(plane.normal_, v0) + plane.d_ > 0;
  const bool in1 = Vec3::dot(plane.normal_, v1) + plane.d_ > 0;
  const bool in2 = Vec3::dot(plane.normal_, v2) + plane.d_ > 0;

  const uint8_t in_count = in0 + in1 + in2;
  if (in_count == 0) {
    // Nothing to do - the triangle is fully clipped out
  } else if (in_count == 3) {
    // The triangle is fully in fromt of the plane
    triangles.push_back(triangle);
  } else if (in_count == 1) {
    // One vertex in front - output is one clipped triangle AB'C'.
    // A is the vertex in front; B and C are behind.
    size_t iA = 0;
    size_t iB = 0;
    size_t iC = 0;
    if (in0) {
      iA = triangle.a_;
      iB = triangle.b_;
      iC = triangle.c_;
    } else if (in1) {
      iA = triangle.b_;
      iB = triangle.c_;
      iC = triangle.a_;
    } else {
      iA = triangle.c_;
      iB = triangle.a_;
      iC = triangle.b_;
    }
    Vec3 vA = vertices[iA];
    Vec3 vB = vertices[iB];
    Vec3 vC = vertices[iC];
    size_t iBp = vertices.size();
    vertices.push_back(intersection(vA, vB, plane));
    size_t iCp = vertices.size();
    vertices.push_back(intersection(vA, vC, plane));
    triangles.push_back({iA, iBp, iCp, triangle.color_});
  } else if (in_count == 2) {
    // Two vertices in front - output is two clipped triangles ABA' and A'BB'.
    // C is the vertex behind; A and B are in front.
    size_t iA = 0;
    size_t iB = 0;
    size_t iC = 0;
    if (!in0) {
      iA = triangle.b_;
      iB = triangle.c_;
      iC = triangle.a_;
    } else if (!in1) {
      iA = triangle.c_;
      iB = triangle.a_;
      iC = triangle.b_;
    } else {
      iA = triangle.a_;
      iB = triangle.b_;
      iC = triangle.c_;
    }
    Vec3 vA = vertices[iA];
    Vec3 vB = vertices[iB];
    Vec3 vC = vertices[iC];
    size_t iAp = vertices.size();
    vertices.push_back(intersection(vA, vC, plane));
    size_t iBp = vertices.size();
    vertices.push_back(intersection(vB, vC, plane));
    triangles.push_back({iA, iB, iAp, triangle.color_});
    triangles.push_back({iAp, iB, iBp, triangle.color_});
  }
}

static ObjectModel transform_and_clip(
    const std::vector<ClippingPlane>& clipping_planes, const ObjectModel& model,
    double scale, const Mat4x4& transform) {
  // Transform the bounding sphere, and attempt early discard
  Vec4 center_h = transform.multiply({model.bounding_sphere_center_.x_,
                                      model.bounding_sphere_center_.y_,
                                      model.bounding_sphere_center_.z_, 1});
  Vec3 center = {center_h.x_, center_h.y_, center_h.z_};
  double radius_scaled = model.bounding_sphere_radius_ * scale;
  for (const ClippingPlane& plane : clipping_planes) {
    const double distance = Vec3::dot(plane.normal_, center) + plane.d_;
    if (distance < -radius_scaled) {
      ObjectModel result = {};
      result.clipped_ = true;
      return result;
    }
  }

  // Apply modelview transform
  std::vector<Vec3> vertices;
  for (const Vec3& v : model.vertices_) {
    const Vec4 v_h = {v.x_, v.y_, v.z_, 1};
    const Vec4 v_transformed_h = transform.multiply(v_h);
    vertices.push_back(
        {v_transformed_h.x_, v_transformed_h.y_, v_transformed_h.z_});
  }

  // Clip the entire model against each successive plane
  std::vector<Triangle> triangles = model.triangles_;
  for (const ClippingPlane& plane : clipping_planes) {
    std::vector<Triangle> new_triangles;
    for (const Triangle& triangle : triangles) {
      clip_triangle(triangle, plane, new_triangles, vertices);
    }
    triangles = new_triangles;
  }

  return {false, vertices, triangles, model.bounding_sphere_center_,
          model.bounding_sphere_radius_};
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
    ObjectModel clipped =
        transform_and_clip(camera->clipping_planes_, *i.model_, i.scale_, m);
    if (!clipped.clipped_) {
      render_model(scene, canvas, clipped);
    }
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
  camera.position_ = {-3, 1, 2};
  camera.orientation_ = Mat4x4::create_rotation_OY(-30);
  std::vector<ClippingPlane> planes;
  double s2 = 1.0 / std::sqrt(2);
  planes.push_back({{0, 0, 1}, -1});    // Near
  planes.push_back({{s2, 0, s2}, 0});   // Left
  planes.push_back({{-s2, 0, s2}, 0});  // Right
  planes.push_back({{0, -s2, s2}, 0});  // Top
  planes.push_back({{0, s2, s2}, 0});   // Bottom
  camera.clipping_planes_ = planes;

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
  cube.triangles_.push_back(Triangle(1, 5, 6, Color::Yellow()));
  cube.triangles_.push_back(Triangle(1, 6, 2, Color::Yellow()));
  cube.triangles_.push_back(Triangle(2, 6, 7, Color::Cyan()));
  cube.triangles_.push_back(Triangle(2, 7, 3, Color::Cyan()));
  cube.triangles_.push_back(Triangle(4, 0, 3, Color::Green()));
  cube.triangles_.push_back(Triangle(4, 1, 0, Color::Magenta()));
  cube.triangles_.push_back(Triangle(4, 3, 7, Color::Green()));
  cube.triangles_.push_back(Triangle(4, 5, 1, Color::Magenta()));
  cube.triangles_.push_back(Triangle(5, 4, 7, Color::Blue()));
  cube.triangles_.push_back(Triangle(5, 7, 6, Color::Blue()));
  cube.bounding_sphere_center_ = {0, 0, 0};
  cube.bounding_sphere_radius_ = std::sqrt(3);

  // Create instances of objects
  ObjectInstance instance = ObjectInstance(&cube);
  instance.position_ = Vec3(-1.5, 0, 7);
  instance.orientation_ = Mat4x4::identity();
  instance.scale_ = 0.75;
  scene.instances_.push_back(instance);
  instance.position_ = Vec3(1.25, 2.5, 7.5);
  instance.orientation_ = Mat4x4::create_rotation_OY(195);
  instance.scale_ = 1.0;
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
