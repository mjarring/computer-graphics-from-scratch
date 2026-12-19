#pragma once

#include "matrix.h"
#include "vector.h"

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
