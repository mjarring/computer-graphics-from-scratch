#pragma once

#include <cstdint>

#include "color.h"
#include "vector.h"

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
