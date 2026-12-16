#include <SDL3/SDL.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <vector>

//! Structs

//! A point or vector in the scene
struct Vec3 {
  float x;
  float y;
  float z;

  Vec3() {
    this->x = 0.0f;
    this->y = 0.0f;
    this->z = 0.0f;
  }

  Vec3(float x, float y, float z) {
    this->x = x;
    this->y = y;
    this->z = z;
  }

  Vec3& operator+=(const Vec3& rhs) {
    this->x += rhs.x;
    this->y += rhs.y;
    this->z += rhs.z;
    return *this;
  }

  Vec3 operator+(const Vec3& rhs) const {
    Vec3 temp = *this;
    temp += rhs;
    return temp;
  }

  Vec3& operator-=(const Vec3& rhs) {
    this->x -= rhs.x;
    this->y -= rhs.y;
    this->z -= rhs.z;
    return *this;
  }

  Vec3 operator-(const Vec3& rhs) const {
    Vec3 temp = *this;
    temp -= rhs;
    return temp;
  }

  Vec3& operator*=(float scalar) {
    x *= scalar;
    y *= scalar;
    z *= scalar;
    return *this;
  }

  friend Vec3 operator*(Vec3 lhs, float scalar) {
    lhs *= scalar;
    return lhs;
  }

  friend Vec3 operator*(float scalar, Vec3 rhs) {
    rhs *= scalar;
    return rhs;
  }

  Vec3& operator/=(float scalar) {
    x /= scalar;
    y /= scalar;
    z /= scalar;
    return *this;
  }

  friend Vec3 operator/(Vec3 lhs, float scalar) {
    lhs /= scalar;
    return lhs;
  }

  friend Vec3 operator/(float scalar, Vec3 rhs) {
    rhs /= scalar;
    return rhs;
  }

  float length() const { return std::sqrt(x * x + y * y + z * z); }

  float lengthSquared() const { return x * x + y * y + z * z; }
};

//! A 24 bit color
struct Color {
  uint8_t r;
  uint8_t g;
  uint8_t b;
  // Alpha (unused right now)
  uint8_t a;

  Color() {
    this->r = 0;
    this->g = 0;
    this->b = 0;
    this->a = 0;
  }

  Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    this->r = r;
    this->g = g;
    this->b = b;
    this->a = a;
  }

  Color& operator*=(float scalar) {
    r = static_cast<uint8_t>(std::clamp(r * scalar, 0.0f, 255.0f));
    g = static_cast<uint8_t>(std::clamp(g * scalar, 0.0f, 255.0f));
    b = static_cast<uint8_t>(std::clamp(b * scalar, 0.0f, 255.0f));
    return *this;
  }

  friend Color operator*(Color lhs, float scalar) {
    lhs *= scalar;
    return lhs;
  }

  friend Color operator*(float scalar, Color rhs) {
    rhs *= scalar;
    return rhs;
  }

  Color& operator+=(const Color& rhs) {
    this->r = static_cast<uint8_t>(std::clamp(r + rhs.r, 0, 255));
    this->g = static_cast<uint8_t>(std::clamp(g + rhs.g, 0, 255));
    this->b = static_cast<uint8_t>(std::clamp(b + rhs.b, 0, 255));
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
  uint32_t width;
  //! Height of the canvas
  uint32_t height;
  std::vector<Color> pixels;

  void init(uint32_t width, uint32_t height) {
    this->width = width;
    this->height = height;
    this->pixels = std::vector<Color>(width * height, {0, 0, 0, 255});
  }

  //! Puts a color in a specific pixel
  //! X and Y are assumed to be in canvas coordinates
  //! and will be converted to screen coordinates
  void put_pixel(int32_t x, int32_t y, const Color& color) {
    int32_t canvas_width = static_cast<int32_t>(this->width);
    int32_t canvas_height = static_cast<int32_t>(this->height);
    int32_t screen_x = canvas_width / 2 + x;
    // subtract 1 below since the y axis is flipped
    int32_t screen_y = canvas_height / 2 - y - 1;

    // Check if the pixel is off screen, and if so don't do anything
    if (screen_x < 0 || screen_x >= canvas_width || screen_y < 0 ||
        screen_y >= canvas_height) {
      return;
    }

    this->pixels[static_cast<uint32_t>(screen_y) * this->width +
                 static_cast<uint32_t>(screen_x)] = color;
  }
};

//! A sphere in the scene
struct Sphere {
  float radius;
  Vec3 center;
  Color color;
  int32_t specular;
  float reflective;

  Sphere() {
    this->radius = 0.0f;
    this->center = Vec3();
    this->color = Color();
    this->specular = 0;
    this->reflective = 0.0f;
  }

  Sphere(float radius, Vec3 center, Color color, int32_t specular,
         float reflective) {
    this->radius = radius;
    this->center = center;
    this->color = color;
    this->specular = specular;
    this->reflective = reflective;
  }
};

enum class LightType { Ambient, Directional, Point };

//! A light
struct Light {
  LightType type;
  float intensity;
  //! position is direction for directional lights
  Vec3 position;

  Light()
      : type(LightType::Ambient),
        intensity(0.0f),
        position({0.0f, 0.0f, 0.0f}) {}

  Light(LightType type, float intensity, Vec3 position) {
    this->type = type;
    this->intensity = intensity;
    this->position = position;
  }

  Light(LightType type, float intensity) {
    this->type = type;
    this->intensity = intensity;
    this->position = {0.0f, 0.0f, 0.0f};
  }
};

//! The scene
struct Scene {
  //! Position of the camera in the scene
  Vec3 camera_origin;
  //! Width of the viewport
  float viewport_width;
  //! Height of the viewport
  float viewport_height;
  //! Distance between camera_origin and viewport
  float viewport_distance;
  //! Spheres in the scene
  std::vector<Sphere> spheres;
  //! Lights in the scene
  std::vector<Light> lights;
};

//! Result of quadratic equation
struct QuadraticResult {
  float t1;
  float t2;
};

//! Result of closest intersection calculation
struct ClosestIntersectionResult {
  //! t value of the closest intersection
  float closest_t;
  //! Pointer to sphere in the scene. Owned by scene vector
  Sphere* closest_sphere;
};

//! Function Definitions
void paint_canvas(Scene* scene, Canvas* canvas);

Vec3 canvas_to_viewport(float x, float y, Scene* scene, Canvas* canvas);

Color trace_ray(Vec3 camera_origin, Vec3 ray, float t_min, float t_max,
                int recursion_depth, Scene* scene);

QuadraticResult intersect_ray_sphere(Vec3 camera_origin, Vec3 ray,
                                     Sphere* sphere);

float compute_lighting(Vec3 point, Vec3 normal, Vec3 view, int32_t specular,
                       Scene* scene);

float dot(const Vec3& a, const Vec3& b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}

//! Constants

//! Screen dimensions in pixels
//! The screen is assumed to be the entire window
constexpr int SCREEN_WIDTH = 600;
constexpr int SCREEN_HEIGHT = 600;
const Color BACKGROUND_COLOR = Color(0, 0, 0, 255);

int main(void) {
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("SDL_Init failed: %s", SDL_GetError());
    return 1;
  }

  SDL_Window* window =
      SDL_CreateWindow("Graphics from Scratch", SCREEN_WIDTH, SCREEN_HEIGHT, 0);
  if (!window) {
    SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
    SDL_Quit();
    return 1;
  }

  // Initialize structs for rendering
  Scene scene = {};
  scene.camera_origin = {0, 0, 0};
  scene.viewport_width = 1;
  scene.viewport_height = 1;
  scene.viewport_distance = 1;

  scene.spheres.emplace_back(1, Vec3(0, -1, 3), Color(255, 0, 0, 255), 500,
                             0.2);
  scene.spheres.emplace_back(1, Vec3(2, 0, 4), Color(0, 0, 255, 255), 500, 0.3);
  scene.spheres.emplace_back(1, Vec3(-2, 0, 4), Color(0, 255, 0, 255), 10, 0.4);
  scene.spheres.emplace_back(5000, Vec3(0, -5001, 0), Color(255, 255, 0, 255),
                             1000, 0.5);

  scene.lights.emplace_back(LightType::Ambient, 0.2f);
  scene.lights.emplace_back(LightType::Point, 0.6f, Vec3(2.0f, 1.0f, 0.0f));
  scene.lights.emplace_back(LightType::Directional, 0.2f,
                            Vec3(1.0f, 4.0f, 4.0f));

  Canvas canvas = {};
  canvas.init(SCREEN_WIDTH, SCREEN_HEIGHT);
  SDL_Surface* canvas_surface = SDL_CreateSurfaceFrom(
      SCREEN_WIDTH, SCREEN_HEIGHT, SDL_PIXELFORMAT_ABGR8888,
      canvas.pixels.data(), static_cast<int32_t>(canvas.width * sizeof(Color)));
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
  int32_t width = static_cast<int32_t>(canvas->width);
  int32_t height = static_cast<int32_t>(canvas->height);
  for (int32_t x = (-1 * width) / 2; x < (width / 2); ++x) {
    for (int32_t y = (-1 * height) / 2; y < (height / 2); ++y) {
      Vec3 ray = canvas_to_viewport(x, y, scene, canvas);
      float t_min = 1.0f;
      float t_max = std::numeric_limits<float>::infinity();
      uint8_t recursion_depth = 3;
      Color color = trace_ray(scene->camera_origin, ray, t_min, t_max,
                              recursion_depth, scene);
      canvas->put_pixel(x, y, color);
    }
  }
}

//! Convert a canvas point to a viewport point
Vec3 canvas_to_viewport(float x, float y, Scene* scene, Canvas* canvas) {
  Vec3 point = {};
  point.x = x * (scene->viewport_width / canvas->width);
  point.y = y * (scene->viewport_height / canvas->height);
  point.z = scene->viewport_distance;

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
ClosestIntersectionResult closest_intersection(Vec3 origin_point,
                                               Vec3 ray_vector, float t_min,
                                               float t_max, Scene* scene) {
  ClosestIntersectionResult intersection_result = {};
  intersection_result.closest_t = std::numeric_limits<float>::infinity();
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
Vec3 reflect_ray(Vec3 ray_vector, Vec3 normal_vector) {
  return 2 * normal_vector * dot(normal_vector, ray_vector) - ray_vector;
}

//! Find the intersection of the ray with objects in the scene
//! @param camera_origin The origin point from which to trace the ray
//! @param ray The vector of the ray to trace
//! @param t_min The minimum t value
//! @param t_max The maximum t value
//! @param recursion_depth The limit to which this can recurse for reflections
//! @param scene The scene to trace ray through
Color trace_ray(Vec3 camera_origin, Vec3 ray, float t_min, float t_max,
                int recursion_depth, Scene* scene) {
  ClosestIntersectionResult intersection_result =
      closest_intersection(camera_origin, ray, t_min, t_max, scene);
  Sphere* closest_sphere = intersection_result.closest_sphere;
  float closest_t = intersection_result.closest_t;

  if (closest_sphere == nullptr) {
    return BACKGROUND_COLOR;
  }

  // Compute the local color
  // compute the intersection point of ray and sphere
  Vec3 intersection_point = camera_origin + closest_t * ray;
  // compute sphere normal at intersection point
  Vec3 sphere_normal = intersection_point - closest_sphere->center;
  // normalize the sphere_normal
  sphere_normal = sphere_normal / sphere_normal.length();
  Color local_color =
      closest_sphere->color * compute_lighting(intersection_point,
                                               sphere_normal, -1 * ray,
                                               closest_sphere->specular, scene);

  // If we hit the recursion limit or the object is not reflective, we're done
  float reflective = closest_sphere->reflective;
  if (recursion_depth <= 0 || reflective <= 0) {
    return local_color;
  }

  // Compute the reflected color
  Vec3 reflected_ray = reflect_ray(-1 * ray, sphere_normal);
  float reflected_t_min = 0.001;
  float reflected_t_max = std::numeric_limits<float>::infinity();
  Color reflected_color =
      trace_ray(intersection_point, reflected_ray, reflected_t_min,
                reflected_t_max, recursion_depth - 1, scene);

  return local_color * (1 - reflective) + reflected_color * reflective;
}

//! Solve the quadratic equation to find where this ray intersects the sphere
QuadraticResult intersect_ray_sphere(Vec3 camera_origin, Vec3 ray,
                                     Sphere* sphere) {
  QuadraticResult result = {};

  float r = sphere->radius;
  Vec3 co = camera_origin - sphere->center;

  float a = dot(ray, ray);
  float b = 2 * dot(co, ray);
  float c = dot(co, co) - r * r;

  float discriminant = b * b - 4 * a * c;
  if (discriminant < 0) {
    result.t1 = std::numeric_limits<float>::infinity();
    result.t2 = std::numeric_limits<float>::infinity();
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
float compute_lighting(Vec3 point, Vec3 normal, Vec3 view, int32_t specular,
                       Scene* scene) {
  float intensity = 0.0f;
  for (Light& light : scene->lights) {
    if (light.type == LightType::Ambient) {
      intensity += light.intensity;
    } else {
      Vec3 light_vector;
      float t_max = 0.0f;
      if (light.type == LightType::Point) {
        light_vector = light.position - point;
        t_max = 1.0f;
      } else {
        light_vector = light.position;
        t_max = std::numeric_limits<float>::infinity();
      }

      // Shadow check
      ClosestIntersectionResult shadow_result =
          closest_intersection(point, light_vector, 0.001, t_max, scene);
      if (shadow_result.closest_sphere != nullptr) {
        // no intensity from this light due to shadow
        continue;
      }

      // Diffuse
      float n_dot_l = dot(normal, light_vector);
      if (n_dot_l > 0) {
        intensity += light.intensity * n_dot_l /
                     (normal.length() * light_vector.length());
      }

      // Specular
      if (specular != -1) {
        Vec3 reflection = reflect_ray(light_vector, normal);
        float r_dot_v = dot(reflection, view);
        if (r_dot_v > 0) {
          intensity += light.intensity *
                       std::pow(r_dot_v / (reflection.length() * view.length()),
                                specular);
        }
      }
    }
  }
  return intensity;
}
