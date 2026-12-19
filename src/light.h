#pragma once

#include "vector.h"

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
