#include <SDL3/SDL.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <vector>

//! Structs

//! A point or vector in the scene
struct Vec3 {
  double x_;
  double y_;
  double z_;

  Vec3() {
    this->x_ = 0.0;
    this->y_ = 0.0;
    this->z_ = 0.0;
  }

  Vec3(double x, double y, double z) {
    this->x_ = x;
    this->y_ = y;
    this->z_ = z;
  }

  Vec3& operator+=(const Vec3& rhs) {
    this->x_ += rhs.x_;
    this->y_ += rhs.y_;
    this->z_ += rhs.z_;
    return *this;
  }

  Vec3 operator+(const Vec3& rhs) const {
    Vec3 temp = *this;
    temp += rhs;
    return temp;
  }

  Vec3& operator-=(const Vec3& rhs) {
    this->x_ -= rhs.x_;
    this->y_ -= rhs.y_;
    this->z_ -= rhs.z_;
    return *this;
  }

  Vec3 operator-(const Vec3& rhs) const {
    Vec3 temp = *this;
    temp -= rhs;
    return temp;
  }

  Vec3& operator*=(double scalar) {
    x_ *= scalar;
    y_ *= scalar;
    z_ *= scalar;
    return *this;
  }

  friend Vec3 operator*(Vec3 lhs, double scalar) {
    lhs *= scalar;
    return lhs;
  }

  friend Vec3 operator*(double scalar, Vec3 rhs) {
    rhs *= scalar;
    return rhs;
  }

  Vec3& operator/=(double scalar) {
    x_ /= scalar;
    y_ /= scalar;
    z_ /= scalar;
    return *this;
  }

  friend Vec3 operator/(Vec3 lhs, double scalar) {
    lhs /= scalar;
    return lhs;
  }

  friend Vec3 operator/(double scalar, Vec3 rhs) {
    rhs /= scalar;
    return rhs;
  }

  double length() const { return std::sqrt(x_ * x_ + y_ * y_ + z_ * z_); }

  double lengthSquared() const { return x_ * x_ + y_ * y_ + z_ * z_; }
};

//! A matrix of 3 Vec3
struct Mat3 {
  Vec3 i_;
  Vec3 j_;
  Vec3 k_;

  Mat3() {
    this->i_ = Vec3();
    this->j_ = Vec3();
    this->k_ = Vec3();
  }

  Mat3(Vec3 i, Vec3 j, Vec3 k) {
    this->i_ = i;
    this->j_ = j;
    this->k_ = k;
  }

  Vec3 multiply(Vec3 vector) {
    Vec3 result = Vec3();
    result.x_ = this->i_.x_ * vector.x_ + this->i_.y_ * vector.y_ +
                this->i_.z_ * vector.z_;
    result.y_ = this->j_.x_ * vector.x_ + this->j_.y_ * vector.y_ +
                this->j_.z_ * vector.z_;
    result.z_ = this->k_.x_ * vector.x_ + this->k_.y_ * vector.y_ +
                this->k_.z_ * vector.z_;
    return result;
  }

  static Mat3 identity() {
    return Mat3(Vec3(1, 0, 0), Vec3(0, 1, 0), Vec3(0, 0, 1));
  }
};

//! A 24 bit color
struct Color {
  uint8_t r_;
  uint8_t g_;
  uint8_t b_;
  // Alpha (unused right now)
  uint8_t a_;

  Color() {
    this->r_ = 0;
    this->g_ = 0;
    this->b_ = 0;
    this->a_ = 0;
  }

  Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    this->r_ = r;
    this->g_ = g;
    this->b_ = b;
    this->a_ = a;
  }

  Color& operator*=(double scalar) {
    r_ = static_cast<uint8_t>(std::clamp(r_ * scalar, 0.0, 255.0));
    g_ = static_cast<uint8_t>(std::clamp(g_ * scalar, 0.0, 255.0));
    b_ = static_cast<uint8_t>(std::clamp(b_ * scalar, 0.0, 255.0));
    return *this;
  }

  friend Color operator*(Color lhs, double scalar) {
    lhs *= scalar;
    return lhs;
  }

  friend Color operator*(double scalar, Color rhs) {
    rhs *= scalar;
    return rhs;
  }

  Color& operator+=(const Color& rhs) {
    this->r_ = static_cast<uint8_t>(std::clamp(r_ + rhs.r_, 0, 255));
    this->g_ = static_cast<uint8_t>(std::clamp(g_ + rhs.g_, 0, 255));
    this->b_ = static_cast<uint8_t>(std::clamp(b_ + rhs.b_, 0, 255));
    return *this;
  }

  Color operator+(const Color& rhs) const {
    Color temp = *this;
    temp += rhs;
    return temp;
  }
};

//! The canvas
struct Canvas {
  //! Width of the canvas
  uint32_t width_;
  //! Height of the canvas
  uint32_t height_;
  std::vector<Color> pixels_;

  void init(uint32_t width, uint32_t height) {
    this->width_ = width;
    this->height_ = height;
    this->pixels_ = std::vector<Color>(width * height, {0, 0, 0, 255});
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
};

//! A sphere in the scene
struct Sphere {
  double radius_;
  Vec3 center_;
  Color color_;
  int32_t specular_;
  double reflective_;

  Sphere() {
    this->radius_ = 0.0;
    this->center_ = Vec3();
    this->color_ = Color();
    this->specular_ = 0;
    this->reflective_ = 0.0;
  }

  Sphere(double radius, Vec3 center, Color color, int32_t specular,
         double reflective) {
    this->radius_ = radius;
    this->center_ = center;
    this->color_ = color;
    this->specular_ = specular;
    this->reflective_ = reflective;
  }
};

enum class LightType { Ambient, Directional, Point };

//! A light
struct Light {
  LightType type_;
  double intensity_;
  //! Position is direction for directional lights
  Vec3 position_;

  Light()
      : type_(LightType::Ambient),
        intensity_(0.0),
        position_({0.0, 0.0, 0.0}) {}

  Light(LightType type, double intensity, Vec3 position) {
    this->type_ = type;
    this->intensity_ = intensity;
    this->position_ = position;
  }

  Light(LightType type, double intensity) {
    this->type_ = type;
    this->intensity_ = intensity;
    this->position_ = {0.0, 0.0, 0.0};
  }
};

//! The camera
struct Camera {
  //! Position of the camera in the scene
  Vec3 position_;
  Mat3 rotation_;

  Camera() {
    this->position_ = Vec3();
    this->rotation_ = Mat3();
  }

  Camera(Vec3 position, Mat3 rotation) {
    this->position_ = position;
    this->rotation_ = rotation;
  }
};

//! The scene
struct Scene {
  //! The camera
  Camera camera;
  //! Width of the viewport
  double viewport_width;
  //! Height of the viewport
  double viewport_height;
  //! Distance between camera_origin and viewport
  double viewport_distance;
  //! Spheres in the scene
  std::vector<Sphere> spheres;
  //! Lights in the scene
  std::vector<Light> lights;
};

//! Result of quadratic equation
struct QuadraticResult {
  double t1;
  double t2;
};

//! Result of closest intersection calculation
struct ClosestIntersectionResult {
  //! t value of the closest intersection
  double closest_t;
  //! Pointer to sphere in the scene. Owned by scene vector
  Sphere* closest_sphere;
};

//! Function Definitions
void paint_canvas(Scene* scene, Canvas* canvas);

Vec3 canvas_to_viewport(double x, double y, Scene* scene, Canvas* canvas);

Color trace_ray(Vec3 camera_origin, Vec3 ray, double t_min, double t_max,
                int recursion_depth, Scene* scene);

QuadraticResult intersect_ray_sphere(Vec3 camera_origin, Vec3 ray,
                                     Sphere* sphere);

double compute_lighting(Vec3 point, Vec3 normal, Vec3 view, int32_t specular,
                        Scene* scene);

static double dot(const Vec3& a, const Vec3& b) {
  return a.x_ * b.x_ + a.y_ * b.y_ + a.z_ * b.z_;
}

static Color background_color() { return Color(0, 0, 0, 255); }

//! Constants

//! Screen dimensions in pixels
//! The screen is assumed to be the entire window
constexpr int SCREEN_WIDTH = 600;
constexpr int SCREEN_HEIGHT = 600;

int main(void) {
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("SDL_Init failed: %s", SDL_GetError());
    return 1;
  }

  SDL_Window* window =
      SDL_CreateWindow("Raytracer", SCREEN_WIDTH, SCREEN_HEIGHT, 0);
  if (!window) {
    SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
    SDL_Quit();
    return 1;
  }

  // Initialize structs for rendering
  Scene scene = {};
  scene.camera = Camera(
      Vec3(3, 0, 1),
      Mat3(Vec3(std::sqrt(2.0) / 2, 0, -std::sqrt(2.0) / 2), Vec3(0, 1, 0),
           Vec3(std::sqrt(2.0) / 2, 0, std::sqrt(2.0) / 2)));
  scene.viewport_width = 1;
  scene.viewport_height = 1;
  scene.viewport_distance = 1;

  scene.spheres.emplace_back(1, Vec3(0, -1, 3), Color(255, 0, 0, 255), 500,
                             0.2);
  scene.spheres.emplace_back(1, Vec3(2, 0, 4), Color(0, 0, 255, 255), 500, 0.3);
  scene.spheres.emplace_back(1, Vec3(-2, 0, 4), Color(0, 255, 0, 255), 10, 0.4);
  scene.spheres.emplace_back(5000, Vec3(0, -5001, 0), Color(255, 255, 0, 255),
                             1000, 0.5);

  scene.lights.emplace_back(LightType::Ambient, 0.2);
  scene.lights.emplace_back(LightType::Point, 0.6, Vec3(2.0, 1.0, 0.0));
  scene.lights.emplace_back(LightType::Directional, 0.2, Vec3(1.0, 4.0, 4.0));

  Canvas canvas = {};
  canvas.init(SCREEN_WIDTH, SCREEN_HEIGHT);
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

  paint_canvas(&scene, &canvas);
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

//! Paint canvas from the scene
void paint_canvas(Scene* scene, Canvas* canvas) {
  int32_t width = static_cast<int32_t>(canvas->width_);
  int32_t height = static_cast<int32_t>(canvas->height_);
  for (int32_t x = (-1 * width) / 2; x < (width / 2); ++x) {
    for (int32_t y = (-1 * height) / 2; y < (height / 2); ++y) {
      Vec3 ray = scene->camera.rotation_.multiply(
          canvas_to_viewport(x, y, scene, canvas));
      double t_min = 1.0;
      double t_max = std::numeric_limits<double>::infinity();
      uint8_t recursion_depth = 3;
      Color color = trace_ray(scene->camera.position_, ray, t_min, t_max,
                              recursion_depth, scene);
      canvas->put_pixel(x, y, color);
    }
  }
}

//! Convert a canvas point to a viewport point
Vec3 canvas_to_viewport(double x, double y, Scene* scene, Canvas* canvas) {
  Vec3 point = {};
  point.x_ = x * (scene->viewport_width / canvas->width_);
  point.y_ = y * (scene->viewport_height / canvas->height_);
  point.z_ = scene->viewport_distance;

  return point;
}

//! Compute the intersection of the closest sphere for the
//! ray cast from an origin point.
//! @param origin_point The origin point P
//! @param ray_vector The ray to cast D
//! @param t_min The minimum value of t allowed for a valid intersection
//! @param t_max The max value of t allowed for a valid intersection
//! @param scene The scene to evaluate
//! @return ClosestIntersectionResult containing the closest_t value and
//! the sphere that was closest
static ClosestIntersectionResult closest_intersection(Vec3 origin_point,
                                                      Vec3 ray_vector,
                                                      double t_min,
                                                      double t_max,
                                                      Scene* scene) {
  ClosestIntersectionResult intersection_result = {};
  intersection_result.closest_t = std::numeric_limits<double>::infinity();
  intersection_result.closest_sphere = nullptr;
  for (Sphere& sphere : scene->spheres) {
    QuadraticResult quad_result =
        intersect_ray_sphere(origin_point, ray_vector, &sphere);
    if (quad_result.t1 > t_min && quad_result.t1 < t_max &&
        quad_result.t1 < intersection_result.closest_t) {
      intersection_result.closest_t = quad_result.t1;
      intersection_result.closest_sphere = &sphere;
    }
    if (quad_result.t2 > t_min && quad_result.t2 < t_max &&
        quad_result.t2 < intersection_result.closest_t) {
      intersection_result.closest_t = quad_result.t2;
      intersection_result.closest_sphere = &sphere;
    }
  }
  return intersection_result;
}

//! Compute a reflected ray with respect to normal vector
//! @param ray_vector the ray to reflect
//! @param normal_vector the normal to reflect ray_vector with respect to
static Vec3 reflect_ray(Vec3 ray_vector, Vec3 normal_vector) {
  return 2 * normal_vector * dot(normal_vector, ray_vector) - ray_vector;
}

//! Find the intersection of the ray with objects in the scene
//! @param camera_origin The origin point from which to trace the ray
//! @param ray The vector of the ray to trace
//! @param t_min The minimum t value
//! @param t_max The maximum t value
//! @param recursion_depth The limit to which this can recurse for reflections
//! @param scene The scene to trace ray through
Color trace_ray(Vec3 camera_origin, Vec3 ray, double t_min, double t_max,
                int recursion_depth, Scene* scene) {
  ClosestIntersectionResult intersection_result =
      closest_intersection(camera_origin, ray, t_min, t_max, scene);
  Sphere* closest_sphere = intersection_result.closest_sphere;
  double closest_t = intersection_result.closest_t;

  if (closest_sphere == nullptr) {
    return background_color();
  }

  // Compute the local color
  // compute the intersection point of ray and sphere
  Vec3 intersection_point = camera_origin + closest_t * ray;
  // compute sphere normal at intersection point
  Vec3 sphere_normal = intersection_point - closest_sphere->center_;
  // normalize the sphere_normal
  sphere_normal = sphere_normal / sphere_normal.length();
  Color local_color =
      closest_sphere->color_ *
      compute_lighting(intersection_point, sphere_normal, -1 * ray,
                       closest_sphere->specular_, scene);

  // If we hit the recursion limit or the object is not reflective, we're done
  double reflective = closest_sphere->reflective_;
  if (recursion_depth <= 0 || reflective <= 0) {
    return local_color;
  }

  // Compute the reflected color
  Vec3 reflected_ray = reflect_ray(-1 * ray, sphere_normal);
  double reflected_t_min = 0.001;
  double reflected_t_max = std::numeric_limits<double>::infinity();
  Color reflected_color =
      trace_ray(intersection_point, reflected_ray, reflected_t_min,
                reflected_t_max, recursion_depth - 1, scene);

  local_color = local_color * (1 - reflective) + reflected_color * reflective;
  return local_color;
}

//! Solve the quadratic equation to find where this ray intersects the sphere
QuadraticResult intersect_ray_sphere(Vec3 camera_origin, Vec3 ray,
                                     Sphere* sphere) {
  QuadraticResult result = {};

  double r = sphere->radius_;
  Vec3 co = camera_origin - sphere->center_;

  double a = dot(ray, ray);
  double b = 2 * dot(co, ray);
  double c = dot(co, co) - r * r;

  double discriminant = b * b - 4 * a * c;
  if (discriminant < 0) {
    result.t1 = std::numeric_limits<double>::infinity();
    result.t2 = std::numeric_limits<double>::infinity();
    return result;
  }

  result.t1 = (-b + std::sqrt(discriminant)) / (2 * a);
  result.t2 = (-b - std::sqrt(discriminant)) / (2 * a);
  return result;
}

//! Compute light at point with given normal
//! @param point is the point P on the surface
//! @param normal is the surface normal vector
//! @param view is the view vector from P to the camera
//! @param specular is the specular exponent of the surface
double compute_lighting(Vec3 point, Vec3 normal, Vec3 view, int32_t specular,
                        Scene* scene) {
  double intensity = 0.0;
  for (Light& light : scene->lights) {
    if (light.type_ == LightType::Ambient) {
      intensity += light.intensity_;
    } else {
      Vec3 light_vector;
      double t_max = 0.0;
      if (light.type_ == LightType::Point) {
        light_vector = light.position_ - point;
        t_max = 1.0;
      } else {
        light_vector = light.position_;
        t_max = std::numeric_limits<double>::infinity();
      }

      // Shadow check
      ClosestIntersectionResult shadow_result =
          closest_intersection(point, light_vector, 0.001, t_max, scene);
      if (shadow_result.closest_sphere != nullptr) {
        // no intensity from this light due to shadow
        continue;
      }

      // Diffuse
      double n_dot_l = dot(normal, light_vector);
      if (n_dot_l > 0) {
        intensity += light.intensity_ * n_dot_l /
                     (normal.length() * light_vector.length());
      }

      // Specular
      if (specular != -1) {
        Vec3 reflection = reflect_ray(light_vector, normal);
        double r_dot_v = dot(reflection, view);
        if (r_dot_v > 0) {
          intensity += light.intensity_ *
                       std::pow(r_dot_v / (reflection.length() * view.length()),
                                specular);
        }
      }
    }
  }
  return intensity;
}
