#pragma once

#include "light.h"
#include "object.h"

//! @brief A scene to render
struct Scene {
  //! @brief The width of the viewport in scene units
  double viewport_width_;
  //! @brief The height of the viewport in scene units
  double viewport_height_;
  //! @brief The distance between camera and viewport plane in scene units
  double viewport_distance_;
  //! @brief Instances of objects in the scene
  std::vector<ObjectInstance> instances_;
  //! @brief Lights in the scene
  std::vector<Light> lights_;
};
