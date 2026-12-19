#include <SDL3/SDL.h>

#include <cmath>
#include <cstdint>
#include <limits>
#include <vector>

#include "camera.h"
#include "canvas.h"
#include "color.h"
#include "light.h"
#include "matrix.h"
#include "sphere.h"
#include "vector.h"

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
